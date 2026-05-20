/**
 *  @file       Flash_prm.h
 *
 *  @brief      All the possible configurations are defined within this file
 *
 *
 *  @section    Applicable_Documents
 *                  List here all the applicable documents if needed. <tr>
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2015-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//-------------------------------------- Include Files ----------------------------------------------------------------
#ifndef FLASH_PRM_H_
#define FLASH_PRM_H_

//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"

//=====================================================================================================================
/**
 *    @brief  - Defines the lower and upper limits for Flash memory.
 *    @details-
 *    @note   - Following are the Examples\n
 *              #define FLASH_LOW_LIMIT     0xFFFE0000
 *              #define FLASH_HIGH_LIMIT    0xFFFFFFFF
 */
//=====================================================================================================================
//              #define FLASH_LOW_LIMIT     0xFFFE0000
//              #define FLASH_HIGH_LIMIT    0xFFFFFFFF


extern uint32 __SetingFile_Start;
extern uint32 __SetingFile_End;

#define FLASH_LOW_LIMIT     (uint32)(&__SetingFile_Start)               // Flash lower boundary.
#define FLASH_HIGH_LIMIT    (uint32)(&__SetingFile_End)                 // Flash upper boundary.

/**
 *    @brief  - Defines the lower and upper limits for RAM memory.
 *    @details-
 *
 * @note   - Following are the Examples\n
 *              "#define RAM_LOW_LIMIT                   0x1FFFFE00"
 *              "#define RAM_HIGH_LIMIT                  0x200002FF"
 */
//=====================================================================================================================
#define RAM_LOW_LIMIT			0x1FFFFE00
#define RAM_HIGH_LIMIT			0x20000600
//=====================================================================================================================

#endif // FLASH_PRM_H_


