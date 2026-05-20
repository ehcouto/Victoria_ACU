/**
 *  @file       
 *
 *  @brief      Basic description of file contents
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>	
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2018-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef COMMANDMANAGER_H_
#define COMMANDMANAGER_H_

#include "C_Extensions.h"
#include "SRMotorSwitch.h"
#include "Mci.h"
//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================
void CommandManager__Initialize(void);
void CommandManager__Background25ms(void);
BOOL_TYPE CommandManager__DeblockingRunLoad(SRMOTORSWITCH_LOAD_TYPE motor, sint16 prm, sint16 velocity, uint16 accel);
BOOL_TYPE CommandManager__RunLoad(SRMOTORSWITCH_LOAD_TYPE motor, sint32 velocity, sint32 accel);
BOOL_TYPE CommandManager__RunManualInjection(SRMOTORSWITCH_LOAD_TYPE motor, MCI_INJECTION_TYPE method, sint32 level_x32, sint32 level_rate_x32, sint32 param_x32, sint32 param_rate_x32);
#if (MCI_FVT_TESTS == ENABLED)
MCI_CMD_RESPONSE_TYPE CommandManager__FvtStart(SRMOTORSWITCH_LOAD_TYPE motor);
MCI_CMD_RESPONSE_TYPE CommandManager__FvtStop(SRMOTORSWITCH_LOAD_TYPE motor);
#endif
SRMOTORSWITCH_LOAD_TYPE CommandManager__GetCurrentLoad(void);
SRMOTORSWITCH_LOAD_TYPE CommandManager__GetRequestedLoad(void);
BOOL_TYPE CommandManager__IsCurrentLoadStopped(SRMOTORSWITCH_LOAD_TYPE load);
BOOL_TYPE CommandManager__IsCurrentLoadRunning(SRMOTORSWITCH_LOAD_TYPE load);
BOOL_TYPE CommandManager__GetDigital(SRMOTORSWITCH_LOAD_TYPE load, MCI_DI_TYPE read_data);
BOOL_TYPE CommandManager__GetFault(void);
void CommandManager__ClearFault(void);

#endif // COMMANDMANAGER_H_


