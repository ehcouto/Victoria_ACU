/**
 *  @file       
 *  @defgroup   CLASS_B
 *
 *  @brief      Safety Relevant Motor Switch module
 *
 *  @details    Detailed description of the file contents
 *
 *
   @startuml{SRMotorSwitch_sm.png}
    title SRMotorSwitch State Machine
    ' use uint32 counter


    [*] --> Init

    Init: entry / LoadParameters()
    Init: do / WaitForInitialization()
    Init --> CheckNullCurrents : evInitComplete

    CheckNullCurrents: do / WaitForCurrentNull()
    CheckNullCurrents --> StoppedLoad : evNullCurrentsDetected\n/ SwitchRelay()
    CheckNullCurrents --> Error : evTimeoutNullCurrents

    StoppedLoad --> CheckFeedbackConsistencyFirst : evSwitchCommandReceived\n/ SetSrParameters()
    StoppedLoad --> Error : evCurrentsDetected

    CheckFeedbackConsistencyFirst: entry / SwitchFirstCheck()
    CheckFeedbackConsistencyFirst: do / CheckFeedback()\n\tCheckForMotorStopped()
    CheckFeedbackConsistencyFirst --> CheckFeedbackConsistencySecond : evFeedbackValid
    CheckFeedbackConsistencyFirst --> Error : evFeedbackNotValid
    CheckFeedbackConsistencyFirst --> Error : evCurrentsDetected

    CheckFeedbackConsistencySecond: entry / SwitchSecondCheck()
    CheckFeedbackConsistencySecond: do / CheckFeedback()\n\tCheckForMotorStopped()
    CheckFeedbackConsistencySecond --> DrivingLoad : evFeedbackValid
    CheckFeedbackConsistencySecond --> Error : evFeedbackNotValid
    CheckFeedbackConsistencySecond --> Error : evCurrentsDetected

    DrivingLoad: entry / AssignActualLoad()
    DrivingLoad: do / PeriodicCheckFeedback()
    DrivingLoad: exit / OnExitDriving()
    DrivingLoad --> DrivingLoad : evFeedbackValid
    DrivingLoad --> Error : evFeedbackNotValid
    DrivingLoad --> StoppedLoad : evNullCurrentsDetected

    Error: entry / SRMotorSafetyMgr__ForceStop()
    Error: do / WaitErrorTimeout()
    Error --> CheckNullCurrents : evTimeoutError

    @enduml
 *
 *  @copyright  Copyright 2018-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "SRMotorSwitch.h"
#include "SRMotorSwitch_prv.h"
#include "SRData.h"
#include "Micro.h"
#include "SettingFile.h"
#include "SRMotorSafetyMgr.h"
#include "Crc16.h"
#include <string.h>
//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------

#ifndef COMPILE_4_SIMULINK
typedef uint32 addr_t;
#else
typedef uint64 addr_t;
#endif


#define  DISPL_SR_MOTOR_SIZE                 sizeof(MOTOR_SAFETY_PARAMS_TYPE)
// sum all displacement sizes selected for RAM buffering
#define  MCI_CLASS_B_PARAMETERS_SIZE_RAM     DISPL_SR_MOTOR_SIZE + DISPL_SR_MOTOR_SIZE

// default overload init temperature in case of no VSM drain pump
#define OVERLOAD_TEMP_INIT_DEFAULT     25

//! Unique names used to identify states of the SR Motor Switch state machine.
typedef enum SR_MOTOR_SWITCH_STATE_ENUM
{
    STATE_SR_MOTOR_SWITCH_NONE                              = 0,

    STATE_SR_MOTOR_SWITCH_INIT                              = 1, //!< (initial_state)
    STATE_SR_MOTOR_SWITCH_CHECK_NULL_CURRENTS               = 2,
    STATE_SR_MOTOR_SWITCH_STOPPED_LOAD                      = 3,
    STATE_SR_MOTOR_SWITCH_ERROR                             = 4,
    STATE_SR_MOTOR_SWITCH_CHECK_FEEDBACK_CONSISTENCY_FIRST  = 5,
    STATE_SR_MOTOR_SWITCH_CHECK_FEEDBACK_CONSISTENCY_SECOND = 6,
    STATE_SR_MOTOR_SWITCH_DRIVING_LOAD                      = 7,

    STATE_SR_MOTOR_SWITCH_END                               = 8
} SR_MOTOR_SWITCH_STATE_TYPE;

//! SR Parameters sequential RAM allocation
uint8 SR_Mci_Params_Ram[MCI_CLASS_B_PARAMETERS_SIZE_RAM];
//! SR Parameters displacement pointers
addr_t SR_Mci_SF_Displs[SRMOTORSWITCH_LOAD_NUMBER];
MOTOR_SAFETY_PARAMS_TYPE* SR_Cooling_Params;

static SRMOTORSWITCH_LOAD_TYPE SR_Requested_Load;
static SRMOTORSWITCH_LOAD_TYPE SR_Actual_Load;
static uint8 SR_Driving_State;
static uint32 SR_Fbk_Signal_Debounce_Counter;
static uint8 SR_Actual_Fbk_Signal;
static uint8 SR_Fbk_Signal_K_1;
static BOOL_TYPE SR_Motor_Switch_Fault_Holder;
static float32 SR_Cooling_Temperature;
static uint32 SR_Cooling_Counter;
//! The state variable for the SR Motor Switch state machine.
//! State machines with a history pseudostate may write to this variable during initialization.
//! Other state machines must only write to this variable through auto-generated functions.
static SR_MOTOR_SWITCH_STATE_TYPE SR_Motor_Switch_State;

//! The transition variable for the SR Motor Switch state machine.
//! Flag used by the state machine to track when a transition occurs in the middle of a state's
//! Entry() or Do() action that contains more than one function.
static BOOL_TYPE SR_Motor_Switch_Transitioned;

//! The counter variable for the SR Motor Switch state machine.
//! The auto-generated code automatically sets it to zero upon changing states.
//! The auto-generated code automatically increments it while running.
static uint32 SR_Motor_Switch_Up_Counter;

static uint8 NSR_Requested_Load;
static uint8 NSR_Actual_Load;
static uint8 NSR_Driving_State;
static uint32 NSR_Fbk_Signal_Debounce_Counter;
static uint8 NSR_Actual_Fbk_Signal;
static uint8 NSR_Fbk_Signal_K_1;
static uint8 NSR_Motor_Switch_Fault_Holder;
static uint8 NSR_Motor_Switch_State;
static uint8 NSR_Motor_Switch_Transitioned;
static uint32 NSR_Motor_Switch_Up_Counter;
static float32 NSR_Cooling_Temperature;
static uint32 NSR_Cooling_Counter;

//-------------------------------------- PRIVATE (Macros) -------------------------------------
// CHECK Macro defs
//lint -emacro( 928, SR_MOTORSWITCH_CHECK_REQUESTED_LOAD )
#define SR_MOTORSWITCH_CHECK_REQUESTED_LOAD()                       SRData__CheckByte((uint8*)&SR_Requested_Load, (uint8*)&NSR_Requested_Load)
//lint -emacro( 928, SR_MOTORSWITCH_CHECK_ACTUAL_LOAD )
#define SR_MOTORSWITCH_CHECK_ACTUAL_LOAD()                          SRData__CheckByte((uint8*)&SR_Actual_Load, (uint8*)&NSR_Actual_Load)
//lint -emacro( 928, SR_MOTORSWITCH_CHECK_DRIVING_STATE )
#define SR_MOTORSWITCH_CHECK_DRIVING_STATE()                        SRData__CheckByte(&SR_Driving_State, &NSR_Driving_State)
//lint -emacro( 928, SR_MOTORSWITCH_CHECK_SIGNAL_DEBOUNCE_COUNTER )
#define SR_MOTORSWITCH_CHECK_SIGNAL_DEBOUNCE_COUNTER()              SRData__CheckLong(&SR_Fbk_Signal_Debounce_Counter, &NSR_Fbk_Signal_Debounce_Counter)
//lint -emacro( 928, SR_MOTORSWITCH_CHECK_ACTUAL_FBK_SIGNAL )
#define SR_MOTORSWITCH_CHECK_ACTUAL_FBK_SIGNAL()                    SRData__CheckByte(&SR_Actual_Fbk_Signal, &NSR_Actual_Fbk_Signal)
//lint -emacro( 928, SR_MOTORSWITCH_CHECK_FBK_SIGNAL_K_1 )
#define SR_MOTORSWITCH_CHECK_FBK_SIGNAL_K_1()                       SRData__CheckByte(&SR_Fbk_Signal_K_1, &NSR_Fbk_Signal_K_1)
//lint -emacro( 928, SR_MOTORSWITCH_CHECK_FAULT_HOLDER)
#define SR_MOTORSWITCH_CHECK_FAULT_HOLDER()                         SRData__CheckByte((uint8*)&SR_Motor_Switch_Fault_Holder, (uint8*)&NSR_Motor_Switch_Fault_Holder)
//lint -emacro( 928, SR_MOTORSWITCH_CHECK_STATE )
#define SR_MOTORSWITCH_CHECK_STATE()                                SRData__CheckByte((uint8*)&SR_Motor_Switch_State, (uint8*)&NSR_Motor_Switch_State)
//lint -emacro( 928, SR_MOTORSWITCH_CHECK_TRANSITIONED )
#define SR_MOTORSWITCH_CHECK_TRANSITIONED()                         SRData__CheckByte((uint8*)&SR_Motor_Switch_Transitioned, (uint8*)&NSR_Motor_Switch_Transitioned)
//lint -emacro( 928, SR_MOTORSWITCH_CHECK_UP_COUNTER )
#define SR_MOTORSWITCH_CHECK_UP_COUNTER()                           SRData__CheckLong(&SR_Motor_Switch_Up_Counter, &NSR_Motor_Switch_Up_Counter)
//lint -emacro( 928, SR_MOTORSWITCH_CHECK_COOLING_TEMPERATURE )
#define SR_MOTORSWITCH_CHECK_COOLING_TEMPERATURE()                  SRData__CheckFloat(&SR_Cooling_Temperature, &NSR_Cooling_Temperature)
//lint -emacro( 928, SR_MOTORSWITCH_CHECK_COOLING_COUNTER )
#define SR_MOTORSWITCH_CHECK_COOLING_COUNTER()                      SRData__CheckLong(&SR_Cooling_Counter, &NSR_Cooling_Counter)

// UPDATE Macro defs
//lint -emacro( 928, SR_MOTORSWITCH_UPDATE_REQUESTED_LOAD )
#define SR_MOTORSWITCH_UPDATE_REQUESTED_LOAD(value)                 SRData__UpdateByte((uint8*)&SR_Requested_Load, (uint8*)&NSR_Requested_Load, value)
//lint -emacro( 928, SR_MOTORSWITCH_UPDATE_ACTUAL_LOAD )
#define SR_MOTORSWITCH_UPDATE_ACTUAL_LOAD(value)                    SRData__UpdateByte((uint8*)&SR_Actual_Load, (uint8*)&NSR_Actual_Load, value)
//lint -emacro( 928, SR_MOTORSWITCH_UPDATE_DRIVING_STATE )
#define SR_MOTORSWITCH_UPDATE_DRIVING_STATE(value)                  SRData__UpdateByte(&SR_Driving_State, &NSR_Driving_State, value)
//lint -emacro( 928, SR_MOTORSWITCH_UPDATE_SIGNAL_DEBOUNCE_COUNTER )
#define SR_MOTORSWITCH_UPDATE_SIGNAL_DEBOUNCE_COUNTER(value)        SRData__UpdateLong(&SR_Fbk_Signal_Debounce_Counter, &NSR_Fbk_Signal_Debounce_Counter, value)
//lint -emacro( 928, SR_MOTORSWITCH_UPDATE_ACTUAL_FBK_SIGNAL )
#define SR_MOTORSWITCH_UPDATE_ACTUAL_FBK_SIGNAL(value)              SRData__UpdateByte(&SR_Actual_Fbk_Signal, &NSR_Actual_Fbk_Signal, value)
//lint -emacro( 928, SR_MOTORSWITCH_UPDATE_FBK_SIGNAL_K_1 )
#define SR_MOTORSWITCH_UPDATE_FBK_SIGNAL_K_1(value)                 SRData__UpdateByte(&SR_Fbk_Signal_K_1, &NSR_Fbk_Signal_K_1, value)
//lint -emacro( 928, SR_MOTORSWITCH_UPDATE_FAULT_HOLDER )
#define SR_MOTORSWITCH_UPDATE_FAULT_HOLDER(value)                   SRData__UpdateByte((uint8*)&SR_Motor_Switch_Fault_Holder, (uint8*)&NSR_Motor_Switch_Fault_Holder, value)
//lint -emacro( 928, SR_MOTORSWITCH_UPDATE_STATE )
#define SR_MOTORSWITCH_UPDATE_STATE(value)                          SRData__UpdateByte((uint8*)&SR_Motor_Switch_State, (uint8*)&NSR_Motor_Switch_State, value)
//lint -emacro( 928, SR_MOTORSWITCH_UPDATE_TRANSITIONED )
#define SR_MOTORSWITCH_UPDATE_TRANSITIONED(value)                   SRData__UpdateByte((uint8*)&SR_Motor_Switch_Transitioned, (uint8*)&NSR_Motor_Switch_Transitioned, value)
//lint -emacro( 928, SR_MOTORSWITCH_UPDATE_UP_COUNTER )
#define SR_MOTORSWITCH_UPDATE_UP_COUNTER(value)                     SRData__UpdateLong(&SR_Motor_Switch_Up_Counter, &NSR_Motor_Switch_Up_Counter, value)
//lint -emacro( 928, SR_MOTORSWITCH_UPDATE_COOLING_TEMPERATURE )
#define SR_MOTORSWITCH_UPDATE_COOLING_TEMPERATURE(value)            SRData__UpdateFloat(&SR_Cooling_Temperature, &NSR_Cooling_Temperature, value)
//lint -emacro( 928, SR_MOTORSWITCH_UPDATE_COOLING_COUNTER )
#define SR_MOTORSWITCH_UPDATE_COOLING_COUNTER(value)                SRData__UpdateLong(&SR_Cooling_Counter, &NSR_Cooling_Counter, value)

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================

static BOOL_TYPE IsSwitchSequenceInProgress(void);
static uint8 CheckSafetyParameters(void);

// -- Private Function Prototypes used by the state machine for customization functions --
static void AssignActualLoad(void);
static void CheckFeedback(void);
static void CheckForMotorStopped(void);
static void LoadParameters(void);
static void OnExitDriving(void);
static void PeriodicCheckFeedback(void);
static void SetSrParameters(void);
static void SwitchFirstCheck(void);
static void SwitchRelay(void);
static void SwitchSecondCheck(void);
static void UpdateCoolingModel(void);
static void WaitErrorTimeout(void);
static void WaitForCurrentNull(void);
static void WaitForInitialization(void);

// -- Private Function Prototypes used by the state machine for standard state machine functions --
static void EventCurrentsDetected(void);
static void EventFeedbackNotValid(void);
static void EventFeedbackValid(void);
static void EventInitComplete(void);
static void EventNullCurrentsDetected(void);
static void EventSwitchCommandReceived(void);
static void EventTimeoutError(void);
static void EventTimeoutNullCurrents(void);
static void SRMotorSwitchExecute(void);
static void SRMotorSwitchInitialize(void);

//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      It Initializes the module SRMotorSwitch and its variables
 *
 */
