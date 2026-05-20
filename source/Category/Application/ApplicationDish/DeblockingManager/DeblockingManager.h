/**
 *  @file       DeblockingManager.h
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

#ifndef DEBLOCKINGMANAGER_H_
#define DEBLOCKINGMANAGER_H_

#include "C_Extensions.h"

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
typedef PACKED struct
{
    uint16  Dc_Current_Ampl;        // in the ManualInjection format (Ampere x32)
    uint16  Step_Duration;          // in s x 100
    uint16  Electrical_Rev;         // numbers of electrical revolutions
} DEBLOCKING_PARAMS_DISPL_TYPE;

typedef struct
{
    uint16  Dc_Current_Ampl;        // in the ManualInjection format (x32)
    uint16  Step_Duration;
    uint16  Total_Steps;
} DEBLOCKING_PARAMS_TYPE;


//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================
void DeblockingManager__Initialize(void);
BOOL_TYPE DeblockingManager__SetParams(uint16  displ);
BOOL_TYPE DeblockingManager__GetParameterLoaded(void);
void DeblockingManager__Background(void);
BOOL_TYPE DeblockingManager__StartSequence(sint32 speed_rpm, sint32 ramp_rpm_per_s);
BOOL_TYPE DeblockingManager__GetParametersLoaded(void);
BOOL_TYPE DeblockingManager__IsNotRunning(void);







#endif /* DEBLOCKINGMANAGER_H_ */
