/**
 *  @file       Mci_prm.h
 *  @brief      Basic description of file contents
 *
 *---------------------------------------------------------------------------------------------------------------------
 *------------------- Copyright 2007.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL ---------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
#ifndef MCI_PRM_H_
    #define MCI_PRM_H_

#include "C_Extensions.h"
#include "Comparator.h"
//#include "SRMCPwm.h"
#include "IQMath.h"
#include "SRMC_defs.h"



////////////////////////////////////////////
//          Motor Parameters              //
////////////////////////////////////////////

#ifndef PI
    #define PI 3.1415926535897932384626433832795f
#endif
#ifndef RPM_TO_RADS
    #define RPM_TO_RADS     0.10471975511965977461542144610932f
#endif

//! Converts a value into TRUE or FALSE; 0 is FALSE, otherwise is TRUE
#define GET_TRUE_FALSE(value)           (BOOL_TYPE)(((value) == 0) ? (FALSE) : (TRUE))

// Motor Parameters
#define FSW                                  10000.0f            //!< PWM Frequency and ISR call rate
#define TSW                                  1.0f/FSW             //!< Sampling time in seconds

#define BASE_SPEED_RPM                      5500.0f
#define BASE_SPEED                          BASE_SPEED_RPM      //!< PARAMS_RATED_SPEED  //!< [rpm] base speed
#define BASE_TORQUE                         1.5f                //!< [Nm] base of torque in Nm.
#define BASE_SPEED_RADS                     ((BASE_SPEED/60.0f)*2.0f*PI) //! [rad/s] base of speed in rad/s
#define BASE_POWER                          ((float)(BASE_VOLTAGE * BASE_CURRENT))
#define BASE_MECH_POWER                     ((float)(BASE_TORQUE * BASE_SPEED_RADS))
#define BASE_IMPEDANCE                      (float32)(BASE_VOLTAGE / BASE_CURRENT)

#define MAX_ACCELERATION_SAT                10000

// Bus voltage thresholds
#define MINIMAL_VOLTAGE_RUN_MOTOR       80      //!< Minimal voltage in VOLTS which the motor will run
#define MIN_BUS_IDLE_VOLTAGE            120     //!< Minimal voltage in VOLTS which the motor return from failure to run
#define NOMINAL_BUS_VOLTAGE             170     //!< This is the VBUS nominal value in Volts
#define MAXIMAL_BUS_VOLTAGE_ALLOWED     430     //!< Maximum allowed bus voltage in VOLTS
#define MAXIMAL_IDLE_BUS_VOLTAGE        430     //!< Maximum idle bus voltage in VOLTS

// Current thresholds
#define MAXIMAL_MOTOR_CURRENT_ALLOWED   2.50f     //!< Maximum allowed motor phase current in AMPS
#define MINIMAL_MOTOR_CURRENT_ALLOWED   0.02f     //!< Minum allowed motor phase current in AMPS

#define MAX_MOTOR_UNDER_CURRENT_SAMPLES 200       //!< Maximum allowed motor phase current samples under the minimum [@ 5ms rate]

// If it is defined, the pwm is turned off by the stopping handler state for a time equal to FREE_STOP_TIMEOUT,
// otherwise the stopping handler is executed only once, and the latest pwm patters of running state is applied.
#define FREE_STOP_TIMEOUT                10000 /* 1.0 sec @ 10KHz */

#define MCI_MEASURE_INVERTER_TEMP
#ifdef MCI_MEASURE_INVERTER_TEMP
    #define MODULE_TEMP_TO_STOP          120
    #define MODULE_TEMP_TO_START         80
#endif


