/**
 *  @file       MclFvt.c
 *  @brief      MacroBlock Functional Verification Tests
 *
 *  @details    It perfoms all required FVT algorithms. Like current and DC bus voltage sensors,
 *              over current circuit and surge relay
 *
    @startuml{MCL_FVT_Class_Diagram.png}

    package "MclFvt"  {
        Gpio :
        SurgeRelay :
        ClrkPark :
        MotorSafetyMgr :
        C_Extensions :
        Mci_API:
        MacroBlocks:
    }
    @enduml
 *
 *
 *---------------------------------------------------------------------------------------------------------------------
 *------------------- Copyright 2017.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL ---------------------
 *---------------------------------------------------------------------------------------------------------------------
 */

//-------------------------------------- Include Files ----------------------------------------------------------------
#include "MclFvt.h"
#include "MclConfig.h"
#include "MotorSafetyMgr.h"

#ifdef MCLFVT_TEMPERATURE_TEST
#include "MicroTemp.h"
#endif

#if defined (SURGE_RELAY_USED) && defined (SURGE_RELAY_FVT)
#include "SurgeRelay.h"
#endif


//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------

//! Define states of the FVT
typedef enum
{
    MCL_FVT_TEST_NOT_DEFINED = 0,                   //!< Not defined, it shall not be used
    MCL_FVT_TEST_ADC_IDLE,                          //!< Measure ADC signals with inverter off
    MCL_FVT_TEST_INJECT_DC_CURRENT,                 //!< Apply controlled dc current to check current and dc bus voltage sensors
#if defined (SURGE_RELAY_USED) && defined (SURGE_RELAY_FVT)
    MCL_FVT_TEST_SURGE_RELAY,                       //!< Apply current and open and close surge relay.
#endif
#ifdef OC_FVT
    MCL_FVT_TEST_OVERCURRENT_CIRCUIT,               //!< Apply high voltage to trigger the over current sensor
#endif
    MCL_FVT_TEST_WAITING,                           //!< Reenable surge relay and wait until it is in normal operation.
    MCL_FVT_TEST_FINISHED,                          //!< After finishing all steps, stays here until feedback is read
} MCL_FVT_TEST_SEQUENCE_TYPE;


//! Status of FVT
typedef enum
{
    MCLFVT_STATUS_ACTIVE = 0,                              //!< FVT is engaged and running; false when all routines is performed

} MCLFVT_STATUS_TYPE;



//! Data used to capture the FVT results during dc current injection
typedef struct
{
    float32 Averaged_DC_Bus;
    float32 Averaged_Inverter_Temp;
    float32 Averaged_Micro_Temp;
    float32 Averaged_Delta_Temp;

    sint32 Sample_Counter;

} MCL_FVT_TEST_DATA_SENSORS_ADC_IDLE_TYPE;


//! Data used to capture the FVT results during dc current injection
typedef struct
{
    float32 Averaged_DC_Bus_Min;
    float32 Averaged_DC_Bus_Max;
    float32 Averaged_DC_Bus_Ripple;
    float32 Averaged_Phase_Voltage_A;
    float32 Averaged_Phase_Voltage_B;
    float32 Averaged_Phase_Voltage_C;
    float32 Averaged_Phase_Current_A;
    float32 Averaged_Phase_Current_B;
    float32 Averaged_Phase_Current_C;

    sint32 Sample_Counter;
} MCL_FVT_TEST_DATA_SENSORS_DC_CURR_AVERAGE_TYPE;


//! Data used to capture the FVT results during surge relay test
typedef struct
{
    float Averaged_DC_Bus_Relay_Open;
    float Averaged_DC_Bus_Relay_Closed;

    sint32 Sample_Counter;

} MCL_FVT_TEST_DATA_SURGE_RELAY_AVERAGE_TYPE;


uint8 MclFvt_Step;                                  //!< Define steps; each state has it own meaning
uint8 MclFvt_Position_Step;                         //!< Define steps; each state has it own meaning
MCL_FVT_TEST_SEQUENCE_TYPE MclFvt_State;            //!< [MCL_FVT_TEST_SEQUENCE_TYPE] define the state the FVT is performing

MCL_FVT_TEST_DATA_SENSORS_ADC_IDLE_TYPE MclFvt_Data_Test_ADC_Idle;

//! [MCL_FVT_TEST_DATA_SENSORS_DC_CURR_AVERAGE_TYPE] Data acquired inject DC current - sensor check algorithm
MCL_FVT_TEST_DATA_SENSORS_DC_CURR_AVERAGE_TYPE MclFvt_Data_Test_Dc_Current[MCLFVT_INJECTION_POSITION_STEPS_MAX];


static float32 Vdc_Min_Acc;
static float32 Vdc_Max_Acc;
static uint16 Vdc_Period_Cnt;

#if defined (SURGE_RELAY_USED) && defined (SURGE_RELAY_FVT)
//! [MCL_FVT_TEST_DATA_SURGE_RELAY_AVERAGE_TYPE] data acquired during the surge relay tests
static MCL_FVT_TEST_DATA_SURGE_RELAY_AVERAGE_TYPE MclFvt_Data_Test_Surge_Relay;
#endif

#ifdef OC_FVT
static uint8 MclFvt_OC_Detected[MCLFVT_OC_POSITION_STEPS_MAX];  //!< [Boolea] Over current was detected while running FVT
#endif

static MCLFVT_STATUS_TYPE MclFvt_Status;                   //!< Status of fvt tests

static float32 MclFvt_Current_Ref;                         //!< [A] - define the level used in the manual injection
static float32 MclFvt_Current_Target;                      //!< [A] - define the peak level for manual injection according to the user request
static float32 MclFvt_Current_Ramp_Rate;                   //!< [A] - Rate change of the level in level/s
static float32 MclFvt_Position_Ref;                        //!< [rad] - position to apply current
static float32 MclFvt_Position_Target;                     //!< [rad] - position to apply current
static float32 MclFvt_Position_Ramp_Rate;                  //!< [rad] - position to apply current

