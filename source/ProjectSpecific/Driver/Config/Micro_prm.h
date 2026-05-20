/**
 *  @file
 *  @defgroup   CLASS_B

 *  @brief      Contains the public configuration/parameters for the Micro GDM for RX210.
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
#ifndef MICRO_PRM_H
    #define MICRO_PRM_H
#include "C_Extensions.h"
#include "uc.h"

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief  - Defines the Enabling or disabling of the Safety relevent test features
 *    @details- Below are the tests to be performed during boot and run-time -
 *              CPU Register test,
 *              Stack Test
 *              RAM Test
 *              Flash Test
 *              Watchdog Test
 *
 *              If not defined, it will be set ENABLED if CLASSB_FEATURE is ENABLED, DISABLED otherwise
 *
 *    @param  - ENABLED(1)    - Which Enables the ClassB Test. ClassB software shall enable this macro
 *              DISABLED(0)   – Which Disables the ClassB Test. ClassA software can disables this macro
 *
 *    @note -   "#define MICRO_SR_FEATURE_TEST                   ENABLED"
 *              "#define MICRO_SR_FEATURE_TEST                   DISABLED"
 */
#define MICRO_SR_FEATURE_TEST                       ENABLED

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief  - Defines whether to use the External/Internal Oscillator as Clock source
 *
 *    @param  - ENABLED   – Uses the HSE as the clock source
 *              DISABLED  – Uses the HSI as the clock source
 *
 *    @note -   "#define MICRO_EXTERNAL_CRYSTAL    ENABLED"
 *              "#define MICRO_EXTERNAL_CRYSTAL    DISABLED"
 */
#define MICRO_EXTERNAL_CRYSTAL              		DISABLED

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief  - Defines whether to use the main oscillator stabilization time. This is mostly depend on the external crystal,
 *              if This value greater than expected value then micro will wake up slowly.
 *
 *    @param  - 0-7   – Uses the stabilization time to stable PLL clock source according to LOCO (4MHz) clock
 *
 *    @note -   0 -	2 cycles		0.5us
 *    			1 - 1024 cycles		256us
 *    			2 - 2048 cycles		512us
 *    			3 - 4096 cycles		1.024ms
 *    			4 - 8192 cycles		2.048ms
 *    			5 - 16384 cycles	4.096ms
 *    			6 - 32768 cycles	8.192ms
 *    			7 - 65536 cycles	16.384ms
 *
 *              "#define MICRO_MAIN_OSCILLATOR_WAIT_COUNT    7" 	(wait time 65536 cycles)
 *
 *              by default(after reset) this value assigned as 4 = 8192 cycles
 *
 */

#define MICRO_MAIN_OSCILLATOR_WAIT_COUNT			4

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief  - Defines whether to use the PLL Oscillator feature for Clock source
 *				Available for both external and internal (HOCO) clock, not working yet it should be kept DISABLED by now.
 *    @param  - ENABLED   – Uses the PLL Oscillator as the clock source
 *              DISABLED  – Uses the Main/HOCO clock as source
 *
 *    @note -   "#define MICRO_PLL_FEATURE    	ENABLED" 	        PLL feature enabled
 *              "#define MICRO_PLL_FEATURE    	DISABLED" 	        PLL feature Disabled
 */
#define MICRO_PLL_FEATURE                   		ENABLED

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief   - Defines the HSE(High Speed External) Clock frequency, which ranges up to 20MHz(Max)
 *    @details - 1. The HSE clock frequency ranges up to 20MHz and the configuration value
 *                     should be within this range.
 *               2. HSE is recommended for Application which needs fine clock accuracy like WIDE Application
 *               3. HSE is selected as a PLL clock source if its connected
 *               4. This macro must be defined even if the system uses an internal oscillator as system clock
 *
 *    @param   - 1000000 to 20000000 (1MHz to 20MHz)
 *
 *    @note -  "#define MICRO_HIGH_SPEED_EXTERNAL_CLOCK   1000000"          If the External Clock is of 1MHz
 *              "#define MICRO_HIGH_SPEED_EXTERNAL_CLOCK   20000000"        If the External Clock is of 20MHz
 */
#define MICRO_HIGH_SPEED_EXTERNAL_CLOCK   			20000000

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief   - Defines the HSI(High Speed Internal) clock frequency.
 *    @details - This parameter defines the HSI clock frequency to use when MICRO_EXTERNAL_CRYSTAL is DISABLED
 *
 *    @param   - 32000000 (default), 64000000

 *    @note    - when MICRO_PLL_FEATURE is enabled, this parameter must be set to 32000000 or not defined
 */
