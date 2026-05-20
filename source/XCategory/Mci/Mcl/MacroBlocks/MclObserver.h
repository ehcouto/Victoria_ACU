/**
 *  @file
 *  @brief       Motor Control Loop 3-phase motors: DQ Reference Generation Macro Block.
 *  @details     This module implements theDQ Reference Generation  module.
 *  @author      alessio.beato/luigi.fagnano  (only temporary, since it is not integrated in MKS)
 *  $Header: FOC/Mcl.h 1.3 2015/11/05 11:53:55CET Marcelo Silva (SILVAMC) Exp  $
 * @copyright Copyright 2012 - $Date: 2015/11/05 11:53:55CET $. Whirlpool Corporation. All rights reserved � CONFIDENTIAL
*/
/*
 *
 *---------------------------------------------------------------------------------------------------------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
#ifndef MCL_OBSERVER_H_
    #define MCL_OBSERVER_H_


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "MclCrossTypes.h"
#include "ObserverPmsm.h"
//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================

typedef struct
{
    uint32  Pole_Pairs;        //!< Motor pole pairs number
	float32 K_Theta_Comp;      //!< angle compensation gain
	//----------------- HARDWARE CONFIGURATION PARAMETERS - end -------

	//------------- MOTOR TABLE PARAMETERS  - begin ------
	float32 K_Speed_Theta;      //!< Tracking observer Speed/Position integral gain

	float32 K_Torque;     	//!< Constant to calculate the permanent magnet torque
	float32 K_Deflux;     	//!< Constant to calculate the reluctance torque

	// DQ Observer
	float32 Prop_Gain_DQ_Obs;    //!< DQ observer proportional gain
	float32 Integ_Gain_DQ_Obs;   //!< DQ observer integral gain

	float32  I_Coeff;        //!< Ld/(Ld+Ts*Rs) - Current coefficient
	float32  U_Coeff;        //!< Ts/(Ld+Ts*Rs) - Voltage coefficient
	float32  WI_Coeff;       //!< Ts*Lq/(Ld+Ts*Rs)/2 - Speed/Current coefficient
	float32  E_Coeff;        //!< Ts/(Ld+Ts*Rs)/2 - Back-EMF coefficient

	// Dq Theta Error Filter Parameters
	float32  Filt_DQ_Obs_Params_B1;
	float32  Filt_DQ_Obs_Params_B2;
	float32  Filt_DQ_Obs_Params_A2;

	// Tracking Observer Parameters
	float32 Prop_Gain_TO_Low;    //!< Tracking observer proportional gain mantissa value low speed
	float32 Integ_Gain_TO_Low;   //!< Tracking observer integral gain mantissa value low speed

    // Startup Observer Parameters
    float32 Prop_Gain_S_Obs;    //!< Startup observer proportional gain mantissa value low speed
    float32 Integ_Gain_S_Obs;   //!< Startup observer integral gain mantissa value low speed
    float32 K1_S_Obs;           //!< Startup observer model constant
    float32 K2_S_Obs;           //!< Startup observer model constant

    float32 Current_Startup;    //!< Current value used for startup [A]

	// Startup
	uint32 Alignment_Duration;   	//!< Q pause duration between IRP mode and injection speed control mode
	float32 Close_Loop_Speed;      	//!< Speed to switch from Injection to Bemf Observer control mode
	uint32 Close_Loop_Time;       	//!< Q1.15 Time Threshold to switch from Injection to Bemf Observer control mode
	float32 Phim;                	//!< Permanent Magnet Rotor Flux
}MCL_OBSERVER_PARAMS_TYPE;

extern BEMF_OBSERVER_PARAMS_F_TYPE  Bemf_Observer_Params;           //!< bemf observer parameters
//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================

void MclObserver__ResetState(MCL_OBSERVER_IO_F_TYPE* io, MCL_OBSERVER_PARAMS_TYPE* params);
void MclObserver__Initialize(MCL_OBSERVER_IO_F_TYPE* io, MCL_OBSERVER_PARAMS_TYPE* params);
void MclObserver__RunningHandler(MCL_OBSERVER_IO_F_TYPE* io, MCL_OBSERVER_PARAMS_TYPE* params);



#endif // MCL_OBSERVER_H_
