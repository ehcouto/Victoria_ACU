/**
 *  @file       CommandManager_prv.h
 *
 *  @brief      Private parameters for the CommandManager module
 *
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2016-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef COMMANDMANAGER_PRV_H_
#define COMMANDMANAGER_PRV_H_

#include "Gpio.h"

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
#define DEFAULT_LOAD LOAD_L0

#define DEFAULT_STOPPING_DECEL 500
#define COMMAND_MANAGER_STOP_TIMEOUT            (10 * 50) // 10 s
#define COMMAND_MANAGER_SWITCH_TIMEOUT          (10 * 50) // 10 s
#define COMMAND_MANAGER_PARAMETERS_TIMEOUT      (5 * 50) // 5 s

#define SWITCH_PUMPS_RELAY_PORT            PORTB
#define SWITCH_PUMPS_RELAY_PIN             3

#define RELAY__INIT()           Gpio__PinConfig(SWITCH_PUMPS_RELAY_PORT, SWITCH_PUMPS_RELAY_PIN, OUTPUT_PUSHPULL)
#define RELAY__SWITCH_TO_L0()   GPIO__PIN_SET(SWITCH_PUMPS_RELAY_PORT, SWITCH_PUMPS_RELAY_PIN)
#define RELAY__SWITCH_TO_L1()   GPIO__PIN_CLR(SWITCH_PUMPS_RELAY_PORT, SWITCH_PUMPS_RELAY_PIN)
#define RELAY__SWITCH_TO_DEFAULT_LOAD() RELAY__SWITCH_TO_L0()

#endif // COMMANDMANAGER_PRV_H_