static uint32 MclFvt_Generic_Timer;                        //!< [s /pwm rate] - generic timer used to calculate some delays
static MCI_FVT_ERROR_TYPE MclFvt_Error_List;               //!< Saves all information during FVT execution

static MCL_FVT_PARAMS_TYPE *Mcl_Fvt_Prm;
static BOOL_TYPE MclFvt_Params_Loaded;

//! The externalized variables are explicit in order to access the variables
extern MCL_DQ_CTRL_IO_F_TYPE Mcl_DQ_Ctrl_IO;          //!< DQ Controller variables


//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
#ifndef MCL_FVT_ENTRY_CALLBACK
    #define MCL_FVT_ENTRY_CALLBACK()
#endif

#ifndef MCL_FVT_PWM_CALLBACK
    #define MCL_FVT_PWM_CALLBACK()
#endif

#ifndef MCL_FVT_EXIT_CALLBACK
    #define MCL_FVT_EXIT_CALLBACK()
#endif


static BOOL_TYPE DC_Current_Injection_Control(float32 current_target,float32 position_target);

static void Test_ADC_Idle_Reset(void);
static BOOL_TYPE Test_ADC_Idle(void);

static void Test_ADC_Injection_Reset(void);
static BOOL_TYPE Test_ADC_Injection(void);
static BOOL_TYPE Test_ADC_Injection_Step(uint8 step_index);
static void Test_ADC_Injection_Vdc_Calculation(void);

#if defined (SURGE_RELAY_USED) && defined (SURGE_RELAY_FVT)
static void Test_Surge_Relay_Reset(void);
static BOOL_TYPE Test_Surge_Relay(void);
#endif

#ifdef OC_FVT
static void Test_Overcurrent_Reset(void);
static BOOL_TYPE Test_Overcurrent(void);
#endif


//---------------------------------------------------------------------------------------------------------------------
/**
 * Initialize all FVT variables at micro reset.
 *
 */
void MclFvt__Initialize(void)
{
    MclFvt_Params_Loaded = FALSE;

    MclFvt__Entry();
}



//---------------------------------------------------------------------------------------------------------------------
/**
 * Entry point to initialize all FVT variables before running tests.
 *
 */
void MclFvt__Entry(void)
{
    MCL_FVT_ENTRY_CALLBACK();

    BIT_SET(MclFvt_Status, MCLFVT_STATUS_ACTIVE);

    MclFvt_Error_List = (MCI_FVT_ERROR_TYPE)0;

    Mcl_IO.All_Devices_Off = FALSE;
    Mcl_IO.Lowers_On = FALSE;
    Mcl_IO.Duty.A = 0.5f;
    Mcl_IO.Duty.B = 0.5f;
    Mcl_IO.Duty.C = 0.5f;

    MclFvt_State = MCL_FVT_TEST_ADC_IDLE;

    Test_ADC_Idle_Reset();
}




//---------------------------------------------------------------------------------------------------------------------
/**
 * Exit point to reset all FVT variables before exiting FVT.
 *
 */
void MclFvt__Exit(void)
{
    MCL_FVT_EXIT_CALLBACK();
}




//---------------------------------------------------------------------------------------------------------------------
/**
 * Pwm handler of FVT. All required tests are performed in this handler. The FVT state machine is
 * performed within this handler.

     @startuml{MclFvt_State_Machine.png}

        title MclFvt - Macroblock Functional Verification Tests - FVT state machine

        [*] --> MCL_FVT_TEST_ADC_IDLE

        MCL_FVT_TEST_ADC_IDLE : Read adc values with inverter off
        MCL_FVT_TEST_ADC_IDLE --> MCL_FVT_TEST_INJECT_DC_CURRENT   : [No error found] AND\n[Time is over]

        MCL_FVT_TEST_INJECT_DC_CURRENT : Apply controlled dc current to check current and dc bus voltage sensors
        MCL_FVT_TEST_INJECT_DC_CURRENT --> MCL_FVT_TEST_SURGE_RELAY   : [No error found] AND\n[Time is over]

        MCL_FVT_TEST_SURGE_RELAY : Apply current and open and close surge relay.
        MCL_FVT_TEST_SURGE_RELAY --> MCL_FVT_TEST_OVERCURRENT_CIRCUIT : [No error found] AND\n[Time is over]

        MCL_FVT_TEST_OVERCURRENT_CIRCUIT : Reenable surge relay and wait until it is in normal operation.
        MCL_FVT_TEST_OVERCURRENT_CIRCUIT --> MCL_FVT_TEST_WAITING   : [[No error found] AND [OC detected]] OR\n[Time is over]

        MCL_FVT_TEST_WAITING : Waiting for Class B to be finish its checks,\ne.g. perform plausibility check.
        MCL_FVT_TEST_WAITING --> MCL_FVT_TEST_FINISHED               : [No error found] AND\n[Time is over]

        MCL_FVT_TEST_FINISHED : After finishing all steps, stays here until feedback is read

    @enduml
 *
 */
