/**
 *  @file       MciSensorsDw.h
 *
 *  @brief      Header file for Mci Sensors Algorithms module
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2019-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef MCISENSORSDW_H_
    #define MCISENSORSDW_H_


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "Mci.h"
#include "CommandManager.h"
//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================


//! Analog integer inputs to application
typedef enum
{
    MCISENSORSDW_AI_VWI_CHANNEL_0 = MCI_AI_NR_OF_AI,
    MCISENSORSDW_AI_VWI_CHANNEL_1,

    MCISENSORSDW_AI_NR_OF_AI                                //!< Total declared of analog inputs
} MCISENSORSDW_AI_TYPE;

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================

sint32 MciSensorsDw__GetAnalog(SRMOTORSWITCH_LOAD_TYPE motor, MCISENSORSDW_AI_TYPE read_data);

#endif /* MCISENSORSDW_H_ */



