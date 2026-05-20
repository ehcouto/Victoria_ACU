/**
 *  @file      DeblockingManager.c
 *
 *  @brief      Basic description of file contents
 *
 *  @details
 *
 *  @copyright  Copyright 2018. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "DeblockingManager.h"
#include "DeblockingManager_prv.h"
#include "C_Extensions.h"
#include "Mci.h"
#include "SettingFile.h"
#include "string.h"


//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------


//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
#ifndef DEBLOCKING_SETTINGFILE_SUPPORT
    #define DEBLOCKING_SETTINGFILE_SUPPORT  ENABLED         // disabled mode shall be only temporary till Gese implementation is available
#endif

static DEBLOCKING_PARAMS_TYPE Deblocking_Params;


typedef union
{
    struct
    {
        uint16 params_loaded               :  1;    //!< deblocking parameters are loaded
        uint16 request_pending             :  1;    //!< deblocking request is pending
        uint16 error                       :  1;    //!< error occurs during the last deblocking sequence
        uint16 reserved                    : 13;    //!< Reserved bits
    } bit;
    uint16 all;                                     //!< Deblocking manager Flags
} DEBLOCKING_MANAGER_FLAGS_TYPE;                    //!< Type containing flags for Deblocking manager


static DEBLOCKING_MANAGER_FLAGS_TYPE Deblocking_Flags;



//! Unique names used to identify states of the Deblocking state machine.
typedef enum DEBLOCKING_MANAGER_STATE_ENUM
{
    STATE_DEBLOCKING_NONE                 = 0,
    STATE_DEBLOCKING_INIT                 = 1,   //!< (initial_state)
    STATE_DEBLOCKING_IDLE                 = 2,
    STATE_DEBLOCKING_RUNNING              = 3,
    STATE_DEBLOCKING_COMPLETED            = 4,
    STATE_DEBLOCKING_ERROR                = 6,
} DEBLOCKING_STATE_TYPE;

//! The state variable for the Deblocking state machine.
static DEBLOCKING_STATE_TYPE Deblocking_State;

static sint32 Deblocking_Speed;    // final speed to be executed at the end of deblocking sequence
static sint32 Deblocking_Ramp;     // final acceleration to be executed at the end of deblocking sequence

static uint16 Deblocking_Counter;  // tracking the time elapsed
static uint16 Deblocking_Step;     // tracking the number of steps
static sint32 Deblocking_Angle;    // actual deblocking angle



static void DeblockingSMInitialize(void);
static void DeblockingSMExecute(void);
static void ResetDeblocking(void);
static void RunDeblocking(void);






//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      It Initializes the module DeblockingManager and its variables
 *
 */