void MclFvt__PwmHandler(void)
{
    MCL_FVT_PWM_CALLBACK();

    if(MclFvt_State == MCL_FVT_TEST_ADC_IDLE)
    {
        if(Test_ADC_Idle()==TRUE)
        {//measurement is completed

            Test_ADC_Injection_Reset();

            MclFvt_State = MCL_FVT_TEST_INJECT_DC_CURRENT;
        }
    }

    //////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////

    else if(MclFvt_State == MCL_FVT_TEST_INJECT_DC_CURRENT)
    {
        if(Test_ADC_Injection()==TRUE)
        {
            #if defined (SURGE_RELAY_USED) && defined (SURGE_RELAY_FVT)
                Test_Surge_Relay_Reset();
                MclFvt_State = MCL_FVT_TEST_SURGE_RELAY;
            #else
            #ifdef OC_FVT
                Test_Overcurrent_Reset();
                MclFvt_State = MCL_FVT_TEST_OVERCURRENT_CIRCUIT;
            #else
                MclFvt_State = MCL_FVT_TEST_WAITING;
            #endif
            #endif
        }
    }

    //////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////
#if defined (SURGE_RELAY_USED) && defined (SURGE_RELAY_FVT)
    else if(MclFvt_State == MCL_FVT_TEST_SURGE_RELAY)
    {
        if(Test_Surge_Relay()==TRUE)
        {//test completed
            #ifdef OC_FVT
            Test_Overcurrent_Reset();
            MclFvt_State = MCL_FVT_TEST_OVERCURRENT_CIRCUIT;
            #else
            MclFvt_State = MCL_FVT_TEST_WAITING;
            #endif
        }
    }
#endif

    //////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////
#ifdef OC_FVT
    else if(MclFvt_State == MCL_FVT_TEST_OVERCURRENT_CIRCUIT)
    {
        if(Test_Overcurrent()==TRUE)
        {//test completed
            MclFvt_State = MCL_FVT_TEST_WAITING;
        }
    }
#endif
    //////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////
    else if( MclFvt_State == MCL_FVT_TEST_WAITING)
    {
        // Wait until the system is recovered. Prevent false failure reporting
        MclFvt_State = MCL_FVT_TEST_FINISHED;
        BIT_CLR(MclFvt_Error_List, MCI_FVT_ERROR_DATA_OLD);
    }

    //////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////
    //////////////////////////////////////////////////////////////////////////////
    else if(MclFvt_State == MCL_FVT_TEST_FINISHED)
    {
        // do nothing, just stay here until the status is read...
        BIT_CLR(MclFvt_Status, MCLFVT_STATUS_ACTIVE);
    }


    // If OC happened while not testing OC
    if(SRMotorSafetyMgr__AnyFaultFound()==TRUE)
    {
#ifdef OC_FVT
        if(MclFvt_State != MCL_FVT_TEST_OVERCURRENT_CIRCUIT)
#endif
        {
            BIT_SET(MclFvt_Error_List, MCI_FVT_ERROR_WRONG_OC);
        }

    }
    else if(Mci__GetError(MOTOR0,MCI_ERROR_ANY_ERROR_FOUND)==TRUE)
    {
        BIT_SET(MclFvt_Error_List, MCI_FVT_MCI_ERROR);
    }

}




//---------------------------------------------------------------------------------------------------------------------
/**
 * Get if the guard condition to exit FVT is met.
 * @return TRUE: condition is met; FALSE: condition not met yet. FVT may be still running.
 *
 */
uint8 MclFvt__GuardCondition(void)
{
    return(!BIT_TEST(MclFvt_Status, MCLFVT_STATUS_ACTIVE));
}




//---------------------------------------------------------------------------------------------------------------------
/**
 * Get status if FVT test sequence is finished.
 * @return TRUE: sequence finished; FALSE: test are still running
 *
 */
uint8 MclFvt__GetStatus(MCI_FVT_STATUS_TYPE this_status)
{
    uint8 ret_val;

    ret_val = FALSE;

    if(this_status == MCI_FVT_STATUS_FINISHED)
    {
        ret_val = (MclFvt_State == MCL_FVT_TEST_FINISHED);
    }
    else if(this_status == MCI_FVT_STATUS_STARTED)
    {
        ret_val = TRUE;
    }

    return(ret_val);
}




//---------------------------------------------------------------------------------------------------------------------
/**
 * Get the FVT tests. The results are updated only after finishing the tests
 * @param MCLFVT_TEST_RESULT_TYPE *result: pointer to the result. The caller contains the structure instance
 *
 */
