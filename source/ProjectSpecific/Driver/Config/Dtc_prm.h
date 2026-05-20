/**
 *    @file     Dtc_prm.h
 *    @brief    The macro value in this file are configurable as per the user requirement.
 *    @details  It contains data that can be modified by the user in order to configure the DTCVBR address
 *              for DTC device.
 *
 *  @section    Applicable_Documents
 *                  List here all the applicable documents if needed. <tr>
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2015-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//-------------------------------------- Include Files ----------------------------------------------------------------
#ifndef DTC_PRM_H_
#define DTC_PRM_H_

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
/**
 *    @brief  - This macro defines the DTC vector base register's (DTCVBR)base address.
 *    @details- DTC_VECTOR_LOCATION is used to set the base adress for register "DTCVBR" for calculating the DTC Vector Table Address.
 *              The Lower 12 bit of the "DTCVBR" address (b11 to b0) are always 0 & cannot be modified.
 *              Upper 4 bit of the "DTCVBR" address (b31 to b28) are egnored
 *              Address of "DTCVBR" register is extended by the value specified by b27
 *
 *    @param  -
 *
 *    @note   - Following are the Examples\n
 *              "#define DTC_VECTOR_LOCATION    0x0000000000001000L"
 *
 */
//=====================================================================================================================
#define DTC_VECTOR_LOCATION  0x0000000000001000L

#endif // DTC_PRM_H_
