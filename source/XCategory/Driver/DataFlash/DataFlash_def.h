/**
 *  @file
 *  @brief      DataFlash defines for DataFlash module for Renesas RX210
 *
 *  $Header: DataFlash_def.h 1.3 2014/09/24 15:09:29EDT MANOEL GARBUIO DE SOUZA (SOUZAMG) Exp  $
 *
 *  @copyright  Copyright 2012-$Date: 2014/09/24 15:09:29EDT $. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------

#ifndef DATAFLASH_DEF_H_
#define DATAFLASH_DEF_H_
#include "C_Extensions.h"

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================
/**
 * This macro defines the address type of the Flash memory, where each microcontroller supports for
 * different Address type depending on the size of the Flash memory
 */
//=====================================================================================================================
#define ADDRESS_TYPE            uint32

//=====================================================================================================================
/**
 * This macro defines the Data Type for the address pointer of the Flash memory,
 * where each microcontroller have different address pointer type depend on Flash memory
 */
#define ADDRESS_PTR_TYPE        uint8 *

//=====================================================================================================================
/**
 * This macro defines the Data Type for the size of the Flash memory,
 * where each microcontroller have different Flash size
 */
//=====================================================================================================================
#define SIZE_TYPE               uint16

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================
//=====================================================================================================================
/**
 *    @brief  - This method handles the Dataflash_ISR interrupt for background write mode.
 *    @details- This needs to be configured in the SRInterruptVector_prm.h file as below-\n
 *              This ISR is called when the Data flash write operation start.
 *                #define SRINTERRUPTVECTOR__FRDYI          DataFlash__ISRCloseFlashOperation
 *
 *
 *    @param  - None
 *    @note   - ISR should be defined as below in the SRInterruptVector_prm.h file\n
 *              For Class B
 *              #define SRINTERRUPTVECTOR__FRDYI          DataFlash__ISRCloseFlashOperation
 *
 *              For Class A
 *              #define INTERRUPTVECTOR__FRDYI          DataFlash__ISRCloseFlashOperation
 *
 */
//=====================================================================================================================
//void  DataFlash__ISRCloseFlashOperation(void);


#endif //DATAFLASH_DEF_H_


