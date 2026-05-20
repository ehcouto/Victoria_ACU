/**
 *  @file       SystemConfig_prm.h
 *
 *  @brief      Public parameters of the SystemConfig module.
 *
 *  @copyright  Copyright 2015-2016 Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef _SYSTEMCONFIG_PRM_H_
#define _SYSTEMCONFIG_PRM_H_
#include "C_Extensions.h"
#include "Uart.h"

//=====================================================================================================================
//-------------------------------------- APPLICATION ------------------------------------------------------------------
//=====================================================================================================================
//! Number of appliance compartments running cycles (Maximum 8).
//! Category (platform) specific (same for all projects in a specific category).
#define APPLIANCE_MAX_COMPARTMENTS      (1)
#define COMPARTMENT_DEFAULT             (0)
#define VWI_FEATURE						ENABLED
#define HMI_ENABLE_BY_BOARDID_FEATURE	ENABLED

//! If ENABLED the project compiles all the features related to new sensed drain.
#define NEW_SENSED_DRAIN_FEATURES		ENABLED

//! Define if the appliance need calibration support
#define CALIBRATION_DATA_FEATURE   DISABLED

//=====================================================================================================================
//-------------------------------------- GENERAL     -------------------------------------------------
//=====================================================================================================================

//--------------------------------------- System Board Configuration --------------------------------------------------
//! ENABLED if this board is the Main ACU.
#define SYSTEM_ACU_HANDLING             ENABLED

//! ENABLED if this board is the Main HMI.
#define SYSTEM_HMI_HANDLING             DISABLED

//! ENABLED if this board is an Expansion ACU.
#define SYSTEM_ACU_EXPANSION_HANDLING   DISABLED

//! ENABLED if this board is an Expansion HMI.
#define SYSTEM_HMI_EXPANSION_HANDLING   DISABLED

//! ENABLED if this board manages Expansion boards.
#define SYSTEM_EXPANSION_HANDLING       DISABLED

#define SYSTEM_MCU_HANDLING             DISABLED

//! ENABLED if this board is an Expansion board and drives a load on the Main ACU.
#define EXPANSION_DRIVES_MAIN_LOAD      DISABLED

//! ENABLED if this board is a Main ACU and allows an Expansion board to drive a load on this board.
#define ACU_ACCEPTS_LOAD_FROM_EXPANSION DISABLED

//! ENABLED if this board supports connectivity APIs and handling.
#define SYSTEM_CONNECTIVITY_HANDLING    DISABLED

//! ENABLED to control remote application-layer functions on external nodes.
#define API013_CLIENT_FEATURE           DISABLED

//! ENABLED to receive command related to remote application-layer functions from external nodes.
#define API013_SERVER_FEATURE           DISABLED

//! ENABLED to send or receive Class B content over Reveal.
#define API020SAFETY_FEATURE            DISABLED

#if (SYSTEM_ACU_HANDLING == ENABLED)
//! Set API221_CLIENT_FEATURE to ENABLED if the application does the following:
//!     - Sends commands to an external node that directly controls a motor
//!     - Gets status from an external node that directly controls a motor
#define API221_CLIENT_FEATURE           ENABLED
#define API221_SERVER_FEATURE           ENABLED
//! ENABLED to send or receive direct commands to the MCI
#define API220MOTORCONTROL_FEATURE      ENABLED

//! ENABLED to use API004 feature
#define API004DEBUG_FEATURE      		DISABLED

//! ENABLED if Cycle Time Estimation feature is requested
#define TIME_ESTIMATION_FEATURE         ENABLED
#endif

//--------------------------------------- Board WIN Configuration -----------------------------------------------------
//! Node address for the Main ACU
#define WIN_ACU_ADDRESS                 1

//! Node address for the Main HMI
#define WIN_UI_ADDRESS                  4

//! Node address for MCU
#define WIN_MCU_ADDRESS                 0

//! Node address for Expansion
#define WIN_EXP_ADDRESS                 2

//! Define Comunications port used by this board.
#define WIN_PORT                       COM5

//! Define the WIN Node for this board (Hard coded or default for dynamic addressing).
#define WIN_NODE_DEF                    WIN_ACU_ADDRESS


#define  COMMUNICATION_MONITOR_NODES_TO_MONITOR     { WIN_UI_ADDRESS        ,0  }

//--------------------------------------- Fast Handler Configuration --------------------------------------------------
//! Uncomment to enable Fast Handler feature
#define FAST_HANDLER_FEATURE            ENABLED
#define FAST_HANDLER_TIMING_USEC		250

//! If FAST_HANDLER_FEATURE is ENABLED, uncomment and configure FAST_HANDLER_TIMER and FAST_HANDLER_TIMER_CHANNEL
//! Recommended to use same TIMERx and a different and unused TIMER_CHANNELy on VirtualPin ZeroCross pin configured.
#define FAST_HANDLER_TIMER              TIMER2
#define FAST_HANDLER_TIMER_CHANNEL      TIMER_CHANNEL1


//=====================================================================================================================
//-------------------------------------- HBL     -------------------------------------------------
//=====================================================================================================================

//! Uncomment to override HBLACU_ZEROCROSS_FEATURE default value:
//!		ENABLED for ACU, DISABLED for HMI
#define HBLACU_ZEROCROSS_FEATURE		DISABLED

//---------------------------------------------------------------------------------------------------------------------
// Virtual Pin variants
//---------------------------------------------------------------------------------------------------------------------

#define	STATUS_LED_FEATURE			ENABLED

//---------------------------------------------------------------------------------------------------------------------
// LLI - Define the type and number of LLIs on this board (Not defined or defined as 0 will unlink the feature).
//---------------------------------------------------------------------------------------------------------------------
#define HBL_LLI_NUM_ANALOG          16
#define HBL_LLI_NUM_DIGITAL         16
#define HBL_LLI_NUM_CONDUCTIVITY    0
#define HBL_LLI_NUM_FEEDBACK        5
#define HBL_LLI_NUM_INPUTCAPTURE	1
#define HBL_LLI_NUM_TRIACFEEDBACK	0
#define HBL_LLI_NUM_PULSECOUNTER	1
#define HBL_LLI_NUM_VIRTUAL_DIGITAL 0
#define HBL_LLI_NUM_ENCODER         0
#define HBL_LLI_NUM_MULTIINPUT      0

//---------------------------------------------------------------------------------------------------------------------
// GI - Define the type and number of GIs on this board (Not defined or defined as 0 will unlink the feature).
//---------------------------------------------------------------------------------------------------------------------
#define HBL_GI_NUM_MOISTURESENSOR    	1
#define HBL_GI_NUM_PROBE            	1
#define HBL_GI_NUM_DOORSWITCH			0
#define HBL_GI_NUM_WATERCOUNTER			1
#define HBL_GI_NUM_PROBE_LPS			0
#define HBL_GI_NUM_ABSOLUTE_ENCODER     0
#define HBL_GI_NUM_KEY                  0
#define HBL_GI_NUM_CONVERT			    16


//---------------------------------------------------------------------------------------------------------------------
// LOADS - Define the type and number of Loads on this board (Not defined or defined as 0 will unlink the feature).
//---------------------------------------------------------------------------------------------------------------------
#define HBL_LOAD_NUM_DCFAN   		0
#define HBL_LOAD_NUM_ALTERNATE		1
#define HBL_LOAD_NUM_TRIACMCI       0
#define HBL_LOAD_NUM_HEATER	        1

//---------------------------------------------------------------------------------------------------------------------
// Pilots - Define the type and number of Pilots on this board (Not defined or defined as 0 will unlink the feature).
//---------------------------------------------------------------------------------------------------------------------
#define HBL_PILOT_NUM_CHARGEPUMP            1
#define HBL_PILOT_NUM_DIGITALOUTPUT         20
#define HBL_PILOT_NUM_DIGITALOUTPUTMULTI    4
#define HBL_PILOT_NUM_ZCRELAY               4
#define HBL_PILOT_NUM_FSM		            0
#define HBL_PILOT_NUM_STEADYPWMPROFILE      2
#define HBL_PILOT_NUM_MULTISEQUENCE			4
#define HBL_PILOT_NUM_MOTOR					0
#define HBL_PILOT_NUM_PWM_OUTPUT			0
#define HBL_PILOT_NUM_PWM_HI_RES_OUTPUT		1
#define HBL_PILOT_NUM_ANALOGOUTPUT			0//2
#define HBL_PILOT_NUM_EXTERNAL_MOTOR		2
#define HBL_PILOT_NUM_EMBEDDED_MOTOR		0

#define HBL_PILOT_NUM_SRDIGITALOUTPUTMULTI	0

//=====================================================================================================================
//---------------------------------------DRIVERS ----------------------------------------------------------------------
//=====================================================================================================================
// NOTE: to be removed when C_Extensions.h is updated !!!!!
#define BIT_SET16(mem,bit)              ((mem)=(uint16)((mem) | (1UL << (bit))))      ///< This macro is used to set the bit in data of 16 bits
#define BIT_CLR16(mem,bit)              ((mem)=(uint16)((mem) & (~(1UL << (bit)))))   ///< This macro is used to clear the bit in data of 16 bits
#define BIT_TOGGLE16(mem,bit)           ((mem)=(uint16)((mem)^(1UL << (bit))))        ///< This macro is used to clear the bit in data of 16 bits

#define BIT_SET8(mem,bit)               ((mem)=(uint8)((mem) | (1UL << (bit))))     ///< This macro is used to set the bit in data of 8 bits
#define BIT_CLR8(mem,bit)               ((mem)=(uint8)((mem) & (~(1UL << (bit)))))  ///< This macro is used to clear the bit in data of 8 bits
#define BIT_TOGGLE8(mem,bit)            ((mem)=(uint8)((mem)^(1UL << (bit))))       ///< This macro is used to clear the bit in data of 8 bits

#endif // _SYSTEMCONFIG_PRM_H_
