/**
 *  @file
 *  @defgroup   CLASS_B
 *  @brief      Thre's a default for each register which is applied to the register when Gpio__Initialize and
 *  Gpio__RefreshConfig are called.
 *  \ If the DEFAULT register is not defined it the specific register is not affected.
 *  \ If the DEFAULT register is defined and the MASK is not defined for that specific port the register will be
 *  full overwrite by the default.
 *  \ If the DEFAULT register is defined and the MASK is also defined for that specific port, the register will be
 *  affected by the DEFAULT value only on the bits set to 1 in the MASK define.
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
#ifndef GPIO_PRM_H_
	#define GPIO_PRM_H_

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
// DDR - 0 	- input
// DDR - 1 	- output
// PODR - 00 - LOW
// PODR - FF - HIGH
// ICR  - 00 - OUTPUT
// ICR  - FF-  INPUT
// PMR  - 0: Use pin as general I/O port.
// PMR  - 1: Use pin as I/O port for peripheral functions.

//#define PORT0_MASK                  	0xFF
//#define PORT0_PODR_DEFAULT            0x00
//#define PORT0_PDR_DEFAULT           	0xFF
//#define PORT0_PMR_MASK			  	0xFF
//#define PORT0_PMR_DEFAULT			  	0X00
//
//#define PORT1_MASK                  	0xFF
//#define PORT1_PODR_DEFAULT            0x00
//#define PORT1_PDR_DEFAULT           	0xFF
//#define PORT1_PMR_MASK			  	0xFF
//#define PORT1_PMR_DEFAULT			  	0X00
//
//#define PORT2_MASK                  	0xFF
//#define PORT2_PODR_DEFAULT            0x00
//#define PORT2_PDR_DEFAULT           	0xFF
//#define PORT2_PMR_MASK			  	0xFF
//#define PORT2_PMR_DEFAULT			  	0X00
//
//#define PORT3_MASK                  	0xFF
//#define PORT3_PODR_DEFAULT            0x00
//#define PORT3_PDR_DEFAULT           	0xFF
//#define PORT3_PMR_MASK			  	0xFF
//#define PORT3_PMR_DEFAULT			  	0X00
//
//#define PORT4_MASK                  	0xFF
//#define PORT4_PODR_DEFAULT            0x00
//#define PORT4_PDR_DEFAULT           	0xFF
//#define PORT4_PMR_MASK			  	0xFF
//#define PORT4_PMR_DEFAULT			  	0X00
//
//#define PORT5_MASK                  	0xFF
//#define PORT5_PODR_DEFAULT            0x00
//#define PORT5_PDR_DEFAULT           	0xFF
//#define PORT5_PMR_MASK			  	0xFF
//#define PORT5_PMR_DEFAULT			  	0X00
//
//#define PORT6_MASK                  	0xFF
//#define PORT6_PODR_DEFAULT            0x00
//#define PORT6_PDR_DEFAULT           	0xFF
//#define PORT6_PMR_MASK			  	0xFF
//#define PORT6_PMR_DEFAULT			  	0X00
//
//
//#define PORT7_MASK                  	0xFF
//#define PORT7_PODR_DEFAULT            0x00
//#define PORT7_PDR_DEFAULT           	0xFF
//#define PORT7_PMR_MASK			  	0xFF
//#define PORT7_PMR_DEFAULT			  	0X00
//
//#define PORT8_MASK                  	0xFF
//#define PORT8_PODR_DEFAULT            0x00
//#define PORT8_PDR_DEFAULT           	0xFF
//#define PORT8_PMR_MASK			  	0xFF
//#define PORT8_PMR_DEFAULT			  	0X00
//
//#define PORT9_MASK                  	0xFF
//#define PORT9_PODR_DEFAULT            0x00
//#define PORT9_PDR_DEFAULT           	0xFF
//#define PORT9_PMR_MASK			  	0xFF
//#define PORT9_PMR_DEFAULT			  	0X00
//
//#define PORTA_MASK                  	0xFF
//#define PORTA_PODR_DEFAULT            0x00
//#define PORTA_PDR_DEFAULT           	0xFF
//#define PORTA_PMR_MASK			  	0xFF
//#define PORTA_PMR_DEFAULT			  	0X00
//
//#define PORTB_MASK                  	0xFF
//#define PORTB_PODR_DEFAULT            0x00
//#define PORTB_PDR_DEFAULT           	0xFF
//#define PORTB_PMR_MASK			  	0xFF
//#define PORTB_PMR_DEFAULT			  	0X00
//
//#define PORTD_MASK                  	0xFF
//#define PORTD_PODR_DEFAULT            0x00
//#define PORTD_PDR_DEFAULT           	0xFF
//#define PORTD_PMR_MASK			  	0xFF
//#define PORTD_PMR_DEFAULT			  	0X00
//
//#define PORTE_MASK                  	0xFF
//#define PORTE_PODR_DEFAULT            0x00
//#define PORTE_PDR_DEFAULT           	0xFF
//#define PORTE_PMR_MASK			  	0xFF
//#define PORTE_PMR_DEFAULT			  	0X00
//
//! This directive controls the code that protects some operations about being interrupted.
//! IT accepts the options ENABLED / DISABLED
#define GPIO_PROTECTION_FEATURE   		ENABLED
//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================

#endif // GPIO_PRM_H_


