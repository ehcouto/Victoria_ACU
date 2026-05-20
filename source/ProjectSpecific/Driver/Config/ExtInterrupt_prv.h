/**
 *  @file       
 *
 *  @brief      This module handles some of GPIO pins of the Renesas Rx62T micro controller are configured as External Interrupt
 *
 *
 *  Port-bit for External Interrupts channels
  *  -------------------------------------------------------- -------------------------
 * |                 |  REMAP 0   |  REMAP 1   |  REMAP 2   |  REMAP 3   |  REMAP 4   |
 * | EXT_IRQ CHANNEL |------------|------------|------------|------------|------------|
 * |                 | PORT | PIN | PORT | PIN | PORT | PIN | PORT | PIN | PORT | PIN |
 * |-----------------|------|-----|------|-----|------|-----|------------|------------
 * |      IRQ0       |PORTE |  5  |PORT5 |  2  |PORT1 |  0  |
 * |-----------------|------|-----|------|-----|------|-----|------------
 * |      IRQ1       |PORTE |  4  |PORTA |  5  |PORT5 |  3  |PORT1 |  1  |
 * |-----------------|------|-----|------|-----|------|-----|------|-----|
 * |      IRQ2       |PORT0 |  0  |PORTE |  3  |PORTD |  4  |PORT5 |  4  |
 * |-----------------|------|-----| -----|-----|------|-----|------------
 * |      IRQ3       |PORTD |  5  |PORTB |  4  |PORT5 |  5  |
 * |-----------------|------|-----| -----|-----|------|-----|
 * |      IRQ4       |PORT0 |  1  |PORT9 |  6  |PORT6 |  0  |
 * |-----------------|------|-----| -----|-----|------|-----|-------------------------
 * |      IRQ5       |PORT0 |  2  |PORT6 |  1  |PORT7 |  0  |PORTB |  6  |PORTD |  6  |
 * |-----------------|------|-----| -----|-----|------|-----|-------------------------
 * |      IRQ6       |PORT2 |  1  |PORT3 |  1  |PORT6 |  2  |
 * |-----------------|------|-----| -----|-----|------|-----|
 * |      IRQ7       |PORT2 |  0  |PORT3 |  0  |PORT6 |  3  |
 *  ------------------------------</-----|-----|------------ <pre>
 *
 *
 *              Based on the External interrupt pin use the IntMgr__ExtInterruptIRQx() function for handling the ISR's for example -
 *              If the external interrupt is configured IRQ0 for PORT1, PIN0 and IRQ5 PORT7, PIN0 then the InterruptVector_prm.h.h file shall look like this -
 *              #define INTERRUPTVECTOR__ICU_IRQ0                IntMgr__ExtInterruptIRQ0   	//This handles the EXT_IRQ0 for PORT1.PIN0
 *              #define INTERRUPTVECTOR__ICU_IRQ1                Micro__Trap
 *              #define INTERRUPTVECTOR__ICU_IRQ2                Micro__Trap
 *              #define INTERRUPTVECTOR__ICU_IRQ3                Micro__Trap
 *              #define INTERRUPTVECTOR__ICU_IRQ4                Micro__Trap
 *              #define INTERRUPTVECTOR__ICU_IRQ5                IntMgr__ExtInterruptIRQ5
 *              #define INTERRUPTVECTOR__ICU_IRQ6                Micro__Trap   					//This handles the EXT_IRQ5 for PORT7.PIN0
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
#ifndef EXTINTERRUPT_PRV_H_
#define EXTINTERRUPT_PRV_H_

//=====================================================================================================================
//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
//=====================================================================================================================
                                        //port     //pin   //ext_func
//#define EXTINTERRUPT_LINE_LIST       {   \
//                                        {PORTB,     6,      NULL}    \
//                                     }


//#define EXTINTERRUPT_TOTAL_LINE        1

//=====================================================================================================================
/**
 * @brief  - This macro defines the External interrupt group priority.
 * @details- Interrupt priority must be assigned to interrupt as 0 priority means disable
 *              interrupt and 15 means highest priority for interrupt. This interrupt priority
 *              is for interrupt only.
 *
 * @param  - 0 - 15
 *
 * @note   - Following are the Examples\n
 *           "#define EXTINT_IRQ0_PRIORITY 		1"  	//The External IRQ3 having the lowest priority
 *           "#define EXTINT_IRQ3_PRIORITY 		15"  	//The External IRQ3 having the highest priority
 */
//=====================================================================================================================
#define EXTINT_IRQ0_PRIORITY           1
#define EXTINT_IRQ1_PRIORITY           1
#define EXTINT_IRQ2_PRIORITY           1
#define EXTINT_IRQ3_PRIORITY           1
#define EXTINT_IRQ4_PRIORITY           1
#define EXTINT_IRQ5_PRIORITY           1
#define EXTINT_IRQ6_PRIORITY           1
#define EXTINT_IRQ7_PRIORITY           1


#endif // EXTINTERRUPT_PRV_H_
