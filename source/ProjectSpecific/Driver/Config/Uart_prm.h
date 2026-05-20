/**
 * 	  @file     Uart_prm.h
 *    @brief    The macro value in this file are configurable as per the user requirement.
 *    @details  It contains data that can be modified by the user in order to configure the Uart Tx,
 *              Rx buffer size,Enable/Disable the Uart Com Port,port pin configuration.
 *
 *    @note     RX / TX Port pin configuration is depend on series of micro controller
 *              Please refer the specific data sheet for configure the port pin
 *
 *              Below is the example of Rx24T Micro
 *
 * <pre>
 *  ---------------------------------------------------
 * |         Uart COM            |  Port    |   Pin    |
 * |-----------------------------|----------|----------|
 * |    COM1     |   Tx Pin      |   PORTD  |   3      |
 * |   (UART1)   |---------------|----------|----------|
 * |             |   Rx Pin      |   PORTD  |   5      |
 * |-------------|---------------|----------|----------|
 * |    COM5     |   Tx Pin      |   PORTB  |   5      |
 * |   (UART5)   |               |   PORTD  |   7      |
 * |             |---------------|----------|----------|
 * |             |   Rx pin      |   PORTB  |   6      |
 * |             |               |   PORTE  |   0      |
 * |-------------|---------------|----------|----------|
 * |    COM6     |   Tx Pin      |   PORT8  |   1      |
 * |   (UART6)   |               |   PORTB  |   0      |
 * |             |               |   PORTB  |   2      |
 * |             |---------------|----------|----------|
 * |             |   Rx pin      |   PORT8  |   0      |
 * |             |               |   PORTA  |   5      |
 * |             |               |   PORTB  |   1      |
 *  --------------------------------------------------- </pre>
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
#ifndef UART_PRM_H_
	#define UART_PRM_H_

#include "C_Extensions.h"
#include "uc.h"
#include "Gpio.h"


//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
/**
 *    @brief  - This macro defines the memory segment used to define the Uart related variable.
 */
//==============================================================================================================================================
#define UART_MEMORY_SEGMENT

//===========================================================================================================================================
/**
 *    @brief  - This macro Enables or Disables the COMx(UART1/UART5/UART6).
 *    @details- The com port must be Enabled before using in the application.
 *
 *    @param  - ENABLED(1)  - Which Enables the COMx(UARTx)
 *              DISABLED(0) – Which Disables the COMx(UARTx)
 *
 *    @note   - Following are the Examples\n
 *              "#define UART1_PERIPHERAL       ENABLED"
 *              "#define UART1_PERIPHERAL       DISABLED"
 */
//==============================================================================================================================================
#define UART1_PERIPHERAL        ENABLED
#define UART5_PERIPHERAL        ENABLED
#define UART6_PERIPHERAL        DISABLED


//===========================================================================================================================================
/**
 *    @brief    Defines the Interrupt priority for UARTx Transmission Interrupt.
 *
 *    @details  Interrupt priority must be assigned to interrupt as 0 priority means disable
 *              interrupt and 15 means highest priority for interrupt. This interrupt priority
 *              is for interrupt only.
 *
 *    @param    0-15
 *
 */
//==============================================================================================================================================
#define UART1_TX_PRIORITY        3
#define UART5_TX_PRIORITY        3
#define UART6_TX_PRIORITY        3


//===========================================================================================================================================
/**
 *    @brief    Defines the Interrupt priority for UARTx Reception Interrupt.
 *
 *    @details  Interrupt priority must be assigned to interrupt as 0 priority means disable
 *              interrupt and 15 means highest priority for interrupt. This interrupt priority
 *              is for interrupt only.
 *
 *    @param    0-15
 *
 */
//==============================================================================================================================================
#define UART1_RX_PRIORITY        3
#define UART5_RX_PRIORITY        3
#define UART6_RX_PRIORITY        4

//==============================================================================================================================================
/**
 *    @brief  - This macro defines the COMx(UARTx) Tx FIFO Buffer size.
 *    @details- The Tx FIFO buffer size should be non-zero value.\n
 *              For the Reveal Protocol application it’s recommended that the buffer size should be 22.
 *
 *    @param  - <1\n
 *              <22 for Reveal Application
 *
 *    @note   - Following are the Examples\n
 *              "#define UART_FIFO_SIZE           10"
 *              "#define UART_FIFO_SIZE           22"
 */
//==============================================================================================================================================
#define UART_FIFO_SIZE           22


//==============================================================================================================================================
/**
 * Valid options for TXD1\n
 *      PORT    PIN   MPC       VALUE
 *      PORTD   B3    PD3PFS    0xA
 */
#define TXD1_PORT       PORTD
#define TXD1_PIN        B3
#define TXD1_MPC        PD3PFS
#define TXD1_VALUE_MPC  0xA

//-------------------------------
/**
 * Valid options for RXD1\n
 *      PORT    PIN   MPC       VALUE
 *      PORTD   B5    PD5PFS    0xA
 */
