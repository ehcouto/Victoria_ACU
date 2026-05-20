/**
 * @file
 * @brief       Private parameters for the API221MotionCtrl module.
 *
 * @details     Refer to the C source file for more detailed information.
 *
 * @copyright   Copyright 2016-2017 Whirlpool Corporation.  All rights reserved - CONFIDENTIAL.
 */

#ifndef API221MOTIONCTRL_PRV_H_
#define API221MOTIONCTRL_PRV_H_


//  --- Include Files -------------------------------------------------------------------------------------------------

// -- This Module --

// -- Other Modules --
#if (API221_SERVER_FEATURE == ENABLED)
	#include "CommandManager.h"
	#include "McuFaultManager.h"
	#include "MciSensorsDw.h"
	#include "Mode.h"
#endif


//=====================================================================================================================
//  --- Private Properties ---------------------------------------------------------------------------------------------
//=====================================================================================================================


// -- Private Constant Declarations --

//! The average number of milliseconds between calls to the API221MotionCtrl__Background() function.
#define API221_MS_PER_CALL_TO_BACKGROUND 25

#if (API221_CLIENT_FEATURE == ENABLED)
    //! The maximum number of event handlers that can register for API221 events at the same time.
    #define API221_MAX_EVENT_HANDLERS 5

    //! The time between commands to the server to keep running.
    //! This value must be less than API221_MS_TIMEOUT_TO_STOP on the server(s).
    //! If not defined, the client will assume a value of 2000.
    #define API221_MS_KEEP_RUNNING_TIMER 0

    //! The maximum number of analog input values that can be buffered by the API221_Client.
    //! Set this to zero if there is no intent on reading analog data from any motor.
    #define API221_STORED_ANALOG_INPUTS 10
#endif      // #if (API221_CLIENT_FEATURE == ENABLED)

#if (API221_SERVER_FEATURE == ENABLED)
    //! The default deceleration (in rpm/s) to use when the motor is stopped due to client inactivity.
    #define API221_DEFAULT_DECELERATION 500

    //! The time (in milliseconds) between a command from the client related to a specific motor
    //! and an automatic stop of that same motor.
    //! The time (in milliseconds) between a command from the client related to a specific motor
    //! and an automatic stop of that same motor.
    //! The valid range for this value is 1000 <= API221_MS_TIMEOUT_TO_STOP <= 15000
    //! This value must be more than API221_MS_KEEP_RUNNING_TIMER on the client.
    //! If not defined, the server will assume a value of 5000.
    //! Set this value to 0 to disable this feature on the server.
    #define API221_MS_TIMEOUT_TO_STOP 0

    //! The number of motors supported by this API221 server implementation.
    #define API221_SERVER_MOTOR_COUNT 2
#endif      // #if (API221_SERVER_FEATURE == ENABLED)


// -- Private Enumerated Constant Declarations --


// -- Private Type Declarations --


// -- Private Flash-Based Constant Definitions --

#if (API221_CLIENT_FEATURE == ENABLED)
    //! An array of motor IDs to use in the API221 communications.
    //! This list has a one-to-one correspondence with the #API221_CLIENT_MOTOR_INDEX_TYPE.
    //! The first parameter of each entry is the communication node for the motor controller.
    //! The second parameter of each entry is the 0-based server-side motor index.
    static const API221_MOTOR_ID_TYPE API221_MOTOR_IDS[] =
    {
    //  Server    Server-Side
    //  {Node,    Motor Index   }
        {   1,              0   },
        {   1,              1   }
    };
#endif      // #if (API221_CLIENT_FEATURE == ENABLED)


//=====================================================================================================================
//  --- Private Methods ------------------------------------------------------------------------------------------------
//=====================================================================================================================


// -- Private Macro Declarations --

#if (API221_SERVER_FEATURE == ENABLED)
    //
    //  NOTE: Some of the following macros are optional. Mandatory macros are:
    //        API221_DEVICE_RUN(), API221_DEVICE_STOP(), API221_READ_MOTOR_STATUS()
    //

    //! A command to the motor or motor-controlled device to perform a platform-specific behavior.
    //! @param motor = The server-based motor index.
    //! @param buffer = Pointer to an array of platform-specific parameters.
    //! @param size = Size of the 'buffer' array.
    //! @return TRUE if the requested motion behavior was accepted. Otherwise, FALSE.
    // Comment out or delete the API221_DEVICE_MOTION() macro if the feature is not supported.
    //#define API221_DEVICE_MOTION(motor, buffer, size) ((Mode__GetMode() == MODE_NORMAL) ? CommandManager__DeblockingRunLoad((SRMOTORSWITCH_LOAD_TYPE) (motor), (buffer), (size)) : FALSE)

    //! A command to run the motor or motor-controlled device to perform a pulse action.
    //! @param motor = The server-based motor index.
    //! @param command = Specifies the specific pulse action that should be executed.
    //!                  The value is of type #EXTERNAL_MOTOR_SIMPLE_COMMAND_TYPE.
    //!                  EXTERNAL_MOTOR_PULSE_IMMEDIATE = Run pulse immediately.
    //!                  EXTERNAL_MOTOR_PULSE_MODIFY = Modify currently running pulse if possible.
    //!                  EXTERNAL_MOTOR_PULSE_QUEUE = Run pulse after currently running pulse.
    //! @param pulse = Pointer to the pulse parameters (defined by #EMP_PULSE_PARAM_TYPE).
    //! @return TRUE if the command was accepted. Otherwise, FALSE.
    // Comment out or delete the API221_DEVICE_PULSE() macro if the feature is not supported.
