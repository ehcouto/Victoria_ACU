/**
 *  @file       SRMCAtod_macros.h
 *  @brief      Basic description of file contents
 *
 *---------------------------------------------------------------------------------------------------------------------
 *------------------- Copyright 2012.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL ---------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
#ifndef SRMCATOD_MACROS_H_
#define SRMCATOD_MACROS_H_

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
/**
 * There are definitions for data registers referred to according analog port
 */
#define SRMCATOD_AN_100_REG()     S12AD1.ADDR0
#define SRMCATOD_AN_101_REG()     S12AD1.ADDR1
#define SRMCATOD_AN_102_REG()     S12AD1.ADDR2
#define SRMCATOD_AN_103_REG()     S12AD1.ADDR3

#define SRMCATOD_AN_000_REG()     S12AD.ADDR0
#define SRMCATOD_AN_001_REG()     S12AD.ADDR1
#define SRMCATOD_AN_002_REG()     S12AD.ADDR2

#define SR_MCATOD_MINIMUM_12BITS_AD_VALUE      0x0000
#define SR_MCATOD_MAXIMUM_12BITS_AD_VALUE      0x0FFF
#define SR_MCATOD_HALF_RANGE_12BITS_AD_VALUE   0x0800


//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================

#endif // MCATOD_MACROS_H_
