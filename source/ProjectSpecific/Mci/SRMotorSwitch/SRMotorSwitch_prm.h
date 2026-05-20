/**
 *  @file       
 *  @defgroup   CLASS_B
 *
 *  @brief      Safety Relevant Motor Switch module public parameter file
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2019-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef SRMOTORSWITCH_PRM_H_
#define SRMOTORSWITCH_PRM_H_

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================

//! Redefine standard load names with actual loads
#define SRMOTORSWITCH_LOAD_WASH_PUMP    SRMOTORSWITCH_LOAD_L0
//! Redefine standard load names with actual loads
#define SRMOTORSWITCH_LOAD_DRAIN_PUMP   SRMOTORSWITCH_LOAD_L1

//! Default load, driven at startup
#define SRMOTORSWITCH_DEFAULT_LOAD      SRMOTORSWITCH_LOAD_DRAIN_PUMP

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================

#endif // SRMOTORSWITCH_PRM_H_
