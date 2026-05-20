/**
 * @file		EmbeddedMotorPilot.c
 * @brief       Implements a motor pilot based on an embedded controlled motor.
 *
 * @details     This module uses ExternalMotor interface to get commands for motor controller. It
 *              accepts two types of commands: simple and normal commands. They are identified
 *              using bit 7 of the first byte of the command. 0 = Simple command. 1 = Custom
 *              command.
 *
 *              Simple Commands:
 *                  EXTERNAL_MOTOR_NO_COMMAND: 0x00
 *                  This command indicates that no module requested anything for the external
 *                  motor. In this case, the pilot will turn off the motor.
 *
 *                  EXTERNAL_MOTOR_NO_CHANGE: 0x01
 *                  This command indicates that the application requested that the pilot maintain
 *                  the most recent command. In this case, the pilot will not do anything.
 *
 *                  EXTERNAL_MOTOR_STOP: 0x02, deceleration (lo,hi)
 *                  The pilot will send the Stop command with the specified deceleration. However,
 *                  if this command is a copy of the previously sent command, then this command
 *                  will do nothing.
 *
 *                  EXTERNAL_MOTOR_RUN: 0x03, velocity (lo,hi), acceleration (lo,hi)
 *                  The pilot will send the Run command with the specified velocity and
 *                  acceleration. However, if this command is a copy of the previously sent
 *                  command, then this command will do nothing.
 *
 *              Custom commands (optional):
 *                  Always the same format: 0x80 + size, buffer
 *              These commands are used to perform custom platform-specific behaviors. Neither
 *              this module, nor the API221 module have any code to implement these custom
 *              behaviors. The platform-specific code on the API221 server will parse the buffer.
 *
 *              Custom commands are only expected to be set on change. In between changes, the
 *              EXTERNAL_MOTOR_NO_CHANGE simple command should be sent.
 *
 *              If the external motor control node is not connected on the Reveal communications
 *              bus, then the EmbeddedMotorPilot will save the command until the node connects. It will
 *              then send the most recent command.
 *
 * Setting file data structures for EmbeddedMotorPilot
 *      EmbeddedMotorPilot Configuration
 *              | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
 *      +0000h  |        Refresh_Seconds        |          Motor_Index          |
 *      +0001h  |         Deceleration          | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
 *
 *          Refer to the #EXTERNAL_MOTOR_PILOT_SF_CONFIG_TYPE for descriptions of the fields.
 *
 * @copyright   Copyright 20120 Whirlpool Corporation.  All rights reserved - CONFIDENTIAL.
 */


//  --- Include Files -------------------------------------------------------------------------------------------------

// -- This Module --
#include "SystemConfig.h"
#if (HBL_PILOT_NUM_EMBEDDED_MOTOR > 0)
#include "EmbeddedMotorPilot.h"
#include "EmbeddedMotorPilot_prv.h"

#include <limits.h>
#include "Log.h"
#include <string.h>
#include "SystemTimers.h"

#ifndef EMBEDDEDMOTORPILOT__STOP
	#error "EMBEDDEDMOTORPILOT__STOP(motor_id, decel) must be defined!"
#endif

#ifndef EMBEDDEDMOTORPILOT__RUN
	#error "EMBEDDEDMOTORPILOT__RUN(motor_id, velocity, accel) must be defined!"
#endif

#ifndef EMBEDDEDMOTORPILOT__INITIALIZE_INSTANCE
	#define EMBEDDEDMOTORPILOT__INITIALIZE_INSTANCE(motor_id)					((motor_id) != UCHAR_MAX)
#endif

#ifndef EMBEDDEDMOTORPILOT__KEEP_RUN
	#define EMBEDDEDMOTORPILOT__KEEP_RUN(motor_id)
#endif

#ifndef EMBEDDEDMOTORPILOT__MOTOR_WASH
	#define	EMBEDDEDMOTORPILOT__MOTOR_WASH(motor_id, wash_ptr)					(FALSE)