void MclFvt__GetResult(MCI_FVT_TEST_RESULT_TYPE *fvt_result)
{
    if(MclFvt_State == MCL_FVT_TEST_FINISHED)
    {
        fvt_result->adc_idle.Sensors_Test_Avg_DC_Bus_Idle = (sint16)(64.0f * MclFvt_Data_Test_ADC_Idle.Averaged_DC_Bus);
#ifdef MCLFVT_TEMPERATURE_TEST
        fvt_result->adc_idle.Sensors_Test_Avg_Inverter_Temp = (sint16)(64.0f * MclFvt_Data_Test_ADC_Idle.Averaged_Inverter_Temp);
        fvt_result->adc_idle.Sensors_Test_Avg_Micro_Temp = (sint16)(64.0f * MclFvt_Data_Test_ADC_Idle.Averaged_Micro_Temp);
        fvt_result->adc_idle.Sensors_Test_Avg_Delta_Temp = (sint16)(64.0f * MclFvt_Data_Test_ADC_Idle.Averaged_Delta_Temp);
#else
        fvt_result->adc_idle.Sensors_Test_Avg_Inverter_Temp = 0;
        fvt_result->adc_idle.Sensors_Test_Avg_Micro_Temp = 0;
        fvt_result->adc_idle.Sensors_Test_Avg_Delta_Temp = 0;
#endif
        for(uint8 i= 0; i < MCLFVT_INJECTION_POSITION_STEPS_MAX; i++)
        {     
            fvt_result->current_inj[i].Sensors_Test_Avg_DC_Bus_Min = (sint16)(64.0f * MclFvt_Data_Test_Dc_Current[i].Averaged_DC_Bus_Min);
            fvt_result->current_inj[i].Sensors_Test_Avg_DC_Bus_Max = (sint16)(64.0f * MclFvt_Data_Test_Dc_Current[i].Averaged_DC_Bus_Max);
            fvt_result->current_inj[i].Sensors_Test_Avg_DC_Bus_Ripple = (sint16)(64.0f * MclFvt_Data_Test_Dc_Current[i].Averaged_DC_Bus_Ripple);

            fvt_result->current_inj[i].Sensors_Test_Avg_Phase_Volt_A = (sint16)(64.0f * MclFvt_Data_Test_Dc_Current[i].Averaged_Phase_Voltage_A);
            fvt_result->current_inj[i].Sensors_Test_Avg_Phase_Volt_B = (sint16)(64.0f * MclFvt_Data_Test_Dc_Current[i].Averaged_Phase_Voltage_B);
            fvt_result->current_inj[i].Sensors_Test_Avg_Phase_Volt_C = (sint16)(64.0f * MclFvt_Data_Test_Dc_Current[i].Averaged_Phase_Voltage_C);
        	
        	fvt_result->current_inj[i].Sensors_Test_Avg_Curr_A = (sint16)(1024.0f * MclFvt_Data_Test_Dc_Current[i].Averaged_Phase_Current_A);
            fvt_result->current_inj[i].Sensors_Test_Avg_Curr_B = (sint16)(1024.0f * MclFvt_Data_Test_Dc_Current[i].Averaged_Phase_Current_B);
            fvt_result->current_inj[i].Sensors_Test_Avg_Curr_C = (sint16)(1024.0f * MclFvt_Data_Test_Dc_Current[i].Averaged_Phase_Current_C);
        }

#if defined (SURGE_RELAY_USED) && defined (SURGE_RELAY_FVT)

        fvt_result->Surge_Test_Avg_DC_Bus_Volt_Open = (sint16)(64.0f * MclFvt_Data_Test_Surge_Relay.Averaged_DC_Bus_Relay_Open);
        fvt_result->Surge_Test_Avg_DC_Bus_Volt_Close = (sint16)(64.0f * MclFvt_Data_Test_Surge_Relay.Averaged_DC_Bus_Relay_Closed);

#else

        fvt_result->Surge_Test_Avg_DC_Bus_Volt_Open = 0;
        fvt_result->Surge_Test_Avg_DC_Bus_Volt_Close = 0;

#endif
#ifdef OC_FVT
        for(uint8 i= 0; i < MCLFVT_OC_POSITION_STEPS_MAX; i++)
        {
            fvt_result->OC_Test_Found[i] = MclFvt_OC_Detected[i];
        }
#else
        for(uint8 i= 0; i < MCLFVT_OC_POSITION_STEPS_MAX; i++)
        {
            fvt_result->OC_Test_Found[i] = 0;
        }
#endif

        BIT_CLR(MclFvt_Error_List, MCI_FVT_ERROR_RESULT_NO_FVT_TEST);

        fvt_result->Error_List = MclFvt_Error_List;

        BIT_SET(MclFvt_Error_List, MCI_FVT_ERROR_DATA_OLD);
    }
    else
    {

        fvt_result->adc_idle.Sensors_Test_Avg_DC_Bus_Idle = 0;
        fvt_result->adc_idle.Sensors_Test_Avg_Inverter_Temp = 0;
        fvt_result->adc_idle.Sensors_Test_Avg_Micro_Temp = 0;
        fvt_result->adc_idle.Sensors_Test_Avg_Delta_Temp = 0;


        for(uint8 i= 0; i < MCLFVT_INJECTION_POSITION_STEPS_MAX; i++)
        {
            fvt_result->current_inj[i].Sensors_Test_Avg_DC_Bus_Min = 0;
            fvt_result->current_inj[i].Sensors_Test_Avg_DC_Bus_Max = 0;
            fvt_result->current_inj[i].Sensors_Test_Avg_DC_Bus_Ripple = 0;

            fvt_result->current_inj[i].Sensors_Test_Avg_Phase_Volt_A = 0;
            fvt_result->current_inj[i].Sensors_Test_Avg_Phase_Volt_B = 0;
            fvt_result->current_inj[i].Sensors_Test_Avg_Phase_Volt_C = 0;
            
            fvt_result->current_inj[i].Sensors_Test_Avg_Curr_A = 0;
            fvt_result->current_inj[i].Sensors_Test_Avg_Curr_B = 0;
            fvt_result->current_inj[i].Sensors_Test_Avg_Curr_C = 0;
        }

        fvt_result->Surge_Test_Avg_DC_Bus_Volt_Open = 0;
        fvt_result->Surge_Test_Avg_DC_Bus_Volt_Close = 0;

        for(uint8 i= 0; i < MCLFVT_OC_POSITION_STEPS_MAX; i++)
        {
          fvt_result->OC_Test_Found[i] = FALSE;
        }

        BIT_SET(MclFvt_Error_List, MCI_FVT_ERROR_RESULT_NO_FVT_TEST);

        fvt_result->Error_List = MclFvt_Error_List;

        BIT_SET(MclFvt_Error_List, MCI_FVT_ERROR_DATA_OLD);
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief       Set the MclFvt internal state in pending, i.e. not finished.
 *
 * @details     This method is needed when the request for FVT is asynchronous with respect to MCI. For instance, in
 *              the case of dual motor configuration (dishwasher).
 *
 * @return      TRUE: The set pending request has been accepted.
 *              FALSE: The set pending request has been denied since there was already a FVT running.
 */
BOOL_TYPE MclFvt__SetPending(void)
{
    BOOL_TYPE res = FALSE;

    if (MclFvt_State == MCL_FVT_TEST_FINISHED)
    {
        MclFvt_State = MCL_FVT_TEST_NOT_DEFINED;
        res = TRUE;
    }

    return res;
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Write the address of Mcl FVT parameters.
 *  @details
 *
 * @return  TRUE - value accepted
 *          FALSE - value denied - default answer.
 */
BOOL_TYPE MclFvt__SetParams(void*  fvt_params_address)
{
    BOOL_TYPE ret_val = FALSE;

    if (fvt_params_address != NULL)
    {
        Mcl_Fvt_Prm = (MCL_FVT_PARAMS_TYPE*) (*((addr_t*)fvt_params_address + MCL_FVT_PARAMETERS_OFFSET));

        MclFvt_Params_Loaded = TRUE;
        ret_val = TRUE;
    }

    return ret_val;
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Get parameters loaded status.
 *  @details
 *
 * @return  TRUE - parameters are loaded
 *          FALSE - parameters not loaded
 */
BOOL_TYPE MclFvt__GetParameterLoaded(void)
{
    return MclFvt_Params_Loaded;
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Get parameters.
 *  @details
 *
 * @return  void
 */
MCL_FVT_PARAMS_TYPE * MclFvt__GetParameters(void)
{
    return Mcl_Fvt_Prm;
}
//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief  Performs current control
 */
BOOL_TYPE DC_Current_Injection_Control(float32 current_target,float32 position_target)
{
    BOOL_TYPE steady_reached = FALSE;


    // Variables and its meaning in MANUAL_DC_CURRENT_INJECTION
    // Mcl_IO.Manual_Injection_Level            - define the current level
    // Mcl_IO.Manual_Injection_Level_Rate       - define the current rate in volts/s
    // Mcl_IO.Manual_Injection_Param            - define position of the voltage vector in degrees
    // Mcl_IO.Manual_Injection_Param_Rate       - not used
    Mcl_IO.Manual_Injection_Level = (sint32)(32.0f*MclFvt_Current_Target);
    Mcl_IO.Manual_Injection_Level_Rate = (sint32)(32.0f*MclFvt_Current_Ramp_Rate);

    Mcl_IO.Manual_Injection_Param = (sint32)(32.0f*MclFvt_Position_Ref);
    Mcl_IO.Manual_Injection_Param_Rate = 0;
    Mcl__SetDigital(MCL_WRITE_INJECTION_DC_CURRENT);


    // Handle the position target increase
    if(MclFvt_Position_Ref < position_target)
    {
        MclFvt_Position_Ref += TSW*MclFvt_Position_Ramp_Rate;
    }
    else
    {
        MclFvt_Position_Ref = position_target;
    }

    Mcl_IO.Manual_Injection_Param = (sint32)(32.0f*MclFvt_Position_Ref);


    Mcl__ManualHandler();

    MclFvt_Current_Ref = *Mcl_DQ_Ctrl_IO.D_Ref;

    if(MclFvt_Position_Ref == position_target)
    {
        if((MclFvt_Current_Ref < (current_target*1.05f))&&(MclFvt_Current_Ref > (current_target*0.95f)))
        {
            steady_reached = TRUE;
        }
    }

    //TODO insert a steady state timeout

    return steady_reached;
}
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
///                     ADC IDLE MEASUREMENTS
//////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------

void Test_ADC_Idle_Reset(void)
{
    MclFvt_Data_Test_ADC_Idle.Averaged_DC_Bus =  0.0f;
    MclFvt_Data_Test_ADC_Idle.Averaged_Inverter_Temp =  0.0f;
    MclFvt_Data_Test_ADC_Idle.Averaged_Micro_Temp =  0.0f;
    MclFvt_Data_Test_ADC_Idle.Sample_Counter = 0;
}


BOOL_TYPE Test_ADC_Idle(void)
{
    float32 temp_f;

    BOOL_TYPE measure_completed = FALSE;

    if(Mcl_Fvt_Prm->ADC_Idle_Average_Time > 0)
    {
    	// Accumulate the reading
    	MclFvt_Data_Test_ADC_Idle.Averaged_DC_Bus  += ((1.0f/65536.0f)*Mci__GetAnalog(MOTOR0, MCI_AI_BUS_VOLTAGE_S16));
#ifdef MCLFVT_TEMPERATURE_TEST
    	MclFvt_Data_Test_ADC_Idle.Averaged_Inverter_Temp  += ((1.0f/65536.0f)*Mci__GetAnalog(MOTOR0, MCI_AI_INVERTER_TEMP_S16));
    	MclFvt_Data_Test_ADC_Idle.Averaged_Micro_Temp  += ((1.0f/65536.0f)*MicroTemp__GetMicroTemp_s16());
#endif
    	MclFvt_Data_Test_ADC_Idle.Sample_Counter++;

    	if(MclFvt_Data_Test_ADC_Idle.Sample_Counter >= Mcl_Fvt_Prm->ADC_Idle_Average_Time)
    	{
    		temp_f = 1.0f / (float)MclFvt_Data_Test_ADC_Idle.Sample_Counter; // Do only one conversion from int to float

    		// Average all quantities
    		MclFvt_Data_Test_ADC_Idle.Averaged_DC_Bus *= temp_f;
#ifdef MCLFVT_TEMPERATURE_TEST
    		MclFvt_Data_Test_ADC_Idle.Averaged_Inverter_Temp *= temp_f;
    		MclFvt_Data_Test_ADC_Idle.Averaged_Micro_Temp *= temp_f;
    		MclFvt_Data_Test_ADC_Idle.Averaged_Delta_Temp = MATHCALC__FABS(MclFvt_Data_Test_ADC_Idle.Averaged_Inverter_Temp-MclFvt_Data_Test_ADC_Idle.Averaged_Micro_Temp);
#endif
    		MclFvt_Data_Test_ADC_Idle.Sample_Counter = 0;

    		measure_completed = TRUE;
    	}
    }
    else
    {
    	measure_completed = TRUE;
    }

    return measure_completed;

}

//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
///                  ADC INJECTION MEASUREMENTS
//////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------


void Test_ADC_Injection_Reset(void)
{
    for(uint8 i = 0; i < MCLFVT_INJECTION_POSITION_STEPS_MAX; i++)
    {
        MclFvt_Data_Test_Dc_Current[i].Averaged_DC_Bus_Min = 0.0f;
        MclFvt_Data_Test_Dc_Current[i].Averaged_DC_Bus_Max = 0.0f;
        MclFvt_Data_Test_Dc_Current[i].Averaged_DC_Bus_Ripple = 0.0f;
        MclFvt_Data_Test_Dc_Current[i].Averaged_Phase_Voltage_A = 0.0f;
        MclFvt_Data_Test_Dc_Current[i].Averaged_Phase_Voltage_B = 0.0f;
        MclFvt_Data_Test_Dc_Current[i].Averaged_Phase_Voltage_C = 0.0f;
        MclFvt_Data_Test_Dc_Current[i].Averaged_Phase_Current_A = 0.0f;
        MclFvt_Data_Test_Dc_Current[i].Averaged_Phase_Current_B = 0.0f;
        MclFvt_Data_Test_Dc_Current[i].Averaged_Phase_Current_C = 0.0f;
        MclFvt_Data_Test_Dc_Current[i].Sample_Counter = 0;
    }

    MclFvt_Generic_Timer = Mcl_Fvt_Prm->ADC_Injection_Steady_Waiting_Time;

    MclFvt_Current_Target       = Mcl_Fvt_Prm->ADC_Injection_Current_Level;
    MclFvt_Current_Ref          = 0.0f;
    MclFvt_Current_Ramp_Rate    = Mcl_Fvt_Prm->ADC_Injection_Current_Rate;

    MclFvt_Position_Target      = Mcl_Fvt_Prm->ADC_Injection_Position_Init;
    MclFvt_Position_Ref         = Mcl_Fvt_Prm->ADC_Injection_Position_Init;
    MclFvt_Position_Ramp_Rate   = Mcl_Fvt_Prm->ADC_Injection_Position_Rate;


    MclFvt_Step = 0;
    MclFvt_Position_Step = 0;

    Vdc_Min_Acc = 0.0f;
    Vdc_Max_Acc = 0.0f;
    Vdc_Period_Cnt = 0;

    Mcl__ResetAll();

    Mcl__ManualReset();
}



BOOL_TYPE Test_ADC_Injection(void)
{
  BOOL_TYPE measure_completed = FALSE;
  BOOL_TYPE steady_reached;

  if(Mcl_Fvt_Prm->ADC_Injection_Steps > 0)
  {
	  steady_reached = DC_Current_Injection_Control(MclFvt_Current_Target,MclFvt_Position_Target);

	  // Ramp up current - transient
	  if((MclFvt_Step == 0)&&(steady_reached == TRUE))
	  {
		  if(MclFvt_Generic_Timer)
		  {
			  MclFvt_Generic_Timer--;
		  }
		  else
		  {
			  MclFvt_Step = 1;
		  }
	  }

	  // Steady state current
	  else if(MclFvt_Step == 1)
	  {
		  if(Test_ADC_Injection_Step(MclFvt_Position_Step))
		  {//measurement is completed

			  MclFvt_Position_Step++;

			  if(MclFvt_Position_Step < Mcl_Fvt_Prm->ADC_Injection_Steps)
			  {
				  MclFvt_Position_Target += Mcl_Fvt_Prm->ADC_Injection_Position_Delta;

				  MclFvt_Step = 0;

				  MclFvt_Generic_Timer = Mcl_Fvt_Prm->ADC_Injection_Steady_Waiting_Time;
			  }
			  else
			  {
				  measure_completed = TRUE;
			  }
		  }
	  }
  }
  else
  {
	  measure_completed = TRUE;
  }


  return measure_completed;

}



BOOL_TYPE Test_ADC_Injection_Step(uint8 step_index)
{
  float32 temp_f;

  BOOL_TYPE measure_completed = FALSE;

  Test_ADC_Injection_Vdc_Calculation();

  // Accumulate the reading
  MclFvt_Data_Test_Dc_Current[step_index].Averaged_Phase_Voltage_A += ((1.0f/65536.0f)*Mci__GetAnalog(MOTOR0, MCI_AI_VOLTAGE_PHASE_A_S16));
  MclFvt_Data_Test_Dc_Current[step_index].Averaged_Phase_Voltage_B += ((1.0f/65536.0f)*Mci__GetAnalog(MOTOR0, MCI_AI_VOLTAGE_PHASE_B_S16));
  MclFvt_Data_Test_Dc_Current[step_index].Averaged_Phase_Voltage_C += ((1.0f/65536.0f)*Mci__GetAnalog(MOTOR0, MCI_AI_VOLTAGE_PHASE_C_S16));
  MclFvt_Data_Test_Dc_Current[step_index].Averaged_Phase_Current_A += ((1.0f/65536.0f)*Mci__GetAnalog(MOTOR0, MCI_AI_CURR_PHASE_A_S16));
  MclFvt_Data_Test_Dc_Current[step_index].Averaged_Phase_Current_B += ((1.0f/65536.0f)*Mci__GetAnalog(MOTOR0, MCI_AI_CURR_PHASE_B_S16));
  MclFvt_Data_Test_Dc_Current[step_index].Averaged_Phase_Current_C += ((1.0f/65536.0f)*Mci__GetAnalog(MOTOR0, MCI_AI_CURR_PHASE_C_S16));

  MclFvt_Data_Test_Dc_Current[step_index].Sample_Counter++;

  if(MclFvt_Data_Test_Dc_Current[step_index].Sample_Counter >= (Mcl_Fvt_Prm->ADC_Injection_Average_Time))
  {
      temp_f = 1.0f / (float)MclFvt_Data_Test_Dc_Current[step_index].Sample_Counter; // Do only one conversion from int to float

      // Average all quantities
      MclFvt_Data_Test_Dc_Current[step_index].Averaged_DC_Bus_Min = Vdc_Min_Acc/Vdc_Period_Cnt;
      MclFvt_Data_Test_Dc_Current[step_index].Averaged_DC_Bus_Max = Vdc_Max_Acc/Vdc_Period_Cnt;
      MclFvt_Data_Test_Dc_Current[step_index].Averaged_DC_Bus_Ripple =  MclFvt_Data_Test_Dc_Current[step_index].Averaged_DC_Bus_Max-MclFvt_Data_Test_Dc_Current[step_index].Averaged_DC_Bus_Min;


      MclFvt_Data_Test_Dc_Current[step_index].Averaged_Phase_Voltage_A *= temp_f;
      MclFvt_Data_Test_Dc_Current[step_index].Averaged_Phase_Voltage_B *= temp_f;
      MclFvt_Data_Test_Dc_Current[step_index].Averaged_Phase_Voltage_C *= temp_f;


      MclFvt_Data_Test_Dc_Current[step_index].Averaged_Phase_Current_A *= temp_f;
      MclFvt_Data_Test_Dc_Current[step_index].Averaged_Phase_Current_B *= temp_f;
      MclFvt_Data_Test_Dc_Current[step_index].Averaged_Phase_Current_C *= temp_f;

      MclFvt_Data_Test_Dc_Current[step_index].Sample_Counter = 0;

      Vdc_Min_Acc = 0.0f;
      Vdc_Max_Acc = 0.0f;
      Vdc_Period_Cnt = 0;

      measure_completed = TRUE;
  }

  return measure_completed;

}


void Test_ADC_Injection_Vdc_Calculation(void)
{
    float32 vdc;
    static uint8 window_avg = 80;
    static float32 Vdc_Min = BASE_VOLTAGE_BUS;
    static float32 Vdc_Max = 0.0f;

    vdc = ((1.0f/65536.0f)*Mci__GetAnalog(MOTOR0, MCI_AI_BUS_VOLTAGE_S16));

    // Look for the min/max values
    if(vdc < Vdc_Min)
    {
        Vdc_Min = vdc;
    }

    if(vdc > Vdc_Max)
    {
        Vdc_Max = vdc;
    }

    // every 80 samples we update the min/max/ripple (8000Hz / 100Hz = 80)
    window_avg--;
    if(!window_avg)
    {
        window_avg = 80;

        Vdc_Min_Acc += Vdc_Min;
        Vdc_Max_Acc += Vdc_Max;

        Vdc_Min = 450.0f;
        Vdc_Max = 0.0f;

        Vdc_Period_Cnt++;
    }
}


//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
///                     SURGE RELAY TEST
//////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------

#if defined (SURGE_RELAY_USED) && defined (SURGE_RELAY_FVT)
//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief  Check if signal of Over Current (OC) hardware is triggered
 */

static void Test_Surge_Relay_Reset(void)
{
    MclFvt_Generic_Timer = Mcl_Fvt_Prm->Surge_Relay_Open_Waiting_Time;
    MclFvt_Step = 0;

    MclFvt_Data_Test_Surge_Relay.Averaged_DC_Bus_Relay_Open = 0.0f;
    MclFvt_Data_Test_Surge_Relay.Averaged_DC_Bus_Relay_Closed = 0.0f;
    MclFvt_Data_Test_Surge_Relay.Sample_Counter = 0;

    MclFvt_Current_Target       = Mcl_Fvt_Prm->Surge_Relay_Inj_Current_Level;
    MclFvt_Current_Ramp_Rate    = Mcl_Fvt_Prm->Surge_Relay_Inj_Current_Rate;
    MclFvt_Position_Target      = Mcl_Fvt_Prm->Surge_Relay_Inj_Position_Init;
    MclFvt_Position_Ramp_Rate   = Mcl_Fvt_Prm->Surge_Relay_Inj_Position_Rate;

    SurgeRelay__Action(SURGERELAY_OPEN);
}

static BOOL_TYPE Test_Surge_Relay(void)
{
    BOOL_TYPE measure_completed = FALSE;
    BOOL_TYPE steady_reached;
    float32 temp_f;

    if(Mcl_Fvt_Prm->Surge_Relay_Average_Time > 0)
    {
    	//Inject current during Surge Relay test
    	steady_reached = DC_Current_Injection_Control(MclFvt_Current_Target,MclFvt_Position_Target);

    	// Ramp up current - transient
    	if((MclFvt_Step == 0)&&(steady_reached == TRUE))
    	{
    		// Delay some time to wait the voltage stabilizes at lower value
    		if(MclFvt_Generic_Timer)
    		{
    			MclFvt_Generic_Timer--;
    		}
    		else
    		{
    			MclFvt_Step = 1;
    		}
    	}
    	else if(MclFvt_Step == 1)
    	{
    		MclFvt_Data_Test_Surge_Relay.Averaged_DC_Bus_Relay_Open  += ((1.0f/65536.0f)*Mci__GetAnalog(MOTOR0, MCI_AI_BUS_VOLTAGE_S16));
    		MclFvt_Data_Test_Surge_Relay.Sample_Counter++;

    		if(MclFvt_Data_Test_Surge_Relay.Sample_Counter >= (Mcl_Fvt_Prm->Surge_Relay_Average_Time))
    		{
    			temp_f = 1.0f / (float)MclFvt_Data_Test_Surge_Relay.Sample_Counter; // Do only one conversion from int to float

    			// Average all quantities
    			MclFvt_Data_Test_Surge_Relay.Averaged_DC_Bus_Relay_Open *= temp_f;

    			MclFvt_Generic_Timer = Mcl_Fvt_Prm->Surge_Relay_Close_Waiting_Time;
    			MclFvt_Data_Test_Surge_Relay.Sample_Counter = 0;
    			SurgeRelay__Action(SURGERELAY_CLOSE);
    			MclFvt_Step = 2;
    		}
    	}
    	else if(MclFvt_Step == 2)
    	{
    		// Delay some time to wait the voltage stabilizes at higher valuevalue
    		if(MclFvt_Generic_Timer)
    		{
    			MclFvt_Generic_Timer--;
    		}
    		else
    		{
    			MclFvt_Step = 3;
    		}
    	}
    	else if(MclFvt_Step == 3)
    	{
    		// Average voltage at higher voltage
    		MclFvt_Data_Test_Surge_Relay.Averaged_DC_Bus_Relay_Closed  += ((1.0f/65536.0f)*Mci__GetAnalog(MOTOR0, MCI_AI_BUS_VOLTAGE_S16));
    		MclFvt_Data_Test_Surge_Relay.Sample_Counter++;

    		if(MclFvt_Data_Test_Surge_Relay.Sample_Counter >= (Mcl_Fvt_Prm->Surge_Relay_Average_Time))
    		{
    			temp_f = 1.0f / (float)MclFvt_Data_Test_Surge_Relay.Sample_Counter; // Do only one conversion from int to float

    			// Average all quantities
    			MclFvt_Data_Test_Surge_Relay.Averaged_DC_Bus_Relay_Closed *= temp_f;

    			MclFvt_Step = 4;
    		}
    	}
    	else if(MclFvt_Step == 4)
    	{
    		SurgeRelay__Action(SURGERELAY_NORMAL);

    		if(SurgeRelay__IsBusReady())
    		{
    			measure_completed = TRUE;
    		}
    	}
    }
    else
    {
    	measure_completed = TRUE;
    }

    return measure_completed;
}
#endif
#ifdef OC_FVT
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
///                     OVERCURRENT TEST
//////////////////////////////////////////////////////////////////////////////
//----------------------------------------------------------------------------

/**
 *  @brief  Check if signal of Over Current (OC) hardware is triggered
 */

static void Test_Overcurrent_Reset(void)
{
    MclFvt_Generic_Timer = Mcl_Fvt_Prm->OC_Starting_Waiting_Time;
    MclFvt_Step = 0;

    MclFvt_Position_Step = 0;

    MclFvt_Current_Target       = Mcl_Fvt_Prm->OC_Injection_Current_Level;
    MclFvt_Current_Ref          = 0.0f;
    MclFvt_Current_Ramp_Rate    = Mcl_Fvt_Prm->OC_Injection_Current_Rate;

    MclFvt_Position_Target      = Mcl_Fvt_Prm->OC_Injection_Position_Init;
    MclFvt_Position_Ref         = Mcl_Fvt_Prm->OC_Injection_Position_Init;
    MclFvt_Position_Ramp_Rate   = Mcl_Fvt_Prm->OC_Injection_Position_Rate;

    Mcl__ManualReset();

    Mcl__ResetAll();

    for(uint8 i = 0; i < MCLFVT_OC_POSITION_STEPS_MAX; i++)
    {
        MclFvt_OC_Detected[i] = FALSE;
    }

}


static BOOL_TYPE Test_Overcurrent(void)
{
    BOOL_TYPE measure_completed = FALSE;
    BOOL_TYPE steady_reached;
    uint8 oc_found;


    if(Mcl_Fvt_Prm->OC_Injection_Steps > 0)
    {
    	if(MclFvt_Step == 0) //init state - waiting time
    	{
    		// Delay some time to wait the voltage stabilizes at lower value
    		if(MclFvt_Generic_Timer)
    		{
    			MclFvt_Generic_Timer--;
    		}
    		else
    		{
    			MCL_FVT_SET_COMPARATOR_THRESHOLD(MclFvt_Position_Step,Mcl_Fvt_Prm->OC_Overcurrent_Thr); // set comparator threshold to test level

    			MclFvt_Generic_Timer = Mcl_Fvt_Prm->OC_Detection_Timeout;    //overcurrent detection timeout since the current reached the steady state

    			MclFvt_Step = 1;
    		}
    	}
    	else if(MclFvt_Step == 1) //current injection
    	{
    		// current injection
    		steady_reached = DC_Current_Injection_Control(MclFvt_Current_Target,MclFvt_Position_Target);

    		if(steady_reached)
    		{//injection reached steady completed

    			if(MclFvt_Generic_Timer)
    			{
    				MclFvt_Generic_Timer--;
    			}

    			// Check if overcurrent occurred
    			oc_found = MotorSafetyMgr__GetFault(SR_FAULT_OVER_CURRENT);

    			if((oc_found!=0)||(MclFvt_Generic_Timer==0))
    			{//overcurrent failure detected or timeout expired

    				if(!MclFvt_Generic_Timer)
    				{
    					BIT_SET(MclFvt_Error_List, MCI_FVT_ERROR_OC_TIMEOUT);

    					MclFvt_OC_Detected[MclFvt_Position_Step] = FALSE;
    				}
    				else
    				{
    					MclFvt_OC_Detected[MclFvt_Position_Step] = TRUE;
    				}

    				// Restore comparator threshold to default value
    				MCL_FVT_RESTORE_COMPARATOR_THRESHOLD(MclFvt_Position_Step);


    				Mcl__ResetAll();    //reset injection duties cycle and variables

    				MclFvt_Generic_Timer = Mcl_Fvt_Prm->OC_Restore_Timeout; // hardware overcurrent needs 600 ms to recover "ELECTRONIC_FAIL_TIMEOUT"

    				MclFvt_Step = 2;

    			}
    		}

    	}
    	else if(MclFvt_Step == 2)  // overcurrent restoring
    	{
    		if(MclFvt_Generic_Timer)
    		{
    			MclFvt_Generic_Timer--;

    			MotorSafetyMgr__Prepare2StartMotor();  //restart inverter if a previous overcurrent occurred
    		}

    		if((MotorSafetyMgr__DoesClassAHaveAccessToPwm() == TRUE)||(MclFvt_Generic_Timer==0))
    		{
    			if(!MclFvt_Generic_Timer)
    			{
    				// overcurrent failure not restored in expected time -> stop the test
    				BIT_SET(MclFvt_Error_List, MCI_FVT_ERROR_OC_TIMEOUT);

    				Mcl__ResetAll();    //reset injection duties cycle and variables

    				// stop the test
    				measure_completed = TRUE;
    			}
    			else
    			{
    				MclFvt_Position_Step++;

    				// overcurrent failure restored, let's continue the FVT test
    				if(MclFvt_Position_Step < Mcl_Fvt_Prm->OC_Injection_Steps)
    				{
    					//injection initialization for overcurrent test step
    					MclFvt_Position_Target += Mcl_Fvt_Prm->OC_Injection_Position_Delta;
    					MclFvt_Current_Ref      = 0.0f;      //restart current injection from zero
    					MclFvt_Position_Ref     = MclFvt_Position_Target;


    					// set comparator threshold to test level
    					MCL_FVT_SET_COMPARATOR_THRESHOLD(MclFvt_Position_Step,Mcl_Fvt_Prm->OC_Overcurrent_Thr);

    					MclFvt_Generic_Timer = Mcl_Fvt_Prm->OC_Detection_Timeout;    //overcurrent detection timeout since the current reached the steady state

    					MclFvt_Step = 1;  // start current injection again and wait for overcurrent detection
    				}
    				else
    				{
    					measure_completed = TRUE;
    				}

    			}
    		}

    	}
    }
    else
    {
    	measure_completed = TRUE;
    }

    return measure_completed;
}
#endif