#define MICRO_HIGH_SPEED_INTERNAL_CLOCK   			32000000

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief  - Divides the external / internal clock frequency if MICRO_PLL_FEATURE is ENABLED.
 *    @details- This macro divides the clock frequency when HSE or HSI (32MHz only) is used as the PLL clock source.
 *
 *    @param  - 0 = MICRO_HIGH_SPEED_xxx_CLOCK  / 1
 * 				1 = MICRO_HIGH_SPEED_xxx_CLOCK  / 2
 * 				2 = MICRO_HIGH_SPEED_xxx_CLOCK  / 4
 *
 * 	  @note   - Clock = (MICRO_HIGH_SPEED_xxx_CLOCK / <divider according to MICRO_PLL_DIVIDER>)\n
 * 					Final PLL output clock must be between 40MHz and 80MHz - do not go above 80MHz
 *    			HSI (HOCO) clock source must have parameter set as 2 or to not define this macro - 2 will be used.
 *
 * 	  @note -   "#define MICRO_HIGH_SPEED_EXTERNAL_CLOCK /  MICRO_PLL_DIVIDER"    (if MICRO_PLL_DIVIDER =1 then 20000000 / 2 = 10000000)
 *              "#define MICRO_HIGH_SPEED_EXTERNAL_CLOCK /  MICRO_PLL_DIVIDER"    (if MICRO_PLL_DIVIDER =0 then 20000000 / 1 = 20000000)
 */
#define MICRO_PLL_DIVIDER                 			2

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief   - Multiplies the PLL clock source for the clock.
 *    @details - This macro multiplies the PLL clock frequency when PLL is enabled and HSE or HSI (32MHz only) clock is used.
 *              Using the PLL it is recommended to rise the PLL output clock between 40MHz and 80MHz - do not go above 80MHz
 *
 *              Source clock is calculated using the below formula for clock frequency:
 *              Source clock = (MICRO_HIGH_SPEED_xxx_CLOCK / MICRO_PLL_DIVIDER) * ((MICRO_PLL_MULTIPLIER + 1) / 2)
 *
 *    @param  - 7  = freq * 4
 *    			8  = freq * 4.4
 * 				9  = freq * 5
 * 				10 = freq * 5.5
 * 				11 = freq * 6
 * 				12 = freq * 6.5
 * 				13 = freq * 7
 * 				14 = freq * 7.5
 * 				15 = freq * 8
 * 				16 = freq * 8.5
 * 				17 = freq * 9
 * 				18 = freq * 9.5
 * 				19 = freq * 10
 * 				20 = freq * 10.5
 * 				21 = freq * 11
 * 				21 = freq * 11.5
 * 				23 = freq * 12
 * 				24 = freq * 12.5
 * 				25 = freq * 13
 * 				26 = freq * 13.5
 * 				27 = freq * 14
 * 				28 = freq * 14.5
 * 				29 = freq * 15
 * 				30 = freq * 15.5
 *
 */

#define MICRO_PLL_MULTIPLIER              19

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief   - Divider the source clock for the System Clock (CPU, RAM, DTC)
 *    @details -This macro divides the internal source clock frequency
 *
 *
 *    @param  - 0 = 1
 * 				1 = 1/2
 * 				2 = 1/4
 * 				3 = 1/8
 * 				4 = 1/16
 * 				5 = 1/32
 * 				6 = 1/64
 *
 *	  @note - System Clock = Source Clock / <divider according to MICRO_SYSTEM_CLOCK_DIVIDER>
 *                Source Clock = (MICRO_HIGH_SPEED_xxx_CLOCK / MICRO_PLL_DIVIDER) * ((MICRO_PLL_MULTIPLIER + 1) / 2)
 *	  		 Max System Clock value = 80MHz
 *
 */
#define MICRO_SYSTEM_CLOCK_DIVIDER        0

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief   -Divides the system clock frequency by Selected value for Flash clock  select.
 *    @details -This macro divides the System clock frequency & generate the Flash Clock source for flash module.
 *
 *
 *    @param  - 0 = 1
 * 				1 = 1/2
 * 				2 = 1/4
 * 				3 = 1/8
 * 				4 = 1/16
 * 				5 = 1/32
 * 				6 = 1/64
 *
 * 	  @note   - Flash Clock = Source Clock / <divider according to MICRO_FLASH_CLOCK_DIVIDER>
 *                  Source Clock = (MICRO_HIGH_SPEED_xxx_CLOCK / MICRO_PLL_DIVIDER) * ((MICRO_PLL_MULTIPLIER + 1) / 2)
 * 	            Max FLASH Clock value = 32MHz.
 *
 */
#define MICRO_FLASH_CLOCK_DIVIDER         2


