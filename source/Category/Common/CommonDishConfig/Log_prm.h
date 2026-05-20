/**
 *  @file
 *  @brief      Automatically generated public parameters for the Log module.
 *
 *  @details    This file was automatically generated on 6/20/2024 12:11:11 PM by
 *              LogPreprocessor.exe (v1.3.0)  Copyright © 2013-2017 Whirlpool Corporation.
 *
 *              LogPreprocessor.exe attempts to preserve user settings.
 *              The user should test to make sure that changes to this file are handled as expected.
 *
 *  $Header: Program.cs 1.13 2015/10/30 11:22:11EDT Nelson Ferragut II (FERRANJ) Exp  $
 *
 *  @copyright  Copyright 2012 - $Date: 2015/10/30 11:22:11EDT $  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL.
 */
#ifndef LOG_PRM_H_
#define LOG_PRM_H_

//  --- Include Files -------------------------------------------------------------------------------------------------

// -- This Module --

// -- Other Modules --


//=====================================================================================================================
//  --- Public Parameters ---------------------------------------------------------------------------------------------
//=====================================================================================================================

// -- Compiler Directives --


//---------------------------------------------------------------------------------------------------------------------
/**
 * The LOG_MODULE_ENABLE declaration is used to enable or disable the Log module.
 *
 * Valid settings:
 *
 * ENABLED = Module works as intended. Functions are defined and compiled into the code.
 *
 * DISABLED = The module's public interface is replaced with dummy macros so that the system will
 *          compile. However, none of the functionality is present.
 *
 * The Log.h file shall declare LOG_MODULE_ENABLE as ENABLED if it is missing.
 */
#define LOG_MODULE_ENABLE                           (ENABLED)


//---------------------------------------------------------------------------------------------------------------------
/**
 * The LOG_PEEK_BUFFER_FEATURE declaration is used to enable or disable the Log__PeekBuffer()
 * function.
 *
 * ENABLED = The Log__PeekBuffer() function is defined and available to the application.
 *
 * DISABLED = The Log__PeekBuffer() function is not defined.
 *
 * The Log.h file shall declare LOG_PEEK_BUFFER_FEATURE as DISABLED if it is missing.
 */
#define LOG_PEEK_BUFFER_FEATURE                     (DISABLED)


//---------------------------------------------------------------------------------------------------------------------
/**
 * The LOG_RUN_TIME_FILTERING declaration is used to enable or disable the Log__SetMessageFilter()
 * function.
 *
 * ENABLED = The Log__SetMessageFilter() function is defined and available to the application.
 *          Initial message filters are determined at compile-time through the Log_prva.h file,
 *          but they can be modified at run-time through the Log__SetMessageFilter() function.\
 *          This feature requires an extra byte of RAM for each module that generates Log Messages.
 *
 * DISABLED = The Log__SetMessageFilter() function is not defined. Message filters are determined
 *          at compile-time through the Log_prva.h file.
 *
 * The Log.h file shall declare LOG_RUN_TIME_FILTERING as DISABLED if it is missing.
 */
#define LOG_RUN_TIME_FILTERING                      (DISABLED)


// -- Constant Declarations --

/**
 * The maximum number of Log Messages that the Message Queue can hold.
 * Set this to a value in the range [1..255].
 * The Log module will allocate 5 bytes of RAM for each message that the buffer can hold.
 */
#define LOG_MAX_MESSAGES                            (10)


//=====================================================================================================================
//  --- Public Methods ------------------------------------------------------------------------------------------------
//=====================================================================================================================


//=====================================================================================================================
//  --- Automated Parameters ------------------------------------------------------------------------------------------
//=====================================================================================================================


//---------------------------------------------------------------------------------------------------------------------
/**
 * Automated list of Module Identifiers for all the application modules that generate Log Messages.
 *
 * The LogPreprocessor.exe tool searches all project code for any source files that declare
 * Message Identifiers. The search looks for the pattern below where <NAME> is replaced with the
 * name of the module.
 * <pre>
 *      typedef enum
 *      {
 *          // Log messages enumerated here...
 *      } MODULE_<NAME>_LOG_MESSAGE_ID_TYPE;
 * </pre>
 *
 * For example, if a 'Hello' module declares the MODULE_HELLO_LOG_MESSAGE_ID_TYPE type, then the
 * LogPreprocessor.exe tool will add an enumerated value 'MODULE_HELLO' to the LOG_MODULE_ID_TYPE
 * declared below.
 */
