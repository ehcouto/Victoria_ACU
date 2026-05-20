/**
 *  @file
 *  @brief       Motor Control Loop 3-phase motors.
 *  @details     This module implements the motor oriented control loop for 3-phase motors (DD, BPM, CIM).
 *  @author      alessio.beato/luigi.fagnano  (only temporary, since it is not integrated in MKS)
 *  $Header: FOC/Mcl.c 1.12 2015/11/25 18:36:02CET Luigi Fagnano (FAGNAL) Exp  $
 * @copyright Copyright 2012 - $Date: 2015/11/25 18:36:02CET $. Whirlpool Corporation. All rights reserved � CONFIDENTIAL
*/
/*
 *
 *---------------------------------------------------------------------------------------------------------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
//-------------------------------------- Include Files ----------------------------------------------------------------
//MCL macro-block inclusion
#include "Mcl.h"
#include "MclConfig.h"
#include "McMathCalc_macros.h"
#include "MathCalc.h"
#include "ClrkPark.h"
#include "Filters.h"
#include "Mci.h"

#if (MCL__ADDITIONAL_CHECKS == ENABLED)
#include "MotorSafetyMgr.h"
#endif
//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------

MCL_PARAMS_DISPL1_TYPE* Mcl_Params_Displ1;      //!< MCL parameters
MCL_PARAMS_DISPL2_TYPE* Mcl_Params_Displ2;      //!< MCL parameters for field weakening

MCLDQREF_JOINT_PARAMS_TYPE  MclDqRef_Params;    //!< DqRef macroblock joint parameters


MCL_CS_TYPE Mcl_Cs;         //!< MCL control specific variables
MCL_IO_TYPE Mcl_IO; //!< MCL IO
MCL_QUANTITIES_TYPE Mcl_Quantities;


//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------

#ifndef RAD_TO_RPM
    #define RAD_TO_RPM (9.5492965855137201461330258023509f) // 60 / (2*PI)
#endif
#ifndef INV_3
    #define INV_3           (float32)(1.0f/3.0f)
#endif

typedef enum
{
    STOP_COAST_DOWN_REQUESTED = 0,                  //!< 0 - Stop by coasting down requested
    STOP_REQUESTED,                                 //!< 1 - Stop with braking is requested
    STOP_LOWERS_ON_REQUESTED,                       //!< 2 - Stop with lowers on is requested
    RUNNING_MIN_SPEED_STOP_REACHED,                 //!< 3 - Stop requested and minimum speed was reached

    RUNNING_COAST_DOWN_REQUESTED,                   //!< 6 - Decelerate motor using coast down (turn off all IGBTs) requested
    MANUAL_DC_VOLT_INJECTION,                       //!< 7 - inject DC voltage manually
    MANUAL_AC_VOLT_INJECTION,                       //!< 8 - inject AC voltage manually
    MANUAL_DC_CURRENT_INJECTION,                    //!< 9 - inject DC current manually
    
    MANUAL_AC_CURRENT_INJECTION,                    //!< 10 - inject AC current manually
} MCL_FLOW_MANAGER_TYPE;

#if (MCL__ADDITIONAL_CHECKS == ENABLED)
// Warning variables
uint16 Min_Speed_Cnt;
uint16 Min_Speed_Win_Cnt;
uint16 Min_Bemf_Cnt;
uint16 Max_Speed_Cnt;
uint16 Startup_Failure_Cnt;
uint16 Min_Torque_Ref_Cnt;
float32 Bemf_Ampl_Filt;
float32 Bemf_Ampl;
float32 Bemf_Mask;
float32 Torque_Min_Ref;

uint16 Undercurrent_Cnt_A;
uint16 Undercurrent_Cnt_B;
uint16 Undercurrent_Cnt_C;
#endif

//Input Output Structures declarations ------ begin
//Input Processing IO
MCL_INPUT_PROC_IO_F_TYPE Mcl_Input_Proc_IO;

//Observer IO
MCL_OBSERVER_IO_F_TYPE Mcl_Observer_IO;

//Speed Controller IO
MCL_SPEED_CTRL_IO_F_TYPE Mcl_Speed_Ctrl_IO;

//DQ Reference Generator Controller IO
MCL_DQ_REF_IO_F_TYPE Mcl_DQ_Ref_IO;

//DQ Controllers IO
MCL_DQ_CTRL_IO_F_TYPE Mcl_DQ_Ctrl_IO;

//Pwm IO
MCL_PWM_IO_F_TYPE Mcl_Pwm_IO;
//Input Output Structures declarations ------ end

uint32 Mcl_Flow_Manager;

//! MCL_FLOW_MANAGER_TYPE controls the algorithm flow
#define MCL_SET_FLOW_MANAGER(mcl_flowcontrol)   BIT_SET(Mcl_Flow_Manager, (mcl_flowcontrol))
#define MCL_CLR_FLOW_MANAGER(mcl_flowcontrol)   BIT_CLR(Mcl_Flow_Manager, (mcl_flowcontrol))
#define MCL_TEST_FLOW_MANAGER(mcl_flowcontrol)  BIT_TEST(Mcl_Flow_Manager, (mcl_flowcontrol))

//! Define multiples test cases in one shot because the compiler is optimizing and ignoring the BIT_TEST macro
#define MANUAL_VOLTAGE_INJECTION_FLAGS  (((MCL_FLOW_MANAGER_TYPE)1<<(MANUAL_DC_VOLT_INJECTION)) + ((MCL_FLOW_MANAGER_TYPE)1<<(MANUAL_AC_VOLT_INJECTION)))
#define MANUAL_CURRENT_INJECTION_FLAGS  (((MCL_FLOW_MANAGER_TYPE)1<<(MANUAL_DC_CURRENT_INJECTION)) + (((MCL_FLOW_MANAGER_TYPE)1<<(MANUAL_AC_CURRENT_INJECTION))))


//! Define the flags used to declare running finished.
#define RUNNING_FINISHED_FLOW_FLAGS     ((MCL_FLOW_MANAGER_TYPE)1<<STOP_LOWERS_ON_REQUESTED)  +   \
                                        ((MCL_FLOW_MANAGER_TYPE)1<<STOP_COAST_DOWN_REQUESTED) +   \
                                        ((MCL_FLOW_MANAGER_TYPE)1<<STOP_REQUESTED)

#define MCL_IRMS_CALC_SAMPLES_INV   (float32)(1.0f/MCL_IRMS_CALC_SAMPLES)
#if (MCL__ADDITIONAL_CHECKS == ENABLED)

#define HALF_SEC_AT_5MS  100
#define ONE_SEC_AT_5MS   200
#define MIN_SPEED_SAMPLES_FAULT     160 // 20% of the window on 4s
#define MAX_SPEED_RAD               (0.93f * BASE_SPEED_RPM)*RPM_TO_RADS
#define BEMF_MASK_COEFFICIENT       0.5f
#define BEMF_MASK_COEFFICIENT_Q15   MC_FLOAT_TO_IQ15L(0.5f)
#define BEMF_MAX                    BASE_VOLTAGE * 0.1f //(70.0f/700.0f)

// IIR Bemf Filter Gains
#define BEMF_FILTER_GAIN_1          0.95f
#define BEMF_FILTER_GAIN_1_Q15      MC_FLOAT_TO_IQ15L(BEMF_FILTER_GAIN_1)
#define BEMF_FILTER_GAIN_2          (1.0f - BEMF_FILTER_GAIN_1)
#define BEMF_FILTER_GAIN_2_Q15      MC_FLOAT_TO_IQ15L(BEMF_FILTER_GAIN_2)

#endif

uint16 Mcl_Fault;

#ifdef FREE_STOP_TIMEOUT
uint16 Free_Ramp_Down_Cnt;
#endif


float32 Manual_Inject_Level;                         //!< [A or V] Q17.15 - define the level used in the manual injection
float32 Manual_Inject_Param;                         //!< [rad or Hz] Q17.15 - define the position of frequency of a given method
float32 Manual_Pos_Reference;                        //!< [rad] Q17.15 - angle to calculate direct/inverse transformation

static float32 Ia_Rms_Sum;
static float32 Ib_Rms_Sum;
static float32 Ic_Rms_Sum;
static uint32 N_Samples;

//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
void ResetQuantities(void);
BOOL_TYPE Manual_Injection_Control(void);
static void CalculateCurrentRMS(void);

//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Reset all Mcl quantities.
 *  @details    This routine reset all Mcl quantities, it has to be called at every time the pwm is switched off (motor stop or free down ramp).
 *
 *
 *  @param[in]     
 *  @param[out]
 *  @return        
 */
