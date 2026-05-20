/**
 *  @file       
 *  @defgroup   CLASS_B
 *
 *  @brief      Safety Relevant Motor Switch module private parameter file
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2019-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef SRMOTORSWITCH_PRV_H_
#define SRMOTORSWITCH_PRV_H_

//=====================================================================================================================
//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
//=====================================================================================================================
#include "Gpio.h"
#include "SRTaskSequence.h"
#include "SRException.h"

//! Maximum time to wait for null currents detection
#define SRMOTORSWITCH_NULL_CURRENTS_TIMEOUT     80 // 8 s @ 100 Hz
//! Time to stay in the fault state
#define SRMOTORSWITCH_ERROR_STATE_TIMEOUT       10  // 1 s @ 100 Hz
//! Maximum time to wait for class B parameters loading
#define SRMOTORSWITCH_PARAMETERS_TIMEOUT        50 // 5 s @ 100 Hz
//! Number of consecutive samples to validate the feedback signal
#define SRMOTORSWITCH_SIGNAL_DEBOUNCE_THR       2
//! Time between periodic checks when in running
#define SRMOTORSWITCH_PERIODIC_CHECK_THR        5  // 0.5 s @ 100 Hz
//! Time between cooling model updates
#define SRMOTORSWITCH_COOLING_UPDATE_ONE_SEC    10  // 1.0 s @ 100 Hz

//! GPIO port for the relay drive circuit
#define SRMOTORSWITCH_RELAY_PORT                PORT2
//! GPIO pin for the relay drive circuit
#define SRMOTORSWITCH_RELAY_PIN                 2

//! GPIO port for the feedback input
#define SRMOTORSWITCH_FEEDBACK_PORT             PORT2
//! GPIO pin for the feedback input
#define SRMOTORSWITCH_FEEDBACK_PIN              4

//! Macro to read the feedback signal
#define SRMOTORSWITCH__READ_FBK_SIGNAL()        Gpio__PinRead(SRMOTORSWITCH_FEEDBACK_PORT, SRMOTORSWITCH_FEEDBACK_PIN) //SR_Driving_State
//! Macro to initialize the feedback signal
#define SRMOTORSWITCH__FEEDBACK_INIT()          Gpio__PinConfig(SRMOTORSWITCH_FEEDBACK_PORT, SRMOTORSWITCH_FEEDBACK_PIN, INPUT_FLOAT)

//! Macro to drive the switch for load L0
#define SRMOTORSWITCH__DRIVE_L0()               GPIO__PIN_SET(SRMOTORSWITCH_RELAY_PORT, SRMOTORSWITCH_RELAY_PIN)
//! Macro to drive the switch for load L1
#define SRMOTORSWITCH__DRIVE_L1()               GPIO__PIN_CLR(SRMOTORSWITCH_RELAY_PORT, SRMOTORSWITCH_RELAY_PIN)
//! Macro to initialize the switch circuit
#define SRMOTORSWITCH__DRIVE_INIT()             Gpio__PinConfig(SRMOTORSWITCH_RELAY_PORT, SRMOTORSWITCH_RELAY_PIN, OUTPUT_PUSHPULL)

//! Macro to drive the default load
#define SRMOTORSWITCH__DRIVE_DEFAULT_LOAD()     SRMOTORSWITCH__DRIVE_L0()

//! Definition of the feedback value for L0
#define SRMOTORSWITCH_FBK_L0                    0
//! Definition of the feedback value for L1
#define SRMOTORSWITCH_FBK_L1                    1

// SRFlow macros
#define SRMOTORSWITCH_FLOW_INITIALIZE_BEGIN()
#define SRMOTORSWITCH_FLOW_INITIALIZE_END()     SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_INIT, SRTASKSEQUENCE_APPL_INIT_SRMOTORSWITCH)

#define SRMOTORSWITCH_MAIN_FLOW_HANDLER_BEGIN() 
#define SRMOTORSWITCH_MAIN_FLOW_HANDLER_END()   SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_SRMOTORSWITCH_EXECUTED)

//lint -emacro( 923, SRMOTORSWITCH_PARAMS_CORRUPTION_EXCEPTION )
#define SRMOTORSWITCH_PARAMS_CORRUPTION_EXCEPTION(data)       SRException__Queue(SREXCEPTION_SRDATA_NOISE,0,data)

#endif // SRMOTORSWITCH_PRV_H_
