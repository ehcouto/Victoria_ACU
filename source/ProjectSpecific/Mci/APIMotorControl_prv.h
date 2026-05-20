
/**
 *  @file       APIMotorControl_prv.h
 *
 *  @brief      Private parameters used in the APIMotorControl.
 *
 *  @copyright  Copyright 2013-2018. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef APIMOTORCONTROL_PRV_H_
    #define APIMOTORCONTROL_PRV_H_


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "CommandManager.h"

//=====================================================================================================================
//  --- Private Methods ------------------------------------------------------------------------------------------------
//=====================================================================================================================


// -- Private Macro Declarations --
#define MANUAL_INJECTION_RUN(motor_index, method, level_target, level_rate, parameter, param_rate)              CommandManager__RunManualInjection(motor_index, method, level_target, level_rate, parameter, param_rate)

#define FVT_START(motor_index)                                                                                  CommandManager__FvtStart((SRMOTORSWITCH_LOAD_TYPE)motor_index)
#define FVT_STOP(motor_index)                                                                                   CommandManager__FvtStop((SRMOTORSWITCH_LOAD_TYPE)motor_index)

#define FVT_GET_MOTOR()                                                                                         (MOTOR_ENUM_TYPE) CommandManager__GetCurrentLoad()

#endif // APIMOTORCONTROL_PRV_H_