#define SPEEDREF__TS                              TSW
#define SPEEDREF__MAX_RPM_PER_SEC_ACCEL()         (float32) Mci__GetParams(MOTOR0,MCI_PARAMS_MAX_RPM_PER_SEC_ACCEL) * SPEEDREF__TS * 2.0f * PI / 60.0f
#define SPEEDREF__MAX_RPM_PER_SEC_DECEL()         (float32) Mci__GetParams(MOTOR0,MCI_PARAMS_MAX_RPM_PER_SEC_DECEL) * SPEEDREF__TS * 2.0f * PI / 60.0f
#define SPEEDREF__MIN_RPM_PER_SEC_ACCEL()         (float32) Mci__GetParams(MOTOR0,MCI_PARAMS_MIN_RPM_PER_SEC_ACCEL) * SPEEDREF__TS * 2.0f * PI / 60.0f
#define SPEEDREF__MIN_RPM_PER_SEC_DECEL()         (float32) Mci__GetParams(MOTOR0,MCI_PARAMS_MIN_RPM_PER_SEC_DECEL) * SPEEDREF__TS * 2.0f * PI / 60.0f

#define MAX_SPEED_RPM                             Mci__GetParams(MOTOR0, MCI_PARAMS_MAX_SPEED_RPM)
#define MAX_RPM_PER_SEC_ACCEL                     Mci__GetParams(MOTOR0, MCI_PARAMS_MAX_RPM_PER_SEC_ACCEL)

#define MCI_PARAMETERS_OFFSET                     8 // SF_DISPL_MCI_WASH(DRAIN)_PRM - SF_DISPL_MOTOR_PARAMS_BLAC_WASH(DRAIN)

//=====================================================================================================================
//-------------------------------------- DEBUGGING (Function Prototypes) -------------------------------------------------
//=====================================================================================================================

// COMPILING MODEs:
#ifndef COMPILE_4_SIMULINK

    #include "BoardDebugging.h"
    #define DEBUG_MASTERCOMMANDER   ENABLED

    #define POWERMODULE_MANAGER_USED         ENABLED

    //#define INTERNAL_PARAMS_MCI_BD


#else
    // COMPILE_4_SIMULINK
    //#define INTERNAL_PARAMS_MCI_BD
    #undef MCI_MEASURE_INVERTER_TEMP
    #define POWERMODULE_MANAGER_USED         DISABLED
    #undef ADDITIONAL_CHECKS

#endif



///////////// FVT SECTION  -begin //////////////////////////
#define MCI_FVT_TESTS                      ENABLED

//#define MCL_FVT_LEGACY

//#define MCLFVT_TEMPERATURE_TEST

#define MCL_FVT_PARAMETERS_OFFSET                    6

// Injection parameters for FVT
#define MCLFVT_OC_POSITION_STEPS_MAX                 3       //! Number of position to be measured
#define MCLFVT_INJECTION_POSITION_STEPS_MAX          3       //! Number of position to be measured

//#define SURGE_RELAY_USED

#ifdef SURGE_RELAY_USED
#define SURGE_RELAY_FVT       //! uncomment to test the surge relay during the fvt procedure
#endif
//#define OC_FVT                //! uncomment to test the overcurrent complete circuit during the fvt procedure

#ifdef OC_FVT

#define MCL_FVT_SET_COMPARATOR_THRESHOLD(cmp_index,thr)             Comparator__SetThr((COMPARATOR_CHANNEL_DEF)cmp_index, (uint16)thr);
#define MCL_FVT_RESTORE_COMPARATOR_THRESHOLD(cmp_index)             Comparator__SetThr((COMPARATOR_CHANNEL_DEF)cmp_index, (uint16)140);

#endif

///////////////  FVT SECTION  -end /////////////////////////////////

#ifdef BOARDDEBUGGING_H_
//#define INTERNAL_PARAMS_MCI_BD
#define MCI_INITIALIZE_CALLBACK()       {BoardDebugging__Initialize();}
#define MCI_END_PWM_CALLBACK()          {BoardDebugging__PwmHandler();}
#define MCI_HALLS_CALLBACK()
#define MCI_250US_CALLBACK()            {BoardDebugging__250usHandler();}
#define MCI_1MS_CALLBACK()
#define MCI_5MS_CALLBACK()
#define MCI_25MS_CALLBACK()             {BoardDebugging__25msHandler();}
#endif


//#define MCI_PWM_OPTIMIZATION _Pragma("optimize=speed")
#endif // MCI_PRM_H_