//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief   -Divides the system clock frequency by Selected value for Peripheral clock-A  select.
 *    @details -This macro divides the System clock frequency & generate the Peripheral Clock-A source for these peripherals:
 *    			MTU Timers and General PWM Timer GPTB
 *
 *
 *    @param  - 0 = 1
 * 				1 = 1/2
 * 				2 = 1/4
 * 				3 = 1/8
 * 				4 = 1/16
 * 				5 = 1/32
 * 				6 = 1/64
 *
 * 	  @note   - PCKA Clock = Source Clock / <divider according to MICRO_PCKA_CLOCK_DIVIDER>
 *                  Source Clock = (MICRO_HIGH_SPEED_xxx_CLOCK / MICRO_PLL_DIVIDER) * ((MICRO_PLL_MULTIPLIER + 1) / 2)
 * 	            Max PCKA Clock value = 80MHz.
 *
 */
#define MICRO_PCKA_CLOCK_DIVIDER          0

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief   - Divides the system clock frequency by Selected value for Peripheral clock-B  select.
 *    @details - This macro divides the System clock frequency & generate the Peripheral Clock-B source
 *    			 for all modules excpet Timers (MTU and GPTB) and Atod (S12AD).
 *
 *
 *    @param  - 0 = 1
 * 				1 = 1/2
 * 				2 = 1/4
 * 				3 = 1/8
 * 				4 = 1/16
 * 				5 = 1/32
 * 				6 = 1/64
 *
 * 	  @note   - PCKB Clock = (MICRO_HIGH_SPEED_xxx_CLOCK / MICRO_PLL_DIVIDER) * MICRO_PLL_MULTIPLIER / <divider according to MICRO_PCKB_CLOCK_DIVIDER>
 *                  Source Clock = (MICRO_HIGH_SPEED_xxx_CLOCK / MICRO_PLL_DIVIDER) * ((MICRO_PLL_MULTIPLIER + 1) / 2)
 * 	            Max PCKB Clock value = 40MHz.
 *
 */
#define MICRO_PCKB_CLOCK_DIVIDER          1

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief   - Divides the system clock frequency by Selected value for Peripheral clock-D  select.
 *    @details - This macro divides the System clock frequency & generate the Peripheral Clock-D source
 *    			 for S12AD (Atod) channels.
 *
 *
 *    @param  - 0 = 1
 * 				1 = 1/2
 * 				2 = 1/4
 * 				3 = 1/8
 * 				4 = 1/16
 * 				5 = 1/32
 * 				6 = 1/64
 *
 * 	  @note   - PCKD Clock = (MICRO_HIGH_SPEED_xxx_CLOCK / MICRO_PLL_DIVIDER) * MICRO_PLL_MULTIPLIER / <divider according to MICRO_PCKD_CLOCK_DIVIDER>
 *                  Source Clock = (MICRO_HIGH_SPEED_xxx_CLOCK / MICRO_PLL_DIVIDER) * ((MICRO_PLL_MULTIPLIER + 1) / 2)
 * 	            Max PCKD Clock value = 40MHz.
 *
 */
#define MICRO_PCKD_CLOCK_DIVIDER         1

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief   - Divides the Low speed (4MHz) clock by MICRO_LOWSPEED_SYSTEM_CLOCK_DIVIDER for System clock.
 *    @details - This macro divides the internal Low clock frequency (4MHz) in low speed mode.
 *    				i.e. 4Mhz/16 = 250Khz in low speed mode.
 *    			 Low speed clock reduce up to 62.5Mhz if  MICRO_LOWSPEED_SYSTEM_CLOCK_DIVIDER = 6 (max low speed)
 *
 *    @param  - 0 = 1
 * 				1 = 1/2
 * 				2 = 1/4
 * 				3 = 1/8
 * 				4 = 1/16
 * 				5 = 1/32
 * 				6 = 1/64
 *
 *	  @note - Low Speed System Clock = 4000000 / <divider according to MICRO_SYSTEM_CLOCK_DIVIDER>
 *
 */
#define MICRO_LOWSPEED_SYSTEM_CLOCK_DIVIDER        3

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief   - Divides the Low speed (4MHz) clock by MICRO_LOWSPEED_PERIPHERAL_CLOCK_DIVIDER for Peripherals clock (PCKA, PKCB, PCKD)
 *    @details - This macro divides the internal Low clock frequency (4MHz) in low speed mode.
 *                  i.e. 4Mhz/16 = 250Khz in low speed mode.
 *    			 Low speed clock reduce up to 62.5Mhz if  MICRO_LOWSPEED_SYSTEM_CLOCK_DIVIDER = 6 (max low speed)
 *
 *    @param  - 0 = 1
 * 				1 = 1/2
 * 				2 = 1/4
 * 				3 = 1/8
 * 				4 = 1/16
 * 				5 = 1/32
 * 				6 = 1/64
 *
 *	  @note - Low Speed System Clock = 4000000 / <divider according to MICRO_LOWSPEED_PERIPHERAL_CLOCK_DIVIDER>
 */
