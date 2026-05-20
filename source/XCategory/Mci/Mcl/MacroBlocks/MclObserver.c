/**
 *  @file
 *  @brief       Motor Control Loop Observer .
 *  @details     This module implements the Observer module.
 *  @author      alessio.beato/luigi.fagnano  (only temporary, since it is not integrated in MKS)
 *  $Header: FOC/Mcl.c 1.12 2015/11/25 18:36:02CET Luigi Fagnano (FAGNAL) Exp  $
 * @copyright Copyright 2012 - $Date: 2015/11/25 18:36:02CET $. Whirlpool Corporation. All rights reserved ï¿½ CONFIDENTIAL
*/
/*
 *
 *---------------------------------------------------------------------------------------------------------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
//-------------------------------------- Include Files ----------------------------------------------------------------
#include "MclObserver.h"
#include "ClrkPark.h"
#include "ObserverPmsm.h"
#include "Filters.h"
#include "McMathCalc_macros.h"
#include "Mci.h"


//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------
// Injection & Observer
BEMF_OBSERVER_PARAMS_F_TYPE                  Bemf_Observer_Params;           //!< bemf observer parameters

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
#ifndef DEG_TO_RAD
    #define DEG_TO_RAD(deg) ((deg) / 180.0f * PI)                  //!< Conversion from degrees to radians
#endif

#ifndef OBSERVER__MECH_POWER_CALC
    #define OBSERVER__MECH_POWER_CALC   DISABLED
#endif



#define THETA_OFFSET_SOBS               DEG_TO_RAD(90.0f)
#define THETA_ALIGNMENT                 DEG_TO_RAD(30.0f)

#define BEMF_OBSERVER_PI_UPPER_LIMIT        256.0f
#define BEMF_OBSERVER_PI_LOWER_LIMIT        -256.0f
#define TRACKING_OBSERVER_PI_UPPER_LIMIT    (MAX_SPEED_RPM * RPM_TO_RADS)
#define TRACKING_OBSERVER_PI_LOWER_LIMIT    (-MAX_SPEED_RPM * RPM_TO_RADS)
#define STARTUP_OBSERVER_PI_UPPER_LIMIT     (MAX_SPEED_RPM * RPM_TO_RADS)
#define STARTUP_OBSERVER_PI_LOWER_LIMIT     (-MAX_SPEED_RPM * RPM_TO_RADS)

#ifndef RANDOM_PWM
    #define RANDOM_PWM DISABLED
#endif

static float32 Pole_Pairs_Inv;
static TRACKING_OBSERVER_PARAMS_F_TYPE       Tracking_Observer_Params;       //!< tracking observer parameters
static STARTUP_OBSERVER_PARAMS_F_TYPE        Startup_Observer_Params;

static uint16 Alignment_Cnt;                 	//!< counter for alignment phase duration
static uint16 Commutation_Cnt;               	//!< counter for injection -> observer whitch phase
static IIR1_F_TYPE IIR1_Filter_Dq_Obs;


static float32   Vq_Alignment;          //!< Vq voltage alignment mean value
static float32   Vq_Acc;                //!< Vq voltage alignment accumulator
static uint16    Startup_Pulse_Cnt;     //!< Q17.15 - Counts how many +90° on angle are applied
static float32   Current_Err_Thr;       //!< 5% of current reference during startup
static uint16    Current_Err_Flag;      //!< 1: current error is over 5%
static SIN_COS_F_TYPE  Sin_Cos_Theta_Flux; //!< sin/cos of rotor-flux position, before angle compensation

static float32   Theta_Flux_Est;
static float32   Theta_Flux_Est_Voltage; //!< Rotor-flux position, before angle compensation
static float32   Rotor_Position_Bc;      //!< Rotor-flux position, before angle compensation

static DQ_COOR_SYST_F_TYPE Vs_Dq_SObs;   //!< motor voltages DQ components estimated by startup observer
static DQ_COOR_SYST_F_TYPE Is_Dq_Low_Freq;

#if (OBSERVER__SPEED_FILTER == ENABLED)
static float32 Omega_Acc;
static float32 Omega_Avg;
static uint32 Omega_Samples_Avg_Counter;
static float32 Speed_Fir_Buffer[SPEED_FILTER_SAMPLES_NUMBER];
static volatile float32 Omega_Fir_Filtered;
static uint8 Speed_Fir_Buffer_Idx;
#endif // OBSERVER__SPEED_FILTER

//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
#if (OBSERVER__SPEED_FILTER == ENABLED)
static void AverageMotorEstimatedSpeed(MCL_OBSERVER_IO_F_TYPE* io);
#endif // OBSERVER__SPEED_FILTER
//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Reset all Mcl Observer quantities.
 *  @details    This routine reset all q Reference Generator quantities, it has to be called at every time the pwm is switched off (motor stop or free down ramp).
 *
 *
 *  @param[in]     
 *  @param[out]
 *  @return        
 */
