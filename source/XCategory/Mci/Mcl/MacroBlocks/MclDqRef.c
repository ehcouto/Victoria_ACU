/**
 *  @file
 *  @brief       Motor Control Loop Speed Controller .
 *  @details     This module implements the Speed Control module.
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
#include "MclDqRef.h"
#include "Filters.h"
#include "Pi.h"
#include "MclSpeedCtrl.h"
#include "MathCalc.h"
#include "McMathCalc_macros.h"
//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------
// Pi controller parameters structures - public for LUT
PI_CONTROLLER_F_TYPE Pi_Voltage; //!< Voltage PI parameters
PI_CONTROLLER_F_TYPE Pi_Ovt;     //!< Overtorque PI parameters

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
//#define BRAKING_ENABLED
#undef BRAKING_ENABLED

#define ISD_FILTER_GAIN1            0.97656f  /* Attention, check the potential issue with rounding and then Id component filtering */
#define ISD_FILTER_GAIN2            (1.0 - ISD_FILTER_GAIN1)
#define OVT_ERROR_MARGIN_THR1       MC_FLOAT_TO_IQ15L(0.00f) //0 V on 256 V base
#define OVT_ERROR_MARGIN_THR2       MC_FLOAT_TO_IQ15L(0.078f) //20 V on 256 V base

// Counters
static uint32 Dq_Ref_Ctrl_Loop_Cnt;        //!< counter used to activate the speed-control loop

static float32 VErr_Voltage;  //!< voltage component of pi voltage error
static float32 IErr_Voltage;  //!< current component of pi voltage error

float32 Dbg_D_Ref;
//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
#if (DQREF__TORQUELIMITATIONS == ENABLED)
static float32 Isd_ref_filt; //!< Id reference filtered by 1° order IIR filter
static float32 Isq_err_filt; //!< Id reference filtered by 1° order IIR filter
static float32 Torque_Torque_Limit;
static void UpdateSpeedRegLimits(MCL_DQ_REF_IO_F_TYPE* io, MCL_DQ_REF_PARAMS_TYPE* params);
#endif
//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================





//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Reset all Mcl Dq Reference Generator quantities.
 *  @details    This routine reset all q Reference Generator quantities, it has to be called at every time the pwm is switched off (motor stop or free down ramp).
 *
 *
 *  @param[in]     
 *  @param[out]
 *  @return        
 */
