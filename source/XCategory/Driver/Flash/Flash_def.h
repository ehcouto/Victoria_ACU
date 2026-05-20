/**
 *  @file
 *  @brief      Flash defines for Flash module for Renesas RX210
 *
 *  $Header: Flash_def.h 1.2 2015/06/30 17:51:34EDT MANOEL GARBUIO DE SOUZA (SOUZAMG) Exp  $
 *
 *  @copyright  Copyright 2012-$Date: 2015/06/30 17:51:34EDT $. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------

#ifndef FLASH_DEF_H_
#define FLASH_DEF_H_



//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================
/**
 * This macro defines the address type of the Flash memory, where each microcontroller supports for
 * different Address type depending on the size of the Flash memory
 */
//=====================================================================================================================
#define FLASH_ADDRESS_TYPE           uint32

//=====================================================================================================================
/**
 * This macro defines the Data Type for the address pointer of the Flash memory,
 * where each microcontroller have different address pointer type depend on Flash memory
 */
#define FLASH_ADDRESS_PTR_TYPE        volatile uint8 *

//=====================================================================================================================
/**
 * This macro defines the Data Type for the size of the Flash memory,
 * where each microcontroller have different Flash size
 */
//=====================================================================================================================
#define FLASH_SIZE_TYPE               uint32




#define FLASH_ALIGNMENT             8

#endif //FLASH_DEF_H_


