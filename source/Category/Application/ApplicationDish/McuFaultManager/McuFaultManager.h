/**
 * McuFaultManager.h
 *
 */

#ifndef MCUFAULTMANAGER_H_
    #define MCUFAULTMANAGER_H_

#include "C_Extensions.h"
#include "Mci.h"

//! Error definition to application
typedef enum
{
    MCU_ERROR_DOOR_SENSING_FAILURE = MCI_ERROR_NR_OF_DI,
    MCU_ERROR_MOTOR_SWITCH_FAILURE,
    MCU_ERROR_PARAMS_LOAD_FAILURE,
} MCU_ERROR_TYPE;

uint32 McuFaultManager__GetMCUErrorList(MOTOR_ENUM_TYPE motor);
uint8 McuFaultManager__GetError(MOTOR_ENUM_TYPE motor, MCU_ERROR_TYPE error);
void McuFaultManager__ClearError(MOTOR_ENUM_TYPE motor);

#endif /* MCUFAULTMANAGER_H_ */