void Mcl__ResetAll(void)
{
    ResetQuantities();

    if(Mcl__GetDigital(MCL_READ_PARAMETERS_LOADED) == TRUE)
    {
        MclInputProc__ResetState(&Mcl_Input_Proc_IO, &Mcl_Params_Displ1->Input_Proc_Prm);
        MclObserver__ResetState(&Mcl_Observer_IO, &Mcl_Params_Displ1->Observer_Prm);
        MclSpeedCtrl__ResetState(&Mcl_Speed_Ctrl_IO);
        MclDqRef__ResetState(&Mcl_DQ_Ref_IO);
        MclDqCtrl__ResetState(&Mcl_DQ_Ctrl_IO);
        MclPwm__ResetState(&Mcl_Pwm_IO);
    }
    else
    {
        Mcl_IO.Duty.A = 0.0f;
        Mcl_IO.Duty.B = 0.0f;
        Mcl_IO.Duty.C = 0.0f;
        Mcl_IO.Vs_ABC.A = 0.0f;
        Mcl_IO.Vs_ABC.B = 0.0f;
        Mcl_IO.Vs_ABC.C = 0.0f;
    }
    Mcl_IO.Power_Mech_Filt = 0.0f;
    Mcl_IO.Lowers_On = 0;
    Mcl_IO.All_Devices_Off = 0;
    Ia_Rms_Sum = 0.0f;
    Ib_Rms_Sum = 0.0f;
    Ic_Rms_Sum = 0.0f;
    Mcl_Flow_Manager = 0;

#if (MCL__ADDITIONAL_CHECKS == ENABLED)
    Min_Speed_Cnt = 0;
    Min_Speed_Win_Cnt = 0;
    Min_Bemf_Cnt = 0;
    Max_Speed_Cnt = 0;
    Startup_Failure_Cnt = 0;
    Min_Torque_Ref_Cnt = 0;

    Bemf_Ampl_Filt = 0.0f;

    Undercurrent_Cnt_A = 0;
    Undercurrent_Cnt_B = 0;
    Undercurrent_Cnt_C = 0;
#endif
    Mcl_Fault = 0;

    Mcl_Cs.Control_Mode = ALIGNMENT;
    Mcl_Cs.Flags.bit.startup_failed = 0;

    Mcl__ManualReset();
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Motor Control Loop initialization.
 *  @details    In this routine are called all initialization functions.
 *
 *
 *  @param[in]     
 *  @param[out]     
 *  @param[in]      
 *  @return        
 */
void Mcl__Initialize(void)
{
    Mcl_Cs.Flags.all = 0;

    //----------- Input Processing Input / Output set ------------------
    Mcl_Input_Proc_IO.Is_ABC                   = &Mcl_IO.Is_ABC;
    Mcl_Input_Proc_IO.Vdc                      = &Mcl_IO.Vdc;
    Mcl_Input_Proc_IO.Omega_Rot_Ref            = &Mcl_IO.Speed_Rot_Ref;
    Mcl_Input_Proc_IO.Is_Alpha_Beta            = &Mcl_Quantities.Is_Alpha_Beta;
    Mcl_Input_Proc_IO.Vs_Fw                    = &Mcl_Quantities.Vs_Fw;
    Mcl_Input_Proc_IO.Vdc_Sat                  = &Mcl_Quantities.Vdc_Sat;
    Mcl_Input_Proc_IO.Omega_Rot_Ref_Abs        = &Mcl_Quantities.Omega_Rot_Ref_Abs;
    Mcl_Input_Proc_IO.ctrl_specific            = &Mcl_Cs;
    //-----------------------------------------------------------

    //------------------ Observer Interface Input / Output Set -----------------
    Mcl_Observer_IO.Is_Alpha_Beta              = &Mcl_Quantities.Is_Alpha_Beta;
    Mcl_Observer_IO.Vs_Alpha_Beta              = &Mcl_Quantities.Vs_Alpha_Beta;
    Mcl_Observer_IO.Q_Ref                      = &Mcl_Quantities.Q_Ref;
    Mcl_Observer_IO.Pi_State_D                 = &Mcl_Quantities.Pi_State_D;
    Mcl_Observer_IO.Pi_State_Q                 = &Mcl_Quantities.Pi_State_Q;
    Mcl_Observer_IO.Is_Dq                      = &Mcl_Quantities.Is_Dq;
    Mcl_Observer_IO.Sin_Cos_Theta_Flux_Voltage = &Mcl_Quantities.Sin_Cos_Theta_Flux_Voltage;
    Mcl_Observer_IO.Omega_Flux_Est             = &Mcl_Quantities.Omega_Flux_Est;
    Mcl_Observer_IO.Theta_Flux_Est_Voltage     = &Mcl_Quantities.Theta_Flux_Est_Voltage;
    Mcl_Observer_IO.Omega_Rot_Est_Mech_Abs     = &Mcl_Quantities.Omega_Rot_Est_Mech_Abs;
    Mcl_Observer_IO.Torque                     = &Mcl_IO.Torque;
    Mcl_Observer_IO.Omega_Rot_Est              = &Mcl_IO.Omega_Rot_Est;
    Mcl_Observer_IO.Omega_Rot_Est_Mech         = &Mcl_IO.Omega_Rot_Est_Mech;
    Mcl_Observer_IO.Theta_Rot_Est              = &Mcl_IO.Theta_Rot_Est;
    Mcl_Observer_IO.Power_Mech                 = &Mcl_IO.Power_Mech;
    Mcl_Observer_IO.Power_Mech_Filt            = &Mcl_IO.Power_Mech_Filt;
    Mcl_Observer_IO.Power_El                   = &Mcl_IO.Power_El;
    Mcl_Observer_IO.ctrl_specific              = &Mcl_Cs;
    //------------------------------------------------------------

    //------- Speed Controller Interface Input / Output Set ---------------------
    Mcl_Speed_Ctrl_IO.Omega_Rot_Ref            = &Mcl_Quantities.Omega_Rot_Ref_Abs;
    Mcl_Speed_Ctrl_IO.Omega_Rot                = &Mcl_Quantities.Omega_Rot_Est_Mech_Abs;
    Mcl_Speed_Ctrl_IO.Torque_Ref               = &Mcl_Quantities.Torque_Ref;
    Mcl_Speed_Ctrl_IO.ctrl_specific            = &Mcl_Cs;
    //------------------------------------------------------------

    //-------- Dq Reference Generator Interface set --------------
    Mcl_DQ_Ref_IO.Torque_Ref                   = &Mcl_Quantities.Torque_Ref;
    Mcl_DQ_Ref_IO.Is_Dq                        = &Mcl_Quantities.Is_Dq;
    Mcl_DQ_Ref_IO.Vs_Dq                        = &Mcl_Quantities.Vs_Dq;
    Mcl_DQ_Ref_IO.Vs_Fw                        = &Mcl_Quantities.Vs_Fw;
    Mcl_DQ_Ref_IO.Vs_Q_Max                     = &Mcl_Quantities.Vs_Q_Max;
    Mcl_DQ_Ref_IO.Omega_Rot_Ref_Abs            = &Mcl_Quantities.Omega_Rot_Ref_Abs;
    Mcl_DQ_Ref_IO.D_Ref                        = &Mcl_Quantities.D_Ref;
    Mcl_DQ_Ref_IO.Q_Ref                        = &Mcl_Quantities.Q_Ref;
    Mcl_DQ_Ref_IO.ctrl_specific                = &Mcl_Cs;
    //------------------------------------------------------------


    //----------------- Dq controllers Interface set  ------------
    Mcl_DQ_Ctrl_IO.D_Est                       = &Mcl_Quantities.Is_Dq.D;
    Mcl_DQ_Ctrl_IO.Q_Est                       = &Mcl_Quantities.Is_Dq.Q;
    Mcl_DQ_Ctrl_IO.D_Ref                       = &Mcl_Quantities.D_Ref;
    Mcl_DQ_Ctrl_IO.Q_Ref                       = &Mcl_Quantities.Q_Ref;
    Mcl_DQ_Ctrl_IO.Vdc_Sat                     = &Mcl_Quantities.Vdc_Sat;
    Mcl_DQ_Ctrl_IO.Sin_Cos_Theta_Flux_Voltage  = &Mcl_Quantities.Sin_Cos_Theta_Flux_Voltage;
    Mcl_DQ_Ctrl_IO.Vs_DQ                       = &Mcl_Quantities.Vs_Dq;
    Mcl_DQ_Ctrl_IO.Vs_Alpha_Beta               = &Mcl_Quantities.Vs_Alpha_Beta;
    Mcl_DQ_Ctrl_IO.Vs_Q_Max                    = &Mcl_Quantities.Vs_Q_Max;
    Mcl_DQ_Ctrl_IO.Pi_State_D                  = &Mcl_Quantities.Pi_State_D;
    Mcl_DQ_Ctrl_IO.Pi_State_Q                  = &Mcl_Quantities.Pi_State_Q;
    Mcl_DQ_Ctrl_IO.ctrl_specific               = &Mcl_Cs;
    //------------------------------------------------------------


    //-------- Pwm Interface Update Output -----------------------
    Mcl_Pwm_IO.Vs_Alpha_Beta                   = &Mcl_Quantities.Vs_Alpha_Beta;
    Mcl_Pwm_IO.Is_ABC                          = &Mcl_IO.Is_ABC;
    Mcl_Pwm_IO.Vdc_Sat                         = &Mcl_Quantities.Vdc_Sat;
    Mcl_Pwm_IO.Duty                            = &Mcl_IO.Duty;
    Mcl_Pwm_IO.Vs_ABC                          = &Mcl_IO.Vs_ABC;
    Mcl_Pwm_IO.ctrl_specific                   = &Mcl_Cs;
    //------------------------------------------------------------

    // reset MCL quantities
    Mcl__ResetAll();

    Mcl__ParamsInitialize();
}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Motor Control Loop parameters initialisation.
 *  @details    In this routine are called all initialisation functions.
 *
 *
 *  @param[in]
 *  @param[out]
 *  @param[in]
 *  @return
 */
void Mcl__ParamsInitialize(void)
{
    if (Mcl_Cs.Flags.bit.params_ready == 1)
    {
        MclDqRef_Params.DqRefPrm = &Mcl_Params_Displ1->DQ_Ref_Prm;
        if (Mcl_Params_Displ2 != NULL)
        {
            MclDqRef_Params.Field_Weakening_Enabled = TRUE;
            MclDqRef_Params.Prop_Gain_Voltage = Mcl_Params_Displ2->Prop_Gain_Voltage;
            MclDqRef_Params.Integ_Gain_Voltage = Mcl_Params_Displ2->Integ_Gain_Voltage;
        }
        else
        {
            MclDqRef_Params.Field_Weakening_Enabled = FALSE;
            MclDqRef_Params.Prop_Gain_Voltage = 0;
            MclDqRef_Params.Integ_Gain_Voltage = 0;
        }

#if (MCL__ADDITIONAL_CHECKS == ENABLED)
        Torque_Min_Ref = Mcl_Params_Displ1->Speed_Ctrl_Prm.Torque_Ref_Min * 0.75f;
#endif
        //Input Processing Initialization
        MclInputProc__Initialize(&Mcl_Input_Proc_IO, &Mcl_Params_Displ1->Input_Proc_Prm);

        //Observer Initialization
        MclObserver__Initialize(&Mcl_Observer_IO, &Mcl_Params_Displ1->Observer_Prm);

        //Speed Controller Initialization
        MclSpeedCtrl__Initialize(&Mcl_Speed_Ctrl_IO, &Mcl_Params_Displ1->Speed_Ctrl_Prm);

        //Dq reference generation Initialization
        MclDqRef__Initialize(&Mcl_DQ_Ref_IO, &MclDqRef_Params);

        //Dq controllers Initialization
        MclDqCtrl__Initialize(&Mcl_DQ_Ctrl_IO, &Mcl_Params_Displ1->DQ_Ctrl_Prm);

        //Pwm Initialization
        MclPwm__Initialize(&Mcl_Pwm_IO);

        SpeedRefGen__SetSpeedParams(MAX_RPM_PER_SEC_ACCEL);
        SpeedRefGen__ApplyDefaultAccel(TRUE);

        Mcl_Cs.Flags.bit.params_loaded = 1;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Handle Mcl events of 250us.
 *
 *  @param      none
 *  @return     none
 */
void Mcl__250usHandler(void)
{
    if(Mcl_Cs.Flags.bit.params_loaded == 1)
    {
        CalculateCurrentRMS();
    }
}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Handle Mcl events of 1ms.
 *
 *  @param      none
 *  @return     none
 */
void Mcl__1msHandler(void)
{

}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Handle Mcl events of 5ms.
 *
 *  @param      none
 *  @return     none
 */
void Mcl__5msHandler(void)
{
#if (MCL__ADDITIONAL_CHECKS == ENABLED)
    float32 temp_1;
    float32 temp_2;
    float32 temp_3;

    if((Mcl__GetDigital(MCL_READ_PARAMETERS_LOADED) == TRUE)&&
       (MotorSafetyMgr__DoesClassAHaveAccessToPwm() == TRUE)&&
       (Mcl_Fault == 0)&&
       ((Mcl_Flow_Manager & MANUAL_CURRENT_INJECTION_FLAGS) == FALSE)&&
       (Mcl_Flow_Manager & MANUAL_VOLTAGE_INJECTION_FLAGS) == FALSE)
    {
        //------------- Stall after commutation warning check - begin --------------
        if(Mcl_Cs.Control_Mode < BEMF_OBSERVER)
        {// Starting phase

            Min_Speed_Cnt = 0;
            Min_Speed_Win_Cnt = 0;
            Min_Bemf_Cnt = 0;
            Max_Speed_Cnt = 0;
            Bemf_Ampl_Filt = 0;
            Min_Torque_Ref_Cnt = 0;

            if((Mcl_Cs.Control_Mode <= IRP_DETECTION)||(Mcl_Quantities.Omega_Rot_Ref_Abs >= Mcl_Params_Displ1->Observer_Prm.Close_Loop_Speed))
            {
                Startup_Failure_Cnt++;

                if(Startup_Failure_Cnt >= (ONE_SEC_AT_5MS<<2))
                {
                    BIT_SET(Mcl_Fault, MCL_ERROR_LOCKED_ROTOR_AT_STARTUP);
                }
            }

            // Under current check
            temp_1 = MATHCALC__ABS(Mcl_IO.Is_ABC.A);
            temp_2 = MATHCALC__ABS(Mcl_IO.Is_ABC.B);
            temp_3 = MATHCALC__ABS(Mcl_IO.Is_ABC.C);

            if(temp_1 <= MINIMAL_MOTOR_CURRENT_ALLOWED)
            {
                Undercurrent_Cnt_A++;
            }
            else
            {
                Undercurrent_Cnt_A = 0;
            }

            if(temp_2 <= MINIMAL_MOTOR_CURRENT_ALLOWED)
            {
                Undercurrent_Cnt_B++;
            }
            else
            {
                Undercurrent_Cnt_B = 0;
            }


            if(temp_3 <= MINIMAL_MOTOR_CURRENT_ALLOWED)
            {
                Undercurrent_Cnt_C++;
            }
            else
            {
                Undercurrent_Cnt_C = 0;
            }

            if((Undercurrent_Cnt_A >= MAX_MOTOR_UNDER_CURRENT_SAMPLES)|| \
            (Undercurrent_Cnt_B >= MAX_MOTOR_UNDER_CURRENT_SAMPLES)|| \
            (Undercurrent_Cnt_C >= MAX_MOTOR_UNDER_CURRENT_SAMPLES))
            {
                BIT_SET(Mcl_Fault, MCL_ERROR_UNDER_CURRENT);
            }
        }
        else if(Mcl_Cs.Control_Mode == BEMF_OBSERVER)
        {
            // Bemf Observer Activated
            Startup_Failure_Cnt = 0;

            Bemf_Ampl = MC_SQRT_F(Bemf_Observer_Params.Bemf_Est.D*Bemf_Observer_Params.Bemf_Est.D + Bemf_Observer_Params.Bemf_Est.Q*Bemf_Observer_Params.Bemf_Est.Q);

            // filtering Bemf Amplitude
            Bemf_Ampl_Filt = FILTERS__LOWPASSFILTER_F(Bemf_Ampl_Filt, BEMF_FILTER_GAIN_2, Bemf_Ampl);
            Bemf_Mask = (MATHCALC__ABS(Mcl_Quantities.Omega_Flux_Est) * Mcl_Params_Displ1->Observer_Prm.Phim) * BEMF_MASK_COEFFICIENT;
            if (Bemf_Mask > BEMF_MAX)
            {
                Bemf_Mask = BEMF_MAX;
            }

            // Window counter update
            Min_Speed_Win_Cnt++;
            if (Min_Speed_Win_Cnt >= (ONE_SEC_AT_5MS<<2))
            {
                //reset window
                Min_Speed_Win_Cnt = 0;
            }

            if(Mcl_Quantities.Omega_Flux_Est < Mcl_Params_Displ1->Observer_Prm.Close_Loop_Speed)
            {
                Min_Speed_Cnt++;

                if (Min_Speed_Cnt >= HALF_SEC_AT_5MS)
                {
                    BIT_SET(Mcl_Fault, MCL_ERROR_LOCKED_ROTOR_IN_RUNNING);
                }
            }
            else if(Bemf_Ampl_Filt <= Bemf_Mask)
            {
                Min_Speed_Cnt = 0;
                Min_Bemf_Cnt++;

                if (Min_Bemf_Cnt >= HALF_SEC_AT_5MS)
                {
                    BIT_SET(Mcl_Fault, MCL_ERROR_OBSERVER);
                }
            }
            else if (MATHCALC__ABS(Mcl_Quantities.Omega_Flux_Est) > MAX_SPEED_RAD * Mcl_Params_Displ1->Observer_Prm.Pole_Pairs)
            {
                Min_Speed_Cnt = 0;
                Min_Bemf_Cnt = 0;
                Max_Speed_Cnt++;

                if (Max_Speed_Cnt >= (ONE_SEC_AT_5MS<<1))
                {
                    BIT_SET(Mcl_Fault, MCL_ERROR_MAX_SPEED);
                }
            }
            else if (Mcl_Quantities.Torque_Ref < Torque_Min_Ref)
            {
                Min_Speed_Cnt = 0;
                Min_Bemf_Cnt = 0;
                Max_Speed_Cnt= 0;
                Min_Torque_Ref_Cnt++;

                if (Min_Torque_Ref_Cnt >= (ONE_SEC_AT_5MS<<3))
                {
                    BIT_SET(Mcl_Fault, MCL_ERROR_MIN_TORQUE_REF);
                }
            }
            else
            {
                Min_Speed_Cnt = 0;
                Min_Bemf_Cnt = 0;
                Max_Speed_Cnt = 0;
                Min_Torque_Ref_Cnt = 0;
            }
        }
        else
        {// Stopping phase
            Min_Speed_Cnt = 0;
            Min_Speed_Win_Cnt = 0;
            Min_Bemf_Cnt = 0;
            Max_Speed_Cnt = 0;
            Startup_Failure_Cnt = 0;
            Bemf_Ampl_Filt = 0.0f;
        }

        //------------------- Stall after commutation warning check - end -----------------
    }
    else
    {
        Min_Speed_Cnt = 0;
        Min_Speed_Win_Cnt = 0;
        Min_Bemf_Cnt = 0;
        Max_Speed_Cnt = 0;
        Startup_Failure_Cnt = 0;
        Bemf_Ampl_Filt = 0.0f;
    }
#endif
}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Handle Mcl events of 25ms.
 *
 *  @param      none
 *  @return     none
 */
void Mcl__25msHandler(void)
{
    if(Mcl_Cs.Flags.bit.params_loaded == 1)
    {
        if( (Mcl_Quantities.Omega_Rot_Ref_Abs >= Mcl_Params_Displ1->Speed_Ctrl_Prm.Close_Loop_Speed) &&
            (MATHCALC__FABS(Mcl_IO.Omega_Rot_Est_Mech) >= Mcl_Params_Displ1->Speed_Ctrl_Prm.Close_Loop_Speed))
        {
            SpeedRefGen__ApplyDefaultAccel(FALSE);
        }
    }
}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Handle Mcl starting initialization.
 *
 *  @param      none
 *  @return     none
 */
void Mcl__StartingInitialize(void)
{
}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Handle Mcl starting reset.
 *
 *  @param      none
 *  @return     none
 */
void Mcl__StartingReset(void)
{
    Mcl__ResetAll();
    SpeedRefGen__SetSpeedParams(MAX_RPM_PER_SEC_ACCEL);
    SpeedRefGen__ApplyDefaultAccel(TRUE);
    // handle reversed speed
    if (SpeedRefGen__GetSpeedTarget() >= 0)
    {
        Mcl_Cs.Flags.bit.speed_sign = 0;
    }
    else
    {
        Mcl_Cs.Flags.bit.speed_sign = 1;
    }

    MCL_CLR_FLOW_MANAGER(STOP_REQUESTED);
}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Handle Mcl starting.
 *
 *  @param      none
 *  @return     none
 */
void Mcl__StartingHandler(void)
{
    Mcl__RunningHandler();
}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Handle Mcl running reset.
 *
 *  @param      none
 *  @return     none
 */
void Mcl__RunningReset(void)
{
    Mcl_IO.All_Devices_Off = 0;
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief     Motor Control Loop for 3-Phase motors (DD,BPM,CIM).
 *  @details   Motor control loop routine for 3-Phase motors :
 *             - d axis: rotor flux position
 *             - q axis: rotor flux quadrature axis
 *
 *             This routine is composed by six parts:
 *             - Input processing: tachometer signal processing
 *                                 motor speed reference absolute value
 *                                 motor phase currents swapping in order to work with a positive speed reference.
 *                                 dc voltage filtering
 *
 *             - Observer:           rotor flux speed estimation
 *                                    flux position estimation (FOC: rotor flux, DTC: stator flux)
 *
 *             - Speed Controller: speed PI execution
 *                                   torque reference generation
 *
 *             - Dq Reference Gen: Mtpa
 *                                 Flux Weaking
 *                                    d-reference generation (FOC: current Id, DTC: flux reference)
 *                                    q reference generation (FOC: current Id, DTC: torque reference)
 *                                   torque reference generation
 *
 *             - Dq Controller:   DQ PI execution (FOC: current PI, DTC: flux/torque PI)
 *                                  alpha-beta voltage reference generation
 *
 *             - Pwm:             DC voltage compensation
 *                                   Deadtime compensation
 *                                   PWM Duties generation
 *  @param[in]
 *  @param[out]
 *  @param[in]
 */
void Mcl__RunningHandler(void)
{
    if(Mcl__GetDigital(MCL_READ_PARAMETERS_LOADED) == TRUE)
    {
        //Input Processing Handler
        MclInputProc__RunningHandler(&Mcl_Input_Proc_IO,&Mcl_Params_Displ1->Input_Proc_Prm);

        //Observer Handler
        MclObserver__RunningHandler(&Mcl_Observer_IO,&Mcl_Params_Displ1->Observer_Prm);

        //Speed Controller Handler
        MclSpeedCtrl__RunningHandler(&Mcl_Speed_Ctrl_IO,&Mcl_Params_Displ1->Speed_Ctrl_Prm);

        //Dq reference generation Handler
        MclDqRef__RunningHandler(&Mcl_DQ_Ref_IO,&MclDqRef_Params);

        //Dq controllers Handler
        MclDqCtrl__RunningHandler(&Mcl_DQ_Ctrl_IO,&Mcl_Params_Displ1->DQ_Ctrl_Prm);

        //Pwm Handler
        MclPwm__RunningHandler(&Mcl_Pwm_IO);
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Handle Mcl stopping reset.
 *
 *  @param      none
 *  @return     none
 */
void Mcl__StoppingReset(void)
{
    ResetQuantities();

    if(Mcl__GetDigital(MCL_READ_PARAMETERS_LOADED) == TRUE)
    {
        MclInputProc__ResetState(&Mcl_Input_Proc_IO, &Mcl_Params_Displ1->Input_Proc_Prm);
        MclObserver__ResetState(&Mcl_Observer_IO, &Mcl_Params_Displ1->Observer_Prm);
        MclSpeedCtrl__ResetState(&Mcl_Speed_Ctrl_IO);
        MclDqRef__ResetState(&Mcl_DQ_Ref_IO);
        MclDqCtrl__ResetState(&Mcl_DQ_Ctrl_IO);
    }
#ifdef FREE_STOP_TIMEOUT
    //MclPwm is not called to avoid to apply a zero vector
    Free_Ramp_Down_Cnt = FREE_STOP_TIMEOUT;
    Mcl_Cs.Control_Mode = STOPPING;
#endif
}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Handle Mcl stopping reset.
 *
 *  @param      none
 *  @return     none
 */
void Mcl__StoppingHandler(void)
{
#ifdef FREE_STOP_TIMEOUT
    Mcl_IO.All_Devices_Off = 1;

    if(Free_Ramp_Down_Cnt)
    {
        Free_Ramp_Down_Cnt--;
    }
#endif
}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Handle Mcl manual reset.
 *
 *  @param      none
 *  @return     none
 */
void Mcl__ManualReset(void)
{
    MclDqCtrl__ResetState(&Mcl_DQ_Ctrl_IO);

    Manual_Inject_Level = 0;
    Manual_Inject_Param = 0;
    Manual_Pos_Reference = 0;
}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Handle Mcl manual injection.
 *
 *  @param      none
 *  @return     none
 */
void Mcl__ManualHandler(void)
{
    Manual_Injection_Control();
}





/**
 * Read any digital error from the MCL
 * @param input is index of the parameter. See the Mcl.h file
 * @return TRUE/FALSE according to the type of the passed parameter. The default return is FALSE.
 */
BOOL_TYPE Mcl__GetError(MCL_ERROR_TYPE read_error)
{
    BOOL_TYPE ret_val = FALSE;

    switch(read_error)
    {
        case MCL_ERROR_ANY_ERROR_FOUND:
            ret_val = GET_TRUE_FALSE(Mcl_Fault);
        break;

        case MCL_ERROR_UNDER_CURRENT:
            ret_val = GET_TRUE_FALSE(BIT_TEST(Mcl_Fault, MCL_ERROR_UNDER_CURRENT));
        break;

        case MCL_ERROR_LOCKED_ROTOR_AT_STARTUP:
            ret_val = GET_TRUE_FALSE(BIT_TEST(Mcl_Fault, MCL_ERROR_LOCKED_ROTOR_AT_STARTUP));
        break;

        case MCL_ERROR_LOCKED_ROTOR_IN_RUNNING:
            ret_val = GET_TRUE_FALSE(BIT_TEST(Mcl_Fault, MCL_ERROR_LOCKED_ROTOR_IN_RUNNING));
        break;

        case MCL_ERROR_OBSERVER:
            ret_val = GET_TRUE_FALSE(BIT_TEST(Mcl_Fault, MCL_ERROR_OBSERVER));
        break;

        case MCL_ERROR_MAX_SPEED:
            ret_val = GET_TRUE_FALSE(BIT_TEST(Mcl_Fault, MCL_ERROR_MAX_SPEED));
        break;

        case MCL_ERROR_MIN_TORQUE_REF:
            ret_val = GET_TRUE_FALSE(BIT_TEST(Mcl_Fault, MCL_ERROR_MIN_TORQUE_REF));
        break;

        default:
        //
        break;
    }

    return(ret_val);
}



BOOL_TYPE Mcl__GetDigital(MCL_GET_DIGITAL_DATA_ENUM read_bit)
{
    BOOL_TYPE bit_value;

    bit_value = FALSE;

    switch(read_bit)
    {
        case MCL_READ_STARTING_FINISHED:
            if(Mcl_Cs.Control_Mode >= INJECTION_STARTUP)
            {
                bit_value = TRUE;
            }
            else
            {
                bit_value = FALSE;
            }
            break;

        case MCL_READ_RUNNING_FINISHED:
            if(MCL_TEST_FLOW_MANAGER(STOP_REQUESTED))
            {
                bit_value = TRUE;
            }
            break;

        case MCL_READ_STOPPING_FINISHED:
            if (Free_Ramp_Down_Cnt == 0)
            {
                bit_value = TRUE;
            }
            else
            {
                bit_value = FALSE;
            }
            break;


        case MCL_READ_PARAMETERS_LOADED:
            if (Mcl_Cs.Flags.bit.params_loaded)
            {
                bit_value = TRUE;
            }
            else
            {
                bit_value = FALSE;
            }
            break;

        case MCL_READ_LOW_POWER_MOD_ENABLED:
            bit_value = MclPwm__IsLowPowerMode();
            break;

        case MCL_WRITE_SET_FVT_MODE:
            bit_value = TRUE;
            break;

        default:
            // Left blank intentionally
            break;
    }

    return bit_value;
}



/**
 * Write a digital data to the MCL.
 * @param write_data is the index to the data. See the Mcl.h file.
 * @param value TRUE/FALSE according to the selected data
 * @return  TRUE - value accepted
 *          FALSE - value denied - default answer.
 */
BOOL_TYPE Mcl__SetDigital(MCL_SET_DIGITAL_DATA_ENUM set_bit)
{
    BOOL_TYPE accepted;

    accepted = FALSE;

    switch(set_bit)
    {
        case MCL_WRITE_STOP_COAST_DOWN_REQ:
            MCL_SET_FLOW_MANAGER(STOP_REQUESTED);

            accepted = TRUE;
            break;


        case MCL_WRITE_STOP_LOWERS_ON_REQ:
            MCL_SET_FLOW_MANAGER(STOP_REQUESTED);

            accepted = TRUE;
            break;


        case MCL_WRITE_STOP_REQ:
            MCL_SET_FLOW_MANAGER(STOP_REQUESTED);

            accepted = TRUE;
            break;


        case MCL_WRITE_INJECTION_DC_VOLTAGE:
            MCL_SET_FLOW_MANAGER(MANUAL_DC_VOLT_INJECTION);

            accepted = TRUE;
            break;


        case MCL_WRITE_INJECTION_AC_VOLTAGE:
            MCL_SET_FLOW_MANAGER(MANUAL_AC_VOLT_INJECTION);

            accepted = TRUE;
            break;


        case MCL_WRITE_INJECTION_DC_CURRENT:
            MCL_SET_FLOW_MANAGER(MANUAL_DC_CURRENT_INJECTION);

            accepted = TRUE;
            break;


        case MCL_WRITE_INJECTION_AC_CURRENT:
            MCL_SET_FLOW_MANAGER(MANUAL_AC_CURRENT_INJECTION);

            accepted = TRUE;
            break;

        case MCL_WRITE_SET_LOW_POWER_MOD:
            MclPwm__SetLowPowerMode(TRUE);

            accepted = TRUE;
            break;

        default:
            // Left blank intentionally
            break;
    }

    return accepted;
}



/**
 * Reset digital data to the MCL.
 * @param write_data is the index to the data. See the Mcl.h file.
 * @param value TRUE/FALSE according to the selected data
 * @return  TRUE - value accepted
 *          FALSE - value denied - default answer.
 */
BOOL_TYPE Mcl__ResetDigital(MCL_SET_DIGITAL_DATA_ENUM reset_bit)
{
    BOOL_TYPE accepted;

    accepted = FALSE;

    switch(reset_bit)
    {
        case MCL_WRITE_ALL_INJECTION_METHOD:
            MCL_CLR_FLOW_MANAGER(MANUAL_DC_VOLT_INJECTION);
            MCL_CLR_FLOW_MANAGER(MANUAL_AC_VOLT_INJECTION);
            MCL_CLR_FLOW_MANAGER(MANUAL_DC_CURRENT_INJECTION);
            MCL_CLR_FLOW_MANAGER(MANUAL_AC_CURRENT_INJECTION);

            accepted = TRUE;
            break;

        case MCL_WRITE_SET_LOW_POWER_MOD:
            MclPwm__SetLowPowerMode(FALSE);

            accepted = TRUE;
            break;

        default:
            // Left blank intentionally
            break;
    }

    return accepted;
}



//---------------------------------------------------------------------------------------------------------------------
/**
 * Read analog data from the MCL
 * @param read_data index to the parameter. See the Mcl.h file
 * @return the parameter value. The default return is -32768. Not implemented functions returns -32768
 */
sint32 Mcl__GetAnalog(MCL_AI_TYPE write_data)
{
    sint32 ret_val;

    ret_val = -32768;
    if(Mcl_Cs.Flags.bit.params_loaded == 1)
    {
        switch(write_data)
        {
            case MCL_AI_ACTUAL_SPEED_RPM:
                ret_val = (sint32)Mcl_IO.Omega_Rot_Est_Mech;
                break;

            case MCL_AI_SPEED_REFERENCE_RPM_X10:
                ret_val = (sint32)(Mcl_IO.Speed_Rot_Ref * 10.0f);
                break;

            case MCL_AI_SPEED_REFERENCE_RPM:
                ret_val = (sint32)Mcl_IO.Speed_Rot_Ref;
                break;

            case MCL_AI_ROTOR_SHAFT_POSITION_DEG_X1024:
                ret_val = (sint32)(Mcl_IO.Theta_Rot_Est * 1024.0f);
                break;

            case MCL_AI_ROTOR_SHAFT_SPEED_RPM_X1024:
                ret_val = (sint32)(Mcl_Quantities.Omega_Rot * 1024.0f);
                break;

            case MCL_AI_ELETROMAGNETIC_TORQUE_NM_X1024:
                ret_val = (sint32)(Mcl_IO.Torque * 1024.0f);
                break;

            case MCL_AI_ROTOR_SHAFT_SPEED_REFERENCE_RPM_X16:
                ret_val = (sint32)(Mcl_IO.Speed_Rot_Ref * 16.0f);
                break;

            case MCL_AI_MAX_TORQUE_REF_Q15:
                ret_val = (sint32)(Mcl_Params_Displ1->Speed_Ctrl_Prm.Torque_Ref_Max * 32768.0f);
                break;

            default:
                // Left blank intentionally
                break;
        }
    }


    return(ret_val);
}


/**
 * Write an analog data to the MCL.
 * @param write_data is the index to the data. See Mcl.h file
 * @param value is the value to the data
 * @return  TRUE - value accepted
 *          FALSE - value denied - default answer.
 */
BOOL_TYPE Mcl__SetAnalog(MCL_AO_TYPE write_data, sint32 value)
{
    BOOL_TYPE ret_val;

    ret_val = FALSE;

    switch(write_data)
    {

        case MCL_AO_SPEED_LOOP_GAIN_TABLE_INDEX:
            ret_val = MclSpeedCtrl__SetSpeedRegGains(value);
            break;


        case MCL_AO_SPEED_LIMIT_INDEX:
#if(DQREF__TORQUELIMITATIONS == ENABLED)
            ret_val = MclDqRef__SetTorqueLimit(value);
#endif
            break;

        default:
            // Left blank intentionally
            break;
    }

    return(ret_val);
}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Write the address of mcl parameters.
 *  @details
 *
 * @return  TRUE - value accepted
 *          FALSE - value denied - default answer.
 */

BOOL_TYPE Mcl__SetParams(void*  mcl_params_address)
{
    BOOL_TYPE ret_val = FALSE;

    if (mcl_params_address != NULL)
    {
        Mcl_Params_Displ1 = (MCL_PARAMS_DISPL1_TYPE*)(*(addr_t*)mcl_params_address);
        Mcl_Params_Displ2 = (MCL_PARAMS_DISPL2_TYPE*)(*((addr_t*)mcl_params_address + MCLPARAMS_FIELDWEAKENING_OFFSET_DISPL));

        Mcl_Cs.Flags.bit.params_ready = 1;

        Mcl__ParamsInitialize();

        ret_val = TRUE;
    }

    return ret_val;
}

/**
 *  @brief      Calculate RMS current values in 4khz handler (256ms time windows)
 *  @param[in]  Motor currents
 *  @param[out] Mean RMS current of the three motor phases.
 *  @param[in]  SAMPLES_NUMBER: 10 suitable choice to have ~250ms of time window at 4Khz
 *  @return none
 */
static void CalculateCurrentRMS(void)
{
    Ia_Rms_Sum += (Mcl_IO.Is_ABC.A * Mcl_IO.Is_ABC.A);
    Ib_Rms_Sum += (Mcl_IO.Is_ABC.B * Mcl_IO.Is_ABC.B);
    Ic_Rms_Sum += (Mcl_IO.Is_ABC.C * Mcl_IO.Is_ABC.C);

    N_Samples++;

    if(N_Samples >= MCL_IRMS_CALC_SAMPLES)
    {
        Mcl_Quantities.Is_Rms = MC_SQRT_F((Ia_Rms_Sum+Ib_Rms_Sum+Ic_Rms_Sum)* INV_3* MCL_IRMS_CALC_SAMPLES_INV);

        N_Samples  = 0;
        Ia_Rms_Sum = 0.0f;
        Ib_Rms_Sum = 0.0f;
        Ic_Rms_Sum = 0.0f;
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief     Reset quantities
 *  @param[in]
 *  @param[out]
 *  @param[in]
 *  @return
 */
void ResetQuantities(void)
{
    //  Foc Quantities reset
    Mcl_Quantities.Is_Alpha_Beta.Alpha = 0.0f;
    Mcl_Quantities.Is_Alpha_Beta.Beta = 0.0f;
    Mcl_Quantities.Vs_Alpha_Beta.Alpha = 0.0f;
    Mcl_Quantities.Vs_Alpha_Beta.Beta = 0.0f;
    Mcl_Quantities.Is_Dq.D = 0.0f;
    Mcl_Quantities.Is_Dq.Q = 0.0f;
    Mcl_Quantities.Sin_Cos_Theta_Flux_Voltage.Sin = 0.0f;
    Mcl_Quantities.Sin_Cos_Theta_Flux_Voltage.Cos = 0.0f;
    Mcl_Quantities.Vs_Fw                    = 0.0f;
    Mcl_Quantities.Vdc_Sat                  = 0.0f;
    Mcl_Quantities.Vs_Q_Max                 = 0.0f;
    Mcl_Quantities.Omega_Rot_Abs            = 0.0f;
    Mcl_Quantities.Omega_Rot_Ref_Abs        = 0.0f;
    Mcl_Quantities.Omega_Flux_Est           = 0.0f;
    Mcl_Quantities.Theta_Flux_Est           = 0.0f;
    Mcl_Quantities.Theta_Flux_Est_Voltage   = 0.0f;
    Mcl_Quantities.Torque_Ref               = 0.0f;
    Mcl_Quantities.D_Ref                    = 0.0f;
    Mcl_Quantities.Q_Ref                    = 0.0f;
    Mcl_Quantities.Is_Rms                   = 0.0f;
    Mcl_Quantities.Sector                   = 0;
}




BOOL_TYPE Manual_Injection_Control(void)
{
    float32 temp_level_target;
    float32 temp_level_rate;
    float32 temp_param_target;
    float32 temp_param_rate;
    DQ_COOR_SYST_F_TYPE manual_dq;

    // Input Processing Handler
    MclInputProc__RunningHandler(&Mcl_Input_Proc_IO, &Mcl_Params_Displ1->Input_Proc_Prm);

    // Observer Handler
    MclObserver__RunningHandler(&Mcl_Observer_IO, &Mcl_Params_Displ1->Observer_Prm);

    // Check if AC or DC voltage was selected
    if(Mcl_Flow_Manager & MANUAL_VOLTAGE_INJECTION_FLAGS)
    {

        // Variables and its meaning in MANUAL_AC_VOLT_INJECTION
        // Mcl_IO.Manual_Injection_Level            - define the voltage
        // Mcl_IO.Manual_Injection_Level_Rate       - define the voltage rate in volts/s
        // Mcl_IO.Manual_Injection_Param            - define the frequency
        // Mcl_IO.Manual_Injection_Param_Rate       - define the frequency rate in Hz/s

        // Variables and its meaning in MANUAL_DC_VOLT_INJECTION
        // Mcl_IO.Manual_Injection_Level            - define the voltage
        // Mcl_IO.Manual_Injection_Level_Rate       - define the voltage rate in volts/s
        // Mcl_IO.Manual_Injection_Param            - define position of the voltage vector in degrees
        // Mcl_IO.Manual_Injection_Param_Rate       - not used

        temp_level_target = (float32) (Mcl_IO.Manual_Injection_Level / 32.0f);
        temp_level_rate  = (float32) (Mcl_IO.Manual_Injection_Level_Rate / 32.0f);

        // Handle the voltage target increase
        if(Manual_Inject_Level < temp_level_target)
        {
            Manual_Inject_Level += TSW*temp_level_rate;
        }
        else
        {
            Manual_Inject_Level = temp_level_target;
        }

        temp_level_target = Manual_Inject_Level;

        if(Mcl_Flow_Manager & ((MCL_FLOW_MANAGER_TYPE)1<<MANUAL_AC_VOLT_INJECTION))
        {
            // Handle the frequency
            temp_param_target = (float32) (Mcl_IO.Manual_Injection_Param / 32.0f);      // temp_param_target = (Mcl_IO.Manual_Injection_Param << 15)/(sint32)(32.0);
            temp_param_rate  = (float32) (Mcl_IO.Manual_Injection_Param_Rate / 32.0f);     // temp_param_rate  = (Mcl_IO.Manual_Injection_Param_Rate)/(sint32)(32.0);

            if(MATHCALC__ABS(Manual_Inject_Param) < MATHCALC__ABS(temp_param_target))
            {
                if(temp_param_target > 0)
                {
                    Manual_Inject_Param += TSW*temp_param_rate;
                }
                else
                {
                    Manual_Inject_Param -= TSW*temp_param_rate;
                }
            }
            else
            {
                Manual_Inject_Param = temp_param_target;
            }

            Manual_Pos_Reference += (2.0f*PI*Manual_Inject_Param*TSW);
            if(Manual_Pos_Reference > (2.0f*PI))
            {
                Manual_Pos_Reference = Manual_Pos_Reference -(2.0f*PI);
            }
        }
        else // MANUAL_DC_VOLT_INJECTION
        {
            Manual_Pos_Reference = (float32) (Mcl_IO.Manual_Injection_Param / 32.0f);
            Manual_Pos_Reference = Manual_Pos_Reference / 180.0f * PI;
        }

        // Set proper voltage
        if(!temp_level_target)
        {
            temp_level_target = 0.1f;
        }

        MathCalc__SinCosF(Manual_Pos_Reference, Mcl_DQ_Ctrl_IO.Sin_Cos_Theta_Flux_Voltage);

        // D,Q-current regulators
        Mcl_DQ_Ctrl_IO.Vs_DQ->D = temp_level_target;
        Mcl_DQ_Ctrl_IO.Vs_DQ->Q = 0.0f;

        // inverse Park transformation - transforms rotor voltage D,Q --> Alpha,Beta
        ClrkPark__InverseParkF(Mcl_DQ_Ctrl_IO.Vs_DQ, Mcl_DQ_Ctrl_IO.Vs_Alpha_Beta, Mcl_DQ_Ctrl_IO.Sin_Cos_Theta_Flux_Voltage);
    }
    else if(Mcl_Flow_Manager & MANUAL_CURRENT_INJECTION_FLAGS)
    {

        // Variables and its meaning in MANUAL_AC_CURRENT_INJECTION
        // Mcl_IO.Manual_Injection_Level            - define the current level
        // Mcl_IO.Manual_Injection_Level_Rate       - define the current rate in volts/s
        // Mcl_IO.Manual_Injection_Param            - define the frequency
        // Mcl_IO.Manual_Injection_Param_Rate       - define the frequency rate in Hz/s

        // Variables and its meaning in MANUAL_DC_CURRENT_INJECTION
        // Mcl_IO.Manual_Injection_Level            - define the current level
        // Mcl_IO.Manual_Injection_Level_Rate       - define the current rate in volts/s
        // Mcl_IO.Manual_Injection_Param            - define position of the voltage vector in degrees
        // Mcl_IO.Manual_Injection_Param_Rate       - not used


        temp_level_target = (float32) (Mcl_IO.Manual_Injection_Level / 32.0f);
        temp_level_rate  = (float32) (Mcl_IO.Manual_Injection_Level_Rate / 32.0f);


        // Handle the current target increase
        if(Manual_Inject_Level < temp_level_target)
        {
            Manual_Inject_Level += TSW*temp_level_rate;
        }
        else
        {
            Manual_Inject_Level = temp_level_target;
        }


        temp_level_target = Manual_Inject_Level;

        if(Mcl_Flow_Manager & ((MCL_FLOW_MANAGER_TYPE)1<<MANUAL_AC_CURRENT_INJECTION))
        {

            // Handle the frequency
            temp_param_target = (float32) (Mcl_IO.Manual_Injection_Param / 32.0f);      // temp_param_target = (Mcl_IO.Manual_Injection_Param << 15)/(sint32)(32.0);
            temp_param_rate  = (float32) (Mcl_IO.Manual_Injection_Param_Rate / 32.0f);     // temp_param_rate  = (Mcl_IO.Manual_Injection_Param_Rate)/(sint32)(32.0);

            if(MATHCALC__ABS(Manual_Inject_Param) < MATHCALC__ABS(temp_param_target))
            {
                if(temp_param_target > 0)
                {
                    Manual_Inject_Param += TSW*temp_param_rate;
                }
                else
                {
                    Manual_Inject_Param -= TSW*temp_param_rate;
                }
            }
            else
            {
                Manual_Inject_Param = temp_param_target;
            }

            Manual_Pos_Reference += (2.0f*PI*Manual_Inject_Param*TSW);
            if(Manual_Pos_Reference > (2.0f*PI))
            {
                Manual_Pos_Reference = Manual_Pos_Reference -(2.0f*PI);
            }

        }
        else // MANUAL_DC_CURRENT_INJECTION
        {
            Manual_Pos_Reference = (float32) (Mcl_IO.Manual_Injection_Param / 32.0f);
            Manual_Pos_Reference = Manual_Pos_Reference/180.0f * PI; // Conversion to radians
        }

        MathCalc__SinCosF(Manual_Pos_Reference, Mcl_DQ_Ctrl_IO.Sin_Cos_Theta_Flux_Voltage);

        manual_dq.ZeroSequence = 0.0f;
        ClrkPark__DirectParkF(Mcl_Input_Proc_IO.Is_Alpha_Beta, &manual_dq, Mcl_DQ_Ctrl_IO.Sin_Cos_Theta_Flux_Voltage);

        *Mcl_DQ_Ctrl_IO.D_Ref = temp_level_target;
        *Mcl_DQ_Ctrl_IO.D_Est = manual_dq.D;

        *Mcl_DQ_Ctrl_IO.Q_Ref = 0.0f;
        *Mcl_DQ_Ctrl_IO.Q_Est = manual_dq.Q;

        // Dq controllers Handler
        MclDqCtrl__RunningHandler(&Mcl_DQ_Ctrl_IO, &Mcl_Params_Displ1->DQ_Ctrl_Prm);
    }


#ifdef MANUAL_CONTROL_CALLBACK
    MANUAL_CONTROL_CALLBACK( (Manual_Pos_Reference>>16) );
#endif

    // Pwm Handler
    MclPwm__RunningHandler(&Mcl_Pwm_IO);

    return FALSE;
}