void MclDqRef__ResetState(MCL_DQ_REF_IO_F_TYPE* io)
{
    // Private variables reset
    Dq_Ref_Ctrl_Loop_Cnt = 0;

    //Output Reset
    *(io->D_Ref) = 0.0f;
    *(io->Q_Ref) = 0.0f;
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
void MclDqRef__Initialize(MCL_DQ_REF_IO_F_TYPE* io, MCLDQREF_JOINT_PARAMS_TYPE* params)
{
	// reset MCL quantities
    MclDqRef__ResetState(io);

    //-------Voltage control loop params init  - begin ------
    Pi_Voltage.Kp = params->Prop_Gain_Voltage;
    Pi_Voltage.Ki = params->Integ_Gain_Voltage;
    Pi_Voltage.Upper_Limit = params->DqRefPrm->IsD_Ref_Max;
    Pi_Voltage.Lower_Limit = params->DqRefPrm->IsD_Ref_Min;
    //-------Voltage control loop params init  - end ------
#if(DQREF__TORQUELIMITATIONS == ENABLED)
    //-------Overtorque control loop params init  - begin ------
    Pi_Ovt.Kp = params->Prop_Gain_Ovt;
    Pi_Ovt.Ki = params->Integ_Gain_Ovt;
    Pi_Ovt.upperLimit = params->Torque_Ref_Max;
    Pi_Ovt.lowerLimit = params->Torque_Ref_Max / 16.0f;
    //-------Overtorque control loop params init  - end ------
    Torque_Torque_Limit = (mc_sint32)(params->Torque_Ref_Max);
#endif
    Dbg_D_Ref = 0.0f;
}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief     Dq Reference Generation
 *  @details   Dq Reference Gen: Mtpa
 *                               Flux Weaking
 *                               d-reference generation (FOC: current Id, DTC: flux reference)
 *                               q-reference generation (FOC: current Id, DTC: torque reference)
 *                               torque reference generation
 *  @param[in]     
 *  @param[out]     
 *  @param[in]      
 *  @return        
 */
void MclDqRef__RunningHandler(MCL_DQ_REF_IO_F_TYPE* io, MCLDQREF_JOINT_PARAMS_TYPE* params)
{
    float32 temp32;

#if(ALTERNATIVE_FIELD_WEAKENING == ENABLED)
    float32 lambda_d;
    float32 lambda_q;
    float32 stator_flux_ref;
    float32 error_fw;

    // stator flux calculation
    lambda_d = MOTOR_INDUCTANCE * (*(io->D_Ref)) + MOTOR_MAGNET_FLUX;
    lambda_q = MOTOR_INDUCTANCE * (*(io->Q_Ref));

    stator_flux_ref = MathCalc__SqrtF(lambda_d*lambda_d + lambda_q*lambda_q);
    error_fw = *(io->Vs_Fw) - (stator_flux_ref * *(io->Omega_Rot_Ref_Abs)*MOTOR_POLE_PAIRS);
#endif

    Dq_Ref_Ctrl_Loop_Cnt++;
    if(Dq_Ref_Ctrl_Loop_Cnt >= (params->DqRefPrm->IsrThr))
    {
        Dq_Ref_Ctrl_Loop_Cnt = 0;

        //---------- Q-reference calculation ---- begin
        // Iqref = Torque/(KTorque + Kdeflux*Idref_1)
        temp32 = (*(io->D_Ref) * params->DqRefPrm->K_Deflux) + params->DqRefPrm->K_Torque;
        temp32 = *(io->Torque_Ref) / temp32;

        if (temp32 > params->DqRefPrm->IsQ_Ref_Max)
        {
            *(io->Q_Ref) = params->DqRefPrm->IsQ_Ref_Max;
        }
        else if (temp32 < params->DqRefPrm->IsQ_Ref_Min)
        {
            *(io->Q_Ref)  = params->DqRefPrm->IsQ_Ref_Min;
        }
        else
        {
            *(io->Q_Ref)  = temp32;
        }
        //---------- Q-reference calculation ---- end

        //---------- D-reference calculation ---- begin
#if(ALTERNATIVE_FIELD_WEAKENING == ENABLED)
        Pi_Voltage.Err = error_fw;
        Pi__CalcPiBackCalcF(&Pi_Voltage);
        *(io->D_Ref) = Pi_Voltage.Out;
#endif

        // Standard Field Weakening
        // voltage regulator - field weakening algorithm: the Id current is decreased if the motor voltage reaches the bus voltage.
        // Voltage regulator execution
        if (params->Field_Weakening_Enabled == TRUE)
        {
            VErr_Voltage = *(io->Vs_Q_Max) - ((io->Vs_Dq->Q));
            IErr_Voltage = *(io->Q_Ref) - ((io->Is_Dq->Q));
            Pi_Voltage.Err = (VErr_Voltage - BASE_IMPEDANCE*IErr_Voltage);
            Pi__CalcPiBackCalcF(&Pi_Voltage);
            *(io->D_Ref) = Pi_Voltage.Out;
        }
        else
        {
            // fixed D current reference
            *(io->D_Ref) = Dbg_D_Ref;
        }
        //---------- D-reference calculation ---- end
#if(DQREF__TORQUELIMITATIONS == ENABLED)
        // Torque limitations
        UpdateSpeedRegLimits(io, params);
#endif
    }
}



#if(DQREF__TORQUELIMITATIONS == ENABLED)
//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief     Update Limits for Speed Regulator
 *  @details   Calculation of the speed regulator limits.
 *             PI Speed upper limit is calculated by the overtorque regulator in order to avoid unstable condition and limit
 *             the motor quantities (current, voltage and torque) as set in setting file configuration.
 *  @param[in]
 *  @param[out]
 *  @return
 */
static void UpdateSpeedRegLimits(MCL_DQ_REF_IO_F_TYPE* io, MCL_DQ_REF_PARAMS_TYPE* params)
{
    float32  torque_is_max;
	float32  torque_iq_ref_max, torque_iq_ref_min, torque_iq_err;
    float32  isq_ref_max_ismax_limit;
    float32  torque_ref_max_candidate;
    float32  ovt_out;
    float32  vd_abs;

    //---------------------------------------------------------------------------------------------------------------------
    // iSd filter
    if(Isd_ref_filt == 0)
    {
    	Isd_ref_filt = *(io->D_Ref);
    }
    else
    {
    	//Isd_ref_filt = FILTERS__LOWPASSFILTERF(*(io->D_Ref), Isd_ref_filt, ISD_FILTER_GAIN1, ISD_FILTER_GAIN2);
        Isd_ref_filt = FILTERS__LOWPASSFILTER_F(Isd_ref_filt, ISD_FILTER_GAIN2, *(io->D_Ref));
    }

    // iSq filter
    if(Isq_err_filt == 0)
    {
    	Isq_err_filt = IErr_Voltage;
    }
    else
    {
    	//Isq_err_filt = FILTERS__LOWPASSFILTERF(IErr_Voltage, Isq_err_filt, ISD_FILTER_GAIN1, ISD_FILTER_GAIN2);
        Isq_err_filt = FILTERS__LOWPASSFILTER_F(Isq_err_filt, ISD_FILTER_GAIN2, IErr_Voltage);
    }

    //-------------- iSqref maximal value from IsMax Spin limit - begin --------------
    if ((*(io->Omega_Rot_Ref_Abs)  > params->Is_Max_Thr_Speed) && (params->Is_Max_Spin))
    {
    	if(MATHCALC__ABS(Pi_Voltage.lowerLimit) > (params->Is_Max_Spin))
		{
    		Pi_Voltage.lowerLimit = -params->Is_Max_Spin;   // Id Deflux Limitation -> to avoid negative square root
		}

    	isq_ref_max_ismax_limit = MC_SQRT_F((params->Is_Max_Spin * params->Is_Max_Spin) - (Isd_ref_filt * Isd_ref_filt));
        torque_is_max =	(params->K_Torque * isq_ref_max_ismax_limit) + params->K_Deflux * (Isd_ref_filt * isq_ref_max_ismax_limit);
    }
    else
    {
        torque_is_max = params->Torque_Ref_Max;
        Pi_Voltage.lowerLimit = params->IsD_Ref_Min;
    }
   //-------------- iSqref maximal value from IsMax Spin limit - begin --------------

    //----------- current to torque limitation ------------ begin --------------
    if(io->ctrl_specific->Control_Mode == BEMF_OBSERVER)
    {
        torque_iq_ref_max = params->Torque_Isq_Ref_Max;
    }
    else
    {
        torque_iq_ref_max = params->Torque_Isq_Ref_Max_Low;
    }

    torque_iq_ref_min = params->Torque_Isq_Ref_Min;
    //----------- current to torque limitation ------------ end --------------------


    //---------------------select iSqref_max_candidate - begin -----------------

    // torque limitation - iq error compensation
    torque_iq_err =	(params->K_Torque * Isq_err_filt) + params->K_Deflux * (Isd_ref_filt * Isq_err_filt);

    if(Torque_Torque_Limit > (params->Torque_Ref_Max))
    {
        Torque_Torque_Limit = params->Torque_Ref_Max;
    }

    if(torque_is_max <= Torque_Torque_Limit)
    {
        torque_ref_max_candidate = torque_is_max;
    }
    else
	{
	    torque_ref_max_candidate = Torque_Torque_Limit;
	}

    torque_ref_max_candidate = torque_ref_max_candidate + torque_iq_err;

    if (torque_iq_ref_max <= torque_ref_max_candidate)
    {
        torque_ref_max_candidate = torque_iq_ref_max;
    }

    if(torque_ref_max_candidate >= params->Torque_Ref_Max)
    {
        torque_ref_max_candidate = params->Torque_Ref_Max;
    }
    //---------------------select iSqref_max_candidate - end -----------------

    //---------------------PI Overtorque Regulator  - begin -----------------
    Pi_Ovt.upperLimit = torque_ref_max_candidate;

    // [ the upper saturation limit of the PI Overtorque Reg must be isq_ref_max_candidate ]
    // [ the lower saturation limit of the PI Overtorque Reg must be ZERO ]
    vd_abs = MATHCALC__ABS(io->Vs_Dq->D);

    Pi_Ovt.err = (*(io->Vs_Fw) * params->Ovt_Margin) - vd_abs;
    Pi__CalcPiBackCalcF(&Pi_Ovt);
    ovt_out = Pi_Ovt.out;

    MclSpeedCtrl__SetSpeedRegLimit(MCL_SPEED_LIMITS_UPPER_TYPE, ovt_out);
    MclSpeedCtrl__SetSpeedRegLimit(MCL_SPEED_LIMITS_LOWER_TYPE, torque_iq_ref_min);
    //---------------------PI Overtorque Regulator  - end -----------------
}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Set speed controller limitation.
 *  @details
 *
 * @return  TRUE - value accepted
 *          FALSE - value denied - default answer.
 */

BOOL_TYPE MclDqRef__SetTorqueLimit(float32  value)
{
    BOOL_TYPE value_accepted;

    value_accepted = FALSE;

    if(value != 0)
    {
        Torque_Torque_Limit = value;

        value_accepted = TRUE;
    }

    return(value_accepted);
}

#endif