void DeblockingManager__Initialize(void)
{
    Deblocking_Flags.bit.params_loaded = FALSE;
    DeblockingSMInitialize();
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Write the address of Deblocking Manager parameters.
 *  @details
 *
 * @return  TRUE - value accepted
 *          FALSE - value denied - default answer.
 */
BOOL_TYPE DeblockingManager__SetParams(uint16  displ)
{
    DEBLOCKING_PARAMS_DISPL_TYPE* parameter;
#if (DEBLOCKING_SETTINGFILE_SUPPORT == ENABLED)
    SETTINGFILE_LOADER_TYPE deblocking_prm_flash_ptr;
    // loading from setting file in Flash
    if(SettingFile__BasicLoader(SF_PTR_MCU_ALGORITHMS, displ, &deblocking_prm_flash_ptr) == PASS)
    {
        parameter = (DEBLOCKING_PARAMS_DISPL_TYPE*)deblocking_prm_flash_ptr.Data; //lint !e927 Suppress Info: cast from pointer to pointer [MISRA 2004 Rule 11.4]
#else
    // Parameters internal initialization
    if (displ == DISPL_MCU_DEBLOCKING_WASH)
    {
        parameter = (DEBLOCKING_PARAMS_DISPL_TYPE*)Deblocking_Wash_Displ;
    }
    else
    {
        parameter = (DEBLOCKING_PARAMS_DISPL_TYPE*)Deblocking_Drain_Displ;
    }
    if (parameter!=NULL)
    {
#endif
        // assigning deblocking parameters
        Deblocking_Params.Dc_Current_Ampl = parameter->Dc_Current_Ampl;
        Deblocking_Params.Step_Duration   = (parameter->Step_Duration * DEBLOCKING_BACKGROUND_FREQ)/100;
        Deblocking_Params.Total_Steps     = parameter->Electrical_Rev * DEBLOCKING_STEP_PER_REV;
        Deblocking_Flags.bit.params_loaded = TRUE;
    }
    else
    {
        Deblocking_Flags.bit.params_loaded = FALSE;
    }

    // re-initialize the deblocking state machine
    DeblockingSMInitialize();

    return ((BOOL_TYPE)(Deblocking_Flags.bit.params_loaded));
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Get parameters loaded status.
 *  @details
 *
 * @return  TRUE - parameters are loaded
 *          FALSE - parameters not loaded
 */
BOOL_TYPE DeblockingManager__GetParameterLoaded(void)
{
    return ((BOOL_TYPE)(Deblocking_Flags.bit.params_loaded));
}



void DeblockingManager__Background(void)
{
    DeblockingSMExecute();
}

BOOL_TYPE DeblockingManager__StartSequence(sint32 speed_rpm, sint32 ramp_rpm_per_s)
{
    BOOL_TYPE ret_val = FALSE;
    if ((Deblocking_State == STATE_DEBLOCKING_IDLE) && (Deblocking_Flags.bit.request_pending == FALSE))
    {  // new pending deblocking request to be processed
        Deblocking_Speed = speed_rpm;
        Deblocking_Ramp  = ramp_rpm_per_s;
        Deblocking_Flags.bit.request_pending = TRUE;
        ret_val = TRUE;
    }
    return ret_val;
}



BOOL_TYPE DeblockingManager__IsNotRunning(void)
{
    BOOL_TYPE ret_val = FALSE;
    if ((Deblocking_State == STATE_DEBLOCKING_IDLE)||(Deblocking_State == STATE_DEBLOCKING_INIT))
    {
        ret_val = TRUE;
    }
    return ret_val;
}

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 * The initialization function for the Deblocking state machine.
 * This function resets the state machine to the initial state.
 *
 */
static void DeblockingSMInitialize(void)
{

    Deblocking_State = STATE_DEBLOCKING_INIT;
    ResetDeblocking();
}




//---------------------------------------------------------------------------------------------------------------------
/**
 * The main execution function for the Deblocking state machine.
 * This function should be called periodically while the state machine is running.
 *
     @startuml{Deblocking_State_Machine.png}

        title Deblocking state machine

        [*] --> STATE_DEBLOCKING_INIT

        STATE_DEBLOCKING_INIT : Waits until parameters are loaded properly
        STATE_DEBLOCKING_INIT --> STATE_DEBLOCKING_IDLE : [params_loaded == TRUE]

        STATE_DEBLOCKING_IDLE : Deblocking procedure is idling.
        STATE_DEBLOCKING_IDLE --> STATE_DEBLOCKING_RUNNING : [request_pending == TRUE && Manual Injection command accepted]
        STATE_DEBLOCKING_IDLE --> STATE_DEBLOCKING_ERROR : [request_pending == TRUE && Manual Injection command rejected]
        STATE_DEBLOCKING_IDLE --> STATE_DEBLOCKING_INIT : [DeblockingManager__SetParams called]

        STATE_DEBLOCKING_RUNNING : Deblocking procedure is in progress
        STATE_DEBLOCKING_RUNNING : Entry / ResetDeblocking() and start Manual Injection
        STATE_DEBLOCKING_RUNNING : Do / RunDeblocking()
        STATE_DEBLOCKING_RUNNING --> STATE_DEBLOCKING_ERROR : [Manual Injection command rejected]
        STATE_DEBLOCKING_RUNNING --> STATE_DEBLOCKING_COMPLETED : [Total Steps reached]
        STATE_DEBLOCKING_RUNNING --> STATE_DEBLOCKING_INIT : [DeblockingManager__SetParams called]

        STATE_DEBLOCKING_COMPLETED : Deblocking sequence is completed
        STATE_DEBLOCKING_COMPLETED : Entry / Send Stop Motor Command
        STATE_DEBLOCKING_COMPLETED : Do / Wait for Motor Idle
        STATE_DEBLOCKING_COMPLETED --> STATE_DEBLOCKING_IDLE : [Motor is in idle && Mci Run Command is accepted]
        STATE_DEBLOCKING_COMPLETED --> STATE_DEBLOCKING_ERROR : [Motor is in idle && Mci Run Command is rejected]
        STATE_DEBLOCKING_COMPLETED --> STATE_DEBLOCKING_INIT : [DeblockingManager__SetParams called]

        STATE_DEBLOCKING_ERROR : Deblocking procedure is in error
        STATE_DEBLOCKING_ERROR : Do / Set the error flag and Stop the motor if it is still in manual injection mode,
        STATE_DEBLOCKING_ERROR --> STATE_DEBLOCKING_IDLE : [always true]
    @enduml
 */
static void DeblockingSMExecute(void)
{
    switch(Deblocking_State)
    {
        case STATE_DEBLOCKING_INIT:
            if (Deblocking_Flags.bit.params_loaded  == TRUE)
            {
                Deblocking_State = STATE_DEBLOCKING_IDLE;
            }
            break;

        case STATE_DEBLOCKING_IDLE:
            if (Deblocking_Flags.bit.request_pending == TRUE)
            {
                // on entry for STATE_DEBLOCKING_RUNNING
                ResetDeblocking();
                if (Mci__Manual_Injection(MOTOR0,MCI_MANUAL_INJECTION_DC_CURRENT, Deblocking_Params.Dc_Current_Ampl, DC_CURRENT_RAMP, Deblocking_Angle, 0) == MCI_CMD_ACCEPTED)
                {
                    // command accepted
                    Deblocking_State = STATE_DEBLOCKING_RUNNING;
                }
                else
                {
                    // command rejected
                    Deblocking_State = STATE_DEBLOCKING_ERROR;
                }
            }
            break;

        case STATE_DEBLOCKING_RUNNING:
            if (Mci__GetDigital(MOTOR0, MCI_DI_IDLE))  // if manual control mode stopped from outside
            {
                Deblocking_State = STATE_DEBLOCKING_ERROR;
            }
            else
            {
                RunDeblocking();  // do function
                if (Deblocking_Flags.bit.error == TRUE)   // guard exit for error
                {
                    Deblocking_State = STATE_DEBLOCKING_ERROR;
                }
                else if (Deblocking_Step > Deblocking_Params.Total_Steps)  // guard exit for completed
                {
                    Mci__Stop(MOTOR0,  STOP_RAMP);                      // entry function  -- Mci stop command is always accepted
                    Deblocking_State = STATE_DEBLOCKING_COMPLETED;
                }
            }
            break;

        case STATE_DEBLOCKING_COMPLETED:
            if (Mci__GetDigital(MOTOR0, MCI_DI_IDLE))  // guard exit
            {
                 if (Mci__Run(MOTOR0, Deblocking_Speed, Deblocking_Ramp) == MCI_CMD_ACCEPTED)
                 {
                     Deblocking_State = STATE_DEBLOCKING_IDLE;
                 }
                 else
                 {
                     Deblocking_State = STATE_DEBLOCKING_ERROR;
                 }
            }
            break;

        case STATE_DEBLOCKING_ERROR:
            Deblocking_Flags.bit.error = TRUE;
            if (Mci__GetAnalog(MOTOR0,MCI_AI_INTERNAL_MCI_STATE) == MCI_MANUAL_CONTROL)  // if stucked in manual control mode
            {
                Mci__Stop(MOTOR0, STOP_RAMP);  // stop the motor
            }
            Deblocking_State = STATE_DEBLOCKING_IDLE;
            break;

        default:
            // There is nothing to do for all other values of Deblocking_State.
            break;
    }
}




static void RunDeblocking(void)
{

    Deblocking_Counter++;
    if (Deblocking_Counter > Deblocking_Params.Step_Duration)
    {
        Deblocking_Counter = 0;

        if (Deblocking_Step <= Deblocking_Params.Total_Steps)
        {
            // update the angle according to the running speed direction
            if (Deblocking_Speed >= 0)
            {
                Deblocking_Angle -= STEP_ANGLE;
            }
            else
            {
                Deblocking_Angle += STEP_ANGLE;
            }
            // update the DC injection angle
            if (Mci__Manual_Injection(MOTOR0, MCI_MANUAL_INJECTION_DC_CURRENT, Deblocking_Params.Dc_Current_Ampl, DC_CURRENT_RAMP, Deblocking_Angle, 0) != MCI_CMD_ACCEPTED)
            {   // Command rejected --> throw an error
                Deblocking_Flags.bit.error = TRUE;
            }
            Deblocking_Step++;
        }
    }
}


static void ResetDeblocking(void)
{
    // initialize deblocking variables
    Deblocking_Counter = 0;
    Deblocking_Step = 0;
    Deblocking_Angle = START_ANGLE;
    Deblocking_Flags.bit.error = FALSE;
    Deblocking_Flags.bit.request_pending = FALSE;
}