//    #define API221_DEVICE_PULSE(motor, command, pulse)

    //! A command to run the motor or motor-controlled device to perform a rotation action.
    //! @param motor = The server-based motor index.
    //! @param rotate = Pointer to the rotate parameters (defined by #EMP_ROTATE_PARAM_TYPE).
    //! @return TRUE if the command was accepted. Otherwise, FALSE.
    // Comment out or delete the API221_DEVICE_ROTATE() macro if the feature is not supported.
    #define API221_DEVICE_ROTATE(motor, rotate) ((Mode__GetMode() == MODE_NORMAL) ? CommandManager__DeblockingRunLoad((SRMOTORSWITCH_LOAD_TYPE) (motor), (sint16)((rotate)->Degrees),(sint16)((rotate)->Velocity),(uint16)((rotate)->Acceleration)) : FALSE)

    //! A command to run the motor or motor-controlled device.
    //! @param motor = The server-based motor index.
    //! @param velocity = The target velocity for the motor or motor-controlled device.
    //! @param accel = The acceleration rate for the motor or motor-controlled device.
    //! @return TRUE if the run command was accepted. Otherwise, FALSE.
    #define API221_DEVICE_RUN(motor, velocity, accel)   ((Mode__GetMode() == MODE_NORMAL) ? CommandManager__RunLoad((SRMOTORSWITCH_LOAD_TYPE) (motor), (velocity), (accel)) : FALSE)

    //! A command to stop the motor or motor-controlled device.
    //! @param motor = The server-based motor index.
    //! @param decel = The deceleration rate for the motor or the motor-controlled device.
    //! @return TRUE if the stop command was accepted. Otherwise, FALSE.
    #define API221_DEVICE_STOP(motor, decel)            ((Mode__GetMode() == MODE_NORMAL) ? CommandManager__RunLoad((SRMOTORSWITCH_LOAD_TYPE) (motor), 0, (decel)) : FALSE)

    //! A command to run the motor or motor-controlled device.
    //! @param motor = The server-based motor index.
    //! @param wash = Pointer to the wash parameters (defined by #EMP_WASH_PARAM_TYPE).
    //! @return TRUE if the command was accepted. Otherwise, FALSE.
    // Comment out or delete the API221_DEVICE_WASH() macro if the feature is not supported.
//    #define API221_DEVICE_WASH(motor, wash)

    //! A command to clear any failures associated with the motor or motor-controlled device.
    //! @param motor = The server-based motor index.
    // Comment out or delete the API221_CLEAR_FAILURES() macro if the feature is not supported.
    #define API221_CLEAR_FAILURES(motor)                if(Mode__GetMode() == MODE_NORMAL) { McuFaultManager__ClearError(motor); }

    //! A command to get a specific analog input value.
    //! @param motor = The server-based motor index.
    //! @param chan = The analog input channel whose value is requested.
    //! @return The analog data value as a signed 32-bit value.
    // Comment out or delete the API221_READ_ANALOG_DATA() macro if the feature is not supported.
    #define API221_READ_ANALOG_DATA(motor, chan)        ((Mode__GetMode() == MODE_NORMAL) ? MciSensorsDw__GetAnalog((SRMOTORSWITCH_LOAD_TYPE)motor, (MCISENSORSDW_AI_TYPE)chan) : 0)

    //! A command to get all failures associated with the motor or motor-controlled device.
    //! @param motor = The server-based motor index.
    //! @return The failure flags organized into a single unsigned 32-bit value.
    // Comment out or delete the API221_READ_FAILURE_FLAGS() macro if the feature is not supported.
