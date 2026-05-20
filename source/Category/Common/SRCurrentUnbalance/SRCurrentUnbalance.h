/**
 *  @file       
 *  @defgroup   CLASS_B
 *
 *  @brief      Basic description of file contents
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>	
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2019-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef SRCURRENTUNBALANCE_H_
#define SRCURRENTUNBALANCE_H_

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
#include "C_Extensions.h"

typedef struct
{
    uint32 Sr_Crc;
    float32 Squared_Current_Thr;
    float32 Unbalance_Perc_Thr;
    uint32 Counter_Thr;
    uint32 Fault_Timeout_Thr;
} SRCURRENTUNBALANCE_PARAMS_DISPL_TYPE;

#define SR_CURRENTUNBALANCE_PARAMETERS_NUM sizeof(SRCURRENTUNBALANCE_PARAMS_DISPL_TYPE)
//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================
void SRCurrentUnbalance__Initialize(void);
void SRCurrentUnbalance__Handler(void);
BOOL_TYPE SRCurrentUnbalance__GetFault(void);
BOOL_TYPE SRCurrentUnbalance__GetParameterLoaded(void);

#endif // SRCURRENTUNBALANCE_H_