#endif

#ifndef EMBEDDEDMOTORPILOT__MOTOR_ROTATE
	#define	EMBEDDEDMOTORPILOT__MOTOR_ROTATE(motor_id, rotate_ptr)				(FALSE)
#endif

#ifndef EMBEDDEDMOTORPILOT__MOTOR_PULSE
	#define	EMBEDDEDMOTORPILOT__MOTOR_PULSE(motor_id, command_id, pulse_ptr)	(FALSE)
#endif

#ifndef EMBEDDEDMOTORPILOT__MOTION
	#define	EMBEDDEDMOTORPILOT__MOTION(motor_id, motion_ptr, size)				(FALSE)
#endif

#ifndef EMBEDDEDMOTORPILOT__CLEAR_ERROR
	#define	EMBEDDEDMOTORPILOT__CLEAR_ERROR(motor_id)
#endif

#ifndef EMBEDDEDMOTORPILOT__GET_ERROR
	#define	EMBEDDEDMOTORPILOT__GET_ERROR(motor_id)								(0)
#endif

#ifndef EMBEDDEDMOTORPILOT__CONVERT_ERROR
	#define	EMBEDDEDMOTORPILOT__CONVERT_ERROR(error)							(error)
#endif

#ifndef EMBEDDEDMOTORPILOT__GET_STATUS
	#define	EMBEDDEDMOTORPILOT__GET_STATUS(motor_id)							(0)
#endif

#ifndef EMBEDDEDMOTORPILOT__CONVERT_STATUS
	#define	EMBEDDEDMOTORPILOT__CONVERT_STATUS(status)							(status)
#endif

#ifndef EMBEDDEDMOTORPILOT__IS_STATUS_RUNNING
	#define EMBEDDEDMOTORPILOT__IS_STATUS_RUNNING(status)						(FALSE)
#endif

#ifndef	EMBEDDEDMOTORPILOT__IS_STATUS_ERROR
	#define EMBEDDEDMOTORPILOT__IS_STATUS_ERROR(status)							(FALSE)
#endif

//  --- Private Declarations ------------------------------------------------------------------------------------------

// -- Private Constant Declarations --

//! The name of this module for use by the Log module.
#define MODULE_NAME MODULE_EMBEDDED_MOTOR_PILOT

// -- Private Enumerated Constant Declarations --

//! A list of log message IDs that are generated by this module.
typedef enum MODULE_EMBEDDED_MOTOR_PILOT_LOG_MESSAGE_ID_ENUM
{
    INVALID_MOTOR_REQUEST = 1,                      // Data: HiByte = Motor index, LoByte = Request first byte.
    INVALID_SIMPLE_COMMAND,                         // Data = Motor index.
    DETECTED_DISCONNECTED_MOTOR_NODE                // Data = Motor index.
} MODULE_EMBEDDED_MOTOR_PILOT_LOG_MESSAGE_ID_TYPE;


// -- Private Structure Type Declarations --

//! The setting file data associated with an external motor pilot.
typedef PACKED struct EMBEDDED_MOTOR_PILOT_SF_CONFIG_STRUCT
{
    //! The client-side motor index to use when sending a command.
    uint8 Motor_Index : 3;

    uint8 Reserved : 1;

    //! Refresh time between sending "Keep Running" commands to the MCU.
    //! Set to 0 to disable the "Keep Running" commands to the MCU.
    uint8 Refresh_Seconds : 4;

    //! The deceleration to use when stopping after no command is given.
    uint8 Deceleration;
} EMBEDDEDMOTORPILOT_PARAM_TYPE;

//! Motor pilot parameters type definition.
typedef struct EMBEDDED_MOTOR_PILOT_DATA_STRUCT
{
    //! The time stamp for the last command that was sent to the MCU.
    uint32 Time_Last_Command_Sent;

    //! The currently requested command for the external motor.
    EXTERNAL_MOTOR_COMMAND_TYPE Requested;

    //! The currently processed command for the external motor.
    EXTERNAL_MOTOR_COMMAND_TYPE Processed;

    //! Motor status
    EMBEDDED_MOTOR_STATUS_TYPE Status;

} EMBEDDEDMOTORPILOT_DATA_TYPE;


