/**
 * @file
 * @brief       Public interface declarations for background analysis modules.
 *
 * @details     Background analyses are implemented by individual modules and managed by API039MotionCtrl.
 *
 *              Analyses must implement the following functions:
 *                  DoCommand
 *                  GetStatus
 *
 * @copyright   Copyright 2016 Whirlpool Corporation.  All rights reserved - CONFIDENTIAL.
 */

#ifndef ANALYSISINTERFACE_H_
#define ANALYSISINTERFACE_H_


//  --- Include Files -------------------------------------------------------------------------------------------------

// -- This Module --

// -- Other Modules --
#include "Reveal.h"


//=====================================================================================================================
//  --- Public Properties ---------------------------------------------------------------------------------------------
//=====================================================================================================================


// -- Public Constant Declarations --

// Define NULL values for each type of function pointer.
#define ANALYSIS_BACKGROUND_FUNCTION_NULL ((ANALYSIS_BACKGROUND_FUNCTION_TYPE)0)
#define ANALYSIS_DO_COMMAND_FUNCTION_NULL ((ANALYSIS_DO_COMMAND_FUNCTION_TYPE)0)
#define ANALYSIS_GET_DATA_FUNCTION_NULL ((ANALYSIS_GET_DATA_FUNCTION_TYPE)0)
#define ANALYSIS_GET_STATUS_FUNCTION_NULL ((ANALYSIS_GET_STATUS_FUNCTION_TYPE)0)

//! The maximum number of elements that an analysis can generate.
#define MAX_DATA_ELEMENTS_PER_ANALYSIS 8


// -- Public Type Declarations --

//! The list of possible responses from the command function.
typedef enum ANALYSIS_COMMAND_RESPONSE_ENUM
{
    ANALYSIS_COMMAND_RESPONSE_INVALID = -1,
    ANALYSIS_COMMAND_RESPONSE_INACTIVE = INACTIVE,
    ANALYSIS_COMMAND_RESPONSE_ACTIVE = ACTIVE
} ANALYSIS_COMMAND_RESPONSE_TYPE;

//! The structure used to describe a single data element.
typedef struct ANALYSIS_DATA_ELEMENT_STRUCT
{
    uint8 Id;
    uint8 Value_Hi_Byte;
    uint8 Value_Lo_Byte;
} ANALYSIS_DATA_ELEMENT_TYPE;

/**
 * Background Analysis API Function: Background function that is called periodically while the background analysis is active.
 * @return ACTIVE if the background analysis should be called periodically; otherwise INACTIVE.
 *                  If the background analysis is active, and if this function returns INACTIVE,
 *                  then the ANALYSIS_GET_DATA_ELEMENTS API function will be called one more time.
 */
typedef ACTIVE_TYPE (*ANALYSIS_BACKGROUND_FUNCTION_TYPE) (void);

/**
 * Background Analysis API Function: Execute a background analysis command.
 * @param command = The command that the background analysis should execute.
 *                  A command value of 0 indicates that the background analysis should disable itself.
 * @param params = A pointer to the parameter bytes that are being passed along with the command.
 *                  The params memory is only valid during the function call.
 * @param size = The number of parameter bytes that are being passed along with the command.
 * @retval ANALYSIS_COMMAND_RESPONSE_INACTIVE = The analysis is inactive. Do not call the background function.
 * @retval ANALYSIS_COMMAND_RESPONSE_ACTIVE = The analysis is active. Call the background function periodically.
 * @retval ANALYSIS_COMMAND_RESPONSE_INVALID = The command is not supported.
 */
typedef ANALYSIS_COMMAND_RESPONSE_TYPE (*ANALYSIS_DO_COMMAND_FUNCTION_TYPE) (uint8 command, uint8* params, uint8 size);

/**
 * Background Analysis API Function: Get the data elements associated with the background analysis.
 * @param first_data_element_id = The ID to use for data element #0. Data element #1 uses this value + 1, etc.
 * @param data_elements = Array of ANALYSIS_DATA_ELEMENT_TYPE structures. One for each data element.
 * @param count = The number of data elements that are being returned by this function.
 */
typedef void (*ANALYSIS_GET_DATA_FUNCTION_TYPE) (uint8 first_data_element_id, ANALYSIS_DATA_ELEMENT_TYPE* data_elements, uint8* count);

/**
 * Background Analysis API Function: Get the current status of the background analysis.
 * @param status = This function sets the referenced pointer to point to the buffer that holds the analysis status data.
 * @param size = This function sets the referenced byte to the number of bytes in the analysis status data.
 */
typedef void (*ANALYSIS_GET_STATUS_FUNCTION_TYPE) (uint8** status, uint8* size);

//! A structure that contains API function pointers for a background analysis.
typedef struct ANALYSIS_CONFIG_STRUCT
{
    ANALYSIS_BACKGROUND_FUNCTION_TYPE Background_Function;
    ANALYSIS_DO_COMMAND_FUNCTION_TYPE Do_Command_Function;
    ANALYSIS_GET_DATA_FUNCTION_TYPE Get_Data_Function;
    ANALYSIS_GET_STATUS_FUNCTION_TYPE Get_Status_Function;
} ANALYSIS_HOOK_TYPE;


//=====================================================================================================================
//  --- Public Methods ------------------------------------------------------------------------------------------------
//=====================================================================================================================


#endif      /* ANALYSISINTERFACE_H_ */
