/**
 *  @file
 *  @defgroup   CLASS_B
 *  @brief      Basic description of file contents
 *
 *  @section    Applicable_Documents
 *                  List here all the applicable documents if needed. <tr>
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2015-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//-------------------------------------- Include Files ----------------------------------------------------------------
#ifndef COMPILER_DEFS_H_
#define COMPILER_DEFS_H_

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================

#include <intrinsics.h>
#ifndef _SYSTEM_BUILD
    #pragma system_include
#endif

//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------- Header ---------------------------------------------------------

//Firmware module shall use MICRO_IS_LITTLE_ENDIAN macro only.
#define LITTLE_ENDIAN

#ifdef BIG_ENDIAN
    #error "The Micro and Firmware supports only LITTLE_ENDIAN"
#endif

//---------------------------------------------------- Footer ---------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------

//Define a macro for zero-page memory
#define TINY

//Define a macro for non-zero-page memory
#define NEAR


// define a macro for far address memory
#define FAR


#define INTERRUPT_DIRECTIVE

#ifdef __IAR_SYSTEMS_ICC__
    #define PACKED  __packed

    // Macro that enables interrupts by using the CLI assembly instruction
    #define ENABLE_INTERRUPTS()     __enable_interrupt()

    // Macro that disables interrupts by using the SEI assembly instruction
    #define DISABLE_INTERRUPTS()    __disable_interrupt()

    // Macro to reset the system by executing an illegal instruction.
    // The nop that follows the illegal instruction is to prevent the optimizing
    // compiler from accidentally doing a SYSTEM_RESET() because it gets grouped
    // with other code.
    #define SYSTEM_RESET(){SYSTEM.PRCR.WORD = 0xA502; SYSTEM.SWRR =0xA501;SYSTEM.PRCR.WORD = 0xA500; }


    // Macro to spend CPU cycles by using the NOP assembly instruction
    #define NOP()                   asm("nop\n");
    // Macro to reset the watchdog timer.
    #define SERVICE_WATCHDOG()         IWDT.IWDTRR = 0x00; IWDT.IWDTRR = 0xFF;
	


    // Kick the counter makes it start counting
    #define __evenaccess

    //#pragma bitfields=reversed
 //   #pragma data_alignment=1
    //#pragma bit_order left

	#pragma section ="ISTACK"
	#define RESET_STACK_POINTER()  asm ("MVTC #SFE ISTACK:32,ISP");

	#define NO_INIT   __no_init
#else
    #define PACKED
    #define ENABLE_INTERRUPTS()
    #define DISABLE_INTERRUPTS()
    #define SYSTEM_RESET()
    #define NOP()
    #define SERVICE_WATCHDOG()                
	#define RESET_STACK_POINTER()
	#define NO_INIT
	#define __no_init

    #define __UNSIGNED_CHAR_MAX__   (0xFF)
    #define __SIGNED_CHAR_MAX__    (127)
    #define __SIGNED_CHAR_MIN__    (-128)
    #define __UNSIGNED_SHORT_MAX__ (0xFFFF)
    #define __SIGNED_SHORT_MAX__    (32767)
    #define __SIGNED_SHORT_MIN__    (-32768)
    #define __UNSIGNED_LONG_MAX__   (0xFFFFFFFF)
    #define __SIGNED_LONG_MIN__     (0x80000000)
    #define __SIGNED_LONG_MAX__     (0x7FFFFFFF)
#endif

#endif // COMPILER_DEFS_H_


