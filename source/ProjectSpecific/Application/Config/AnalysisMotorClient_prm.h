/**
 * @file
 * @brief       Project specific public parameters for the AnalysisMotorClient module.
 *
 * @details     Refer to the C source file for more detailed information.
 *
 * @copyright   Copyright 2016 Whirlpool Corporation.  All rights reserved - CONFIDENTIAL.
 */

#ifndef ANALYSISMOTORCLIENT_PRM_H_
#define ANALYSISMOTORCLIENT_PRM_H_


//  --- Include Files -------------------------------------------------------------------------------------------------

// -- This Module --

// -- Other Modules --


//=====================================================================================================================
//  --- Public Properties ---------------------------------------------------------------------------------------------
//=====================================================================================================================


// -- Public Constant Declarations --


// -- Public Enumerated Constant Declarations --

//! Bit definitions for the error data.
typedef enum ANALYSIS_MOTOR_ERROR_BIT_ENUM
{
    ANALYSIS_MOTOR_ERROR_ANY,                         //!< MCI_DI_ANY_ERROR_FOUND

    ANALYSIS_MOTOR_ERROR_DCBUS_OVER_CURRENT,          //!< MCI_DI_DCBUS_OVER_CURRENT
    ANALYSIS_MOTOR_ERROR_DCBUS_OVER_VOLTAGE,          //!< MCI_DI_DCBUS_OVER_VOLTAGE
    ANALYSIS_MOTOR_ERROR_DCBUS_UNDER_VOLTAGE,         //!< MCI_DI_DCBUS_UNDER_VOLTAGE
    ANALYSIS_MOTOR_ERROR_OVER_TORQUE,                 //!< MCI_DI_OVER_TORQUE
    ANALYSIS_MOTOR_ERROR_SPEED_SENSOR_FAILED,         //!< MCI_DI_SPD_SENSOR_FAILED
    ANALYSIS_MOTOR_ERROR_ELECTRONIC_FAILED,           //!< MCI_DI_ELECTRONIC_FAILED
    ANALYSIS_MOTOR_ERROR_MOTOR_TEST_FAILED,           //!< MCI_DI_MOTOR_TEST_FAILED
    ANALYSIS_MOTOR_ERROR_INVERTER_OVER_TEMP,          //!< MCI_DI_INVERTER_OVER_TEMP
    ANALYSIS_MOTOR_ERROR_STATOR_OVER_TEMP,            //!< MCI_DI_STATOR_OVER_TEMP
    ANALYSIS_MOTOR_ERROR_LOCKED_ROTOR,                //!< MCI_DI_LOCKED_ROTOR
    ANALYSIS_MOTOR_ERROR_LOCKED_ROTOR_BY_SD,          //!< MCI_DI_LOCKED_ROTOR_BY_SD
    ANALYSIS_MOTOR_ERROR_PHASE_LOST,                  //!< MCI_DI_PHASE_LOST
    ANALYSIS_MOTOR_ERROR_INT_DISABLED                 //!< MCI_DI_INT_DISABLED
} ANALYSIS_MOTOR_ERROR_BIT_TYPE;

//! List of calculated results reported by the AnalysisMotor module.
//! This list must correspond one-to-one with the #MCI_AI_RESULTS definition.
typedef enum ANALYSIS_MOTOR_RESULT_ENUM
{
    ANALYSIS_MOTOR_RESULT_DRUM_SPEED,               //!< MCI_AI_DRUM_SPEED
    ANALYSIS_MOTOR_RESULT_INSTANT_TORQUE,           //!< MCI_AI_INSTANT_LOAD_TORQUE_FLT_X10
    ANALYSIS_MOTOR_RESULT_MOTOR_TEMPERATURE,        //!< MCI_AI_MOTOR_TEMPERATURE
    ANALYSIS_MOTOR_RESULT_ACTIVE_POWER,             //!< MCI_AI_ACTIVE_POWER_X10
    ANALYSIS_MOTOR_RESULT_ENERGY,

    ANALYSIS_MOTOR_RESULT_COUNT
} ANALYSIS_MOTOR_RESULT_TYPE;


// -- Public Type Declarations --


//=====================================================================================================================
//  --- Public Methods ------------------------------------------------------------------------------------------------
//=====================================================================================================================


#endif      // ANALYSISMOTORCLIENT_PRM_H_



