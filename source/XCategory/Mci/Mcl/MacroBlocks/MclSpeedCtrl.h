/**
 *  @file
 *  @brief       Motor Control Loop 3-phase motors: Speed Controller Macro Block.
 *  @details     This module implements the speed controller module.
 *  @author      alessio.beato/luigi.fagnano  (only temporary, since it is not integrated in MKS)
 *  $Header: FOC/Mcl.h 1.3 2015/11/05 11:53:55CET Marcelo Silva (SILVAMC) Exp  $
 * @copyright Copyright 2012 - $Date: 2015/11/05 11:53:55CET $. Whirlpool Corporation. All rights reserved � CONFIDENTIAL
*/
/*
 *
 *---------------------------------------------------------------------------------------------------------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
#ifndef MCL_SPEED_CTRL_H_
    #define MCL_SPEED_CTRL_H_


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "MclCrossTypes.h"
#include "Pi.h"


//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
typedef enum
{
    MCL_SPEED_LIMITS_UPPER_TYPE = 0,                         //!<  0 - Speed Upper Limit
    MCL_SPEED_LIMITS_LOWER_TYPE = 1,                         //!<  1 - Speed Lower Limit

} MCL_SPEED_LIMITS_TYPE;



typedef struct
{
    uint32 Isr_Thr;          //!< ratio between fast control loop and slow control loop

    float32 Prop_Gain_Speed; 	//!< speed controller proportional gain
    float32 Integ_Gain_Speed; 	//!< speed controller integral gain

    float32 Torque_Ref_Max;      //!< speed controller upper limit in NO-SPINNING region - torque value
    float32 Torque_Ref_Min;      //!< speed controller lower limit in NO-SPINNING region - torque value

    float32 Torque_Startup;   //!< Torque value used for startup [Nm]
    float32 Torque_Boost;     //!< Torque value used for startup [Nm]
    float32 Torque_Delta;     //!< Torque value used for startup [Nm]
    float32 Close_Loop_Speed; //!< Speed to switch from Injection to Bemf Observer control mode

}MCL_SPEED_CTRL_PARAMS_TYPE;

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================

void MclSpeedCtrl__ResetState(MCL_SPEED_CTRL_IO_F_TYPE* io);
void MclSpeedCtrl__Initialize(MCL_SPEED_CTRL_IO_F_TYPE* io, MCL_SPEED_CTRL_PARAMS_TYPE* params);
void MclSpeedCtrl__RunningHandler(MCL_SPEED_CTRL_IO_F_TYPE* io, MCL_SPEED_CTRL_PARAMS_TYPE* params);

BOOL_TYPE MclSpeedCtrl__SetSpeedRegGains(uint32  PiParams);
BOOL_TYPE MclSpeedCtrl__SetSpeedRegLimit(MCL_SPEED_LIMITS_TYPE write_data, float32 value);

#endif // MCL_SPEED_CTRL_H_
