/**
 * @file
 * @brief       Public interface to the API039MotionCtrl module.
 *
 * @details     Refer to the API039MotionCtrl.c source file for more detailed information.
 *
 * @copyright   Copyright 2016 Whirlpool Corporation.  All rights reserved - CONFIDENTIAL.
 */

#ifndef API039MOTIONCTRL_H_
#define API039MOTIONCTRL_H_

#include "SystemConfig.h"

#ifndef API039MOTIONCTRL_FEATURE
    #define API039MOTIONCTRL_FEATURE      DISABLED
#endif

#if (API039MOTIONCTRL_FEATURE == ENABLED)

//  --- Include Files -------------------------------------------------------------------------------------------------

// -- This Module --
#include "API039MotionCtrl_prm.h"
#ifndef API039_SERVER
#define API039_SERVER DISABLED
#endif
#ifndef API039_CLIENT
#define API039_CLIENT DISABLED
#endif

// -- Other Modules --
#include "Reveal.h"


//=====================================================================================================================
//  --- Public Properties ---------------------------------------------------------------------------------------------
//=====================================================================================================================


// -- Public Constant Declarations --

//! A constant to hole the API number for this module.
#define API039_MOTION_CTRL_NUM 39

// Define NULL values for each type of handler function.
#define API039_ANALYSIS_STATUS_HANDLER_NULL ((API039_ANALYSIS_STATUS_HANDLER_TYPE)0)
#define API039_DATA_ELEMENT_HANDLER_NULL ((API039_DATA_ELEMENT_HANDLER_TYPE)0)
#define API039_MOTOR_STATUS_HANDLER_NULL ((API039_MOTOR_STATUS_HANDLER_TYPE)0)


// -- Public Enumerated Constant Declarations --


// -- Public Function Type Declarations --

//! Function to process a background analysis status message.
typedef void        (*API039_ANALYSIS_STATUS_HANDLER_TYPE)  (API039_ANALYSIS_TYPE analysis, uint8 enabled, uint8* status, uint8 size);

//! Function to process a motor activity message.
typedef void        (*API039_MOTOR_STATUS_HANDLER_TYPE)     (uint8* status, uint8 size);

//! Function to process a motor activity message.
typedef void        (*API039_EVENT_HANDLER_TYPE)            (API039_EVENT_TYPE event);


// -- Public Structure Type Declarations --


//=====================================================================================================================
//  --- Public Methods ------------------------------------------------------------------------------------------------
//=====================================================================================================================

void API039MotionCtrl__Initialize(void);
void API039MotionCtrl__Background(void);
REVEAL_RECIPE_STATUS_TYPE API039MotionCtrl__CommandParser(REVEAL_MSG_TYPE* cmd);
void API039MotionCtrl__FeedbackParser(REVEAL_MSG_TYPE * buffer);
void API039MotionCtrl__GetClassBMessage(uint8* message);
void API039MotionCtrl__SetClassBMessage(uint8* message);

#if (API039_CLIENT == ENABLED)
void API039MotionCtrl__ActivityRequestStatus(API039_MOTOR_STATUS_HANDLER_TYPE motor_activity_handler);
void API039MotionCtrl__AllStop(void);
void API039MotionCtrl__AnalysisCommand(API039_ANALYSIS_TYPE analysis, uint8 command, uint8* params, uint8 size);
void API039MotionCtrl__AnalysisRequestStatus(API039_ANALYSIS_TYPE analysis, API039_ANALYSIS_STATUS_HANDLER_TYPE analysis_status_handler);
BOOL_TYPE API039MotionCtrl__GetData(API039_ANALYSIS_TYPE analysis_id, uint8 data_index, uint16* data);
BOOL_TYPE API039MotionCtrl__GetSynchronizedData(API039_ANALYSIS_TYPE analysis_id, uint8 data_index, uint8* sync, uint16* data);
void API039MotionCtrl__RegisterForEvents(API039_EVENT_HANDLER_TYPE event_handler);
void API039MotionCtrl__SetMotorActivity(API039_ACTIVITY_TYPE activity, void* parameters, uint8 size);
void API039MotionCtrl__SetPublicationPeriod(uint16 milliseconds);
void API039MotionCtrl__StopMotorActivity(void);
void API039MotionCtrl__SynchronizeData(API039_ANALYSIS_TYPE analysis_id, uint8 data_index, uint8* sync);
void API039MotionCtrl__UnregisterForEvents(API039_EVENT_HANDLER_TYPE event_handler);
#endif      // #if (API039_CLIENT == ENABLED)

#if (API039_SERVER == ENABLED)
void API039MotionCtrl__PostEvent(API039_EVENT_TYPE event);
#endif      // #if (API039_SERVER == ENABLED)

#endif  //API039MOTIONCTRL_FEATURE
#endif      /* API039MOTIONCTRL_H_ */
