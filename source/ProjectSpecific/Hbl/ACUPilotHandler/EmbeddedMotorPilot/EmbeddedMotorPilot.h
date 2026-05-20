/**
 * @file		EmbeddedMotorPilot.h
 * @brief       Public interface to the EmbeddedMotorPilot module.
 *
 * @details     Refer to the EmbeddedMotorPilot.c source file for more detailed information.
 *
 * @copyright   Copyright 2020 Whirlpool Corporation.  All rights reserved - CONFIDENTIAL.
 */

#ifndef EMBEDDEDMOTORPILOT_H_
#define EMBEDDEDMOTORPILOT_H_

#include "SystemConfig.h"

#ifndef HBL_PILOT_NUM_EMBEDDED_MOTOR
    #define HBL_PILOT_NUM_EMBEDDED_MOTOR 0
#endif

#if (HBL_PILOT_NUM_EMBEDDED_MOTOR > 0)
//  --- Include Files -------------------------------------------------------------------------------------------------

// -- This Module --

// -- Other Modules --
#include "ExternalMotorDeclare.h"
#include "HblDefs.h"


//=====================================================================================================================
//  --- Public Properties ---------------------------------------------------------------------------------------------
//=====================================================================================================================

typedef PACKED struct EMBEDDED_MOTOR_STATUS_STRUCT
{
	HBL_LOAD_STATUS_TYPE Load_Status;
	uint8 Motor_Status_Bitmap;
    uint32 Motor_Error_Bitmap;
} EMBEDDED_MOTOR_STATUS_TYPE;


// -- Public List Declarations --

//! Function pointer definition for pilot methods.
#define EMBEDDED_MOTOR_PILOT_REGISTER       EmbeddedMotorPilot__Initialize,         \
                                            EmbeddedMotorPilot__Allocate,           \
                                            EmbeddedMotorPilot__InitializeInstance, \
                                            EmbeddedMotorPilot__Request,            \
                                            EmbeddedMotorPilot__Process,            \
                                            EmbeddedMotorPilot__GetRequested,       \
                                            EmbeddedMotorPilot__GetProcessed,       \
                                            NULL,                                   \
                                            NULL,                                   \
                                            NULL,                                   \
                                            NULL,                                   \
                                            EmbeddedMotorPilot__GetStatus,          \
                                            sizeof(EXTERNAL_MOTOR_COMMAND_TYPE)


//=====================================================================================================================
//  --- Public Methods ------------------------------------------------------------------------------------------------
//=====================================================================================================================


void            EmbeddedMotorPilot__Initialize           (void);
uint8           EmbeddedMotorPilot__Allocate             (void);
PASS_FAIL_TYPE  EmbeddedMotorPilot__InitializeInstance   (HBL_LOAD_TYPE* load);
PASS_FAIL_TYPE  EmbeddedMotorPilot__Request              (HBL_LOAD_TYPE* load, void* data);
PASS_FAIL_TYPE  EmbeddedMotorPilot__Process              (HBL_LOAD_TYPE* load);
void*           EmbeddedMotorPilot__GetRequested         (HBL_LOAD_TYPE* load);
void*           EmbeddedMotorPilot__GetProcessed         (HBL_LOAD_TYPE* load);
void*           EmbeddedMotorPilot__GetStatus            (HBL_LOAD_TYPE* load);


#endif      // #if (HBL_PILOT_NUM_EMBEDDED_MOTOR > 0)

#endif      // EMBEDDEDMOTORPILOT_H_
