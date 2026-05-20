/**
 *  @file
 *
 *  @brief      Contains controller specific definition for Rx210
 *
 * $Header: Uart_Defs.h 1.2 2015/03/16 19:02:27EDT MANOEL GARBUIO DE SOUZA (SOUZAMG) Exp  $
 *
 * @copyright  Copyright 2011-2013-$Date: 2015/03/16 19:02:27EDT $. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
#ifndef UART_DEFS_H_
#define UART_DEFS_H_

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================


void Uart__Uart1RxISR(void);
void Uart__Uart1ErrISR(void);
void Uart__Uart1TxISR(void);
void Uart__Uart1IRQBreakEnd(void);

void Uart__Uart5RxISR(void);
void Uart__Uart5ErrISR(void);
void Uart__Uart5TxISR(void);
void Uart__Uart5IRQBreakEnd(void);

void Uart__Uart6RxISR(void);
void Uart__Uart6ErrISR(void);
void Uart__Uart6TxISR(void);
void Uart__Uart6IRQBreakEnd(void);

void Uart__Uart12RxISR(void);
void Uart__Uart12ErrISR(void);
void Uart__Uart12TxISR(void);
void Uart__Uart12IRQBreakEnd(void);

#endif // UART_DEFS_H_