// -- Private Macro Declarations --

//! The acceleration (or deceleration) to use when processing a simple command to run or stop.
//! This macro will use a default value if none is provided in the setting file.
#define DECELERATION(ptr)        		(((ptr) == NULL) ? 50 : ((ptr)->Deceleration))

//! The time between sending "Keep Running" commands to the server.
//! This macro will use a default value if none is provided in the setting file.
#define REFRESH_MILLISECONDS(ptr)  		(((ptr) == NULL) ? 1000 : (1000 * (ptr)->Refresh_Seconds))

//! Flag that indicates that the EmbeddedMotorPilot should send "Keep Running" commands to the server.
//! This macro will use a default value if none is provided in the setting file.
#define IS_KEEP_RUNNING_ENABLED(ptr)  	(((ptr) == NULL) ? TRUE : (BOOL_TYPE)((ptr)->Refresh_Seconds != 0))

//! Access the motor index from the setting file data.
//! This macro will use a default value if none is provided in the setting file.
#define MOTOR_INDEX(ptr)           		(((ptr) == NULL) ? 0 : (ptr)->Motor_Index)


//  --- Private Definitions -------------------------------------------------------------------------------------------


// -- Private Variable Definitions --

//! Motor pilot data array. One entry per motor pilot instance.
static EMBEDDEDMOTORPILOT_DATA_TYPE EmbeddedMotorPilot_Data[HBL_PILOT_NUM_EMBEDDED_MOTOR];

//! Tracks the number of motor pilot allocations.
static uint8 EmbeddedMotorPilot_Allocation;

//  --- Private Function Prototypes -----------------------------------------------------------------------------------
static uint8 GetCommandSize(uint8 command);
static void SendProcessed(EMBEDDEDMOTORPILOT_DATA_TYPE *data_ptr, EMBEDDEDMOTORPILOT_PARAM_TYPE *param_ptr);


//=====================================================================================================================
//  --- Public Functions ----------------------------------------------------------------------------------------------
//=====================================================================================================================


//---------------------------------------------------------------------------------------------------------------------
/**
 * Initialize all the instances of this pilot type.
 *  - Initialize static RAM used by the module.
 *  - Initialize any corrupted NVData used by the module.
 */
