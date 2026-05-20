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
 *  @copyright  Copyright 2020-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef EMBEDDEDMOTORPILOT_PRV_H_
#define EMBEDDEDMOTORPILOT_PRV_H_

//=====================================================================================================================
//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
//=====================================================================================================================
#include "CommandManager.h"
#include "McuFaultManager.h"
#include "API221MotionCtrl.h"

#define	EMBEDDEDMOTORPILOT__RUN(motor_id, velocity, accel)		CommandManager__RunLoad((SRMOTORSWITCH_LOAD_TYPE) (motor_id), (velocity), (accel))
#define	EMBEDDEDMOTORPILOT__STOP(motor_id, decel)				CommandManager__RunLoad((SRMOTORSWITCH_LOAD_TYPE) (motor_id), 0, (decel))
#define	EMBEDDEDMOTORPILOT__CLEAR_ERROR(motor_id)				McuFaultManager__ClearError((MOTOR_ENUM_TYPE) (motor_id))
#define EMBEDDEDMOTORPILOT__GET_ERROR(motor_id)					McuFaultManager__GetMCUErrorList((MOTOR_ENUM_TYPE) (motor_id))
#define EMBEDDEDMOTORPILOT__GET_STATUS(motor_id)        		(  					                            	                                \
            (McuFaultManager__GetError((MOTOR_ENUM_TYPE)(motor_id), (MCU_ERROR_TYPE) MCI_ERROR_ANY_ERROR_FOUND)	<< API221_STS_ANY_ERROR_FOUND   ) | \
            (CommandManager__IsCurrentLoadStopped((SRMOTORSWITCH_LOAD_TYPE)(motor_id))                  		<< API221_STS_IS_MOTOR_STOPPED  ) | \
            (CommandManager__GetDigital((SRMOTORSWITCH_LOAD_TYPE)(motor_id), MCI_DI_REACHED_TARGET_SPEED)   	<< API221_STS_REACHED_TARGET    ) | \
            (CommandManager__GetDigital((SRMOTORSWITCH_LOAD_TYPE)(motor_id), MCI_DI_IDLE)                   	<< API221_STS_IS_IDLE           ) | \
            (CommandManager__IsCurrentLoadRunning((SRMOTORSWITCH_LOAD_TYPE)(motor_id))                  		<< API221_STS_MOTOR_RUNNING     )   \
        )
#define EMBEDDEDMOTORPILOT__IS_STATUS_RUNNING(status)			(((status) & (1 << API221_STS_MOTOR_RUNNING)) != 0)
#define EMBEDDEDMOTORPILOT__IS_STATUS_ERROR(status)				(((status) & (1 << API221_STS_ANY_ERROR_FOUND))	!= 0)

#endif // EMBEDDEDMOTORPILOT_PRV_H_
