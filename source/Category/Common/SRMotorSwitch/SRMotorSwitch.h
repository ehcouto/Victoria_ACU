/**
 *  @file       
 *  @defgroup   CLASS_B
 *
 *  @brief      Safety Relevant Motor Switch module
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2018-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef SRMOTORSWITCH_H_
#define SRMOTORSWITCH_H_

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
#include "C_Extensions.h"
#include "SRMotorSwitch_prm.h"


typedef enum SRMOTORSWITCH_LOAD_ENUM
{
    SRMOTORSWITCH_LOAD_L0 = 0,
    SRMOTORSWITCH_LOAD_L1 = 1,

    SRMOTORSWITCH_LOAD_NUMBER,
    SRMOTORSWITCH_LOAD_UNDEFINED = 255,
} SRMOTORSWITCH_LOAD_TYPE;

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================
void SRMotorSwitch__Initialize(void);
void SRMotorSwitch__Handler(void);
void SRMotorSwitch__SwitchMotor(SRMOTORSWITCH_LOAD_TYPE load);
SRMOTORSWITCH_LOAD_TYPE SRMotorSwitch__GetDrivenMotor(void);
BOOL_TYPE SRMotorSwitch__IsMotorStopped(SRMOTORSWITCH_LOAD_TYPE motor);
BOOL_TYPE SRMotorSwitch__IsCurrentMotorStopped(void);
BOOL_TYPE SRMotorSwitch__IsMotorRunning(SRMOTORSWITCH_LOAD_TYPE motor);
BOOL_TYPE SRMotorSwitch__GetFault(void);
void SRMotorSwitch__ClearFault(void);

#endif // SRMOTORSWITCH_H_