typedef enum LOG_MODULE_ID_ENUM
{
    MODULE_ABSOLUTE_HUMIDITY_LLI             = 0,   // 0x00
    MODULE_ACTIVATE_TASK                     = 1,   // 0x01
    MODULE_AIRLOCK_MONITOR                   = 2,   // 0x02
    MODULE_ALTERNATE                         = 3,   // 0x03
    MODULE_API007APP                         = 4,   // 0x04
    MODULE_API007BULKDATA                    = 5,   // 0x05
    MODULE_API007NVDATA                      = 6,   // 0x06
    MODULE_API010_POLL_VAR                   = 7,   // 0x07
    MODULE_API011APPCTRL                     = 8,   // 0x08
    MODULE_API039_MOTION_CTRL                = 9,   // 0x09
    MODULE_API221_MOTION_CTRL                = 10,  // 0x0A
    MODULE_APPLIANCE_MANAGER                 = 11,  // 0x0B
    MODULE_AUTOSTARTFACTORYCYCLE_MONITOR     = 12,  // 0x0C
    MODULE_BROWNOUT                          = 13,  // 0x0D
    MODULE_CALIBRATION                       = 14,  // 0x0E
    MODULE_CLASS_A_FILL                      = 15,  // 0x0F
    MODULE_CONDITION                         = 16,  // 0x10
    MODULE_CROSSLOADS                        = 17,  // 0x11
    MODULE_DC_LOAD_MONITOR                   = 18,  // 0x12
    MODULE_DIGITALOUTPUTPILOT                = 19,  // 0x13
    MODULE_DOOR_OPENING_SYSTEM_MONITOR       = 20,  // 0x14
    MODULE_DOOR_OPENING_SYSTEM_PULL          = 21,  // 0x15
    MODULE_DOOR_OPENING_SYSTEM_PUSH          = 22,  // 0x16
    MODULE_EMBEDDED_MOTOR_PILOT              = 23,  // 0x17
    MODULE_EQUATION                          = 24,  // 0x18
    MODULE_ERROR_EVENTS                      = 25,  // 0x19
    MODULE_ESTIMATOR                         = 26,  // 0x1A
    MODULE_EXTERNAL_MOTOR_PILOT              = 27,  // 0x1B
    MODULE_FAN_MOTOR_FAULT_MONITOR           = 28,  // 0x1C
    MODULE_FAULT                             = 29,  // 0x1D
    MODULE_FILL                              = 30,  // 0x1E
    MODULE_FILL_VALVE_FAULT_MONITOR          = 31,  // 0x1F
    MODULE_FILTERS                           = 32,  // 0x20
    MODULE_HBL                               = 33,  // 0x21
    MODULE_HCD_MONITOR                       = 34,  // 0x22
    MODULE_HEAT                              = 35,  // 0x23
    MODULE_HEAT_MONITOR                      = 36,  // 0x24
    MODULE_HEATER_FAULT_MONITOR              = 37,  // 0x25
    MODULE_HEATER_SHADOWING                  = 38,  // 0x26
    MODULE_HOTHIGHPOT_MONITOR                = 39,  // 0x27
    MODULE_I2C_INFRARED_LLI                  = 40,  // 0x28
    MODULE_I2C_RHT_SENSOR_LLI                = 41,  // 0x29
    MODULE_I2CPRESSURESENSOR                 = 42,  // 0x2A
    MODULE_INTERPRETER                       = 43,  // 0x2B
    MODULE_JUMPIF                            = 44,  // 0x2C
    MODULE_LITT_FAULT_MONITOR                = 45,  // 0x2D
    MODULE_LITT_MONITOR                      = 46,  // 0x2E
    MODULE_LOADS_CONTROL                     = 47,  // 0x2F
    MODULE_MAGNETRON_PILOT                   = 48,  // 0x30
    MODULE_MAGNETRON_PILOT_MAINS_SAMPLER     = 49,  // 0x31
    MODULE_MAGNETRON_PILOT_RELAY_SYNC        = 50,  // 0x32
    MODULE_MAINTAIN                          = 51,  // 0x33
    MODULE_MODE                              = 52,  // 0x34
    MODULE_MODIFIER                          = 53,  // 0x35
    MODULE_MOISTURE_PREVENTION               = 54,  // 0x36
    MODULE_MOTOR_PILOT                       = 55,  // 0x37
    MODULE_NORMAL_FILL                       = 56,  // 0x38
    MODULE_NVDATA                            = 57,  // 0x39
    MODULE_OWI                               = 58,  // 0x3A
    MODULE_OWI_MONITOR                       = 59,  // 0x3B
    MODULE_OWI_ONE_SHOT                      = 60,  // 0x3C
    MODULE_OWI_VRO_READ                      = 61,  // 0x3D
    MODULE_PARTIALDRAIN                      = 62,  // 0x3E
    MODULE_PILOT_RELAY_FAULT_MONITOR         = 63,  // 0x3F
    MODULE_PLUGGING_MONITOR                  = 64,  // 0x40
    MODULE_PRODUCTINFO                       = 65,  // 0x41
    MODULE_PUMPCONTROL                       = 66,  // 0x42
    MODULE_REGENERATE                        = 67,  // 0x43
    MODULE_REGULATIONS                       = 68,  // 0x44
    MODULE_RINSE_AID_DISPENSE                = 69,  // 0x45
    MODULE_RINSE_AID_MONITOR                 = 70,  // 0x46
    MODULE_SALT_SENSING_MONITOR              = 71,  // 0x47
    MODULE_SANITIZATION                      = 72,  // 0x48
    MODULE_SELECTOR                          = 73,  // 0x49
    MODULE_SENSEDDRAIN                       = 74,  // 0x4A
    MODULE_SETLOADQUEUE                      = 75,  // 0x4B
    MODULE_SETTINGFILE                       = 76,  // 0x4C
    MODULE_SETVARIABLE                       = 77,  // 0x4D
    MODULE_SFVERSIONCHECK                    = 78,  // 0x4E
    MODULE_SREXCEPTION                       = 79,  // 0x4F
    MODULE_SRI2CPRESSURESENSOR               = 80,  // 0x50
    MODULE_SSDRAIN_MOTOR_FAULT_MONITOR       = 81,  // 0x51
    MODULE_STABILITY_CONTROL                 = 82,  // 0x52
    MODULE_STATISTICS                        = 83,  // 0x53
    MODULE_STATUS                            = 84,  // 0x54
    MODULE_STATUSLED                         = 85,  // 0x55
    MODULE_SUBCYCLE                          = 86,  // 0x56
    MODULE_SUPERVISOR                        = 87,  // 0x57
    MODULE_SYSTEMTIMERS                      = 88,  // 0x58
    MODULE_TANK_DRAIN                        = 89,  // 0x59
    MODULE_TANK_FILL                         = 90,  // 0x5A
    MODULE_THERMISTOR_FAULT_MONITOR          = 91,  // 0x5B
    MODULE_TRIAC_SHORTED_DRAIN_FAULT_MONITOR = 92,  // 0x5C
    MODULE_TRIACMCI                          = 93,  // 0x5D
    MODULE_VARIABLE                          = 94,  // 0x5E
    MODULE_VOLTAGE_RANGE                     = 95,  // 0x5F
    MODULE_VSDRAIN_MOTOR_FAULT_MONITOR       = 96,  // 0x60
    MODULE_VWI                               = 97,  // 0x61
    MODULE_VWI_MONITOR                       = 98,  // 0x62
    MODULE_WASH_MOTOR_FAULT_MONITOR          = 99,  // 0x63
    MODULE_ZEROCROSS                         = 100, // 0x64

    //! Number of modules that can add Log Messages to the Message Queue.
    NUMBER_OF_MODULES                        = 101
} LOG_MODULE_ID_TYPE;


//---------------------------------------------------------------------------------------------------------------------
/**
 * Automated list of unique identifiers for all application specific Log Messages from all modules.
 *
 * The LogPreprocessor.exe tool searches the code for any source files that declare log messages.
 * Every enumerated message from every module is assigned a unique identifier based on the
 * Module Identifier and the Message Identifier.
 *
 * The debugger will then display the enumeration text instead of the decimal value, making
 * viewing the Log messages much easier during debugging.
 */