void SRMotorSwitch__Initialize(void)
{
    SRMOTORSWITCH_FLOW_INITIALIZE_BEGIN();

    SRMOTORSWITCH__DRIVE_INIT();
    SRMOTORSWITCH__FEEDBACK_INIT();

    SR_MOTORSWITCH_UPDATE_ACTUAL_LOAD((uint8)SRMOTORSWITCH_LOAD_UNDEFINED);
    SR_MOTORSWITCH_UPDATE_ACTUAL_FBK_SIGNAL(0);
    SR_MOTORSWITCH_UPDATE_FBK_SIGNAL_K_1(0);
    SR_MOTORSWITCH_UPDATE_SIGNAL_DEBOUNCE_COUNTER(0);
    SR_MOTORSWITCH_UPDATE_DRIVING_STATE(0);
    SR_MOTORSWITCH_UPDATE_FAULT_HOLDER(FALSE);
    SR_MOTORSWITCH_UPDATE_COOLING_COUNTER(0);

    SRMotorSwitchInitialize();

    SRMOTORSWITCH_FLOW_INITIALIZE_END();
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      SRMotorSwitch handler
 *
 */
void SRMotorSwitch__Handler(void)
{
    SRMOTORSWITCH_MAIN_FLOW_HANDLER_BEGIN();
    SRMotorSwitchExecute();
    UpdateCoolingModel();
    SRMOTORSWITCH_MAIN_FLOW_HANDLER_END();
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Switch the motor
 *
 *  @param[in]  load The target load
 *
 */
void SRMotorSwitch__SwitchMotor(SRMOTORSWITCH_LOAD_TYPE load)
{
    if (SRMotorSafetyMgr__IsInIdle() == TRUE ||
        SRMotorSafetyMgr__GetFault(SR_FAULT_UNLOCK_DOOR_SPEED_FAILED))
    {
        // Skip the request if parameters are not loaded
        if (SR_Mci_SF_Displs[load] != (addr_t)NULL)
        {
            SR_MOTORSWITCH_UPDATE_REQUESTED_LOAD(load);
            EventSwitchCommandReceived();
        }
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Get the driven motor
 *
 *  @return     The currently driven motor
 *
 */
SRMOTORSWITCH_LOAD_TYPE SRMotorSwitch__GetDrivenMotor(void)
{
    MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();
    SRMOTORSWITCH_LOAD_TYPE temp;

    SR_MOTORSWITCH_CHECK_ACTUAL_LOAD();

    MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
    temp = SR_Actual_Load;
    MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();

    return temp;
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Get if the selected motor is stopped
 *
 *  @param[in]  motor   The load to get the status
 *  @return     TRUE: the selected load is stopped or the unlock door speed failure has been detected
 *              FALSE: the selected load is not stopped
 *
 *  @remark     The method returns TRUE also in case the unlock door speed fault is set
 */
BOOL_TYPE SRMotorSwitch__IsMotorStopped(SRMOTORSWITCH_LOAD_TYPE motor)
{
    MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();
    BOOL_TYPE res;
    uint8 temp;

    res = FALSE;

    SR_MOTORSWITCH_CHECK_REQUESTED_LOAD();
    SR_MOTORSWITCH_CHECK_STATE();

    MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();

    temp = SR_Requested_Load;
    if (motor == temp)
    {
        if (IsSwitchSequenceInProgress() == FALSE)
        {
            if (SRMotorSafetyMgr__GetFlag(SR_FLAG_UNLOCK_DOOR_SPEED) == 1)
            {
                res = TRUE;
            }
        }
    }
    else
    {
        // we are requesting information for a motor that is not driven
        // return stopped
        res = TRUE;
    }

    MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();

    return res;
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Get if the selected motor is running
 *
 *  @param[in]  motor   The load to get the status
 *  @return     TRUE: the selected load is running
 *              FALSE: the selected load is not running
 *
 */
BOOL_TYPE SRMotorSwitch__IsMotorRunning(SRMOTORSWITCH_LOAD_TYPE motor)
{
    MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();
    BOOL_TYPE res;
    uint8 temp;

    res = FALSE;

    SR_MOTORSWITCH_CHECK_REQUESTED_LOAD();
    SR_MOTORSWITCH_CHECK_STATE();

    MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();

    temp = SR_Requested_Load;
    if (motor == temp)
    {
        temp = SR_Motor_Switch_State;
        if (temp == STATE_SR_MOTOR_SWITCH_DRIVING_LOAD)
        {
            res = TRUE;
        }
    }

    MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();

    return res;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Get if the current motor is stopped
 *
 *  @return     TRUE: the currently driven motor is stopped
 *              FALSE: the currently driven motor is not stopped
 *
 */
BOOL_TYPE SRMotorSwitch__IsCurrentMotorStopped(void)
{
    MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();
    BOOL_TYPE res;
    uint8 temp;

    res = FALSE;

    SR_MOTORSWITCH_CHECK_STATE();
    MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();

    temp = SR_Motor_Switch_State;
    if (temp == STATE_SR_MOTOR_SWITCH_STOPPED_LOAD)
    {
        res = TRUE;
    }
    MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();

    return res;
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Get the module fault
 *
 *  @return     TRUE: a fault has happened since last time SRMotorSwitch__ClearFault() has been called
 *              FALSE: a fault has not happened
 *
 */
BOOL_TYPE SRMotorSwitch__GetFault(void)
{
    MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();
    BOOL_TYPE temp = FALSE;

    SR_MOTORSWITCH_CHECK_FAULT_HOLDER();

    MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
    temp = SR_Motor_Switch_Fault_Holder;
    MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();

    return temp;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Clear the module fault
 *
 */
void SRMotorSwitch__ClearFault(void)
{
    MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();

    MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
    SR_MOTORSWITCH_UPDATE_FAULT_HOLDER(FALSE);
    MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void CheckFeedback(void)
{
    uint8 fbk_signal;
    uint8 temp8;
    uint32 temp32;

    SR_MOTORSWITCH_CHECK_SIGNAL_DEBOUNCE_COUNTER();
    SR_MOTORSWITCH_CHECK_FBK_SIGNAL_K_1();
    SR_MOTORSWITCH_CHECK_ACTUAL_FBK_SIGNAL();
    SR_MOTORSWITCH_CHECK_DRIVING_STATE();

    fbk_signal = (uint8) SRMOTORSWITCH__READ_FBK_SIGNAL();
    temp32 = SR_Fbk_Signal_Debounce_Counter;
    temp32++;
    SR_MOTORSWITCH_UPDATE_SIGNAL_DEBOUNCE_COUNTER(temp32);

    temp8 = SR_Fbk_Signal_K_1;
    if (fbk_signal != temp8)
    {
        // Signal is changing --> reset debouncer
        SR_MOTORSWITCH_UPDATE_SIGNAL_DEBOUNCE_COUNTER(0);
        SR_MOTORSWITCH_UPDATE_FBK_SIGNAL_K_1(fbk_signal);
    }
    else if (temp32 >= SRMOTORSWITCH_SIGNAL_DEBOUNCE_THR)
    {
        // Signal validated
        temp8 = fbk_signal;
        SR_MOTORSWITCH_UPDATE_ACTUAL_FBK_SIGNAL(temp8);
        // Check consistency
        if (temp8 == SRMOTORSWITCH_FBK_L0)
        {
            temp8 = SR_Driving_State;
            if (temp8 == SRMOTORSWITCH_LOAD_L0)
            {
                EventFeedbackValid();
            }
            else
            {
                EventFeedbackNotValid();
            }
        }
        else if (temp8 == SRMOTORSWITCH_FBK_L1)
        {
            temp8 = SR_Driving_State;
            if (temp8 == SRMOTORSWITCH_LOAD_L1)
            {
                EventFeedbackValid();
            }
            else
            {
                EventFeedbackNotValid();
            }
        }

        SR_MOTORSWITCH_UPDATE_SIGNAL_DEBOUNCE_COUNTER(0);
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static BOOL_TYPE IsSwitchSequenceInProgress(void)
{
    BOOL_TYPE res;

    res = FALSE;
    uint8 temp;

    SR_MOTORSWITCH_CHECK_STATE();
    temp = SR_Motor_Switch_State;
    if (temp != STATE_SR_MOTOR_SWITCH_STOPPED_LOAD &&
        temp != STATE_SR_MOTOR_SWITCH_ERROR &&
        temp != STATE_SR_MOTOR_SWITCH_CHECK_NULL_CURRENTS)
    {
        res = TRUE;
    }

    return res;
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static uint8 CheckSafetyParameters(void)
{
    sint16 check = SRDATA_OK;
    uint16 crc;

    crc = Crc16__RangeProcess((uint8 *)&(SR_Cooling_Params->OverLoad_Temp_Init),0xFFFF,(SAFETY_MOTOR_PARAMETERS_NUM-2)); //lint !e928

    if( crc !=  SR_Cooling_Params->SrCrc)
    {
        SRMOTORSWITCH_PARAMS_CORRUPTION_EXCEPTION(crc);
        check = 1;
    }

    return( (uint8)check);
}

//=====================================================================================================================
//  --- Private State Machine Customization Functions -----------------------------------------------------------------
//=====================================================================================================================


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void SwitchRelay(void)
{
    uint8 temp;
    
    SR_MOTORSWITCH_CHECK_REQUESTED_LOAD();
    temp = SR_Requested_Load;
    switch (temp)
    {
        case SRMOTORSWITCH_LOAD_L0:
            SRMOTORSWITCH__DRIVE_L0();
            SR_MOTORSWITCH_UPDATE_DRIVING_STATE(0);
            break;

        case SRMOTORSWITCH_LOAD_L1:
            SRMOTORSWITCH__DRIVE_L1();
            SR_MOTORSWITCH_UPDATE_DRIVING_STATE(1);
            break;

        default:
            // do nothing
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void WaitForCurrentNull(void)
{
    uint32 temp;

    SR_MOTORSWITCH_CHECK_UP_COUNTER();

    temp = SR_Motor_Switch_Up_Counter;
    if (SRMotorSafetyMgr__GetFlag(SR_FLAG_UNLOCK_DOOR_SPEED) ||
        SRMotorSafetyMgr__GetFault(SR_FAULT_UNLOCK_DOOR_SPEED_FAILED))
    {
        EventNullCurrentsDetected();
    }
    else if (temp >= SRMOTORSWITCH_NULL_CURRENTS_TIMEOUT)
    {
        EventTimeoutNullCurrents();
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void WaitForInitialization(void)
{
    if (SRMotorSafetyMgr__IsInIdle())
    {
        EventInitComplete();
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void UpdateCoolingModel(void)
{
    MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();
    float32 gt;                                       //overall conductance from motor to environment
    float32 qdiss;                                    //overall heat dissipation in the motor (qjoule+qsteel)
    float32 qnet;                                     //net heat accumulated in the motor Capacitance (qdiss-gt(twind-tamb))
    float32 dTdt;                                     //time derivative of the temperature
    float32 temp_delta;                               //difference between motor temperature and environment temperature
    float32 temperature;
    uint32  temp;

    if (SR_Cooling_Params != NULL)
    {
        SR_MOTORSWITCH_CHECK_COOLING_COUNTER();
        temp = SR_Cooling_Counter;
        temp++;
        SR_MOTORSWITCH_UPDATE_COOLING_COUNTER(temp);
        if(temp >= SRMOTORSWITCH_COOLING_UPDATE_ONE_SEC)
        {
            SR_MOTORSWITCH_UPDATE_COOLING_COUNTER(0);

            MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
            CheckSafetyParameters();

            SR_MOTORSWITCH_CHECK_COOLING_TEMPERATURE();

            temperature = SR_Cooling_Temperature;
            // delta temperature calculation
            temp_delta = temperature - SR_Cooling_Params->Rc_Thermal.Tamb;

            /////////////////////////////heat being dissipated by the motor to the air///////////////////////////////
            //Overall thermal conductance from motor mass to the environment
            gt = SR_Cooling_Params->Rc_Thermal.Gtumb1*(temp_delta) + SR_Cooling_Params->Rc_Thermal.Gtumb;  //Tumble

            //Dissipated Heat
            qdiss =  gt*(temp_delta);

            //Net heat stored inside the motor - that generated the temperature variation
            qnet = -qdiss;

            //Temperature derivative with time
            dTdt= qnet*SR_Cooling_Params->Rc_Thermal.Cmot_Inv;

            //Update motor temperature
            temperature = temperature + dTdt*(SR_Cooling_Params->Rc_Thermal.Dt);

            MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();

            SR_MOTORSWITCH_UPDATE_COOLING_TEMPERATURE(temperature);
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void LoadParameters(void)
{
    uint8* mci_class_b_prm_sf_ptr = SR_Mci_Params_Ram;
    SETTINGFILE_LOADER_TYPE temp_flash_ptr;

    if(SettingFile__BasicLoader(SF_PTR_MCU_CLASS_B_MCI, SF_DISPL_MOTOR_SR_PARAMS_BLAC_WASH, &temp_flash_ptr) == PASS)
    {
        // copy from Flash to RAM
        memcpy(mci_class_b_prm_sf_ptr, temp_flash_ptr.Data, temp_flash_ptr.Length); //Copy from Flash to RAM
        // store RAM pointer value to be passed to MCI set params
        SR_Mci_SF_Displs[SRMOTORSWITCH_LOAD_WASH_PUMP] = (addr_t)mci_class_b_prm_sf_ptr;
    }
    else
    {
        // NULL pointer in case of loading exception
        SR_Mci_SF_Displs[SRMOTORSWITCH_LOAD_WASH_PUMP] = (addr_t)NULL;
    }

    // update RAM pointer
    mci_class_b_prm_sf_ptr += temp_flash_ptr.Length;
    if(SettingFile__BasicLoader(SF_PTR_MCU_CLASS_B_MCI, SF_DISPL_MOTOR_SR_PARAMS_BLAC_DRAIN, &temp_flash_ptr) == PASS)
    {
        // copy from Flash to RAM
        memcpy(mci_class_b_prm_sf_ptr, temp_flash_ptr.Data, temp_flash_ptr.Length); //Copy from Flash to RAM
        // store RAM pointer value to be passed to MCI set params
        SR_Mci_SF_Displs[SRMOTORSWITCH_LOAD_DRAIN_PUMP] = (addr_t)mci_class_b_prm_sf_ptr;
    }
    else
    {
        // NULL pointer in case of loading exception
        SR_Mci_SF_Displs[SRMOTORSWITCH_LOAD_DRAIN_PUMP] = (addr_t)NULL;
    }

    if (((void *)SR_Mci_SF_Displs[SRMOTORSWITCH_DEFAULT_LOAD]) != NULL)
    {
        SR_MOTORSWITCH_UPDATE_REQUESTED_LOAD((uint8)SRMOTORSWITCH_DEFAULT_LOAD);

        // Set the SR parameters
        SRMotorSafetyMgr__SetParams((void *)SR_Mci_SF_Displs[SRMOTORSWITCH_DEFAULT_LOAD]);

        // Set initial temperature of cooling model
        if (SRMOTORSWITCH_DEFAULT_LOAD == SRMOTORSWITCH_LOAD_DRAIN_PUMP)
        {
            SR_Cooling_Params = (MOTOR_SAFETY_PARAMS_TYPE*)SR_Mci_SF_Displs[SRMOTORSWITCH_LOAD_WASH_PUMP];
        }
        else
        {
            SR_Cooling_Params = (MOTOR_SAFETY_PARAMS_TYPE*)SR_Mci_SF_Displs[SRMOTORSWITCH_LOAD_DRAIN_PUMP];
        }
    }
    else
    {
        if (SRMOTORSWITCH_DEFAULT_LOAD == SRMOTORSWITCH_LOAD_DRAIN_PUMP)
        {  // Configuration with VSM Wash pump only
            SR_MOTORSWITCH_UPDATE_REQUESTED_LOAD((uint8)SRMOTORSWITCH_LOAD_WASH_PUMP);

            // Set the SR parameters
            SRMotorSafetyMgr__SetParams((void *)SR_Mci_SF_Displs[SRMOTORSWITCH_LOAD_WASH_PUMP]);

            SR_Cooling_Params = NULL;
        }  // VSM Drain Pump only is not allowed
    }

    if (SR_Cooling_Params != NULL)
    {
        SR_MOTORSWITCH_UPDATE_COOLING_TEMPERATURE(SR_Cooling_Params->OverLoad_Temp_Init);
    }
    else
    {
        SR_MOTORSWITCH_UPDATE_COOLING_TEMPERATURE(OVERLOAD_TEMP_INIT_DEFAULT);
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void SetSrParameters(void)
{
    uint8 temp_req_load;
    uint8 temp_drv_state;
    uint16 crc_calc;
    float32 temp_float;
    MOTOR_SAFETY_PARAMS_TYPE* temp_param;

    SR_MOTORSWITCH_CHECK_REQUESTED_LOAD();
    SR_MOTORSWITCH_CHECK_DRIVING_STATE();
    SR_MOTORSWITCH_CHECK_COOLING_TEMPERATURE();

    // Handle request to load parameters
    temp_req_load = SR_Requested_Load;
    temp_drv_state = SR_Driving_State;
    if (temp_req_load != temp_drv_state)
    {
        temp_param = (MOTOR_SAFETY_PARAMS_TYPE*)SR_Mci_SF_Displs[temp_req_load];

        if (temp_req_load == SRMOTORSWITCH_LOAD_L0)
        {
            SR_Cooling_Params = (MOTOR_SAFETY_PARAMS_TYPE*)SR_Mci_SF_Displs[SRMOTORSWITCH_LOAD_L1];
        }
        else if (temp_req_load == SRMOTORSWITCH_LOAD_L1)
        {
            SR_Cooling_Params = (MOTOR_SAFETY_PARAMS_TYPE*)SR_Mci_SF_Displs[SRMOTORSWITCH_LOAD_L0];
        }
        else
        {
            SR_Cooling_Params = NULL;
        }

        if (SR_Cooling_Params != NULL)
        {
            // set the initial temperature from cooling model
            temp_float = SR_Cooling_Temperature;
            temp_param->OverLoad_Temp_Init = (sint16)temp_float;
            // recalculate and overwrite the CRC accordingly
            crc_calc = Crc16__RangeProcess((uint8 *)&(temp_param->OverLoad_Temp_Init),0xFFFF,(SAFETY_MOTOR_PARAMETERS_NUM-2));
            temp_param->SrCrc = crc_calc;
            // initialize the cooling model initial temperature
            temp_float = SRMotorSafetyMgr__GetMotorTemperature();
            SR_MOTORSWITCH_UPDATE_COOLING_TEMPERATURE(temp_float);
            // set the SR parameters
            SRMotorSafetyMgr__SetParams((void *)temp_param);
        }
        else
        {
            SRMotorSafetyMgr__SetParams((void *)SR_Mci_SF_Displs[temp_req_load]);
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void WaitErrorTimeout(void)
{
    uint32 temp;

    SR_MOTORSWITCH_CHECK_UP_COUNTER();
    SR_MOTORSWITCH_CHECK_FAULT_HOLDER();

    SRMotorSafetyMgr__ForceStop();
    SR_MOTORSWITCH_UPDATE_FAULT_HOLDER(TRUE);

    temp = SR_Motor_Switch_Up_Counter;
    if (temp >= SRMOTORSWITCH_ERROR_STATE_TIMEOUT)
    {
        EventTimeoutError();
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void AssignActualLoad(void)
{
    uint8 temp;
    
    SR_MOTORSWITCH_CHECK_ACTUAL_FBK_SIGNAL();
    temp = SR_Actual_Fbk_Signal;
    if (temp == SRMOTORSWITCH_FBK_L0)
    {
        SR_MOTORSWITCH_UPDATE_ACTUAL_LOAD(SRMOTORSWITCH_LOAD_L0);
    }
    else if (temp == SRMOTORSWITCH_FBK_L1)
    {
        SR_MOTORSWITCH_UPDATE_ACTUAL_LOAD(SRMOTORSWITCH_LOAD_L1);
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void OnExitDriving(void)
{
    SR_MOTORSWITCH_UPDATE_ACTUAL_LOAD((uint8)SRMOTORSWITCH_LOAD_UNDEFINED);
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void CheckForMotorStopped(void)
{
    if (SRMotorSafetyMgr__GetFlag(SR_FLAG_UNLOCK_DOOR_SPEED) == 0 &&
        SRMotorSafetyMgr__GetFault(SR_FAULT_UNLOCK_DOOR_SPEED_FAILED) == 0)
    {
        EventCurrentsDetected();
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void PeriodicCheckFeedback(void)
{
    uint32 temp;

    SR_MOTORSWITCH_CHECK_UP_COUNTER();

    temp = SR_Motor_Switch_Up_Counter;
    if (temp >= SRMOTORSWITCH_PERIODIC_CHECK_THR)
    {
        if (SRMotorSafetyMgr__GetFlag(SR_FLAG_UNLOCK_DOOR_SPEED) == 1 ||
            SRMotorSafetyMgr__GetFault(SR_FAULT_UNLOCK_DOOR_SPEED_FAILED) == 1)
        {
            EventNullCurrentsDetected();
        }

        CheckFeedback();
    }
    else
    {
        SR_MOTORSWITCH_UPDATE_SIGNAL_DEBOUNCE_COUNTER(0);
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void SwitchFirstCheck(void)
{
    uint8 temp_req_load;

    SR_MOTORSWITCH_CHECK_REQUESTED_LOAD();

    SR_MOTORSWITCH_UPDATE_SIGNAL_DEBOUNCE_COUNTER(0);

    // switch to the other load
    temp_req_load = SR_Requested_Load;
    if (temp_req_load == SRMOTORSWITCH_LOAD_L0)
    {
        SRMOTORSWITCH__DRIVE_L1();
        SR_MOTORSWITCH_UPDATE_DRIVING_STATE(SRMOTORSWITCH_LOAD_L1);
    }
    else if (temp_req_load == SRMOTORSWITCH_LOAD_L1)
    {
        SRMOTORSWITCH__DRIVE_L0();
        SR_MOTORSWITCH_UPDATE_DRIVING_STATE(SRMOTORSWITCH_LOAD_L0);
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void SwitchSecondCheck(void)
{
    // Switch back to the requested load
    SwitchRelay();
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Currents Detected Event for the SR Motor Switch state machine.
 *
 */
static void EventCurrentsDetected(void)
{
    uint8 temp;

    SR_MOTORSWITCH_CHECK_STATE();
    temp = SR_Motor_Switch_State;
    switch (temp)
    {
        case STATE_SR_MOTOR_SWITCH_STOPPED_LOAD:
        case STATE_SR_MOTOR_SWITCH_CHECK_FEEDBACK_CONSISTENCY_FIRST:
        case STATE_SR_MOTOR_SWITCH_CHECK_FEEDBACK_CONSISTENCY_SECOND:
            SR_MOTORSWITCH_UPDATE_STATE(STATE_SR_MOTOR_SWITCH_ERROR);
            SR_MOTORSWITCH_UPDATE_UP_COUNTER(0);
            SRMotorSafetyMgr__ForceStop();          // Entry Function.
            SR_MOTORSWITCH_UPDATE_TRANSITIONED((uint8)TRUE);
            break;

        default:
            // Event is ignored for all other values of SR_Motor_Switch_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Feedback Not Valid Event for the SR Motor Switch state machine.
 *
 */
static void EventFeedbackNotValid(void)
{
    uint8 temp;

    SR_MOTORSWITCH_CHECK_STATE();
    temp = SR_Motor_Switch_State;
    switch (temp)
    {
        case STATE_SR_MOTOR_SWITCH_CHECK_FEEDBACK_CONSISTENCY_FIRST:
        case STATE_SR_MOTOR_SWITCH_CHECK_FEEDBACK_CONSISTENCY_SECOND:
            SR_MOTORSWITCH_UPDATE_STATE(STATE_SR_MOTOR_SWITCH_ERROR);
            SR_MOTORSWITCH_UPDATE_UP_COUNTER(0);
            SRMotorSafetyMgr__ForceStop();          // Entry Function.
            SR_MOTORSWITCH_UPDATE_TRANSITIONED((uint8)TRUE);
            break;

        case STATE_SR_MOTOR_SWITCH_DRIVING_LOAD:
            OnExitDriving();                        // Exit function.
            SR_MOTORSWITCH_UPDATE_STATE(STATE_SR_MOTOR_SWITCH_ERROR);
            SR_MOTORSWITCH_UPDATE_UP_COUNTER(0);
            SRMotorSafetyMgr__ForceStop();          // Entry Function.
            SR_MOTORSWITCH_UPDATE_TRANSITIONED((uint8)TRUE);
            break;

        default:
            // Event is ignored for all other values of SR_Motor_Switch_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Feedback Valid Event for the SR Motor Switch state machine.
 *
 */
static void EventFeedbackValid(void)
{
    uint8 temp;

    SR_MOTORSWITCH_CHECK_STATE();
    temp = SR_Motor_Switch_State;
    switch (temp)
    {
        case STATE_SR_MOTOR_SWITCH_CHECK_FEEDBACK_CONSISTENCY_FIRST:
            SR_MOTORSWITCH_UPDATE_STATE((uint8)STATE_SR_MOTOR_SWITCH_CHECK_FEEDBACK_CONSISTENCY_SECOND);
            SR_MOTORSWITCH_UPDATE_UP_COUNTER(0);
            SwitchSecondCheck();                    // Entry Function.
            SR_MOTORSWITCH_UPDATE_TRANSITIONED((uint8)TRUE);
            break;

        case STATE_SR_MOTOR_SWITCH_CHECK_FEEDBACK_CONSISTENCY_SECOND:
            SR_MOTORSWITCH_UPDATE_STATE((uint8)STATE_SR_MOTOR_SWITCH_DRIVING_LOAD);
            SR_MOTORSWITCH_UPDATE_UP_COUNTER(0);
            AssignActualLoad();                     // Entry Function.
            SR_MOTORSWITCH_UPDATE_TRANSITIONED((uint8)TRUE);
            break;

        case STATE_SR_MOTOR_SWITCH_DRIVING_LOAD:
            OnExitDriving();                        // Exit function.
            SR_MOTORSWITCH_UPDATE_STATE((uint8)STATE_SR_MOTOR_SWITCH_DRIVING_LOAD);
            SR_MOTORSWITCH_UPDATE_UP_COUNTER(0);
            AssignActualLoad();                     // Entry Function.
            SR_MOTORSWITCH_UPDATE_TRANSITIONED((uint8)TRUE);
            break;

        default:
            // Event is ignored for all other values of SR_Motor_Switch_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Init Complete Event for the SR Motor Switch state machine.
 *
 */
static void EventInitComplete(void)
{
    uint8 temp;

    SR_MOTORSWITCH_CHECK_STATE();
    temp = SR_Motor_Switch_State;
    switch (temp)
    {
        case STATE_SR_MOTOR_SWITCH_INIT:
            SR_MOTORSWITCH_UPDATE_STATE((uint8)STATE_SR_MOTOR_SWITCH_CHECK_NULL_CURRENTS);
            SR_MOTORSWITCH_UPDATE_UP_COUNTER(0);
            SR_MOTORSWITCH_UPDATE_TRANSITIONED((uint8)TRUE);
            break;

        default:
            // Event is ignored for all other values of SR_Motor_Switch_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Null Currents Detected Event for the SR Motor Switch state machine.
 *
 */
static void EventNullCurrentsDetected(void)
{
    uint8 temp;

    SR_MOTORSWITCH_CHECK_STATE();
    temp = SR_Motor_Switch_State;
    switch (temp)
    {
        case STATE_SR_MOTOR_SWITCH_CHECK_NULL_CURRENTS:
            SwitchRelay();                          // Transition action function.
            SR_MOTORSWITCH_UPDATE_STATE((uint8)STATE_SR_MOTOR_SWITCH_STOPPED_LOAD);
            SR_MOTORSWITCH_UPDATE_UP_COUNTER(0);
            SR_MOTORSWITCH_UPDATE_TRANSITIONED((uint8)TRUE);
            break;

        case STATE_SR_MOTOR_SWITCH_DRIVING_LOAD:
            OnExitDriving();                        // Exit function.
            SR_MOTORSWITCH_UPDATE_STATE((uint8)STATE_SR_MOTOR_SWITCH_STOPPED_LOAD);
            SR_MOTORSWITCH_UPDATE_UP_COUNTER(0);
            SR_MOTORSWITCH_UPDATE_TRANSITIONED((uint8)TRUE);
            break;

        default:
            // Event is ignored for all other values of SR_Motor_Switch_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Switch Command Received Event for the SR Motor Switch state machine.
 *
 */
static void EventSwitchCommandReceived(void)
{
    uint8 temp;

    SR_MOTORSWITCH_CHECK_STATE();
    temp = SR_Motor_Switch_State;
    switch (temp)
    {
        case STATE_SR_MOTOR_SWITCH_STOPPED_LOAD:
            SetSrParameters();                      // Transition action function.
            SR_MOTORSWITCH_UPDATE_STATE((uint8)STATE_SR_MOTOR_SWITCH_CHECK_FEEDBACK_CONSISTENCY_FIRST);
            SR_MOTORSWITCH_UPDATE_UP_COUNTER(0);
            SwitchFirstCheck();                     // Entry Function.
            SR_MOTORSWITCH_UPDATE_TRANSITIONED((uint8)TRUE);
            break;

        default:
            // Event is ignored for all other values of SR_Motor_Switch_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Timeout Error Event for the SR Motor Switch state machine.
 *
 */
static void EventTimeoutError(void)
{
    uint8 temp;

    SR_MOTORSWITCH_CHECK_STATE();
    temp = SR_Motor_Switch_State;
    switch (temp)
    {
        case STATE_SR_MOTOR_SWITCH_ERROR:
            SR_MOTORSWITCH_UPDATE_STATE((uint8)STATE_SR_MOTOR_SWITCH_CHECK_NULL_CURRENTS);
            SR_MOTORSWITCH_UPDATE_UP_COUNTER(0);
            SR_MOTORSWITCH_UPDATE_TRANSITIONED((uint8)TRUE);
            break;

        default:
            // Event is ignored for all other values of SR_Motor_Switch_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Timeout Null Currents Event for the SR Motor Switch state machine.
 *
 */
static void EventTimeoutNullCurrents(void)
{
    uint8 temp;

    SR_MOTORSWITCH_CHECK_STATE();
    temp = SR_Motor_Switch_State;
    switch (temp)
    {
        case STATE_SR_MOTOR_SWITCH_CHECK_NULL_CURRENTS:
            SR_MOTORSWITCH_UPDATE_STATE((uint8)STATE_SR_MOTOR_SWITCH_ERROR);
            SR_MOTORSWITCH_UPDATE_UP_COUNTER(0);
            SRMotorSafetyMgr__ForceStop();          // Entry Function.
            SR_MOTORSWITCH_UPDATE_TRANSITIONED((uint8)TRUE);
            break;

        default:
            // Event is ignored for all other values of SR_Motor_Switch_State.
            break;
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * The main execution function for the SR Motor Switch state machine.
 * This function should be called periodically while the state machine is running.
 *
 */
static void SRMotorSwitchExecute(void)
{
    uint32 temp32;
    uint8 temp8;

    SR_MOTORSWITCH_CHECK_STATE();
    SR_MOTORSWITCH_CHECK_UP_COUNTER();
    SR_MOTORSWITCH_CHECK_TRANSITIONED();

    temp32 = SR_Motor_Switch_Up_Counter;
    if (temp32 < 4294967295)
    {
        temp32++;
        SR_MOTORSWITCH_UPDATE_UP_COUNTER(temp32);
    }
    SR_MOTORSWITCH_UPDATE_TRANSITIONED((uint8)FALSE);

    temp8 = (uint8)SR_Motor_Switch_State;
    switch(temp8)
    {
        case STATE_SR_MOTOR_SWITCH_INIT:
            WaitForInitialization();                // Do function.
            break;

        case STATE_SR_MOTOR_SWITCH_CHECK_NULL_CURRENTS:
            WaitForCurrentNull();                   // Do function.
            break;

        case STATE_SR_MOTOR_SWITCH_ERROR:
            WaitErrorTimeout();                     // Do function.
            break;

        case STATE_SR_MOTOR_SWITCH_CHECK_FEEDBACK_CONSISTENCY_FIRST:
        case STATE_SR_MOTOR_SWITCH_CHECK_FEEDBACK_CONSISTENCY_SECOND:
            CheckFeedback();                        // Do function.
            temp8 = SR_Motor_Switch_Transitioned;
            if (temp8 == FALSE)
            {
                CheckForMotorStopped();             // Do function.
            }
            break;

        case STATE_SR_MOTOR_SWITCH_DRIVING_LOAD:
            PeriodicCheckFeedback();                // Do function.
            break;

        default:
            // There is nothing to do for all other values of SR_Motor_Switch_State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * The initialization function for the SR Motor Switch state machine.
 * This function resets the state machine to the initial state.
 *
 */
static void SRMotorSwitchInitialize(void)
{
    SR_MOTORSWITCH_UPDATE_STATE((uint8)STATE_SR_MOTOR_SWITCH_INIT);
    SR_MOTORSWITCH_UPDATE_UP_COUNTER(0);
    LoadParameters();                               // Entry Function.
    SR_MOTORSWITCH_UPDATE_TRANSITIONED((uint8)TRUE);
}