#define API221_READ_FAILURE_FLAGS(motor)  \
    (uint32)                                                                                                                        \
    (                                                                                                                               \
        (McuFaultManager__GetError((MOTOR_ENUM_TYPE)motor, MCI_ERROR_ANY_ERROR_FOUND)           << API221_FF_ANY_ERROR_FOUND    ) | \
        (McuFaultManager__GetError((MOTOR_ENUM_TYPE)motor, MCI_ERROR_DCBUS_OVER_VOLTAGE)        << API221_FF_DCBUS_OVER_VOLTAGE ) | \
        (McuFaultManager__GetError((MOTOR_ENUM_TYPE)motor, MCI_ERROR_DCBUS_UNDER_VOLTAGE)       << API221_FF_DCBUS_UNDER_VOLTAGE) | \
        (McuFaultManager__GetError((MOTOR_ENUM_TYPE)motor, MCI_ERROR_INVERTER_OVER_TEMP)        << API221_FF_INVERTER_OVER_TEMP ) | \
        (McuFaultManager__GetError((MOTOR_ENUM_TYPE)motor, MCI_ERROR_LOCKED_ROTOR_AT_STARTUP)   << API221_FF_LOCKED_ROTOR       ) | \
        (McuFaultManager__GetError((MOTOR_ENUM_TYPE)motor, MCI_ERROR_LOCKED_ROTOR_IN_RUNNING)   << API221_FF_LOCKED_ROTOR       ) | \
        (McuFaultManager__GetError((MOTOR_ENUM_TYPE)motor, MCI_ERROR_OVER_LOAD)                 << API221_FF_MOTOR_OVERLOADED   ) | \
        (McuFaultManager__GetError((MOTOR_ENUM_TYPE)motor, MCI_ERROR_CURRENT_SENSOR_FAILED)     << API221_FF_ELECTRONIC_FAILED  ) | \
        (McuFaultManager__GetError((MOTOR_ENUM_TYPE)motor, MCI_ERROR_VOLTAGE_SENSOR_FAILED)     << API221_FF_ELECTRONIC_FAILED  ) | \
        (McuFaultManager__GetError((MOTOR_ENUM_TYPE)motor, MCI_ERROR_SW_OVER_CURRENT)           << API221_FF_MOTOR_OVER_CURRENT ) | \
        (McuFaultManager__GetError((MOTOR_ENUM_TYPE)motor, MCI_ERROR_HW_OVER_CURRENT)           << API221_FF_DCBUS_OVER_CURRENT ) | \
        (McuFaultManager__GetError((MOTOR_ENUM_TYPE)motor, MCI_ERROR_UNLOCK_DOOR_SPEED_FAILED)  << API221_FF_SPEED_CHECK_FAILED ) | \
        (McuFaultManager__GetError((MOTOR_ENUM_TYPE)motor, MCI_ERROR_PHASE_LOST)                << API221_FF_PHASE_LOST         ) | \
        (McuFaultManager__GetError((MOTOR_ENUM_TYPE)motor, MCI_ERROR_PWM_SHUTDOWN_FAILED)       << API221_FF_ELECTRONIC_FAILED  ) | \
        (McuFaultManager__GetError((MOTOR_ENUM_TYPE)motor, MCI_ERROR_OBSERVER_FAILURE)          << API221_FF_LOCKED_ROTOR       ) | \
        (McuFaultManager__GetError((MOTOR_ENUM_TYPE)motor, MCU_ERROR_MOTOR_SWITCH_FAILURE)      << API221_FF_ELECTRONIC_FAILED  ) | \
        (McuFaultManager__GetError((MOTOR_ENUM_TYPE)motor, MCU_ERROR_PARAMS_LOAD_FAILURE)       << API221_FF_ELECTRONIC_FAILED  ) \
    )

    //! A command to get the flags that indicate the current state of the motor.
    //! @param motor = The server-based motor index.
    //! @return The status flags organized into a single unsigned 8-bit value.
    #define API221_READ_MOTOR_STATUS(motor) \
		((Mode__GetMode() == MODE_NORMAL) ? (uint8)                                                                                                         \
		(  					                            	                                \
				(McuFaultManager__GetError((MOTOR_ENUM_TYPE)((motor)), (MCU_ERROR_TYPE) MCI_ERROR_ANY_ERROR_FOUND)	<< API221_STS_ANY_ERROR_FOUND   ) | \
		        (CommandManager__IsCurrentLoadStopped((SRMOTORSWITCH_LOAD_TYPE)((motor)))                  		<< API221_STS_IS_MOTOR_STOPPED  ) | \
		        (CommandManager__GetDigital((SRMOTORSWITCH_LOAD_TYPE)((motor)), MCI_DI_REACHED_TARGET_SPEED)   	<< API221_STS_REACHED_TARGET    ) | \
		        (CommandManager__GetDigital((SRMOTORSWITCH_LOAD_TYPE)((motor)), MCI_DI_IDLE)                   	<< API221_STS_IS_IDLE           ) | \
		        (CommandManager__IsCurrentLoadRunning((SRMOTORSWITCH_LOAD_TYPE)((motor)))                  		<< API221_STS_MOTOR_RUNNING     )   \
		) : ((1 << API221_STS_IS_MOTOR_STOPPED) | (1 << API221_STS_IS_IDLE)) )
#endif      // #if (API221_SERVER_FEATURE == ENABLED)


#endif      // API221MOTIONCTRL_PRV_H_