void MclObserver__ResetState(MCL_OBSERVER_IO_F_TYPE* io, MCL_OBSERVER_PARAMS_TYPE* params)
{
	//Private variables reset
	// Bemf Observer
    Bemf_Observer_Params.Bemf_Est.D = 0.0f;
    Bemf_Observer_Params.Bemf_Est.Q = 0.0f;
    Bemf_Observer_Params.Current_Est.D = 0.0f;
    Bemf_Observer_Params.Current_Est.Q = 0.0f;
    Bemf_Observer_Params.Pi_D.Integ_K_1 = 0.0f;
    Bemf_Observer_Params.Pi_Q.Integ_K_1 = 0.0f;
    Bemf_Observer_Params.Theta_Flux_Error = 0.0f;

    // Tracking Observer
    Tracking_Observer_Params.Pi.Integ_K_1 = 0.0f;
    Tracking_Observer_Params.Omega_Est = 0.0f;
    Tracking_Observer_Params.Theta_Est = 0.0f;

    // Startup Observer
    Startup_Observer_Params.Pi.Integ_K_1 = 0.0f;
    Startup_Observer_Params.Theta_Est = 0.0f;
    Startup_Observer_Params.Theta_Est_D = 0.0f;
    Startup_Observer_Params.Theta_Est_Q = 0.0f;
    Startup_Observer_Params.Omega_Est = 0.0f;
    Startup_Observer_Params.Omega_Est_D = 0.0f;
    Startup_Observer_Params.Omega_Est_Q = 0.0f;

    Vq_Acc = 0.0f;
    Startup_Pulse_Cnt = 0;
    Current_Err_Flag = 0;

    Alignment_Cnt = 0;
    Commutation_Cnt = 0;

    io->Is_Dq->D = 0.0f;
    io->Is_Dq->Q = 0.0f;

    Is_Dq_Low_Freq.D = 0.0f;
    Is_Dq_Low_Freq.Q = 0.0f;

    *(io->Omega_Flux_Est) = 0.0f;
    Theta_Flux_Est = 0.0f;
    Theta_Flux_Est_Voltage = 0.0f;

    *(io->Torque) = 0.0f;
    *(io->Power_Mech) = 0.0f;
    *(io->Power_El) = 0.0f;
    *(io->Omega_Rot_Est) = 0.0f;
    *(io->Omega_Rot_Est_Mech) = 0.0f;
    *(io->Omega_Rot_Est_Mech_Abs) = 0.0f;
    *(io->Theta_Rot_Est) = 0.0f;

    #if (OBSERVER__SPEED_FILTER == ENABLED)
    // Speed filter variables
    Omega_Avg = 0.0f;
    Omega_Acc = 0.0f;
    Omega_Samples_Avg_Counter = 0;
    #endif // OBSERVER__SPEED_FILTER

    //Output Reset
    MC_SINCOS_F(Rotor_Position_Bc, &Sin_Cos_Theta_Flux);
    MC_SINCOS_F(*(io->Theta_Rot_Est), (io->Sin_Cos_Theta_Flux_Voltage));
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
void MclObserver__Initialize(MCL_OBSERVER_IO_F_TYPE* io, MCL_OBSERVER_PARAMS_TYPE* params)
{
	// reset MCL quantities
	MclObserver__ResetState(io, params);

	Pole_Pairs_Inv = 1.0f / params->Pole_Pairs;

	//-------bemf observer params init  - begin ------
	Bemf_Observer_Params.Pi_D.Kp = params->Prop_Gain_DQ_Obs;
	Bemf_Observer_Params.Pi_D.Ki = params->Integ_Gain_DQ_Obs;
	Bemf_Observer_Params.Pi_D.Upper_Limit = BEMF_OBSERVER_PI_UPPER_LIMIT;
	Bemf_Observer_Params.Pi_D.Lower_Limit = BEMF_OBSERVER_PI_LOWER_LIMIT;

	Bemf_Observer_Params.Pi_Q.Kp = params->Prop_Gain_DQ_Obs;
	Bemf_Observer_Params.Pi_Q.Ki = params->Integ_Gain_DQ_Obs;
	Bemf_Observer_Params.Pi_Q.Upper_Limit = BEMF_OBSERVER_PI_UPPER_LIMIT;
    Bemf_Observer_Params.Pi_Q.Lower_Limit = BEMF_OBSERVER_PI_LOWER_LIMIT;

	Bemf_Observer_Params.I_Coeff = params->I_Coeff;
	Bemf_Observer_Params.U_Coeff = params->U_Coeff;
	Bemf_Observer_Params.WI_Coeff = params->WI_Coeff;
	Bemf_Observer_Params.E_Coeff = params->E_Coeff;
	//-------bemf observer params init  - end ------

	//-------tracking observer params init  - begin ------
	Tracking_Observer_Params.Pi.Kp =  params->Prop_Gain_TO_Low;
	Tracking_Observer_Params.Pi.Ki =  params->Integ_Gain_TO_Low;
	Tracking_Observer_Params.Pi.Upper_Limit = TRACKING_OBSERVER_PI_UPPER_LIMIT * params->Pole_Pairs;
	Tracking_Observer_Params.Pi.Lower_Limit = TRACKING_OBSERVER_PI_LOWER_LIMIT * params->Pole_Pairs;
	Tracking_Observer_Params.Integ_Parameters.Ki = params->K_Speed_Theta;
	//-------tracking observer params init  - end ------

	//-------startup observer params init  - begin ------
	Startup_Observer_Params.Pi.Kp = params->Prop_Gain_S_Obs;
	Startup_Observer_Params.Pi.Ki = params->Integ_Gain_S_Obs;
	Startup_Observer_Params.Pi.Upper_Limit = STARTUP_OBSERVER_PI_UPPER_LIMIT * params->Pole_Pairs;;
	Startup_Observer_Params.Pi.Lower_Limit = STARTUP_OBSERVER_PI_LOWER_LIMIT * params->Pole_Pairs;;
	Startup_Observer_Params.Integ_Parameters.Ki = params->K_Speed_Theta;
	Startup_Observer_Params.K_1 = -params->K1_S_Obs;
	Startup_Observer_Params.K_2 = params->K2_S_Obs;
	//-------startup observer params init  - begin ------

    //-------IIR Filter ---------//
    IIR1_Filter_Dq_Obs.coeff.b0 = params->Filt_DQ_Obs_Params_B1;
    IIR1_Filter_Dq_Obs.coeff.b1 = params->Filt_DQ_Obs_Params_B2;
    IIR1_Filter_Dq_Obs.coeff.a1 = params->Filt_DQ_Obs_Params_A2;
    Filters__IIR1InitF(&IIR1_Filter_Dq_Obs);

    //-------Speed FIR Filter ---------//
    #if (OBSERVER__SPEED_FILTER == ENABLED)
    Omega_Fir_Filtered = 0.0f;
    Speed_Fir_Buffer_Idx = 0;
    #endif // OBSERVER__SPEED_FILTER
}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief     Observer
 *  @details   Observer:  rotor flux speed estimation
 *                        flux position estimation (FOC: rotor flux, DTC: stator flux)
 *  @param[in]     
 *  @param[out]     
 *  @param[in]      
 *  @return        
 */
void MclObserver__RunningHandler(MCL_OBSERVER_IO_F_TYPE* io, MCL_OBSERVER_PARAMS_TYPE* params)
{
	DQ_COOR_SYST_F_TYPE  vs_dq;
	float32 filter_out;                       // output of IIR filter of position estimation error

    float32 theta_flux_est_sobs;
    float32 current_err_d;
    float32 current_err_q;
    float32 current_err;
    float32 omega_fir_acc;
    uint8 i;

	// Inverse Clarke Transform - transforms stator voltage to abc coordinate system
	ClrkPark__DirectParkF(io->Vs_Alpha_Beta, &vs_dq, io->Sin_Cos_Theta_Flux_Voltage);

	// Forward Park Transform - transforms stator currents to DQ coordinate system
    ClrkPark__DirectParkF(io->Is_Alpha_Beta, io->Is_Dq, &Sin_Cos_Theta_Flux);

	current_err_d = MATHCALC__ABS(io->Is_Dq->D);
	current_err_q = *(io->Q_Ref) - (io->Is_Dq->Q);
	current_err_q = MATHCALC__ABS(current_err_q);

	current_err = current_err_d + current_err_q;

	Current_Err_Thr = CURRENT_ERRORL_FACTOR * *(io->Q_Ref);


    if(io->ctrl_specific->Control_Mode == ALIGNMENT)
    { // alignment phase- DC current is applied to align the permanent magnet flux axis to a fixed position

        if(io->Is_Dq->Q >= params->Current_Startup)
         {
             Alignment_Cnt++;

             Vq_Acc = Vq_Acc + *(io->Pi_State_Q);

             if(Alignment_Cnt == ALIGNMENT_DURATION)
             {
                 Vq_Alignment = Vq_Acc / ALIGNMENT_DURATION;

                 Vq_Acc = 0;

                 Alignment_Cnt = 0;

                 Startup_Observer_Params.Theta_Est = THETA_ALIGNMENT;
                 Startup_Observer_Params.Theta_Est_Q = THETA_ALIGNMENT;

                 io->ctrl_specific->Control_Mode = STARTUP_OBSERVER;
             }
         }

         Theta_Flux_Est = THETA_ALIGNMENT;
         *(io->Omega_Flux_Est) = 0.0f;
    }
    else if(io->ctrl_specific->Control_Mode == STARTUP_OBSERVER)
    {

        if(current_err > Current_Err_Thr)
        {
            Current_Err_Flag = 1;
        }
        else
        {
            Current_Err_Flag = 0;
        }

        Vs_Dq_SObs.D = *(io->Pi_State_D);
        Vs_Dq_SObs.Q = *(io->Pi_State_Q);
#if (RANDOM_PWM == ENABLED)
        Startup_Observer_Params.Integ_Parameters.Ki = params->K_Speed_Theta * io->ctrl_specific->Ctrl_Period_Perc;
#endif
        theta_flux_est_sobs = ObserverPmsm__StartupObsF(&Vs_Dq_SObs, Vq_Alignment, &Startup_Observer_Params);

        //---------Open/Close Loop Algorithm - begin ---------
        if((Startup_Observer_Params.Omega_Est_Q >= params->Close_Loop_Speed) && (Current_Err_Flag==0))
        {
            Commutation_Cnt++;

            if(Commutation_Cnt >= params->Close_Loop_Time)
            {
            	io->ctrl_specific->Control_Mode = BEMF_OBSERVER;

                // Dq Observer state initialization
                Bemf_Observer_Params.Bemf_Est.D = 0;
                Bemf_Observer_Params.Bemf_Est.Q = -*(io->Omega_Flux_Est) * params->Phim;
                Bemf_Observer_Params.Current_Est.D = Is_Dq_Low_Freq.D;
                Bemf_Observer_Params.Current_Est.Q = Is_Dq_Low_Freq.Q;
                Bemf_Observer_Params.Pi_D.Integ_K_1 = 0;
                Bemf_Observer_Params.Pi_Q.Integ_K_1 = Bemf_Observer_Params.Bemf_Est.Q;
                Bemf_Observer_Params.Theta_Flux_Error = 0;

                // Tracking Observer
                Tracking_Observer_Params.Pi.Integ_K_1  = Startup_Observer_Params.Omega_Est_Q;
                Tracking_Observer_Params.Omega_Est = Startup_Observer_Params.Omega_Est_Q;
                Tracking_Observer_Params.Theta_Est = Startup_Observer_Params.Theta_Est_Q;

                #if (OBSERVER__SPEED_FILTER == ENABLED)
                // Speed FIR Filter Initialization
                for (i = 0; i < SPEED_FILTER_SAMPLES_NUMBER; i++)
                {
                    Speed_Fir_Buffer[i] = Startup_Observer_Params.Omega_Est_Q;
                }
                Speed_Fir_Buffer_Idx = 0;
                #endif // OBSERVER__SPEED_FILTER
            }
        }
        else
        {
            Commutation_Cnt = 0;

            Alignment_Cnt++;

            if(Alignment_Cnt == params->Alignment_Duration)
            {
                Startup_Observer_Params.Theta_Est    += THETA_OFFSET_SOBS;
                Startup_Observer_Params.Theta_Est_Q  += THETA_OFFSET_SOBS;
                theta_flux_est_sobs                 += THETA_OFFSET_SOBS;

                Startup_Pulse_Cnt++;
                Alignment_Cnt = 0;

                if(Startup_Pulse_Cnt > 1)
                {
                    io->ctrl_specific->Flags.bit.startup_failed = 1;
                }
            }
        }
        //---------Open/Close Loop Algorithm - end ---------

        Theta_Flux_Est = theta_flux_est_sobs;

        if(Current_Err_Flag==0)
        {
            *(io->Omega_Flux_Est) = Startup_Observer_Params.Omega_Est_Q;
        }
        else
        {
            *(io->Omega_Flux_Est) = 0;
        }

    }
    else  // Bemf Observer Control Mode
    {
         ObserverPmsm__BemfObsDQF(io->Is_Dq, &vs_dq, *(io->Omega_Flux_Est), &Bemf_Observer_Params);

         /* Filter observer output error */
         filter_out = Filters__IIR1F(Bemf_Observer_Params.Theta_Flux_Error, &IIR1_Filter_Dq_Obs);
#if (RANDOM_PWM == ENABLED)
         Tracking_Observer_Params.Integ_Parameters.Ki = params->K_Speed_Theta * io->ctrl_specific->Ctrl_Period_Perc;
#endif         
         Theta_Flux_Est  = ObserverPmsm__TrackingObsF(filter_out, &Tracking_Observer_Params);
         *(io->Omega_Flux_Est)  = Tracking_Observer_Params.Omega_Est;
    }

    //Calculation of DQ current components feedback for current regulators
    Is_Dq_Low_Freq.Q = io->Is_Dq->Q;
    Is_Dq_Low_Freq.D = io->Is_Dq->D;

    // angle compensation
#if (RANDOM_PWM == ENABLED)
    Theta_Flux_Est_Voltage = Theta_Flux_Est + *(io->Omega_Flux_Est) * params->K_Theta_Comp * io->ctrl_specific->Ctrl_Period_Perc;
#else
    Theta_Flux_Est_Voltage = Theta_Flux_Est + *(io->Omega_Flux_Est) * params->K_Theta_Comp;
#endif    
    if(Theta_Flux_Est_Voltage > PI)
    {
        Theta_Flux_Est_Voltage -= (2.0f * PI);
    }

    if(Theta_Flux_Est_Voltage < (-PI))
    {
        Theta_Flux_Est_Voltage += (2.0f * PI);
    }

	// Sin Cos Calculation
    MC_SINCOS_F(Theta_Flux_Est, &Sin_Cos_Theta_Flux);
    MC_SINCOS_F(Theta_Flux_Est_Voltage, io->Sin_Cos_Theta_Flux_Voltage);

    // Electrical Omega rot definition
	if (io->ctrl_specific->Flags.bit.speed_sign != 0)
	{
		*(io->Omega_Rot_Est) = -*(io->Omega_Flux_Est);
	}
	else
	{
		*(io->Omega_Rot_Est) = *(io->Omega_Flux_Est);
	}

    #if (OBSERVER__SPEED_FILTER == ENABLED)
	// Averaged speed
    AverageMotorEstimatedSpeed(io);

    // Mechanical speed
    if (io->ctrl_specific->Control_Mode == STARTUP_OBSERVER)
    {
        *(io->Omega_Rot_Est_Mech) = Omega_Avg * Pole_Pairs_Inv;
    }
    else if (io->ctrl_specific->Control_Mode == BEMF_OBSERVER)
    {
        omega_fir_acc = 0.0f;
        for (i=0; i<SPEED_FILTER_SAMPLES_NUMBER; i++)
        {
            omega_fir_acc += Speed_Fir_Buffer[i];
        }
        Omega_Fir_Filtered = (omega_fir_acc / SPEED_FILTER_SAMPLES_NUMBER);
        *(io->Omega_Rot_Est_Mech) = Omega_Fir_Filtered * Pole_Pairs_Inv;
    }
    else
    #endif // OBSERVER__SPEED_FILTER
    {
        *(io->Omega_Rot_Est_Mech) = *(io->Omega_Rot_Est)*Pole_Pairs_Inv;
    }

    // Estimated rotor mechanical speed, absolute value
    *(io->Omega_Rot_Est_Mech_Abs) = MATHCALC__FABS((*(io->Omega_Rot_Est_Mech)));

    // torque estimation
    *(io->Torque) =	params->K_Torque * io->Is_Dq->Q + params->K_Deflux * (io->Is_Dq->D * io->Is_Dq->Q);

    // electrical power estimation
    *(io->Power_El) = 1.5f*(io->Is_Dq->D * vs_dq.D + io->Is_Dq->Q * vs_dq.Q);

    // rotor position estimation
#if (RANDOM_PWM == ENABLED)
    *(io->Theta_Rot_Est) = *(io->Theta_Rot_Est) + *(io->Omega_Rot_Est) * params->K_Speed_Theta * io->ctrl_specific->Ctrl_Period_Perc;     //!< estimated rotor position
#else
    *(io->Theta_Rot_Est) = *(io->Theta_Rot_Est) + *(io->Omega_Rot_Est) * params->K_Speed_Theta;
#endif

#if (OBSERVER__MECH_POWER_CALC == ENABLED)
    // mechanical power estimation
    *(io->Power_Mech) = *(io->Torque) * *(io->Omega_Rot_Est_Mech);

    // Low pass filter the calculated shaft power
    *(io->Power_Mech_Filt) = FILTERS__LOWPASSFILTER_F((*(io->Power_Mech_Filt)), FILTER_FS_8KHZ_FC_10HZ, (*(io->Power_Mech)));
#endif
}

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================

#if (OBSERVER__SPEED_FILTER == ENABLED)
//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief
 */
static void AverageMotorEstimatedSpeed(MCL_OBSERVER_IO_F_TYPE* io)
{
    Omega_Acc = Omega_Acc + *(io->Omega_Rot_Est);
    Omega_Samples_Avg_Counter++;

    if (Omega_Samples_Avg_Counter >= SPEED_FILTER_SAMPLES_NUMBER)
    {
        Omega_Avg = Omega_Acc / SPEED_FILTER_SAMPLES_NUMBER;
        Omega_Acc = 0.0f;
        Omega_Samples_Avg_Counter = 0;

        // Speed FIR filter
        if (Speed_Fir_Buffer_Idx >= SPEED_FILTER_SAMPLES_NUMBER)
        {
            Speed_Fir_Buffer_Idx = 0;
        }

        Speed_Fir_Buffer[Speed_Fir_Buffer_Idx] = Omega_Avg;
        Speed_Fir_Buffer_Idx++;
    }
}
#endif // OBSERVER__SPEED_FILTER
