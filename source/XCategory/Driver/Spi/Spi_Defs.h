/**
 *  @file
 *  @brief      Contains controller specific definition for Rx210T
 *
 *  
 *
 *  @copyright  *****  Copyright 2011-2013.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL  *****
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef SPI_DEFS_H_
#define SPI_DEFS_H_

//=====================================================================================================================
//-------------------------------------- ISR Prototypes----------------------------------------------------------------
//=====================================================================================================================
//=====================================================================================================================
/**
 *    @brief  - This method handles the Spi Transmit interrupt.
 *    @details- This needs to be configured in the SRInterruptVector_prm.h file as below-\n
 *              This ISR is called when the Transmitter is ready to send the Data.
 *              #define SRINTERRUPTVECTOR__SPTI0          Spi0__TxInterruptHandler
 *
 *
 *    @param  - None
 *    @note   - ISR should be defined as below in the SRInterruptVector_prm.h file\n
 *              #define SRINTERRUPTVECTOR__SPTI0          Spi0__TxInterruptHandler
 *
 */
//=====================================================================================================================
void Spi0__TxInterruptHandler(void);
//=====================================================================================================================
/**
 *    @brief  - This method handles the Spi Receive interrupt.
 *    @details- This needs to be configured in the SRInterruptVector_prm.h file as below-\n
 *              This ISR is called when the Transmitter is ready to send the Data.
 *              #define SRINTERRUPTVECTOR__SPRI0          Spi0__RxInterruptHandler
 *				#define INTERRUPTVECTOR__SCI5_RXI5        Spi5__RxInterruptHandler
 *
 *    @param  - None
 *    @note   - ISR should be defined as below in the SRInterruptVector_prm.h file\n
 *              #define SRINTERRUPTVECTOR__SPRI0          Spi0__RxInterruptHandler
 *
 */
//=====================================================================================================================
void Spi0__RxInterruptHandler(void);
void Spi5__RxInterruptHandler(void);
//=====================================================================================================================
/**
 *    @brief  - This method handles the Spi Error interrupt.
 *    @details- This needs to be configured in the SRInterruptVector_prm.h file as below-\n
 *              This ISR is called when the Transmitter is ready to send the Data.
 *              #define SRINTERRUPTVECTOR__SPIEI0          Spi0__ErrInterruptHandler
 *
 *    @param  - None
 *    @note   - ISR should be defined as below in the SRInterruptVector_prm.h file\n
 *              #define SRINTERRUPTVECTOR__SPIEI0          Spi0__ErrInterruptHandler
 *
 */
//=====================================================================================================================
void Spi0__ErrInterruptHandler(void);
void Spi5__ErrInterruptHandler(void);
//----------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the Spi Ideal interrupt
 *    @details  This needs to be configured in the InterruptVector_prm.h file as below-
 *              #define SRINTERRUPTVECTOR__SPTI0          Spi0__TxInterruptHandler
 */
void Spi0__IdleInterruptHandler(void);
//=====================================================================================================================
/**
 *    @brief  - This method handles the Spi5 Transmit End interrupt.
 *    @details- This needs to be configured in the SRInterruptVector_prm.h / InterruptVector_prm.h file as below-\n
 *              This ISR is called when the Transmitter is transmited Data.
 *              #define INTERRUPTVECTOR__SCI5_TEI5          Spi5__TxEndInterruptHandler
 *
 *    @param  - None
 *    @note   - ISR should be defined as below in the SRInterruptVector_prm.h / InterruptVector_prm.h file\n
 *              #define INTERRUPTVECTOR__SCI5_TEI5          Spi5__TxEndInterruptHandler
 *
 */
//=====================================================================================================================
void Spi5__TxEndInterruptHandler(void);

#if (SPI0_POLLING_MODE == ENABLED)
//=====================================================================================================================
/**
 *    @brief  - This method handles the Spi Transmit and Receive.
 *    @details- This needs to be call in ,ain_prm.h file-\n
 *
 *    @param  - None
 */
//=====================================================================================================================
void Spi__Handler(void);
#endif

#endif // SPI_DEFS_H_