#define RXD1_PORT       PORTD
#define RXD1_PIN        B5
#define RXD1_MPC        PD5PFS
#define RXD1_VALUE_MPC  0xA
//==============================================================================================================================================
/**
 * Valid options for TXD5\n
 *      PORT    PIN   MPC       VALUE
 *      PORTD   B7    PD7PFS    0xA
 */
#define TXD5_PORT   	PORTD
#define TXD5_PIN    	B7
#define TXD5_MPC        PD7PFS
#define TXD5_VALUE_MPC  0xA

//-------------------------------
/**
 * Valid options for RXD5\n
 *      PORT    PIN   MPC       VALUE
 *      PORTE   B0    PE0PFS    0xA\n
 */
#define RXD5_PORT       PORTE
#define RXD5_PIN        B0
#define RXD5_MPC        PE0PFS
#define RXD5_VALUE_MPC  0xA

//==============================================================================================================================================
/**
 * Valid options for TXD6\n
 *      PORT    PIN   MPC       VALUE
 *      PORT8   B1    P81PFS    0xA\n
 *      PORTB   B0    PB0PFS    0xA\n
 *      PORTB   B2    PB2PFS    0xA\n
 */
#define TXD6_PORT   	PORTB
#define TXD6_PIN    	B2
#define TXD6_MPC        PB2PFS
#define TXD6_VALUE_MPC  0xA

//-------------------------------
/**
 * Valid options for RXD6\n
 *      PORT    PIN   MPC       VALUE
 *      PORT8   B0    P80PFS    0xA\n
 *      PORTA   B5    PA5PFS    0xA\n
 *      PORTB   B1    PB1PFS    0xA\n
 */
#define RXD6_PORT       PORTB
#define RXD6_PIN        B1
#define RXD6_MPC        PB1PFS
#define RXD6_VALUE_MPC  0xA

//===========================================================================================================================================
/**
 * The following defines how to configure the IRQ external interrupt associated to the RX line for each UART
 * If the defines are commented out it will assume that there's no BREAK handling and the UART works normally
 * The pin related to the external IRQ should be short circuited to the RX ping of the related UART.
 *
 * Depending on the selected IRQ the content of the macro will change
 * For instance:
 * IRQ6 on PORTE.6
 *   #define UART0_IRQ_ISR_ENABLE()         {   MPC.PWPR.BIT.B0WI = 0;    \
 *                                              MPC.PWPR.BIT.PFSWE = 1;   \
 *                                              MPC.PE6PFS.BIT.ISEL = 1;\
 *                                              MPC.PWPR.BIT.PFSWE = 0;   \
 *                                              MPC.PWPR.BIT.B0WI = 1;    \
 *                                              ICU.IER[IER_ICU_IRQ6].BIT.IEN6 = FALSE; \
 *                                              PORTE->PDR.BIT.B6 = 0;    \
 *                                              PORTE->PMR.BIT.B6 = 1;    \
 *                                              ICU.IRQCR[6].BIT.IRQMD = 0x2; \
 *                                              ICU.IR[IR_ICU_IRQ6].BIT.IR = FALSE; \
 *                                              ICU.IPR[IPR_ICU_IRQ6].BIT.IPR = 2; \
 *                                              ICU.IER[IER_ICU_IRQ0].BIT.IEN6 = TRUE; \
 *                                          }
 *
 *   #define UART0_IRQ_ISR_HANDLING()       {   ICU.IER[IER_ICU_IRQ6].BIT.IEN6 = FALSE; \
 *                                              ICU.IR[IR_ICU_IRQ6].BIT.IR = FALSE; \
 *                                          }
 */
//===========================================================================================================================================
//TODO Uncomment this FUNCTION ALSO ADD FOR uart5 AND uarT1
/*
  #define UART6_IRQ_ISR_ENABLE()       {    MPC.PWPR.BIT.B0WI = 0;    \
                                          MPC.PWPR.BIT.PFSWE = 1;   \
                                          MPC.PH1PFS.BIT.ISEL = 1;\
                                          MPC.PWPR.BIT.PFSWE = 0;   \
                                          MPC.PWPR.BIT.B0WI = 1;    \
                                          ICU.IER[IER_ICU_IRQ0].BIT.IEN0 = FALSE; \
                                          GPIOH->PDR.BIT.B1 = 0;    \
                                          GPIOH->PMR.BIT.B1 = 1;    \
                                          ICU.IRQCR[0].BIT.IRQMD = 0x2; \
                                          ICU.IR[IR_ICU_IRQ0].BIT.IR = FALSE; \
                                          ICU.IPR[IPR_ICU_IRQ0].BIT.IPR = 2; \
                                          ICU.IER[IER_ICU_IRQ0].BIT.IEN0 = TRUE; \
                                     }
*/
//#define UART6_IRQ_ISR_HANDLING()     {  ICU.IER[IER_ICU_IRQ0].BIT.IEN0 = FALSE; ICU.IR[IR_ICU_IRQ0].BIT.IR = FALSE;}


#endif // UART_PRM_H_