void EmbeddedMotorPilot__Initialize(void)
{
    EmbeddedMotorPilot_Allocation = 0;
    memset(EmbeddedMotorPilot_Data, 0, sizeof(EmbeddedMotorPilot_Data));
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Reserve memory for this pilot instance.
 * @return The index of the allocated pilot.
 *         Return UCHAR_MAX if there is no space allocated for another pilot of this type.
 */
uint8 EmbeddedMotorPilot__Allocate(void)
{
    uint8 pilot_index = UCHAR_MAX;
    if (EmbeddedMotorPilot_Allocation < HBL_PILOT_NUM_EMBEDDED_MOTOR)
    {
        pilot_index = EmbeddedMotorPilot_Allocation;
        EmbeddedMotorPilot_Allocation++;
    }
    return(pilot_index);
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Initialize this pilot instance.
 * @param load = A pointer to the HBL_LOAD_TYPE structure with load and pilot instance information.
 * @return Always returns PASS.
 *         The return value is ignored by HBL.
 */
PASS_FAIL_TYPE EmbeddedMotorPilot__InitializeInstance(HBL_LOAD_TYPE* load)
{
	PASS_FAIL_TYPE ret_val = FAIL;

    if (load != NULL)
    {
        uint8 pilot_index = load->Pilot_Data_Index;
        if (pilot_index < EmbeddedMotorPilot_Allocation)
        {
            // Initialize motor instance.
        	EMBEDDEDMOTORPILOT_PARAM_TYPE*param_ptr = (void*)load->Parameter_Ptr.Data;
        	ret_val = EMBEDDEDMOTORPILOT__INITIALIZE_INSTANCE(MOTOR_INDEX(param_ptr));
        }
    }
    return(ret_val);
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Update the requested state of the output controlled by this pilot instance.
 * If 'load' correctly identifies a pilot and if 'data' represents an invalid command, then this
 * function will generate a EMBEDDED_MOTOR_NO_COMMAND command.
 * @param load = A pointer to the HBL_LOAD_TYPE structure with load and pilot instance information.
 * @param data = A pointer to memory that contains the new requested pilot state.
 * @return Always returns PASS.
 *         The return value is ignored by HBL.
 */
PASS_FAIL_TYPE EmbeddedMotorPilot__Request(HBL_LOAD_TYPE* load, void* data)
{
    if ((load != NULL) && (data != NULL))
    {
        // Determine if the pilot index is in range.
        uint8 pilot_index = load->Pilot_Data_Index;
        if (pilot_index < EmbeddedMotorPilot_Allocation)
        {
            // Determine the size of the data.
            EXTERNAL_MOTOR_COMMAND_TYPE* cmd = (EXTERNAL_MOTOR_COMMAND_TYPE*)data;
            uint8 size = GetCommandSize(cmd->Common.Command);

            // Determine if command size is in range.
            if ((1 <= size) && (size <= EXTERNAL_MOTOR_MAX_COMMAND_SIZE))
            {
                // Save the external motor command for later processing.
                memcpy(&EmbeddedMotorPilot_Data[pilot_index].Requested, cmd, size);
                return PASS;
            }
            else
            {
                // Invalid command -- stop the motor.
                LOG_ADD_EXCEPTION(INVALID_MOTOR_REQUEST, COMBINE_BYTES(load->Load_Id, cmd->Standard.Command));
                EmbeddedMotorPilot_Data[pilot_index].Requested.Standard.Command = EXTERNAL_MOTOR_NO_COMMAND;
            }
        }
    }
    return FAIL;
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Update the output(s) controlled by this pilot instance based on previous requests.
 *  - If the command is a normal command, then it should always be sent. The same custom
 *      platform-specific commands may need to be sent sequentially more than once.
 *  - If the command is a simple EXTERNAL_MOTOR_NO_CHANGE command, then there is nothing to do.
 *      The previously processed command should be preserved.
 *  - If the command is a simple command, and it is different from the previously processed
 *      command, then send the simple command.
 *  - If the command is a simple command, and it is the same as the previously processed command,
 *      then there is nothing to do. Ignoring duplicate simple commands allows LoadsControl to
 *      eventually control the motor.
 * @param load = A pointer to the HBL_LOAD_TYPE structure with load and pilot instance information.
 * @return Always returns PASS.
 *         The return value is ignored by HBL.
 */
PASS_FAIL_TYPE EmbeddedMotorPilot__Process(HBL_LOAD_TYPE* load)
{
    if (load != NULL)
    {
        uint8 pilot_index = load->Pilot_Data_Index;
        if (pilot_index < EmbeddedMotorPilot_Allocation)
        {
        	EMBEDDEDMOTORPILOT_DATA_TYPE *data_ptr = &EmbeddedMotorPilot_Data[pilot_index];
        	EMBEDDEDMOTORPILOT_PARAM_TYPE*param_ptr = (void*)load->Parameter_Ptr.Data;
        	uint32 local_error;
        	uint8 local_status;
        	BOOL_TYPE changed;
        	uint8 size;

            // Check if the command needs to be processed.
            size = GetCommandSize(data_ptr->Requested.Common.Command);
            changed = (BOOL_TYPE)((data_ptr->Requested.Standard.Command != EXTERNAL_MOTOR_NO_CHANGE) &&
                                            (memcmp(&data_ptr->Processed, &data_ptr->Requested, size) != 0));

            // Update current motor error
            local_error = EMBEDDEDMOTORPILOT__GET_ERROR(MOTOR_INDEX(param_ptr));
			data_ptr->Status.Motor_Error_Bitmap = EMBEDDEDMOTORPILOT__CONVERT_ERROR(local_error);

            // Update current motor status
			local_status = (uint8) EMBEDDEDMOTORPILOT__GET_STATUS(MOTOR_INDEX(param_ptr));
			data_ptr->Status.Motor_Status_Bitmap = EMBEDDEDMOTORPILOT__CONVERT_STATUS(local_status);

            if ((changed == TRUE) || (data_ptr->Requested.Custom.Is_Custom_Command == TRUE))
            {
                // Process the command.
                memcpy(&data_ptr->Processed, &data_ptr->Requested, size);
				SendProcessed(data_ptr, param_ptr);
				data_ptr->Status.Load_Status.Load.Status = HBL_LOAD_STATUS_WAITING_TARGET;
            }
            // Error handling
            else if(EMBEDDEDMOTORPILOT__IS_STATUS_ERROR(data_ptr->Status.Motor_Status_Bitmap) != FALSE)
            {
            	data_ptr->Status.Load_Status.Load.Status = HBL_LOAD_STATUS_FAILURE;
            	data_ptr->Status.Load_Status.Load.Cur_Reg = 0;
            }
            else
            {
                // Send the "Keep Running" command periodically if and only if the motor is running.
                if (IS_KEEP_RUNNING_ENABLED(param_ptr) &&
                         (data_ptr->Processed.Standard.Command != EXTERNAL_MOTOR_NO_COMMAND) &&
                         (data_ptr->Processed.Standard.Command != EXTERNAL_MOTOR_STOP))
                {
                    uint16 milliseconds = (uint16)(SystemTimers__GetFreeRunningCounter() - data_ptr->Time_Last_Command_Sent);
                    if (milliseconds >= REFRESH_MILLISECONDS(param_ptr))
                    {
                   		EMBEDDEDMOTORPILOT__KEEP_RUN(MOTOR_INDEX());
                        data_ptr->Time_Last_Command_Sent = (uint16)SystemTimers__GetFreeRunningCounter();
                    }
                }


                // Save in changed variable Motor running status
                changed = (BOOL_TYPE) (EMBEDDEDMOTORPILOT__IS_STATUS_RUNNING(data_ptr->Status.Motor_Status_Bitmap) != FALSE);
                if(data_ptr->Processed.Standard.Command == EXTERNAL_MOTOR_STOP)
                {
                    // Motor is Stopping?
    				if(changed == FALSE)
                    {
        				data_ptr->Status.Load_Status.Load.Status = HBL_LOAD_STATUS_TARGET_COMPLETED;
                    }
    				data_ptr->Status.Load_Status.Load.Cur_Reg = FALSE;
                }
                // If no Stop command, set Completed once motor started running
                else
                {
    				if(changed != FALSE)
    				{
    					data_ptr->Status.Load_Status.Load.Status = HBL_LOAD_STATUS_TARGET_COMPLETED;
    				}
    				data_ptr->Status.Load_Status.Load.Cur_Reg = TRUE;
                }
            }
        }
    }
    return PASS;
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Get the requested state of the output controlled by this pilot instance.
 * This function does not necessarily return the current state of the output.
 * @param load = A pointer to the HBL_LOAD_TYPE structure with load and pilot instance information.
 * @return A pointer to data that describes the requested state of the output.
 */
void* EmbeddedMotorPilot__GetRequested(HBL_LOAD_TYPE* load)
{
    if (load != NULL)
    {
        uint8 pilot_index = load->Pilot_Data_Index;
        if (pilot_index < EmbeddedMotorPilot_Allocation)
        {
            EMBEDDEDMOTORPILOT_DATA_TYPE* pilot = &EmbeddedMotorPilot_Data[pilot_index];
            if (pilot->Requested.Standard.Command == EXTERNAL_MOTOR_NO_CHANGE)
            {
                // Since the request is to not change anything, return the processed.
                return (&pilot->Processed);
            }
            else if (GetCommandSize(pilot->Requested.Common.Command) > 0)
            {
                // Return the latest request.
                return (&pilot->Requested);
            }
        }
    }
    return NULL;
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Get the state of the output controlled by this pilot instance.
 * @param load = A pointer to the HBL_LOAD_TYPE structure with load and pilot instance information.
 * @return A pointer to data that describes the state of the output.
 */
void* EmbeddedMotorPilot__GetProcessed(HBL_LOAD_TYPE* load)
{
    if (load != NULL)
    {
        uint8 pilot_index = load->Pilot_Data_Index;
        if (pilot_index < EmbeddedMotorPilot_Allocation)
        {
            return (&EmbeddedMotorPilot_Data[pilot_index].Processed);
        }
    }
    return NULL;
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Get the status of this pilot instance.
 * @param load = A pointer to the HBL_LOAD_TYPE structure with load and pilot instance information.
 * @return A pointer to #BOOL_TYPE value that indicates whether the motor is connected.
 *         FALSE = Disconnected. TRUE = Connected.
 */
void* EmbeddedMotorPilot__GetStatus(HBL_LOAD_TYPE* load)
{
    if (load != NULL)
    {
        uint8 pilot_index = load->Pilot_Data_Index;
        if (pilot_index < EmbeddedMotorPilot_Allocation)
        {
            return (&EmbeddedMotorPilot_Data[pilot_index].Status);
        }
    }
    return NULL;
}


//=====================================================================================================================
//  --- Private Functions ---------------------------------------------------------------------------------------------
//=====================================================================================================================


//---------------------------------------------------------------------------------------------------------------------
/**
 * Get the size of the referenced command.
 * @param cmd = A command for the external motor controller.
 * @return The size of the referenced command.
 */
static uint8 GetCommandSize(uint8 command)
{
    uint8 size = 0;
    switch (command)
    {
        case EXTERNAL_MOTOR_NO_COMMAND:
        case EXTERNAL_MOTOR_NO_CHANGE:
        case EXTERNAL_MOTOR_CLEAR_ERROR:
            size = 1;
            break;

        case EXTERNAL_MOTOR_STOP:
            size = 1 + sizeof(EMP_STOP_PARAM_TYPE);
            break;

        case EXTERNAL_MOTOR_RUN:
            size = 1 + sizeof(EMP_RUN_PARAM_TYPE);
            break;

        case EXTERNAL_MOTOR_WASH:
            size = 1 + sizeof(EMP_WASH_PARAM_TYPE);
            break;

        case EXTERNAL_MOTOR_ROTATE_X_DEGREES:
            size = 1 + sizeof(EMP_ROTATE_PARAM_TYPE);
            break;

        case EXTERNAL_MOTOR_PULSE_IMMEDIATE:
        case EXTERNAL_MOTOR_PULSE_MODIFY:
        case EXTERNAL_MOTOR_PULSE_QUEUE:
            size = 1 + sizeof(EMP_PULSE_PARAM_TYPE);
            break;

        default:
            if (BIT_TEST(command, 7) == 1)
            {
                size = command & 0x7F;
                if (size > EXTERNAL_MOTOR_MAX_COMMAND_SIZE)
                {
                    size = 0;
                }
            }
            break;
    }

    return size;
}


//=====================================================================================================================
//  --- Private Functions -----------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the command for the currently running pilot by sending an API221 command.
 * If no command has been processed since reset, then no API221 command is sent.
 */
static void SendProcessed(EMBEDDEDMOTORPILOT_DATA_TYPE *data_ptr, EMBEDDEDMOTORPILOT_PARAM_TYPE *param_ptr)
{
    // Only proceed if a command has been processed since reset.
    if (data_ptr->Processed.Common.Command != UCHAR_MAX)
    {
        // Get the size of the command.
        uint8 size = GetCommandSize(data_ptr->Processed.Common.Command);
        if ((size > 0) &&
        	((EMBEDDEDMOTORPILOT__IS_STATUS_ERROR(data_ptr->Status.Motor_Status_Bitmap) == FALSE) ||
			(data_ptr->Processed.Common.Command == EXTERNAL_MOTOR_CLEAR_ERROR)))
        {
            switch (data_ptr->Processed.Common.Command)
            {
                case EXTERNAL_MOTOR_NO_COMMAND:
                    // This is a simple stop command.
                    // This is also the default command if no command is provided to HBL
					EMBEDDEDMOTORPILOT__STOP(MOTOR_INDEX(param_ptr), DECELERATION(param_ptr));
                    break;

                case EXTERNAL_MOTOR_NO_CHANGE:
                    // The EXTERNAL_MOTOR_NO_CHANGE value should never be in the Processed structure.
                    // Maintaining the previous command is done by not doing anything at all.
                    // The previous command was already sent and is still the active command.
                    break;

                case EXTERNAL_MOTOR_STOP:
					EMBEDDEDMOTORPILOT__STOP(MOTOR_INDEX(param_ptr),
							data_ptr->Processed.Standard.Params.Stop.Deceleration);
                    break;

                case EXTERNAL_MOTOR_RUN:
					if (EMBEDDEDMOTORPILOT__RUN(MOTOR_INDEX(param_ptr),
													data_ptr->Processed.Standard.Params.Run.Velocity,
													data_ptr->Processed.Standard.Params.Run.Acceleration) == TRUE)
					{
						data_ptr->Time_Last_Command_Sent = SystemTimers__GetFreeRunningCounter();
					}
                    break;

                case EXTERNAL_MOTOR_WASH:
                    if (EMBEDDEDMOTORPILOT__MOTOR_WASH(MOTOR_INDEX(param_ptr),
                                                     &data_ptr->Processed.Standard.Params.Wash) == TRUE)
                    {
                        data_ptr->Time_Last_Command_Sent = SystemTimers__GetFreeRunningCounter();
                    }
                    break;

                case EXTERNAL_MOTOR_ROTATE_X_DEGREES:
                    if (EMBEDDEDMOTORPILOT__MOTOR_ROTATE(MOTOR_INDEX(param_ptr),
                                                       &data_ptr->Processed.Standard.Params.Rotate) == TRUE)
                    {
                        data_ptr->Time_Last_Command_Sent = SystemTimers__GetFreeRunningCounter();
                    }
                    break;

                case EXTERNAL_MOTOR_PULSE_IMMEDIATE:
                case EXTERNAL_MOTOR_PULSE_MODIFY:
                case EXTERNAL_MOTOR_PULSE_QUEUE:
                    if (EMBEDDEDMOTORPILOT__MOTOR_PULSE(MOTOR_INDEX(param_ptr),
                                                      data_ptr->Processed.Standard.Command,
                                                      &data_ptr->Processed.Standard.Params.Pulse) == TRUE)
                    {
                        data_ptr->Time_Last_Command_Sent = SystemTimers__GetFreeRunningCounter();
                    }
                    break;

                case EXTERNAL_MOTOR_CLEAR_ERROR:
                	EMBEDDEDMOTORPILOT__CLEAR_ERROR(MOTOR_INDEX(param_ptr));
                    break;

                default:
                    if (EMBEDDEDMOTORPILOT__MOTION(MOTOR_INDEX(param_ptr),
                                                       (uint8*)&data_ptr->Processed.Custom.Params,
                                                       size - 1) == TRUE)
                    {
                        data_ptr->Time_Last_Command_Sent = SystemTimers__GetFreeRunningCounter();
                    }
                    break;
            }
        }
    }
}

#endif      // #if (HBL_PILOT_NUM_EMBEDDED_MOTOR > 0)
