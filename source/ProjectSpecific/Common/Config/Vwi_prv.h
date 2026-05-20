/**
 *  @file       Vwi_prv.h
 *  @brief      Private parameters for Vwi module.
 *
 *---------------------------------------------------------------------------------------------------------------------
 *------------------- Copyright 2011.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL ---------------------
 *---------------------------------------------------------------------------------------------------------------------
 */


//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================


//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================

#ifndef SOURCE_PROJECTSPECIFIC_COMMON_CONFIG_VWI_PRV_H_
#define SOURCE_PROJECTSPECIFIC_COMMON_CONFIG_VWI_PRV_H_

//  --- Include Files -------------------------------------------------------------------------------------------------
#include "CommandManager.h"
#include "limits.h"
#include "MathCalc.h"
//=====================================================================================================================
//  --- Private Parameters --------------------------------------------------------------------------------------------
//=====================================================================================================================

//! Module settings
#define VWI_CLIENT_FEATURE 		(DISABLED)
#define VWI_SERVER_FEATURE 		(DISABLED)


#ifndef VWI_CLIENT_FEATURE
	#error "VWI_CLIENT_FEATURE must be defined as ENABLED or DISABLED."
#endif

#ifndef VWI_SERVER_FEATURE
	#error "VWI_SERVER_FEATURE must be defined as ENABLED or DISABLED."
#endif

#if ((VWI_CLIENT_FEATURE == ENABLED) && (VWI_SERVER_FEATURE == ENABLED))
    #error "There is currently no support for the VWI Client and Server on the same time."
#endif

#if ((VWI_CLIENT_FEATURE == DISABLED) && (VWI_SERVER_FEATURE == DISABLED))
    #define VWI_INTERNAL_COMMUNICATION	(ENABLED)
	#define ACU_MOTOR_CONTROL			(ENABLED)
#else
    #define VWI_INTERNAL_COMMUNICATION	(DISABLED)
	#define ACU_MOTOR_CONTROL			(DISABLED)
#endif

//! Algorithm settings
#define	VWI_SINGLE_SPEED_MOTOR_TYPE				  (DISABLED)
#define	VWI_THREE_PHASE_MOTOR_TYPE				  (ENABLED)
#define VWI_SETTINGFILE_MOTOR_TYPE                (DISABLED)

// TODO move this on vwi.c
#if((VWI_SINGLE_SPEED_MOTOR_TYPE == ENABLED) && (VWI_THREE_PHASE_MOTOR_TYPE == ENABLED))
	#error "Only one type of motor can be enabled"
#endif


#define MOTOR_NUM	(2)

//! SettingFile pointer and displacement
#define VWI_SETTING_FILE_PTR				(SF_PTR_MCU_ALGORITHMS)
#define VWI_SETTING_FILE_DISPL_DEFAULT		(DISPL_MCU_VWI_WASH)


#define VWI_MOTOR_SF_SETTINGS {  \
									DISPL_MCU_VWI_WASH, \
									DISPL_MCU_VWI_DRAIN \
							  }  \



//! Enable options
#define SPEED_CHANGES_COMP                ENABLED   //!< Speed changes compensation for VSM motor ENABLED
#define VWI_CALIBRATION               	  ENABLED   //!< Vwi calibration

//! Gnereral parameters
#define VWI_STABILIZATION_TIME_MS           2000    //!< Stabilization time after motor is ON
#define VWI_DEBOUNCE_TIME_MS                 500    //!< #Vwi_Status debounce time
#define VWI_INIT_CAL_CORRECTION_DIV            2    //!< Divider for initial #Vwi_Calibration_Correction calculation
#define VWI_INIT_VARIANCE_ADD                  7    //!< This value is added to variance thr to get variance initialization value

//! Filtering parameters
#define HEAVY_FILTRATION_ALPHA_BITS            7    //!< Alpha bits for heavy filter
#define LIGHT_FILTRATION_ALPHA_BITS            2    //!< Alpha bits for light filter

