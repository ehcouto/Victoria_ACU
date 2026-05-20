/**
 *  @file       
 *
 *  @brief      Basic description of file contents
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>	
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2018-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef MCL_MCLCONFIG_H_
#define MCL_MCLCONFIG_H_

#include "C_Extensions.h"
#include "Mci_prm.h"
//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
#define LONG_LUT    0
#define SHORT_LUT   1

#define LUT_SIZE    LONG_LUT

#ifndef COMPILE_4_SIMULINK
#define MCL__ADDITIONAL_CHECKS      ENABLED
#else
#define MCL__ADDITIONAL_CHECKS      DISABLED
#endif

#define DQREF__FLUXWEAKENING        DISABLED
#define DQREF__TORQUELIMITATIONS    DISABLED

#define OBSERVER__SPEED_FILTER      ENABLED
#define OBSERVER__MECH_POWER_CALC   ENABLED

//#define DQCTRL_M_INDEX                1.15f

#define MCLPARAMS_FIELDWEAKENING_OFFSET_DISPL   4

/* Filter defines for floating point low pass filter implementation */
#define FILTER_FS_1KHZ_FC_3HZ   1.0f/(float32) (1<<6) //FILTER_SHIFT_FS_1KHZ_FC_3HZ
#define FILTER_FS_8KHZ_FC_956HZ 1.0f/(float32) (1<<1) //FILTER_SHIFT_FS_8KHZ_FC_956HZ
#define FILTER_FS_8KHZ_FC_10HZ  1.0f/(float32) (1<<7) //FILTER_SHIFT_FS_8KHZ_FC_10HZ
#define FILTER_FS_1KHZ_FC_5HZ   1.0f/(float32) (1<<5) //FILTER_SHIFT_FS_1KHZ_FC_5HZ


#define MCL_IRMS_CALC_SAMPLES       10

#define ALIGNMENT_DURATION              5000  // 0.5s @ 10KHz
#define SPEED_FILTER_SAMPLES_NUMBER     16
#define CURRENT_ERRORL_FACTOR           0.10f
//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================

#endif // MCL_MCLCONFIG_H_