typedef enum LOG_MODULE_MESSAGE_ID_ENUM
{
    MODULE_ABSOLUTE_HUMIDITY_LLI_CONFIGURE_ENABLE_PIN_FAILED                        = 1,     // 0x0001
    MODULE_ABSOLUTE_HUMIDITY_LLI_CONFIGURE_FEEDBACK_PIN_FAILED                      = 2,     // 0x0002
    MODULE_ABSOLUTE_HUMIDITY_LLI_CONFIGURE_PWM_PIN_FAILED                           = 3,     // 0x0003
    MODULE_ABSOLUTE_HUMIDITY_LLI_CONFIGURE_PWM_FAILED                               = 4,     // 0x0004
    MODULE_ABSOLUTE_HUMIDITY_LLI_HUMIDITY_SENSOR_ERROR_PRESENT_IN_UNBALANCED        = 5,     // 0x0005
    MODULE_ABSOLUTE_HUMIDITY_LLI_HUMIDITY_SENSOR_ERROR_PRESENT_IN_BALANCED          = 6,     // 0x0006
    MODULE_ABSOLUTE_HUMIDITY_LLI_HUMIDITY_SENSOR_ERROR_CANCEL                       = 7,     // 0x0007
    MODULE_ACTIVATE_TASK_INVALID_PROCESS_CONTROL                                    = 257,   // 0x0101
    MODULE_ACTIVATE_TASK_INVALID_PROCESS_PARAMETERS                                 = 258,   // 0x0102
    MODULE_ACTIVATE_TASK_INVALID_TASK_MANIPULATION_PARAMETER                        = 259,   // 0x0103
    MODULE_ACTIVATE_TASK_NON_EXISTENT_TASK                                          = 260,   // 0x0104
    MODULE_AIRLOCK_MONITOR_ERROR_LOADING_PARAMETERS                                 = 513,   // 0x0201
    MODULE_ALTERNATE_ERROR_PROCESS_CONTROL                                          = 769,   // 0x0301
    MODULE_ALTERNATE_ERROR_LOADING_PARAMETERS                                       = 770,   // 0x0302
    MODULE_ALTERNATE_ERROR_WAIT_STOPPED                                             = 771,   // 0x0303
    MODULE_ALTERNATE_ERROR_WAIT_STOPPED_MAX_ATTEMPS                                 = 772,   // 0x0304
    MODULE_ALTERNATE_ERROR_WAIT_STATUS                                              = 773,   // 0x0305
    MODULE_ALTERNATE_ERROR_WAIT_STATUS_MAX_ATTEMPS                                  = 774,   // 0x0306
    MODULE_ALTERNATE_ERROR_MCU_RESET                                                = 775,   // 0x0307
    MODULE_API007APP_INVALID_CRC_FAILED                                             = 1025,  // 0x0401
    MODULE_API007BULKDATA_MESSAGE_NONE                                              = 1280,  // 0x0500
    MODULE_API007NVDATA_ERROR_INSUFFECIENT_API007NVDATA_CLIENT_NUM_BLOCKS           = 1536,  // 0x0600
    MODULE_API007NVDATA_ERROR_UNABLE_TO_ALLOCATE_CLAIMED_SIZE_IN_SERVER             = 1537,  // 0x0601
    MODULE_API007NVDATA_ERROR_SERVER_NOT_SENDING_FEEDBACK                           = 1538,  // 0x0602
    MODULE_API010_POLL_VAR_TOO_MUCH_DATA                                            = 1793,  // 0x0701
    MODULE_API011APPCTRL_TO_MANY_CONSECUTIVE_REGULATIONS_SETS                       = 2048,  // 0x0800
    MODULE_API011APPCTRL_TO_MANY_CONSECUTIVE_REGULATIONS_REQUESTS                   = 2049,  // 0x0801
    MODULE_API011APPCTRL_TO_MANY_CONSECUTIVE_STATUS_REQUESTS                        = 2050,  // 0x0802
    MODULE_API039_MOTION_CTRL_COMMAND_MESSAGE_NOT_HANDLED                           = 2305,  // 0x0901
    MODULE_API039_MOTION_CTRL_FEEDBACK_MESSAGE_NOT_HANDLED                          = 2306,  // 0x0902
    MODULE_API039_MOTION_CTRL_TOO_MANY_CALCULATED_RESULTS                           = 2307,  // 0x0903
    MODULE_API221_MOTION_CTRL_MOTOR_STOPPED_DUE_TO_TIMEOUT                          = 2561,  // 0x0A01
    MODULE_API221_MOTION_CTRL_MOTOR_REJECTED_STOP_FROM_TIMEOUT                      = 2562,  // 0x0A02
    MODULE_API221_MOTION_CTRL_PERIODIC_PUBLICATION_FAILED                           = 2563,  // 0x0A03
    MODULE_API221_MOTION_CTRL_FEEDBACK_OPCODE_NOT_SUPPORTED                         = 2564,  // 0x0A04
    MODULE_API221_MOTION_CTRL_ADD_CHANS_INVALID_PARAMS                              = 2565,  // 0x0A05
    MODULE_API221_MOTION_CTRL_CLEAR_FAILURES_INVALID_PARAMS                         = 2566,  // 0x0A06
    MODULE_API221_MOTION_CTRL_MOTION_INVALID_PARAMS                                 = 2567,  // 0x0A07
    MODULE_API221_MOTION_CTRL_PULSE_INVALID_PARAMS                                  = 2568,  // 0x0A08
    MODULE_API221_MOTION_CTRL_PULSE_INVALID_COMMAND                                 = 2569,  // 0x0A09
    MODULE_API221_MOTION_CTRL_ROTATE_INVALID_PARAMS                                 = 2570,  // 0x0A0A
    MODULE_API221_MOTION_CTRL_RUN_INVALID_PARAMS                                    = 2571,  // 0x0A0B
    MODULE_API221_MOTION_CTRL_STOP_INVALID_PARAMS                                   = 2572,  // 0x0A0C
    MODULE_API221_MOTION_CTRL_WASH_INVALID_PARAMS                                   = 2573,  // 0x0A0D
    MODULE_API221_MOTION_CTRL_GET_DATA_INVALID_PARAMS                               = 2574,  // 0x0A0E
    MODULE_API221_MOTION_CTRL_GET_SYNC_DATA_INVALID_PARAMS                          = 2575,  // 0x0A0F
    MODULE_API221_MOTION_CTRL_IS_MOTOR_PRESENT_INVALID_PARAMS                       = 2576,  // 0x0A10
    MODULE_API221_MOTION_CTRL_DEPRECATED_KEEP_RUNNING_API                           = 2577,  // 0x0A11
    MODULE_API221_MOTION_CTRL_REMOVE_CHANS_INVALID_PARAMS                           = 2578,  // 0x0A12
    MODULE_API221_MOTION_CTRL_REQ_ANALOG_DATA_INVALID_PARAMS                        = 2579,  // 0x0A13
    MODULE_API221_MOTION_CTRL_REQ_FAILURES_INVALID_PARAMS                           = 2580,  // 0x0A14
    MODULE_API221_MOTION_CTRL_REQ_PER_DATA_STATUS_INVALID_PARAMS                    = 2581,  // 0x0A15
    MODULE_API221_MOTION_CTRL_REQ_STATUS_INVALID_PARAMS                             = 2582,  // 0x0A16
    MODULE_API221_MOTION_CTRL_SET_PERIOD_INVALID_PARAMS                             = 2583,  // 0x0A17
    MODULE_APPLIANCE_MANAGER_MAX_TIMEOUT_REACHED                                    = 2817,  // 0x0B01
    MODULE_AUTOSTARTFACTORYCYCLE_MONITOR_ERROR_LOADING_PARAMETERS                   = 3073,  // 0x0C01
    MODULE_AUTOSTARTFACTORYCYCLE_MONITOR_ERROR_READING_SELECTOR_DATA                = 3074,  // 0x0C02
    MODULE_BROWNOUT_BROWNOUT_STABLE_POWER_DETECTED                                  = 3329,  // 0x0D01
    MODULE_BROWNOUT_BROWNOUT_EVENT_DETECTED                                         = 3330,  // 0x0D02
    MODULE_CALIBRATION_IMPROPER_BUFFER_SIZE                                         = 3585,  // 0x0E01
    MODULE_CLASS_A_FILL_ERROR_LOADING_PARAMETERS                                    = 3841,  // 0x0F01
    MODULE_CONDITION_EVAL_ERROR                                                     = 4096,  // 0x1000
    MODULE_CONDITION_LOAD_CONDITION_TABLE                                           = 4097,  // 0x1001
    MODULE_CONDITION_LOAD_VARIABLE_ERROR                                            = 4098,  // 0x1002
    MODULE_CONDITION_LOAD_VARIABLE_AS_OPERAND_ERROR                                 = 4099,  // 0x1003
    MODULE_CONDITION_OPERAND_ERROR                                                  = 4100,  // 0x1004
    MODULE_CONDITION_OPERATOR_ERROR                                                 = 4101,  // 0x1005
    MODULE_CROSSLOADS_NUM_OF_SETTING_CROSSLOADS_EXCEEDEDS_MAX_NUM                   = 4352,  // 0x1100
    MODULE_CROSSLOADS_INVALID_CROSSLOAD_HANDLER                                     = 4353,  // 0x1101
    MODULE_DC_LOAD_MONITOR_ERROR_MISSING_COMPONENTS                                 = 4609,  // 0x1201
    MODULE_DC_LOAD_MONITOR_ERROR_MISSING_PARAMETERS                                 = 4610,  // 0x1202
    MODULE_DIGITALOUTPUTPILOT_INVALID_VIRTUAL_PIN                                   = 4864,  // 0x1300
    MODULE_DOOR_OPENING_SYSTEM_MONITOR_ERROR_MISSING_PARAMETERS                     = 5121,  // 0x1401
    MODULE_DOOR_OPENING_SYSTEM_PULL_ERROR_MISSING_PARAMETERS                        = 5377,  // 0x1501
    MODULE_DOOR_OPENING_SYSTEM_PUSH_ERROR_MISSING_PARAMETERS                        = 5633,  // 0x1601
    MODULE_EMBEDDED_MOTOR_PILOT_INVALID_MOTOR_REQUEST                               = 5889,  // 0x1701
    MODULE_EMBEDDED_MOTOR_PILOT_INVALID_SIMPLE_COMMAND                              = 5890,  // 0x1702
    MODULE_EMBEDDED_MOTOR_PILOT_DETECTED_DISCONNECTED_MOTOR_NODE                    = 5891,  // 0x1703
    MODULE_EQUATION_EQ_NO_ERROR                                                     = 6144,  // 0x1800
    MODULE_EQUATION_EQ_INVALID_SF_EQUATION                                          = 6145,  // 0x1801
    MODULE_EQUATION_EQ_UNSUPPORTED_EQUATION_ELEMENT                                 = 6146,  // 0x1802
    MODULE_EQUATION_EQ_UNBALANCED_EQUATION                                          = 6147,  // 0x1803
    MODULE_EQUATION_EQ_STACK_UNDERFLOW                                              = 6148,  // 0x1804
    MODULE_EQUATION_EQ_STACK_OVERFLOW                                               = 6149,  // 0x1805
    MODULE_EQUATION_EQ_ARITHMETIC_OVERFLOW                                          = 6150,  // 0x1806
    MODULE_EQUATION_EQ_DIVIDE_BY_ZERO                                               = 6151,  // 0x1807
    MODULE_EQUATION_EQ_INVALID_VARIABLE                                             = 6152,  // 0x1808
    MODULE_EQUATION_EQ_MAP_INVALID_SF_LOOK_UP_TABLE                                 = 6160,  // 0x1810
    MODULE_EQUATION_EQ_MAP_INVALID_INPUT_MIN_MAX                                    = 6161,  // 0x1811
    MODULE_EQUATION_EQ_MAP_INVALID_SF_INPUT_LIST                                    = 6162,  // 0x1812
    MODULE_EQUATION_EQ_MAP_INVALID_SF_OUTPUT_LIST                                   = 6163,  // 0x1813
    MODULE_EQUATION_EQ_MAP_OUTPUT_LIST_WRONG_SIZE                                   = 6164,  // 0x1814
    MODULE_ERROR_EVENTS_REGISTER_INVALID_OBSERVER_FAILED                            = 6400,  // 0x1900
    MODULE_ERROR_EVENTS_UNREGISTER_INVALID_OBSERVER_FAILED                          = 6401,  // 0x1901
    MODULE_ERROR_EVENTS_NOTIFY_INVALID_ERROR_EVENT_FAILED                           = 6402,  // 0x1902
    MODULE_ERROR_EVENTS_REQUEST_INVALID_ERROR_EVENT_DATA                            = 6403,  // 0x1903
    MODULE_ESTIMATOR_FIRST_STATEMENT_OUT_OF_RANGE                                   = 6657,  // 0x1A01
    MODULE_ESTIMATOR_ERROR_READING_SELECTOR_DATA                                    = 6658,  // 0x1A02
    MODULE_ESTIMATOR_CANCELLED_DUE_TO_TOO_MUCH_TIME                                 = 6659,  // 0x1A03
    MODULE_ESTIMATOR_CANCELLED_DUE_TO_PROBABLE_INFINITE_LOOP                        = 6660,  // 0x1A04
    MODULE_EXTERNAL_MOTOR_PILOT_INVALID_MOTOR_REQUEST                               = 6913,  // 0x1B01
    MODULE_EXTERNAL_MOTOR_PILOT_DETECTED_DISCONNECTED_MOTOR_NODE                    = 6914,  // 0x1B02
    MODULE_FAN_MOTOR_FAULT_MONITOR_ERROR_MISSING_COMPONENTS                         = 7169,  // 0x1C01
    MODULE_FAN_MOTOR_FAULT_MONITOR_ERROR_MISSING_PARAMETERS                         = 7170,  // 0x1C02
    MODULE_FAULT_IGNORED_DEFINED_FAULT                                              = 7424,  // 0x1D00
    MODULE_FAULT_REQUESTED_MISSING_FAULT_INFO                                       = 7425,  // 0x1D01
    MODULE_FAULT_SF_MISSING_SPECIFIC_DATA_FAULT_DATA                                = 7426,  // 0x1D02
    MODULE_FAULT_MISSING_SORTED_FAULT_LIST                                          = 7427,  // 0x1D03
    MODULE_FILL_PROCESS_CONTROL_IS_NULL                                             = 7681,  // 0x1E01
    MODULE_FILL_PROCESS_CONTROL_PARAMS_EXCEED_LIMITS                                = 7682,  // 0x1E02
    MODULE_FILL_ERROR_INCONSISTENT_AVERAGE_DATA                                     = 7683,  // 0x1E03
    MODULE_FILL_VALVE_FAULT_MONITOR_ERROR_LOADING_PARAMETERS                        = 7937,  // 0x1F01
    MODULE_FILTERS_UNSUPPORTED_FILTER_TYPE                                          = 8193,  // 0x2001
    MODULE_HBL_INVALID_GI_HANDLER_INDEX                                             = 8448,  // 0x2100
    MODULE_HBL_INVALID_LLI_HANDLER_INDEX                                            = 8449,  // 0x2101
    MODULE_HBL_INVALID_LOAD_HANDLER_INDEX                                           = 8450,  // 0x2102
    MODULE_HBL_INVALID_PILOT_HANDLER_INDEX                                          = 8451,  // 0x2103
    MODULE_HBL_GI_ALLOCATION_FAILED                                                 = 8452,  // 0x2104
    MODULE_HBL_GI_INSTANCE_INITIALIZATION_FAILED                                    = 8453,  // 0x2105
    MODULE_HBL_LLI_ALLOCATION_FAILED                                                = 8454,  // 0x2106
    MODULE_HBL_LLI_INSTANCE_INITIALIZATION_FAILED                                   = 8455,  // 0x2107
    MODULE_HBL_LLI_INPUTCAPTURE_ALLOCATION_FAILED                                   = 8456,  // 0x2108
    MODULE_HBL_LOAD_ALLOCATION_FAILED                                               = 8457,  // 0x2109
    MODULE_HBL_LOAD_INSTANCE_INITIALIZATION_FAILED                                  = 8458,  // 0x210A
    MODULE_HBL_LOAD_OUTPUTCOMPARE_ALLOCATION_FAILED                                 = 8459,  // 0x210B
    MODULE_HBL_NUM_OF_SETTING_GIS_EXCEEDEDS_HBL_MAX_NUM_GENERICINPUT                = 8460,  // 0x210C
    MODULE_HBL_NUM_OF_SETTING_LLIS_EXCEEDEDS_HBL_MAX_NUM_LOWLEVELINPUT              = 8461,  // 0x210D
    MODULE_HBL_NUM_OF_SETTING_LOADS_EXCEEDEDS_HBL_MAX_NUM_LOADS                     = 8462,  // 0x210E
    MODULE_HBL_PILOT_ALLOCATION_FAILED                                              = 8463,  // 0x210F
    MODULE_HBL_PILOT_INSTANCE_INITIALIZATION_FAILED                                 = 8464,  // 0x2110
    MODULE_HBL_LOAD_DIRECT_HANDLER_REMAP                                            = 8465,  // 0x2111
    MODULE_HCD_MONITOR_ERROR_LOADING_PARAMETERS                                     = 8705,  // 0x2201
    MODULE_HCD_MONITOR_ERROR_MISSING_PARAMETERS                                     = 8706,  // 0x2202
    MODULE_HEAT_ERROR_PROCESS_CONTROL                                               = 8961,  // 0x2301
    MODULE_HEAT_ERROR_LOADING_PARAMETERS                                            = 8962,  // 0x2302
    MODULE_HEAT_MONITOR_ERROR_LOADING_PARAMETERS                                    = 9217,  // 0x2401
    MODULE_HEATER_FAULT_MONITOR_ERROR_MISSING_COMPONENTS                            = 9473,  // 0x2501
    MODULE_HEATER_FAULT_MONITOR_ERROR_MISSING_PARAMETERS                            = 9474,  // 0x2502
    MODULE_HEATER_SHADOWING_ERROR_MISSING_COMPONENTS                                = 9729,  // 0x2601
    MODULE_HEATER_SHADOWING_ERROR_MISSING_PARAMETERS                                = 9730,  // 0x2602
    MODULE_HOTHIGHPOT_MONITOR_ERROR_LOADING_PARAMETERS                              = 9985,  // 0x2701
    MODULE_I2C_INFRARED_LLI_ERROR_COMMUNICATION                                     = 10241, // 0x2801
    MODULE_I2C_INFRARED_LLI_ERROR_DATA_STUCK                                        = 10242, // 0x2802
    MODULE_I2C_RHT_SENSOR_LLI_ERROR_COMMUNICATION                                   = 10497, // 0x2901
    MODULE_I2C_RHT_SENSOR_LLI_ERROR_DATA_STUCK                                      = 10498, // 0x2902
    MODULE_I2CPRESSURESENSOR_ERROR_COMMUNICATION                                    = 10753, // 0x2A01
    MODULE_I2CPRESSURESENSOR_ERROR_DATA_STUCK                                       = 10754, // 0x2A02
    MODULE_INTERPRETER_COMPARTMENT_OUT_OF_RANGE                                     = 11009, // 0x2B01
    MODULE_INTERPRETER_PROCESS_FUNCTION_NULL                                        = 11010, // 0x2B02
    MODULE_INTERPRETER_NOP_PROCESS                                                  = 11011, // 0x2B03
    MODULE_INTERPRETER_FIRST_STATEMENT_OUT_OF_RANGE                                 = 11012, // 0x2B04
    MODULE_INTERPRETER_NULL_POINTER                                                 = 11013, // 0x2B05
    MODULE_INTERPRETER_INVALID_SET_STATE_FLAG                                       = 11014, // 0x2B06
    MODULE_INTERPRETER_INVALID_END_SUB_CYCLE                                        = 11015, // 0x2B07
    MODULE_INTERPRETER_INVALID_COMPLETION_CODE                                      = 11016, // 0x2B08
    MODULE_INTERPRETER_SF_PTR_SUB_CYCLE_FAIL                                        = 11017, // 0x2B09
    MODULE_INTERPRETER_JUMP_OCCURRED                                                = 11018, // 0x2B0A
    MODULE_INTERPRETER_STARTED_NEW_STEP                                             = 11019, // 0x2B0B
    MODULE_INTERPRETER_STARTED_NEW_PHASE                                            = 11020, // 0x2B0C
    MODULE_INTERPRETER_JUMP_TO_CYCLE_OCCURRED                                       = 11021, // 0x2B0D
    MODULE_INTERPRETER_SUB_CYCLE_COMPLETION_INVALID_PHASE                           = 11022, // 0x2B0E
    MODULE_JUMPIF_INVALID_PROCESS_CONTROL                                           = 11265, // 0x2C01
    MODULE_JUMPIF_INVALID_PROCESS_PARAMETERS                                        = 11266, // 0x2C02
    MODULE_JUMPIF_NO_TARGET_AVAILABLE                                               = 11267, // 0x2C03
    MODULE_JUMPIF_TARGET_STATEMENT_OUT_OF_RANGE                                     = 11268, // 0x2C04
    MODULE_JUMPIF_TARGET_PHASE_OUT_OF_RANGE                                         = 11269, // 0x2C05
    MODULE_JUMPIF_TARGET_CYCLE_OUT_OF_RANGE                                         = 11270, // 0x2C06
    MODULE_JUMPIF_GESE_SHOULD_USE_NEG_128                                           = 11271, // 0x2C07
    MODULE_JUMPIF_CPS_NULL_REFERENCE                                                = 11272, // 0x2C08
    MODULE_LITT_FAULT_MONITOR_ERROR_MISSING_COMPONENTS                              = 11521, // 0x2D01
    MODULE_LITT_MONITOR_ERROR_LOADING_PARAMETERS                                    = 11777, // 0x2E01
    MODULE_LOADS_CONTROL_PROCESS_CONTROL_IS_NULL                                    = 12033, // 0x2F01
    MODULE_LOADS_CONTROL_PROCESS_CONTROL_PARAMS_EXCEED_LIMITS                       = 12034, // 0x2F02
    MODULE_LOADS_CONTROL_SF_BAD_DISPLACEMENT                                        = 12035, // 0x2F03
    MODULE_LOADS_CONTROL_SF_BAD_LOADS_DEFINITION                                    = 12036, // 0x2F04
    MODULE_LOADS_CONTROL_SF_PULSE_TIMES_MISSING                                     = 12037, // 0x2F05
    MODULE_LOADS_CONTROL_SF_BAD_ANALOG_CONFIG_DEFINITION                            = 12038, // 0x2F06
    MODULE_LOADS_CONTROL_TRACE_STATE                                                = 12160, // 0x2F80
    MODULE_MAGNETRON_PILOT_INVALID_REQUEST_VALUE                                    = 12289, // 0x3001
    MODULE_MAGNETRON_PILOT_INVALID_PILOT_PARAMETER_VERSION                          = 12290, // 0x3002
    MODULE_MAGNETRON_PILOT_REQUEST_REJECT_DUE_TO_TURBO_FEATURE_DISABLE              = 12291, // 0x3003
    MODULE_MAGNETRON_PILOT_NOT_ALLOW_TO_CHANGE_STATE_FROM_ON_TO_TURBO               = 12292, // 0x3004
    MODULE_MAGNETRON_PILOT_DOOR_GI_IS_NOT_CONFIGURED_CORRECTLY                      = 12293, // 0x3005
    MODULE_MAGNETRON_PILOT_INVALID_PILOT_PARAMETER_LENGTH                           = 12294, // 0x3006
    MODULE_MAGNETRON_PILOT_MAINS_SAMPLER_MAINS_SIGNAL_FOUND                         = 12545, // 0x3101
    MODULE_MAGNETRON_PILOT_MAINS_SAMPLER_MAINS_SIGNAL_EARLY_WARNING                 = 12546, // 0x3102
    MODULE_MAGNETRON_PILOT_MAINS_SAMPLER_MAINS_SIGNAL_LOST                          = 12547, // 0x3103
    MODULE_MAGNETRON_PILOT_RELAY_SYNC_MW_RELAY_ON_DELAY_EXCEED_LIMITATION           = 12801, // 0x3201
    MODULE_MAGNETRON_PILOT_RELAY_SYNC_MW_RELAY_OFF_DELAY_EXCEED_LIMITATION          = 12802, // 0x3202
    MODULE_MAGNETRON_PILOT_RELAY_SYNC_MW_RELAY_ERROR_PRESENT                        = 12803, // 0x3203
    MODULE_MAGNETRON_PILOT_RELAY_SYNC_MW_RELAY_ERROR_CANCEL                         = 12804, // 0x3204
    MODULE_MAINTAIN_INVALID_PROCESS_CONTROL                                         = 13057, // 0x3301
    MODULE_MAINTAIN_INVALID_PROCESS_PARAMETERS                                      = 13058, // 0x3302
    MODULE_MAINTAIN_INVALID_NON_VOLATILE_VALUES_RECOVERED                           = 13059, // 0x3303
    MODULE_MODE_INVALID_SYSTEM_TIMER                                                = 13312, // 0x3400
    MODULE_MODIFIER_CANNOT_LOAD_PARAMETERS                                          = 13569, // 0x3501
    MODULE_MODIFIER_INVALID_OVERALL_OPERATION                                       = 13570, // 0x3502
    MODULE_MODIFIER_INVALID_DTV_OPTION                                              = 13571, // 0x3503
    MODULE_MODIFIER_CONVERT_STATUS_FAILED                                           = 13572, // 0x3504
    MODULE_MODIFIER_MISSING_TABLE_DATA                                              = 13573, // 0x3505
    MODULE_MODIFIER_NO_32BIT_TABLE_SUPPORT_AVAILABLE                                = 13574, // 0x3506
    MODULE_MODIFIER_CANNOT_GET_VARIABLE_VALUE                                       = 13575, // 0x3507
    MODULE_MODIFIER_INVALID_ACTION                                                  = 13576, // 0x3508
    MODULE_MODIFIER_DATATYPE_NOT_SUPPORTED                                          = 13577, // 0x3509
    MODULE_MOISTURE_PREVENTION_ERROR_LOADING_PARAMETERS                             = 13825, // 0x3601
    MODULE_MOTOR_PILOT_MOTOR_COMMAND_TOO_BIG                                        = 14081, // 0x3701
    MODULE_NORMAL_FILL_ERROR_LOADING_PARAMETERS                                     = 14337, // 0x3801
    MODULE_NVDATA_INSUFFICIENT_APPLIENCE_OR_STATISTICS_NONVOLATILE_MEMORY_ALLOCATED = 14592, // 0x3900
    MODULE_NVDATA_INSUFFICIENT_STATIC_NONVOLATILE_MEMORY_ALLOCATED                  = 14593, // 0x3901
    MODULE_OWI_PROCESS_CONTROL_IS_NULL                                              = 14849, // 0x3A01
    MODULE_OWI_PROCESS_CONTROL_PARAMS_EXCEED_LIMITS                                 = 14850, // 0x3A02
    MODULE_OWI_MONITOR_ERROR_PROCESS_CONTROL                                        = 15105, // 0x3B01
    MODULE_OWI_MONITOR_ERROR_LOADING_PARAMETERS                                     = 15106, // 0x3B02
    MODULE_OWI_ONE_SHOT_ERROR_PROCESS_CONTROL                                       = 15361, // 0x3C01
    MODULE_OWI_ONE_SHOT_ERROR_LOADING_PARAMETERS                                    = 15362, // 0x3C02
    MODULE_OWI_VRO_READ_INVALID_PROCESS_CONTROL                                     = 15617, // 0x3D01
    MODULE_OWI_VRO_READ_ERROR_MISSING_PROCESS_PARAMETERS                            = 15618, // 0x3D02
    MODULE_OWI_VRO_READ_ERROR_MISSING_MACHINE_CONFIG_PARAMETERS                     = 15619, // 0x3D03
    MODULE_OWI_VRO_READ_ERROR_INCONSISTENT_PARAMETER_VALUE                          = 15620, // 0x3D04
    MODULE_OWI_VRO_READ_ERROR_INCONSISTENT_AVERAGE_DATA                             = 15621, // 0x3D05
    MODULE_PARTIALDRAIN_PARTIALDRAIN_ERROR_PROCESS_CONTROL                          = 15873, // 0x3E01
    MODULE_PARTIALDRAIN_PARTIALDRAIN_ERROR_PROCESS_PARAMETERS                       = 15874, // 0x3E02
    MODULE_PARTIALDRAIN_PARTIALDRAIN_ERROR_MOTOR_INVALID                            = 15875, // 0x3E03
    MODULE_PILOT_RELAY_FAULT_MONITOR_ERROR_MISSING_COMPONENTS                       = 16129, // 0x3F01
    MODULE_PLUGGING_MONITOR_ERROR_LOADING_PARAMETERS                                = 16385, // 0x4001
    MODULE_PRODUCTINFO_INVALID_PROJECT_DATA                                         = 16640, // 0x4100
    MODULE_PRODUCTINFO_INVALID_BOARD                                                = 16641, // 0x4101
    MODULE_PRODUCTINFO_INVALID_PROJECT                                              = 16642, // 0x4102
    MODULE_PUMPCONTROL_ERROR_PROCESS_CONTROL                                        = 16897, // 0x4201
    MODULE_PUMPCONTROL_ERROR_LOADING_PARAMETERS                                     = 16898, // 0x4202
    MODULE_PUMPCONTROL_ERROR_WAIT_STOPPED                                           = 16899, // 0x4203
    MODULE_PUMPCONTROL_ERROR_WAIT_STOPPED_MAX_ATTEMPS                               = 16900, // 0x4204
    MODULE_PUMPCONTROL_ERROR_WAIT_STATUS                                            = 16901, // 0x4205
    MODULE_PUMPCONTROL_ERROR_WAIT_STATUS_MAX_ATTEMPS                                = 16902, // 0x4206
    MODULE_PUMPCONTROL_ERROR_MCU_RESET                                              = 16903, // 0x4207
    MODULE_REGENERATE_INVALID_PROCESS_CONTROL                                       = 17153, // 0x4301
    MODULE_REGENERATE_ERROR_MISSING_PROCESS_PARAMETERS                              = 17154, // 0x4302
    MODULE_REGENERATE_ERROR_MISSING_WATER_SOFTENER_PARAMETERS                       = 17155, // 0x4303
    MODULE_REGULATIONS_GI_POSITION_AND_TYPE_DOES_NOT_EXIST                          = 17408, // 0x4400
    MODULE_REGULATIONS_POSITION_OUT_OF_RANGE                                        = 17409, // 0x4401
    MODULE_REGULATIONS_TOO_MANY_REGULATIONS_DEFINED                                 = 17410, // 0x4402
    MODULE_REGULATIONS_INDEX_OUT_OF_RANGE                                           = 17411, // 0x4403
    MODULE_REGULATIONS_CONFIG_NOT_FOUND                                             = 17412, // 0x4404
    MODULE_RINSE_AID_DISPENSE_ERROR_PROCESS_CONTROL                                 = 17665, // 0x4501
    MODULE_RINSE_AID_DISPENSE_ERROR_LOADING_PARAMETERS                              = 17666, // 0x4502
    MODULE_RINSE_AID_MONITOR_ERROR_LOADING_PARAMETERS                               = 17921, // 0x4601
    MODULE_SALT_SENSING_MONITOR_ERROR_MISSING_PARAMETERS                            = 18177, // 0x4701
    MODULE_SANITIZATION_ERROR_LOADING_PARAMETERS                                    = 18433, // 0x4801
    MODULE_SELECTOR_NUMBER_OF_CYCLES_OUT_OF_RANGE                                   = 18689, // 0x4901
    MODULE_SELECTOR_SF_PTR_CROSS_PRODUCT_CONFIG_FAIL                                = 18690, // 0x4902
    MODULE_SELECTOR_SELECTOR_DATA_OVERFLOW                                          = 18691, // 0x4903
    MODULE_SELECTOR_CYCLE_OUT_OF_RANGE                                              = 18692, // 0x4904
    MODULE_SELECTOR_PHASE_OUT_OF_RANGE                                              = 18693, // 0x4905
    MODULE_SELECTOR_SF_PHASE_DATA                                                   = 18695, // 0x4907
    MODULE_SELECTOR_SF_HI_STATEMENTS                                                = 18696, // 0x4908
    MODULE_SELECTOR_SF_LO_STATEMENTS                                                = 18697, // 0x4909
    MODULE_SELECTOR_SF_PROGRAM_HEADING_TARGET_FAIL                                  = 18698, // 0x490A
    MODULE_SELECTOR_SF_PROGRAM_HEADING_ITEM_SIZE                                    = 18699, // 0x490B
    MODULE_SELECTOR_CYCLE_NOT_FOUND                                                 = 18700, // 0x490C
    MODULE_SENSEDDRAIN_SENSEDDRAIN_ERROR_PROCESS_CONTROL                            = 18945, // 0x4A01
    MODULE_SENSEDDRAIN_SENSEDDRAIN_ERROR_PROCESS_PARAMETERS                         = 18946, // 0x4A02
    MODULE_SENSEDDRAIN_SENSEDDRAIN_ERROR_MOTOR_INVALID                              = 18947, // 0x4A03
    MODULE_SENSEDDRAIN_SENSEDDRAIN_ERROR_PARTIALDRAIN_PARAMETERS                    = 18948, // 0x4A04
    MODULE_SETLOADQUEUE_QUEUE_DATA_SIZE_TOO_SMALL                                   = 19200, // 0x4B00
    MODULE_SETTINGFILE_UNHANDLED_SECTION_ENDIANNESS                                 = 19456, // 0x4C00
    MODULE_SETTINGFILE_UNHANDLED_HARDCODED_ENDIANNESS                               = 19457, // 0x4C01
    MODULE_SETVARIABLE_INVALID_PROCESS_CONTROL                                      = 19712, // 0x4D00
    MODULE_SETVARIABLE_INVALID_PROCESS_PARAMETERS                                   = 19713, // 0x4D01
    MODULE_SETVARIABLE_INVALID_PROCESS_OPTION                                       = 19714, // 0x4D02
    MODULE_SETVARIABLE_INVALID_SETTINGFILE_PARAMETERS                               = 19715, // 0x4D03
    MODULE_SETVARIABLE_INVALID_VARIABLE                                             = 19716, // 0x4D04
    MODULE_SFVERSIONCHECK_INVALID_SETTING_FILE                                      = 19969, // 0x4E01
    MODULE_SFVERSIONCHECK_SETTING_FILE_VERSION_OLD_FW_MAJOR_MINOR                   = 19970, // 0x4E02
    MODULE_SFVERSIONCHECK_SETTING_FILE_VERSION_OLD_FW_BUILD_REVISION                = 19971, // 0x4E03
    MODULE_SREXCEPTION_EVENT_TYPE                                                   = 20224, // 0x4F00
    MODULE_SREXCEPTION_EVENT_DATA1                                                  = 20225, // 0x4F01
    MODULE_SREXCEPTION_EVENT_DATA2                                                  = 20226, // 0x4F02
    MODULE_SRI2CPRESSURESENSOR_ERROR_COMMUNICATION                                  = 20481, // 0x5001
    MODULE_SRI2CPRESSURESENSOR_ERROR_DATA_STUCK                                     = 20482, // 0x5002
    MODULE_SSDRAIN_MOTOR_FAULT_MONITOR_ERROR_MISSING_COMPONENTS                     = 20737, // 0x5101
    MODULE_SSDRAIN_MOTOR_FAULT_MONITOR_ERROR_MISSING_PARAMETERS                     = 20738, // 0x5102
    MODULE_SSDRAIN_MOTOR_FAULT_MONITOR_ERROR_VENT_DELAY_OUT_OF_RANGE                = 20739, // 0x5103
    MODULE_STABILITY_CONTROL_ERROR_LOADING_PARAMETERS                               = 20993, // 0x5201
    MODULE_STATISTICS_REQUESTED_CYCLE_OUT_OF_RANGE                                  = 21249, // 0x5301
    MODULE_STATISTICS_REQUESTED_FAULT_OUT_OF_RANGE                                  = 21250, // 0x5302
    MODULE_STATISTICS_REQUESTED_FAULT_BLACK_BOX_OUT_OF_RANGE                        = 21251, // 0x5303
    MODULE_STATISTICS_REQUESTED_LAST_CYCLE_OUT_OF_RANGE                             = 21252, // 0x5304
    MODULE_STATISTICS_REQUESTED_PRE_FAULT_OUT_OF_RANGE                              = 21253, // 0x5305
    MODULE_STATISTICS_REQUESTED_PRE_FAULT_BLACK_BOX_OUT_OF_RANGE                    = 21254, // 0x5306
    MODULE_STATISTICS_DATA_LOST_DUE_TO_CORRUPTION                                   = 21255, // 0x5307
    MODULE_STATUS_STATUS_LOG_BAD_SETTINGFILE                                        = 21504, // 0x5400
    MODULE_STATUS_RECEIVED_INCORRECT_STATUS_MESSAGE_LENGTH                          = 21505, // 0x5401
    MODULE_STATUS_VARIABLE_MISSING                                                  = 21506, // 0x5402
    MODULE_STATUS_INVALID_DATA_TYPE                                                 = 21507, // 0x5403
    MODULE_STATUSLED_INVALID_VIRTUAL_PIN_INDEX                                      = 21761, // 0x5501
    MODULE_STATUSLED_INVALID_PROFILE                                                = 21762, // 0x5502
    MODULE_SUBCYCLE_ERROR_LOADING_SUB_CYCLE_DEFINITIONS                             = 22017, // 0x5601
    MODULE_SUBCYCLE_UNEXPECTED_SUB_CYCLE_FORMAT                                     = 22018, // 0x5602
    MODULE_SUPERVISOR_COMPARTMENT_OUT_OF_RANGE                                      = 22273, // 0x5701
    MODULE_SUPERVISOR_PROGRAMMING_CYCLE_NOT_FOUND                                   = 22274, // 0x5702
    MODULE_SUPERVISOR_MAX_INTERPRETER_STEPS                                         = 22275, // 0x5703
    MODULE_SUPERVISOR_NOT_SUBMODE_NORMAL_SUPERVISOR                                 = 22276, // 0x5704
    MODULE_SUPERVISOR_AUTO_START_CYCLE_ENDED_RESTARTED                              = 22277, // 0x5705
    MODULE_SUPERVISOR_ATTEMPT_TO_PAUSE_CYCLE_NOT_ALLOWED                            = 22278, // 0x5706
    MODULE_SUPERVISOR_NO_REGULATION_DEFINED_FOR_DELAY                               = 22279, // 0x5707
    MODULE_SUPERVISOR_SELECTOR_CLEARED_BEFORE_EXTERNAL_START                        = 22280, // 0x5708
    MODULE_SUPERVISOR_INVALID_CYCLE_STATE_ON_COLD_RESET                             = 22281, // 0x5709
    MODULE_SUPERVISOR_TRACE_STATE                                                   = 22372, // 0x5764
    MODULE_SYSTEMTIMERS_INVALID_HANDLE                                              = 22529, // 0x5801
    MODULE_TANK_DRAIN_ERROR_LOADING_PARAMETERS                                      = 22785, // 0x5901
    MODULE_TANK_FILL_ERROR_LOADING_PARAMETERS                                       = 23041, // 0x5A01
    MODULE_THERMISTOR_FAULT_MONITOR_ERROR_LOADING_PARAMETERS                        = 23297, // 0x5B01
    MODULE_TRIAC_SHORTED_DRAIN_FAULT_MONITOR_ERROR_MISSING_COMPONENTS               = 23553, // 0x5C01
    MODULE_TRIAC_SHORTED_DRAIN_FAULT_MONITOR_ERROR_MISSING_PARAMETERS               = 23554, // 0x5C02
    MODULE_TRIACMCI_INVALID_VIRTUAL_PIN                                             = 23808, // 0x5D00
    MODULE_VARIABLE_BOUNDARY_CHECK_INDEX                                            = 24064, // 0x5E00
    MODULE_VARIABLE_BOUNDARY_CHECK_OFFSET                                           = 24065, // 0x5E01
    MODULE_VARIABLE_BOUNDARY_1_CHECK_INDEX                                          = 24066, // 0x5E02
    MODULE_VARIABLE_INVALID_INDEX                                                   = 24067, // 0x5E03
    MODULE_VARIABLE_INVALID_SETVARIABLE                                             = 24068, // 0x5E04
    MODULE_VARIABLE_REGULATION_ERROR                                                = 24069, // 0x5E05
    MODULE_VARIABLE_DATATYPE_ERROR                                                  = 24070, // 0x5E06
    MODULE_VARIABLE_POINTER_1_NULL                                                  = 24071, // 0x5E07
    MODULE_VARIABLE_POINTER_2_NULL                                                  = 24072, // 0x5E08
    MODULE_VARIABLE_BOUNDARY_CHECK_FOR_ESTIMATE                                     = 24073, // 0x5E09
    MODULE_VARIABLE_OFFSET_CHECK_FOR_ESTIMATE                                       = 24074, // 0x5E0A
    MODULE_VARIABLE_NULL_POINTER_FOR_ESTIMATE                                       = 24075, // 0x5E0B
    MODULE_VARIABLE_NULL_POINTERS_ON_KVP                                            = 24076, // 0x5E0C
    MODULE_VARIABLE_NOT_WRITABLE                                                    = 24077, // 0x5E0D
    MODULE_VARIABLE_ENCOUNTER_DIVIDE_BY_ZERO                                        = 24078, // 0x5E0E
    MODULE_VARIABLE_INVALID_MATH_OPERATION                                          = 24079, // 0x5E0F
    MODULE_VARIABLE_VARIABLES_FEATURE_DISABLED                                      = 24080, // 0x5E10
    MODULE_VOLTAGE_RANGE_VOLTAGERANGE_STATUS_CHANGED                                = 24321, // 0x5F01
    MODULE_VOLTAGE_RANGE_VOLTAGERANGE_INSTABILITY_COUNTER                           = 24322, // 0x5F02
    MODULE_VSDRAIN_MOTOR_FAULT_MONITOR_ERROR_MISSING_PARAMETERS                     = 24577, // 0x6001
    MODULE_VSDRAIN_MOTOR_FAULT_MONITOR_ERROR_NO_VSM_DRAIN_MOTOR                     = 24578, // 0x6002
    MODULE_VWI_ERROR_LOADING_PARAMETERS                                             = 24832, // 0x6100
    MODULE_VWI_MONITOR_ERROR_LOADING_VWI_PARAMETERS                                 = 25089, // 0x6201
    MODULE_WASH_MOTOR_FAULT_MONITOR_ERROR_MISSING_PARAMETERS                        = 25345, // 0x6301
    MODULE_ZEROCROSS_INVALID_ZEROCROSS_RANGE                                        = 25601, // 0x6401
    MODULE_ZEROCROSS_DEPRECATED_API_ZEROCROSS_EVENTS                                = 25602, // 0x6402
    MODULE_ZEROCROSS_DEPRECATED_API_ATOD_SERVICE                                    = 25603, // 0x6403

    //! This is a purposely invalid Module/Message ID used to identify invalid Log Messages.
    MODULE_LOG_INVALID_MESSAGE                                                      = 65535
} LOG_MODULE_MESSAGE_ID_TYPE;



#endif  // LOG_PRM_H_