#define MICRO_LOWSPEED_PERIPHERAL_CLOCK_DIVIDER        3

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief   - Divides the Low speed (4MHz) clock by MICRO_LOWSPEED_FLASH_CLOCK_DIVIDER for Flash clock
 *    @details - This macro divides the internal Low clock frequency (4MHz) in low speed mode.
 *                  i.e. 4Mhz/16 = 250Khz in low speed mode.
 *    			 Low speed clock reduce up to 62.5Mhz if  MICRO_LOWSPEED_SYSTEM_CLOCK_DIVIDER = 6 (max low speed)
 *
 *    @param  - 0 = 1
 * 				1 = 1/2
 * 				2 = 1/4
 * 				3 = 1/8
 * 				4 = 1/16
 * 				5 = 1/32
 * 				6 = 1/64
 *
 *	  @note - Low Speed System Clock = 4000000 / <divider according to MICRO_LOWSPEED_FLASH_CLOCK_DIVIDER>
 */
#define MICRO_LOWSPEED_FLASH_CLOCK_DIVIDER        3

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This macro defines the Low Voltage monitor feature.
 *
 *    @note  ENABLED(1)    - Which Enables the LOW_VOLTAGE_MONITOR_FEATURE
 *              DISABLED(0)   – Which Disables the LOW_VOLTAGE_MONITOR_FEATURE
 */
#define MICRO_LOW_VOLTAGE_MONITOR_1_FEATURE         		DISABLED
//#define MICRO_LOW_VOLTAGE_MONITOR_2_FEATURE        		ENABLED

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief  - This macro defines the Low Voltage detection level for Voltage monitor1 & Voltage monitor2.(for Rx210)
 *
 *    @details -0 0 0 0: 4.15 V (Vdet1_0)   = 0
 *              0 0 0 1: 4.00 V (Vdet1_1)   = 1
 *              0 0 1 0: 3.85 V (Vdet1_2)   = 2
 *              0 0 1 1: 3.70 V (Vdet1_3)   = 3
 *              0 1 0 0: 3.55 V (Vdet1_4)   = 4
 *              0 1 0 1: 3.40 V (Vdet1_5)   = 5
 *              0 1 1 0: 3.25 V (Vdet1_6)   = 6
 *              0 1 1 1: 3.10 V (Vdet1_7)   = 7
 *              1 0 0 0: 2.95 V (Vdet1_8)   = 8
 *              1 0 0 1: 2.80 V (Vdet1_9)   = 9
 *              1 0 1 0: 2.65 V (Vdet1_A)   = 10
 *              1 0 1 1: 2.50 V (Vdet1_B)   = 11
 *              1 1 0 0: 2.35 V (Vdet1_C)   = 12
 *              1 1 0 1: 2.20 V (Vdet1_D)   = 13
 *              1 1 1 0: 2.05 V (Vdet1_E)   = 14
 *              1 1 1 1: 1.90 V (Vdet1_F)   = 15
 *
 *
 *  @note  - MICRO_VOLTAGE_DETTECTION_LEVEL     7           (Voltage monitor get interrupt on below 3.10v)
 *              MICRO_VOLTAGE_DETTECTION_LEVEL     14       (Voltage monitor get interrupt on below 2.05v)
 *
 *  @note     - Above configuration is done for Rx210 ..it may different for other micro
 *              please refer data sheet for other micro
 */
#define MICRO_VOLTAGE_DETTECTION_LEVEL        		8

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief  -  Watchdog Configurations are done in Config.icf file
 *
 *  @details- __OFS0 fuse register is used to configure the Watchdog
 *
 *  Option Function Select Register 0 (OFS0)
 *      b1 - (0)IWDT is automatically activated in auto-start mode after a reset
 *
 *      b3, b2 IWDTTOPS[1:0] IWDT Timeout Period Select b3 b2
 *          0 0: 1024 cycles (03FFh)
 *          0 1: 4096 cycles (0FFFh)
 *          1 0: 8192 cycles (1FFFh)
 *          1 1: 16384 cycles (3FFFh)
 *
 *      b7 to b4 IWDTCKS[3:0] IWDT Clock Frequency Division Ratio Select
 *          0 0 0 0:  1 (Cycle period: 131 ms)
 *          0 0 1 0:  1/16 (Cycle period: 2.10 s)
 *          0 0 1 1:  1/32 (Cycle period: 4.19 s)
 *          0 1 0 0:  1/64 (Cycle period: 8.39 s)
 *          1 1 1 1:  1/128 (Cycle period: 16.8 s)
 *          0 1 0 1:  1/256 (Cycle period: 33.6 s)
 *
 *  @note -  define exported symbol __OFS0           = 0xFFFFFF24;      Setting configures 524288 micro seconds timeout ( 4096 cycles with 1/16 division ration)
 *           define exported symbol __OFS0           = 0xFFFFFFFF;      Setting disables the watchdog
 */

#endif