#define SPEED_COMP_MULTIPLIER                1024    //!< Signal is multiplied by this value and divided by proper value from table


//=====================================================================================================================
//  --- Private Methods -----------------------------------------------------------------------------------------------
//=====================================================================================================================

#if ((VWI_CLIENT_FEATURE == ENABLED) || (VWI_SERVER_FEATURE == ENABLED))

#define DATA_CHANNEL_CONFIG {										     	 							 \
								{MCISENSORSDW_AI_VWI_CHANNEL_0, (void*)&Vwi_Signal, 			 0, 16}, \
								{MCISENSORSDW_AI_VWI_CHANNEL_0, (void*)&Vwi_Variance,			16, 16}, \
								{MCISENSORSDW_AI_VWI_CHANNEL_1, (void*)&Vwi_Heavy_Filt_Signal,	 0, 16}, \
								{MCISENSORSDW_AI_VWI_CHANNEL_1, (void*)&Vwi_Status,				16,  4}, \
								{MCISENSORSDW_AI_VWI_CHANNEL_1, (void*)&Vwi_Last_Valid_Status,	20,  4}, \
								{MCISENSORSDW_AI_VWI_CHANNEL_1, (void*)&Vwi_Motor_current,		24,  8}  \
							}												 							 \

#define DATA_CHANNEL_PERIOD_CONFIG 	{ \
										{MCISENSORSDW_AI_VWI_CHANNEL_0, 	1000, 	FALSE},\
										{MCISENSORSDW_AI_VWI_CHANNEL_1, 	1000, 	FALSE}\
									} \

#endif //#if ((VWI_CLIENT_FEATURE == ENABLED) || (VWI_SERVER_FEATURE == ENABLED))



#if(VWI_THREE_PHASE_MOTOR_TYPE == ENABLED)
	#define VWI_GET_MOTOR_SPEED(motor)				(Mci__GetAnalog(MOTOR0, MCI_AI_ACTUAL_SPEED_S16)>>16)	//!< Function witch provide actual speed of the motor
	#define VWI_IS_MOTOR_ROTATE(motor)				(Mci__GetDigital(MOTOR0, MCI_DI_MOTOR_RUNNING))	//!< Function witch provide actual state of the motor
	#define VWI_GET_MOTOR_ID()						(CommandManager__GetCurrentLoad())
	#define VWI_SET_WASH_MOTOR_TYPE(motor_type)
#else
	#define VWI_GET_MOTOR_SPEED(motor)				(0)	//!< Function witch provide actual speed of the motor
	#define VWI_IS_MOTOR_ROTATE(motor)				(FALSE)	//!< Function witch provide actual state of the motor
	#define VWI_GET_MOTOR_ID()						(255)
	#define VWI_SET_WASH_MOTOR_TYPE(motor_type)		Mci__SetWashMotorType(motor_type)
#endif


#if(VWI_SINGLE_SPEED_MOTOR_TYPE == ENABLED)
	#define VWI_GET_MOTOR_SIGNAL(motor)				(0) //!< Function witch provide signal for single speed motors
#endif

#if(VWI_THREE_PHASE_MOTOR_TYPE == ENABLED)
    #define MAX_TORQUE     Vwi_Signal_Max
    #define MAX_TORQUE_INV ((1<<30)/MAX_TORQUE)
	#if(SPEED_CHANGES_COMP == ENABLED)
		#define VWI_GET_MOTOR_SIGNAL(motor)		(IQMATH__IQ2IQ((uint32)(MATHCALC__ABS(Mci__GetAnalog(MOTOR0, MCI_AI_LOAD_TORQUE_S16))*MAX_TORQUE_INV), IQ31, IQ12)) //!< Function witch provide signal for 3-PHASE motors
	#else
		#define VWI_GET_MOTOR_SIGNAL(motor)		(0) //!< Function witch provide signal for single speed motors
	#endif
#endif

#endif // SOURCE_PROJECTSPECIFIC_COMMON_CONFIG_VWI_PRV_H_






