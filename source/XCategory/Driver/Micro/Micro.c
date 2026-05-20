/**
 *  @file
 *  @defgroup   CLASS_B
 *
 *  @brief      This module implements the standard API (Application Programming Interface) for
 *              Rx24T SRMicro module.
 *
 *  @details    This module provides the interface to the application to configure the controller and to perform the
 *              CLASSB safety relevant controller tests.
 *
 *              Configuring the Controller such as-
 *              Initializing microcontroller bus clock, configuring clock for microcontroller,
 *              Configures the controller to work either in slow, normal or sleep mode of operation,
 *              servicing Window and Independent watchdog,
 *              enabling/disabling or store/restoring of the interrupts,
 *              Providing FLASH size ,RAM size and ID of microcontroller,
 *              provision to detect Low voltage.
 *
 *              CLASS B safety-relevant controller test during boot as well as run time such as -
 *              CPU Register Test,
 *              Watchdog test,
 *              RAM test,
 *              Flash test
 *              stack test
 *
 *  @section    Applicable_Documents
 *                  List here all the applicable documents if needed. <tr>
 *
 *  $Header: $
 *
 *    @copyright  Copyright 2016-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "SRSystemConfig.h"
#include "uc.h"
#include "Micro.h"
#include "Micro_prv.h"
#include "SRException.h"
#include "Crc8.h"
#include "string.h"

#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
    #include "SRTaskSequence.h"
#endif

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief  - Defines the Enabling or disabling of the Safety relevant test features
 *    @details-
 *
 *    Below are the tests to be performed during boot and run-time -
 *    CPU Register test,
 *    Stack Test
 *    RAM Test
 *    Flash Test
 *    Watchdog Test
 *
 *    @param  - ENABLED(1)    - Which Enables the ClassB Test. ClassB software shall enable this macro
 *              DISABLED(0)   – Which Disables the ClassB Test. ClassA software can disables this macro
 *
 *    @note -   "#define MICRO_SR_FEATURE_TEST                   ENABLED"
 *              "#define MICRO_SR_FEATURE_TEST                   DISABLED"
 */
#if (CLASSB_FEATURE == ENABLED)
    #ifndef MICRO_SR_FEATURE_TEST
        #define MICRO_SR_FEATURE_TEST                               ENABLED
    #endif
#else
    #ifndef MICRO_SR_FEATURE_TEST
        #define MICRO_SR_FEATURE_TEST                               DISABLED
    #endif
#endif

#if(MICRO_SR_FEATURE_TEST == ENABLED)
	#include "SRData.h"
#endif

//=====================================================================================================================
/**
 *    @brief  - SRClock Monitor configuration
 *
 *    Procedure :
 *
 *    Step 1 :  Configure the MICRO_GENERATE_PERIODIC_INTERRUPT_FROM_INDEPENDENT_CLOCK_EVERY_NUMBER_OF_MILLISECONDS to non zero value.
 *              Recommenced value is 5000
 *
 *    Step 2 : In the interrupt call back function make sure to call the SRClockMonitor__MonitorExtClk() as below
 *              #define MICRO_INTERRUPT_FROM_INDEPENDENT_CLOCK_REACHED_THE_NUMBER_OF_MILLISECONDS(milliseconds)     SRClockMonitor__MonitorExtClk(milliseconds)
 *
 *    Step 3 : In the InterruptVector_prm.h file call the Micro__IndependentClockISR() from the INTERRUPTVECTOR__CAC_MENDF
 *              #define   INTERRUPTVECTOR__CAC_MENDF              Micro__IndependentClockISR
 */
//---------------------------------------------------------------------------------------------------------------------

//=====================================================================================================================
/**
 *    @brief  - This feature shall be for SRClockMonotor module
 *              This macro enables or disables the feature of generating the periodic interrupt after every number of milli seconds
 *    @details- It can generate in terms of 65.536ms resolution
 *
 *    This module does not prevent the configured value to be of the exact resolution
 *
 *    Procedure :
 *
 *    Step 1 :  Configure the MICRO_GENERATE_PERIODIC_INTERRUPT_FROM_INDEPENDENT_CLOCK_EVERY_NUMBER_OF_MILLISECONDS to non zero value.
 *              Recommenced value is 2000 milli seconds
 *
 *    Step 2 : In the interrupt call back function make sure to call the SRClockMonitor__MonitorExtClk() as below
 *              #define MICRO_INTERRUPT_FROM_INDEPENDENT_CLOCK_REACHED_THE_NUMBER_OF_MILLISECONDS(milliseconds)     SRClockMonitor__MonitorExtClk(milliseconds)
 *
 *    Step 3 : In the InterruptVector_prm.h file call the Micro__IndependentClockISR() from the INTERRUPTVECTOR__CAC_MENDF
 *              #define   INTERRUPTVECTOR__CAC_MENDF              Micro__IndependentClockISR
 *
 *
 *    @param  - 65 to 65536 milli seconds  - Enables the periodic interrupt as per the configuration
 *              0 - Disables the interrupt generation
 *
 *    @note   - Following are the Examples\n
 *              "#define MICRO_GENERATE_PERIODIC_INTERRUPT_FROM_INDEPENDENT_CLOCK_EVERY_NUMBER_OF_MILLISECONDS         2000"  // Interrupt generated every 2 second
 *              "#define MICRO_GENERATE_PERIODIC_INTERRUPT_FROM_INDEPENDENT_CLOCK_EVERY_NUMBER_OF_MILLISECONDS         0"  // no interrupt
 */
//---------------------------------------------------------------------------------------------------------------------
#ifndef MICRO_GENERATE_PERIODIC_INTERRUPT_FROM_INDEPENDENT_CLOCK_EVERY_NUMBER_OF_MILLISECONDS
    #if (SRCLOCKMONITOR_FEATURE == ENABLED)
        #define MICRO_GENERATE_PERIODIC_INTERRUPT_FROM_INDEPENDENT_CLOCK_EVERY_NUMBER_OF_MILLISECONDS         2000
    #else
        #define MICRO_GENERATE_PERIODIC_INTERRUPT_FROM_INDEPENDENT_CLOCK_EVERY_NUMBER_OF_MILLISECONDS         0
    #endif
#endif

//=====================================================================================================================
/**
 *    @brief  - Call-back function every time the independent clock interrupt occurs
 *
 *    @param  - User defined application function prototype
 *
 *    @note  -  " #include "SRClockMonitor.h"
 *              " #define MICRO_INTERRUPT_FROM_INDEPENDENT_CLOCK_REACHED_THE_NUMBER_OF_MILLISECONDS(milliseconds)     SRClockMonitor__MonitorExtClk(milliseconds) "
 *
 */
//=====================================================================================================================
	#if((MICRO_GENERATE_PERIODIC_INTERRUPT_FROM_INDEPENDENT_CLOCK_EVERY_NUMBER_OF_MILLISECONDS > 0) && (MICRO_SR_FEATURE_TEST == ENABLED))
    #include "SRClockMonitor.h"
    #define MICRO_INTERRUPT_FROM_INDEPENDENT_CLOCK_REACHED_THE_NUMBER_OF_MILLISECONDS(milliseconds)     SRClockMonitor__MonitorExtClk(milliseconds)
#endif


#define MICRO_MIN_IWDG_PRESCALER                0
#define MICRO_MIN_IWDG_CLOCK                    0
#define MICRO_IWDT_CLOCK_IN_HZ                (15000)

#ifndef MICRO_RELOCATABLE_VECTOR_TABLE
    #define MICRO_RELOCATABLE_VECTOR_TABLE    DISABLED
#endif

#ifndef MICRO_MAIN_OSCILLATOR_WAIT_COUNT
	#define MICRO_MAIN_OSCILLATOR_WAIT_COUNT						4
#endif

#ifndef MICRO_LOW_SPEED_TICK_TIMER
	#define MICRO_LOW_SPEED_TICK_TIMER			25
#endif

#ifndef MICRO_GENERATE_PERIODIC_INTERRUPT_FROM_INDEPENDENT_CLOCK_EVERY_NUMBER_OF_MILLISECONDS
	#define MICRO_GENERATE_PERIODIC_INTERRUPT_FROM_INDEPENDENT_CLOCK_EVERY_NUMBER_OF_MILLISECONDS 		0
#endif

	#if((MICRO_GENERATE_PERIODIC_INTERRUPT_FROM_INDEPENDENT_CLOCK_EVERY_NUMBER_OF_MILLISECONDS > 0) && (MICRO_SR_FEATURE_TEST == ENABLED))
    #define SRMICRO_CAC_IWDT_CLOCK_PRESCALER                            (8192)
    #define SRMICRO_CAC_INTERRUPT_GENERATED_EVERY_MILLI_SECONDS         ((1000 * SRMICRO_CAC_IWDT_CLOCK_PRESCALER) / MICRO_IWDT_CLOCK_IN_HZ)

    static uint16 Micro_CAC_Count_In_MS;
    static uint16 Micro_CAC_Ms_Divider;
	static uint16 N_Micro_CAC_Count_In_MS;
	static uint16 N_Micro_CAC_Ms_Divider;
#endif

#ifndef	MICRO_EXTERNAL_CRYSTAL
	#define MICRO_EXTERNAL_CRYSTAL		DISABLED
#endif

#ifndef	MICRO_PLL_FEATURE
	#define MICRO_PLL_FEATURE			DISABLED
#endif

#ifndef MICRO_HIGH_SPEED_EXTERNAL_CLOCK
    #error: "The MICRO_HIGH_SPEED_EXTERNAL_CLOCK must be defined as something in between 100000 to 20000000"
#endif

#if((MICRO_HIGH_SPEED_EXTERNAL_CLOCK < 1000000) || (MICRO_HIGH_SPEED_EXTERNAL_CLOCK > 20000000))
    #error: "The minimum MICRO_HIGH_SPEED_EXTERNAL_CLOCK is 1000000  & The maximum MICRO_HIGH_SPEED_EXTERNAL_CLOCK is 20000000"
#endif

#ifndef MICRO_HIGH_SPEED_INTERNAL_CLOCK
    #define MICRO_HIGH_SPEED_INTERNAL_CLOCK			32000000L
#endif

#if(MICRO_HIGH_SPEED_INTERNAL_CLOCK == 32000000)
	#define HSI_HOCO	HSI_HOCO_32000
	#define HSI_HSTS	0x05
#elif(MICRO_HIGH_SPEED_INTERNAL_CLOCK == 64000000)
	#define HSI_HOCO	HSI_HOCO_64000
	#define HSI_HSTS	0x06
#else
    #error: "MICRO_HIGH_SPEED_INTERNAL_CLOCK can be 32000000 or 64000000"
#endif

#define		MICRO_LOW_SPEED_INTERNAL_CLOCK			32000000L

//The watchdog is configured from the fuse bits defined in the Config.icf file
#define MICRO_WATCHDOG_FEATURE  ENABLED

//The Run time register test will be delayed by 2 seconds
#define PERIODIC_TEST_CALLING_RATE          100
#define MICRO_2_SECONDS_INITIAL_DELAY       (2000 / PERIODIC_TEST_CALLING_RATE)


// Clock source selection
#define PDL_CGC_CLK_LOCO            0x0000
#define PDL_CGC_CLK_HOCO            0x0100
#define PDL_CGC_CLK_MAIN            0x0200
#define PDL_CGC_CLK_SUB_CLOCK       0x0300
#define PDL_CGC_CLK_PLL             0x0400

#if(MICRO_PLL_FEATURE == ENABLED)
	#if(MICRO_EXTERNAL_CRYSTAL == ENABLED)
		#if (MICRO_PLL_DIVIDER == 0)
			#define PLL_DIV     	1
		#elif (MICRO_PLL_DIVIDER == 1)
			#define PLL_DIV     	2
		#elif (MICRO_PLL_DIVIDER == 2)
			#define PLL_DIV     	4
		#else
			#error "Invalid MICRO_PLL_DIVIDER option for HSE, the available options are 0,1 and 2"
		#endif
	#elif(!defined(MICRO_PLL_DIVIDER) || (MICRO_PLL_DIVIDER == 2))
		#define PLL_DIV     		4
	#else
		#error "Invalid MICRO_PLL_DIVIDER option for HSI, the available option is 2"
	#endif

	#if ((MICRO_PLL_MULTIPLIER >= 7) && (MICRO_PLL_MULTIPLIER <= 30))
		#define PLL_MULT_2			(MICRO_PLL_MULTIPLIER + 1)
	#else
		#error "Invalid MICRO_PLL_MULTIPLIER option, the available options are from 7 to 30"
	#endif
	#define		SCKCR3_VALUE		PDL_CGC_CLK_PLL
#else
	#define PLL_DIV     			1
	#define PLL_MULT_2				2
	#if(MICRO_EXTERNAL_CRYSTAL == ENABLED)
		#define		SCKCR3_VALUE	PDL_CGC_CLK_MAIN
	#else
		#define		SCKCR3_VALUE	PDL_CGC_CLK_HOCO
	#endif
#endif

#if (MICRO_SYSTEM_CLOCK_DIVIDER == 0)
    #define SYSTEM_CLK_DIV  1
#elif (MICRO_SYSTEM_CLOCK_DIVIDER == 1)
    #define SYSTEM_CLK_DIV  2
#elif (MICRO_SYSTEM_CLOCK_DIVIDER == 2)
    #define SYSTEM_CLK_DIV  4
#elif (MICRO_SYSTEM_CLOCK_DIVIDER == 3)
    #define SYSTEM_CLK_DIV  8
#elif (MICRO_SYSTEM_CLOCK_DIVIDER == 4)
    #define SYSTEM_CLK_DIV  16
#elif (MICRO_SYSTEM_CLOCK_DIVIDER == 5)
    #define SYSTEM_CLK_DIV  32
#elif (MICRO_SYSTEM_CLOCK_DIVIDER == 6)
    #define SYSTEM_CLK_DIV  64
#else
    #error "Invalid MICRO_SYSTEM_CLOCK_DIVIDER, valid range 0 to 6"
#endif


#if (MICRO_FLASH_CLOCK_DIVIDER == 0)
    #define FLASH_CLK_DIV  1
#elif (MICRO_FLASH_CLOCK_DIVIDER == 1)
    #define FLASH_CLK_DIV  2
#elif (MICRO_FLASH_CLOCK_DIVIDER == 2)
    #define FLASH_CLK_DIV  4
#elif (MICRO_FLASH_CLOCK_DIVIDER == 3)
    #define FLASH_CLK_DIV  8
#elif (MICRO_FLASH_CLOCK_DIVIDER == 4)
    #define FLASH_CLK_DIV  16
#elif (MICRO_FLASH_CLOCK_DIVIDER == 5)
    #define FLASH_CLK_DIV  32
#elif (MICRO_FLASH_CLOCK_DIVIDER == 6)
    #define FLASH_CLK_DIV  64
#else
    #error "Invalid MICRO_FLASH_CLOCK_DIVIDER, valid range 0 to 6"
#endif

#if (MICRO_PCKA_CLOCK_DIVIDER == 0)
    #define PCKA_CLK_DIV  1
#elif (MICRO_PCKA_CLOCK_DIVIDER == 1)
    #define PCKA_CLK_DIV  2
#elif (MICRO_PCKA_CLOCK_DIVIDER == 2)
    #define PCKA_CLK_DIV  4
#elif (MICRO_PCKA_CLOCK_DIVIDER == 3)
    #define PCKA_CLK_DIV  8
#elif (MICRO_PCKA_CLOCK_DIVIDER == 4)
    #define PCKA_CLK_DIV  16
#elif (MICRO_PCKA_CLOCK_DIVIDER == 5)
    #define PCKA_CLK_DIV  32
#elif (MICRO_PCKA_CLOCK_DIVIDER == 6)
    #define PCKA_CLK_DIV  64
#else
    #error "Invalid MICRO_PCKA_CLOCK_DIVIDER, valid range 0 to 6"
#endif

#if (MICRO_PCKB_CLOCK_DIVIDER == 0)
    #define PCKB_CLK_DIV  1
#elif (MICRO_PCKB_CLOCK_DIVIDER == 1)
    #define PCKB_CLK_DIV  2
#elif (MICRO_PCKB_CLOCK_DIVIDER == 2)
    #define PCKB_CLK_DIV  4
#elif (MICRO_PCKB_CLOCK_DIVIDER == 3)
    #define PCKB_CLK_DIV  8
#elif (MICRO_PCKB_CLOCK_DIVIDER == 4)
    #define PCKB_CLK_DIV  16
#elif (MICRO_PCKB_CLOCK_DIVIDER == 5)
    #define PCKB_CLK_DIV  32
#elif (MICRO_PCKB_CLOCK_DIVIDER == 6)
    #define PCKB_CLK_DIV  64
#else
    #error "Invalid MICRO_PCKB_CLOCK_DIVIDER, valid range 0 to 6"
#endif


#if (MICRO_PCKD_CLOCK_DIVIDER == 0)
    #define PCKD_CLK_DIV  1
#elif (MICRO_PCKD_CLOCK_DIVIDER == 1)
    #define PCKD_CLK_DIV  2
#elif (MICRO_PCKD_CLOCK_DIVIDER == 2)
    #define PCKD_CLK_DIV  4
#elif (MICRO_PCKD_CLOCK_DIVIDER == 3)
    #define PCKD_CLK_DIV  8
#elif (MICRO_PCKD_CLOCK_DIVIDER == 4)
    #define PCKD_CLK_DIV  16
#elif (MICRO_PCKD_CLOCK_DIVIDER == 5)
    #define PCKD_CLK_DIV  32
#elif (MICRO_PCKD_CLOCK_DIVIDER == 6)
    #define PCKD_CLK_DIV  64
#else
    #error "Invalid MICRO_PCKD_CLOCK_DIVIDER, valid range 0 to 6"
#endif

#if (MICRO_LOWSPEED_SYSTEM_CLOCK_DIVIDER == 0)
    #define MICRO_LOWSPEED_SYSTEM_CLK_DIV  1
#elif (MICRO_LOWSPEED_SYSTEM_CLOCK_DIVIDER == 1)
    #define MICRO_LOWSPEED_SYSTEM_CLK_DIV  2
#elif (MICRO_LOWSPEED_SYSTEM_CLOCK_DIVIDER == 2)
    #define MICRO_LOWSPEED_SYSTEM_CLK_DIV  4
#elif (MICRO_LOWSPEED_SYSTEM_CLOCK_DIVIDER == 3)
    #define MICRO_LOWSPEED_SYSTEM_CLK_DIV  8
#elif (MICRO_LOWSPEED_SYSTEM_CLOCK_DIVIDER == 4)
    #define MICRO_LOWSPEED_SYSTEM_CLK_DIV  16
#elif (MICRO_LOWSPEED_SYSTEM_CLOCK_DIVIDER == 5)
    #define MICRO_LOWSPEED_SYSTEM_CLK_DIV  32
#elif (MICRO_LOWSPEED_SYSTEM_CLOCK_DIVIDER == 6)
    #define MICRO_LOWSPEED_SYSTEM_CLK_DIV  64
#else
    #error "Invalid MICRO_LOWSPEED_SYSTEM_CLOCK_DIVIDER, valid range 0 to 6"
#endif

#if (MICRO_LOWSPEED_PERIPHERAL_CLOCK_DIVIDER == 0)
    #define MICRO_LOWSPEED_PERIPHERAL_CLK_DIV  1
#elif (MICRO_LOWSPEED_PERIPHERAL_CLOCK_DIVIDER == 1)
    #define MICRO_LOWSPEED_PERIPHERAL_CLK_DIV  2
#elif (MICRO_LOWSPEED_PERIPHERAL_CLOCK_DIVIDER == 2)
    #define MICRO_LOWSPEED_PERIPHERAL_CLK_DIV  4
#elif (MICRO_LOWSPEED_PERIPHERAL_CLOCK_DIVIDER == 3)
    #define MICRO_LOWSPEED_PERIPHERAL_CLK_DIV  8
#elif (MICRO_LOWSPEED_PERIPHERAL_CLOCK_DIVIDER == 4)
    #define MICRO_LOWSPEED_PERIPHERAL_CLK_DIV  16
#elif (MICRO_LOWSPEED_PERIPHERAL_CLOCK_DIVIDER == 5)
    #define MICRO_LOWSPEED_PERIPHERAL_CLK_DIV  32
#elif (MICRO_LOWSPEED_PERIPHERAL_CLOCK_DIVIDER == 6)
    #define MICRO_LOWSPEED_PERIPHERAL_CLK_DIV  64
#else
    #error "Invalid MICRO_LOWSPEED_PERIPHERAL_CLOCK_DIVIDER, valid range 0 to 6"
#endif

#if (MICRO_LOWSPEED_FLASH_CLOCK_DIVIDER == 0)
    #define MICRO_LOWSPEED_FLASH_CLK_DIV  1
#elif (MICRO_LOWSPEED_FLASH_CLOCK_DIVIDER == 1)
    #define MICRO_LOWSPEED_FLASH_CLK_DIV  2
#elif (MICRO_LOWSPEED_FLASH_CLOCK_DIVIDER == 2)
    #define MICRO_LOWSPEED_FLASH_CLK_DIV  4
#elif (MICRO_LOWSPEED_FLASH_CLOCK_DIVIDER == 3)
    #define MICRO_LOWSPEED_FLASH_CLK_DIV  8
#elif (MICRO_LOWSPEED_FLASH_CLOCK_DIVIDER == 4)
    #define MICRO_LOWSPEED_FLASH_CLK_DIV  16
#elif (MICRO_LOWSPEED_FLASH_CLOCK_DIVIDER == 5)
    #define MICRO_LOWSPEED_FLASH_CLK_DIV  32
#elif (MICRO_LOWSPEED_FLASH_CLOCK_DIVIDER == 6)
    #define MICRO_LOWSPEED_FLASH_CLK_DIV  64
#else
    #error "Invalid MICRO_LOWSPEED_FLASH_CLOCK_DIVIDER, valid range 0 to 6"
#endif

#if(MICRO_LOWSPEED_SYSTEM_CLK_DIV > 2)
	#define LOWSPEED_OPCCR	0x02
#else
	#define LOWSPEED_OPCCR	0x00
#endif


/* Low-speed on-chip oscillator control */
#define PDL_CGC_LOCO_ENABLE        0x00000010ul
#define PDL_CGC_LOCO_DISABLE      0x00000020ul

/* High-speed on-chip oscillator control */
#define PDL_CGC_HOCO_ENABLE        0x00000040ul
#define PDL_CGC_HOCO_DISABLE      0x00000080ul

/* High-speed on-chip oscillator frequency control */
#define HSI_HOCO_32000        0
#define HSI_HOCO_64000        3

/* High-speed on-chip oscillator power control */
#define PDL_CGC_HOCO_POWER_ON      0x00001000ul
#define PDL_CGC_HOCO_POWER_OFF      0x00002000ul

/* Main clock oscillator control */
#define PDL_CGC_MAIN_ENABLE        0x00004000ul
#define PDL_CGC_MAIN_DISABLE      0x00008000ul

/* Main clock oscillator type */
#define PDL_CGC_MAIN_RESONATOR      0x00010000ul
#define PDL_CGC_MAIN_EXTERNAL      0x00020000ul

/* Main clock oscillator forced oscillation control */
#define PDL_CGC_MAIN_FORCED_ENABLE    0x00040000ul
#define PDL_CGC_MAIN_FORCED_DISABLE    0x00080000ul

/* Main clock oscillator drive type 1 */
#define PDL_CGC_MAIN_CERAMIC_SMT_16_24  0x00100000ul
#define PDL_CGC_MAIN_CERAMIC_LEAD_16_24  0x00200000ul

/* Main clock oscillator drive type 2 */
#define PDL_CGC_MAIN_1_8        0x00400000ul
#define PDL_CGC_MAIN_8_16        0x00800000ul
#define PDL_CGC_MAIN_16_24        0x01000000ul

/* Oscillation Stop Detection control */
#define PDL_CGC_OSC_STOP_ENABLE      0x02000000ul
#define PDL_CGC_OSC_STOP_INTERRUPT    0x04000000ul
#define PDL_CGC_OSC_STOP_DISABLE    0x08000000ul
#define PDL_CGC_OSC_STOP_CLEAR_FLAG    0x10000000ul

/* Sub-clock oscillator drive ability */
#define PDL_CGC_SUB_CLOCK_CL_LOW    0x20000000ul
#define PDL_CGC_SUB_CLOCK_CL_STANDARD  0x40000000ul

/* Sub-clock oscillator control */
#define PDL_CGC_SUB_CLOCK_ENABLE    0x01u
#define PDL_CGC_SUB_CLOCK_DISABLE    0x02u

/* PLL control */
#define PDL_CGC_PLL_ENABLE        0x04u
#define PDL_CGC_PLL_DISABLE        0x08u

/* IWDT-dedicated low-speed on-chip oscillator control */
#define PDL_CGC_IWDTLOCO_ENABLE      0x10u
#define PDL_CGC_IWDTLOCO_DISABLE     0x20u

//=====================================================================================================================
//Variable section
//=====================================================================================================================
 const uint8 MICRO_ID[] = {'R','X','2','4','T'};
 static const MICRO_ID_TYPE MICRO_CPU_IDENTIFICATION = {(uint8 *)MICRO_ID,'5'};
static NO_INIT uint32 Micro_Execute_BootTest;

#if (MICRO_SR_FEATURE_TEST == ENABLED)
    static uint16 Micro_Initial_Delay;
    static uint16 NMicro_Initial_Delay;

    static BOOL_TYPE Micro_RunTimeRegisterTestStatus;
    static BOOL_TYPE NMicro_RunTimeRegisterTestStatus;
#endif

//---------------------------------------------------------------------------------------------------------------------
/**
 * List all the generic structures, variable, private function prototype
 */
#ifndef MICRO_SRPOWERMGR_FEATURE
    #define MICRO_SRPOWERMGR_FEATURE    DISABLED
#endif

#if (MICRO_SRPOWERMGR_FEATURE == ENABLED)
    #include "SRPowerMgr.h"
#endif

#define MICRO_RESETINFO_STRING_SIZE             44

PACKED typedef struct
{
    uint8 Header[MICRO_RESETINFO_STRING_SIZE];

    //The Reset member shall be always after the Header memeber
    MICRO_LAST_RESET_TYPE Reset;
    MICRO_LAST_RESET_TYPE Actual_Reset;
    MICRO_RESET_MODE_TYPE Mode;
    MICRO_WARM_RESET_ACTION_TYPE Warm_Reset_Actions;
    uint8 Loop_Reset_Count;
    uint8 Warm_Reset_Count;

    //This variable shall always be at the end of the structure
    uint8 Crc8_Data_Integrator;
}MICRO_RESET_INFO_HEADER_TYPE;

//! Holds the Clock status
static MICRO_CLOCK_DEF  Micro_ClocksStatus;

const uint8 MICRO_RESETINFO_HEADER[MICRO_RESETINFO_STRING_SIZE] =      {"Dream is not the thing you see in sleep but"};
const uint8 MICRO_RESETINFO_FOOTER[MICRO_RESETINFO_STRING_SIZE] =      {"it is that thing that doesn't let you sleep"};

#pragma location = ".RESET_INFO_HEADER"
static NO_INIT MICRO_RESET_INFO_HEADER_TYPE Micro_ResetInfo;

#pragma location = ".RESET_INFO_FOOTER"
static NO_INIT uint8 Micro_ResetInfo_Footer[MICRO_RESETINFO_STRING_SIZE];

//=====================================================================================================================
// CLASSB macros
//=====================================================================================================================

#define MICRO_RESETINFO_CLASSB_DATA_FROM      ((uint8 *)&Micro_ResetInfo.Reset)
#define MICRO_RESETINFO_CLASSB_DATA_SIZE      (sizeof(Micro_ResetInfo) - MICRO_RESETINFO_STRING_SIZE - 1)       // -1 to exclude the Crc location

#define MICRO_BOOT_TEST_CHECK                  0xABCDEFAB

//! Stack test patterns
#define STACK_TEST_PATTERN                    0x55
#define STACK_TEST_PATTERN_INV                0xAA
#define STACK_TEST_BKD                        0x00
#define STACK_TEST_BKD_INV                    0xFF

//"Whirlpool100Year"
#define STACK_TEST_PATTERN1                 0x72696857
#define STACK_TEST_PATTERN2                 0x6F6F706C
#define STACK_TEST_PATTERN3                 0x3030316C
#define STACK_TEST_PATTERN4                 0x72616559

//"EES Organization"
#define STACK_TEST_PATTERN5                 0x20534545
#define STACK_TEST_PATTERN6                 0x6167724F
#define STACK_TEST_PATTERN7                 0x617A696E
#define STACK_TEST_PATTERN8                 0x6E6F6974

#ifndef MICRO_CALLBACK_BEFORE_WATCHDOG_INIT
    #define MICRO_CALLBACK_BEFORE_WATCHDOG_INIT()
#endif

#define MICRO_BOOT_SEQUENCE_1               3
#define MICRO_BOOT_SEQUENCE_2               5
#define MICRO_BOOT_SEQUENCE_3               11
#define MICRO_BOOT_RAM_TEST_FLAG            0x5A000000
#define MICRO_BOOT_RAM_TEST_MASK            0xFF000000
#define MICRO_BOOT_RAM_TEST_SEQUENCE_MASK   0x000000FF

#define RUN_TIME_STACK_TEST_TRUE              0x00000080
#define RUN_TIME_STACK_TEST_COUNT_MASK        0x0000007F
#define RUN_TIME_STACK_TEST_PROP_MASK         0x000000FF

#ifndef MICRO_WARM_RESET_COUNTER_LIMIT
    #define MICRO_WARM_RESET_COUNTER_LIMIT  20
#endif

// Below symbols are exported from the linker file (config.icf)

#pragma section = "STACK_UNDERFLOW_SIGNATURE"
#pragma section = "STACK_OVERFLOW_SIGNATURE"

extern uint32  __ICFEDIT_region_RAM_start__;
extern uint32  __ICFEDIT_region_RAM_end__;

#define MICRO_RAM_START_ADDRESS         ((uint32)&__ICFEDIT_region_RAM_start__)
#define MICRO_RAM_END_ADDRESS           ((uint32)&__ICFEDIT_region_RAM_end__)

#define MICRO_STACK_TEST_START_ADDRESS         ((uint32)__section_begin("STACK_OVERFLOW_SIGNATURE"))
#define MICRO_STACK_TEST_END_ADDRESS           ((uint32)__section_begin("STACK_UNDERFLOW_SIGNATURE"))

extern uint32  MICRO_FLASH_START;
extern uint32  MICRO_FLASH_END;

#define MICRO_FLASH_START_ADDRESS   ((uint32 *)&MICRO_FLASH_START)
#define MICRO_FLASH_END_ADDRESS     ((uint32 *)&MICRO_FLASH_END)

#ifndef MICRO_SR_FEATURE_TEST
    #define MICRO_SR_FEATURE_TEST  DISABLED
#elif (MICRO_SR_FEATURE_TEST == ENABLED)
    /**
     * Ram Periodic Test
     */
    #ifndef MICRO_NUM_BYTE_FOR_RAM_CONTINUOUS_TEST
//When 4 words are processed per call then time taken to detect the fault is 25.6 seconds for 1KB Stack memory.
        #define MICRO_NUM_BYTE_FOR_RAM_CONTINUOUS_TEST  4
    #elif (MICRO_NUM_BYTE_FOR_RAM_CONTINUOUS_TEST > 127)
        #error :"MICRO_NUM_BYTE_FOR_RAM_CONTINUOUS_TEST macro value should not be more than 127 bytes per call"
    #endif

    // Below symbols are exported from the linker file (config.icf)
uint32 *Run_Time_Stack_Pointer;
uint32 *N_Run_Time_Stack_Pointer;
    /**
     * Flash Periodic Test
     *
     * The time taken for 1 word test is 5.9us were the system clock is 72MHz by the Inbuilt tool.
     * The time taken for 10 word test is 56.9us were the system clock is 72MHz by the Inbuilt tool.
     *
     */
    #ifndef MICRO_NUM_WORD_FOR_FLASH_CONTINUOUS_TEST
        //When 8 words are processed per call then time taken to detect the fault is 13.3 minutes for 256KB Flash
        #define MICRO_NUM_WORD_FOR_FLASH_CONTINUOUS_TEST   8
    #elif (MICRO_NUM_WORD_FOR_FLASH_CONTINUOUS_TEST > 255)
        #error :"MICRO_NUM_WORD_FOR_FLASH_CONTINUOUS_TEST macro value should not be more than 255 bytes per call"
    #endif

    // crc GDM should be included if the Flash test is enabled.
    #ifndef CRC_H
        #include "Crc16.h"
    #endif

    // symbol MICRO_FLASH_CRC created by the IELF tool, this holds the calculated CRC value on the flash memory.
    extern uint16 MICRO_FLASH_CRC;

    static uint16 Micro_Flash_Crc;
    static uint32 * Micro_Flash_Crc_Pt;
    static uint16 N_Micro_Flash_Crc;
    static uint32 * N_Micro_Flash_Crc_Pt;

    #define MICRO_CRC_INITIAL           0x0000
#endif

    //-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
static void MicroInitClk(void);
static void MicroHWInit(void);
static MICRO_LAST_RESET_TYPE MicroReadActualReset(void);

#if (MICRO_SR_FEATURE_TEST == ENABLED)
    static void MicroBootFlashTest(void);
    static void MicroBootWatchdogTest(void);
    static void CpuTestGPRsCouplingPartA(void);
    static void CpuTestGPRsCouplingPartB(void);
    static void CpuTestControl(void);
    static void CpuTestAccumulator(void);
    static void CpuTestPC(void);
    static uint32 TestPCTestFunction(uint32 value);
    static uint8 RamrunCpuTestGPRsCouplingPartA(void);
    static BOOL_TYPE MicroStartupRegisterTest(void);
    static BOOL_TYPE MicroRunRegisterTest(void);
    static uint32 * GetUnderflowSignatureLocation(void);
    static uint32 * GetOverFlowflowSignatureLocation(void);
#endif


static void MicroResetHandling(void);
static void MicroClearResetData(void);
static void MicroSetRamSignature(void);
static BOOL_TYPE MicroIsResetSignatureValid(void);
static void MicroValidateResetInfoDataCrc(void);
static void MicroUpdateResetInfoDataCrc(void);

#if (MICRO_SR_FEATURE_TEST == ENABLED)
    static void MicroBootFlashTest(void);
    static void MicroFailSafe(void);
#endif


//End of Generic Section ---------------------------------------------------------------------------------------------

// After boot test __iar_program_start which calls the void main(void)
extern void _iar_program_start( void );

//Create a lib_init() function, for the C initialization. This function will copy the initial values for
//static and global initialized variables from ROM to RAM, and initialize zero-initialized data to 0
#ifndef RAM_DATA_INITIALIZE
    extern void __iar_data_init2(void);
    #define RAM_DATA_INITIALIZE()   __iar_data_init2()
#endif

extern void main(void);

#define MICRO_BOOTTEST_WDTINIT()
#define MICRO_BOOTTEST_MICROHWINIT()                  MicroHWInit()
#define MICRO_BOOTTEST_CLKINIT()                      MicroInitClk()

#if (MICRO_SR_FEATURE_TEST == ENABLED)
#define MICRO_BOOTTEST_RAMTEST()                      __BootTimeRamTest()
#define MICRO_BOOTTEST_REGTEST()                      MicroStartupRegisterTest()
#define MICRO_BOOTTEST_FLASHTEST()                    MicroBootFlashTest()
#define MICRO_BOOTTEST_WDTEST()                       MicroBootWatchdogTest()
#define MICRO_RUNTIME_REGISTER_TEST()                 MicroRunRegisterTest()
#endif

#define MICRO_RAM_SIZE()     (MICRO_RAM_END_ADDRESS    -   MICRO_RAM_START_ADDRESS+1)
#define MICRO_FLASH_SIZE()   (MICRO_FLASH_END_ADDRESS  -   MICRO_FLASH_START_ADDRESS+1)
#define MICRO_CPU_ID()       ((MICRO_ID_TYPE * )(&MICRO_CPU_IDENTIFICATION))

//
extern void vector_table(void);
uint32 *Micro_Vector_Table_Ptr;


//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method initializes the Micro module
 *    @details  This method is used to initialize clock, Nested Vectored Interrupt (NVIC) and
 *              window watchdog configuration. It should be called prior to any other application method is called
 *              since it initializes micro module.
 *              The SRGpio module must be re-initialized if the Micro__Initialize() is called in the middle
 *              of the Application code.
 */
void Micro__Initialize(void)
{
	#if (MICRO_SR_FEATURE_TEST == ENABLED)
		register uint32 * pt_stack_test;
	#endif

    MicroInitClk();

    #if (MICRO_SR_FEATURE_TEST == ENABLED)
        SRData__UpdateShort(&Micro_Initial_Delay, &NMicro_Initial_Delay, MICRO_2_SECONDS_INITIAL_DELAY);

        //Initialize the flash periodic test variables.
        SRData__UpdateShort(&Micro_Flash_Crc, &N_Micro_Flash_Crc, MICRO_CRC_INITIAL);
        SRData__UpdateLong((void *) &Micro_Flash_Crc_Pt,(void *) &N_Micro_Flash_Crc_Pt, (uint32) MICRO_FLASH_START_ADDRESS);

        //Initialize the Ram periodic test variables.
        SRData__UpdateLong((void *)&Run_Time_Stack_Pointer, (void *)&N_Run_Time_Stack_Pointer,MICRO_STACK_TEST_START_ADDRESS);
        
        //Write the signatures over the stack top and bottom to detect
        pt_stack_test =(uint32*)MICRO_STACK_TEST_END_ADDRESS;
        pt_stack_test[3] = STACK_TEST_PATTERN4;
        pt_stack_test[2] = STACK_TEST_PATTERN3;
        pt_stack_test[1] = STACK_TEST_PATTERN2;
        pt_stack_test[0] = STACK_TEST_PATTERN1;

        pt_stack_test =(uint32*)MICRO_STACK_TEST_START_ADDRESS;
        pt_stack_test[0] = STACK_TEST_PATTERN5;
        pt_stack_test[1] = STACK_TEST_PATTERN6;
        pt_stack_test[2] = STACK_TEST_PATTERN7;
        pt_stack_test[3] = STACK_TEST_PATTERN8;

    #endif

    DISABLE_INTERRUPTS();

    //Assigns the interrupt vector table address to the INTB
    Micro_Vector_Table_Ptr = (uint32 *)vector_table;
    asm("MOV.L     #_vector_table:32,R1\n"
    "MVTC R1, INTB;\n");

    //refresh the wathcdog
    Micro__ServiceWatchdog();
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    It configure the microcontroller bus clock in low speed mode
 *    @details  This function initializes system bus frequency cpu clock/MICRO_LOWSPEED_SYSTEM_CLOCK_DIVIDER for low speed
 *              in power save mode. This method provides a way to switch from normal to slow mode of operation
 *              with this method system frequency reduce up to 1.5Mhz. make sure Flash clock should not go below 4Mhz
 *              so would better to keep low speed clock = 6.5Mhz.
 *              make sure when this method call then again initialize all peripheral like(UART,PWM,SPI,I2C etc)
 *    @image    html SRMicro_Low_Normal_Speed_Test.jpg
 *    Note - 1. The low speed peripheral clock should not be set less than system clock.
 *           2. Use the Internal clock source during the low speed.
 */

void Micro__SetLowSpeedMode(void)
{
	MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();

	MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
	#if((MICRO_GENERATE_PERIODIC_INTERRUPT_FROM_INDEPENDENT_CLOCK_EVERY_NUMBER_OF_MILLISECONDS > 0) && (MICRO_SR_FEATURE_TEST == ENABLED))
			SRData__CheckShort(&Micro_CAC_Ms_Divider, &N_Micro_CAC_Ms_Divider);
			SRData__UpdateShort(&Micro_CAC_Ms_Divider, &N_Micro_CAC_Ms_Divider, MICRO_LOW_SPEED_TICK_TIMER);
			SRData__CheckShort(&Micro_CAC_Ms_Divider, &N_Micro_CAC_Ms_Divider);
 	#endif

	SYSTEM.PRCR.WORD = 0xA503;

	SYSTEM.HOCOCR2.BIT.HCFRQ 	= HSI_HOCO_32000;
	SYSTEM.HOCOWTCR.BYTE 		= 0x05;
	SYSTEM.HOCOCR.BYTE = 0x00;
	while (0 == SYSTEM.OSCOVFSR.BIT.HCOVF)
	{
	   NOP();
	}

	SYSTEM.SCKCR.LONG = ((MICRO_LOWSPEED_FLASH_CLOCK_DIVIDER << 28) |
		(MICRO_LOWSPEED_SYSTEM_CLOCK_DIVIDER << 24) |
		(MICRO_LOWSPEED_PERIPHERAL_CLOCK_DIVIDER << 16) |
		(MICRO_LOWSPEED_PERIPHERAL_CLOCK_DIVIDER << 12) |
		(MICRO_LOWSPEED_PERIPHERAL_CLOCK_DIVIDER << 8) |
		(MICRO_LOWSPEED_PERIPHERAL_CLOCK_DIVIDER));
	SYSTEM.SCKCR3.WORD = PDL_CGC_CLK_HOCO;
	SYSTEM.MEMWAIT.BYTE = 0x00;
	SYSTEM.LOCOCR.BYTE = 0x01;
	SYSTEM.PLLCR2.BYTE = 0x01;
	SYSTEM.OPCCR.BYTE = LOWSPEED_OPCCR;
	while(1 == SYSTEM.OPCCR.BIT.OPCMTSF){
	   NOP();
	}
	SYSTEM.PRCR.WORD = 0xA500;

	Micro_ClocksStatus.ClockSource = MICRO_HI_CLOCK;
	Micro_ClocksStatus.XTAL_Frequency = MICRO_LOW_SPEED_INTERNAL_CLOCK;
	Micro_ClocksStatus.SYSCLK_Frequency = (MICRO_LOW_SPEED_INTERNAL_CLOCK  / MICRO_LOWSPEED_SYSTEM_CLK_DIV);
	Micro_ClocksStatus.FLASH_Frequency  = (MICRO_LOW_SPEED_INTERNAL_CLOCK  / MICRO_LOWSPEED_FLASH_CLK_DIV);
	Micro_ClocksStatus.PCLKA_Frequency  = (MICRO_LOW_SPEED_INTERNAL_CLOCK  / MICRO_LOWSPEED_PERIPHERAL_CLK_DIV);
	Micro_ClocksStatus.PCLKB_Frequency  = (MICRO_LOW_SPEED_INTERNAL_CLOCK  / MICRO_LOWSPEED_PERIPHERAL_CLK_DIV);
	Micro_ClocksStatus.PCLKD_Frequency  = (MICRO_LOW_SPEED_INTERNAL_CLOCK  / MICRO_LOWSPEED_PERIPHERAL_CLK_DIV);

    MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();

}

//---------------------------------------------------------------------------------------------------------------------
/**   @brief    This method configured the Low Voltage Detection if the feature is available.
 *    @details  For Voltage monitor1 interrupt occurs on VCC < 3.9v
 *    @image    html SRMicro_LVD.jpg
 *
 */

void Micro__ConfigureLvd(void)
{
    #if(MICRO_LOW_VOLTAGE_MONITOR_1_FEATURE == ENABLED)
    {
        SYSTEM.PRCR.WORD = 0xA508;
        SYSTEM.LVCMPCR.BIT.LVD1E = 0;
        SYSTEM.LVCMPCR.BIT.LVD2E = 0;
        SYSTEM.LVDLVLR.BIT.LVD1LVL = MICRO_VOLTAGE_DETTECTION_LEVEL;			// Voltage Detection 1 Level Select (Standard voltage during drop in voltage = 3.10v)
        SYSTEM.LVD1CR0.BIT.LVD1FSAMP = 0;
        SYSTEM.LVD1CR0.BIT.LVD1DFDIS = 1;   		// Disable the digital filter
        SYSTEM.LVD1CR0.BIT.LVD1RI =	0;      		// Voltage monitoring 1 interrupt enabled when Vdet1 is  crossed
        SYSTEM.LVD1CR1.BIT.LVD1IDTSEL = 1;			// test CMPA1 < CVREFA
        SYSTEM.LVD1CR1.BIT.LVD1IRQSEL = 0;			// 0: Non-maskable interrupt   1: Maskable interrupt
        SYSTEM.LVCMPCR.BIT.LVD1E = 1;				// 1: Voltage detection 1 and comparator A1 circuit are enabled
        Micro__DelayNumNops(50);					// delay
        SYSTEM.LVD1CR0.BIT.LVD1CMPE = 1;			// Comparator A1 circuit comparison result output is   enabled.
        Micro__DelayNumNops(50);
        SYSTEM.LVD1SR.BIT.LVD1DET = 0;              // 0: Vdet1 passage detection clear
        ICU.NMIER.BIT.LVD1EN = 1;
        SYSTEM.LVD1CR0.BIT.LVD1RIE = 1;				// Voltage Monitoring 1/Comparator A1  Interrupt/Reset Enable
        SYSTEM.PRCR.WORD = 0xA500;

    }
    #elif(MICRO_LOW_VOLTAGE_MONITOR_2_FEATURE == ENABLED)
    {
        SYSTEM.PRCR.WORD = 0xA508;
        SYSTEM.LVCMPCR.BIT.LVD1E = 0;
        SYSTEM.LVCMPCR.BIT.LVD2E = 0;
        SYSTEM.LVDLVLR.BIT.LVD2LVL = MICRO_VOLTAGE_DETTECTION_LEVEL;	// Voltage Detection 1 Level Select (Standard voltage during drop in voltage = 3.10v)
        SYSTEM.LVD2CR0.BIT.LVD2FSAMP = 0;
        SYSTEM.LVD2CR0.BIT.LVD2DFDIS = 1;	// Disable the digital filter
        SYSTEM.LVD2CR0.BIT.LVD2RI = 0;		// Voltage monitoring 1 interrupt enabled when Vdet1 is  crossed
        SYSTEM.LVD2CR1.BIT.LVD2IDTSEL = 1;	// test CMPA1 < CVREFA
        SYSTEM.LVD2CR1.BIT.LVD2IRQSEL = 0;	// 0: Non-maskable interrupt   1: Maskable interrupt
        SYSTEM.LVCMPCR.BIT.LVD2E = 1;		// 1: Voltage detection 1 and comparator A1 circuit are enabled
        Micro__DelayNumNops(50);			// delay
        SYSTEM.LVD2CR0.BIT.LVD2CMPE = 1;	// Comparator A1 circuit comparison result output is   enabled.
        Micro__DelayNumNops(50);
        SYSTEM.LVD2SR.BIT.LVD2DET = 0;		// 0: Vdet1 passage detection clear
        ICU.NMIER.BIT.LVD2EN = 1;
        SYSTEM.LVD2CR0.BIT.LVD2RIE = 1;		// Voltage Monitoring 1/Comparator A1  Interrupt/Reset Enable
        SYSTEM.PRCR.WORD = 0xA500;

    }
    #endif
}
//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief This method should be called from the Low Voltage detection interrupt handle which is application specific.
 *        This function only clear the register related to the interruption if need.
 *        This is not the handler for the interrupt, this code should be managed by the Application specific code which knows
 *        what must be done during the LVD ISR.
 */
void Micro__ClearLvdIsrRegisters(void)
{
    #if (MICRO_LOW_VOLTAGE_MONITOR_1_FEATURE == ENABLED)
        SYSTEM .PRCR.WORD = 0xA508;
        SYSTEM .LVD1SR.BIT.LVD1DET = 0;		         //Clear the voltage status flag
        SYSTEM .PRCR.WORD = 0xA500;
    #elif(MICRO_LOW_VOLTAGE_MONITOR_2_FEATURE == ENABLED)
        SYSTEM.PRCR.WORD = 0xA508;
        SYSTEM.LVD2SR.BIT.LVD2DET = 0;		         //Clear the voltage status flag
        SYSTEM.PRCR.WORD = 0xA500;
    #endif
}
//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief This method returns the current state of the LVD
 * @return MICRO_LVD_DISABLED_NOT_DETECTING,MICRO_LVD_DISABLED_DETECTING,MICRO_LVD_ENABLED_NOT_DETECTING or  MICRO_LVD_ENABLED_DETECTING
 */
MICRO_LVD_STATUS_TYPE  Micro__GetLvdStatus(void)
 {
	MICRO_LVD_STATUS_TYPE lvdreturn;

	lvdreturn = MICRO_LVD_DISABLED;

	#if (MICRO_LOW_VOLTAGE_MONITOR_1_FEATURE == ENABLED)
		if (SYSTEM .LVD1SR.BIT.LVD1DET == 1)
		{
			lvdreturn = MICRO_LVD_ENABLED_DETECTING;
		}
		else
		{
			lvdreturn = MICRO_LVD_ENABLED_NOT_DETECTING;
		}
	#elif (MICRO_LOW_VOLTAGE_MONITOR_2_FEATURE == ENABLED)
		if(SYSTEM.LVD2SR.BIT.LVD2DET == 1)
		{
			lvdreturn = MICRO_LVD_ENABLED_DETECTING;
		}
		else
		{
			lvdreturn = MICRO_LVD_ENABLED_NOT_DETECTING;
		}
	#endif

	return (lvdreturn);
}

//------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This clock is generated by the CAC module periodically
 *    @details  As per the configuration the interrupt is generated every 65.536 milli seconds
 *
 *              Calls the handler when the time reaches to the configured one
 */
#if((MICRO_GENERATE_PERIODIC_INTERRUPT_FROM_INDEPENDENT_CLOCK_EVERY_NUMBER_OF_MILLISECONDS > 0) && (MICRO_SR_FEATURE_TEST == ENABLED))
void Micro__IndependentClockISR(void)
{
    //Clear all the flags
    CAC.CAICR.BIT.MENDFCL   = 1;
    CAC.CAICR.BIT.OVFFCL    = 1;
    CAC.CAICR.BIT.FERRFCL   = 1;

	SRData__CheckShort(&Micro_CAC_Ms_Divider, &N_Micro_CAC_Ms_Divider);
	SRData__CheckShort(&Micro_CAC_Count_In_MS, &N_Micro_CAC_Count_In_MS);
	SRData__UpdateShort(&Micro_CAC_Count_In_MS, &N_Micro_CAC_Count_In_MS, (Micro_CAC_Count_In_MS + SRMICRO_CAC_INTERRUPT_GENERATED_EVERY_MILLI_SECONDS));
	SRData__CheckShort(&Micro_CAC_Count_In_MS, &N_Micro_CAC_Count_In_MS);

    if (Micro_CAC_Count_In_MS > MICRO_GENERATE_PERIODIC_INTERRUPT_FROM_INDEPENDENT_CLOCK_EVERY_NUMBER_OF_MILLISECONDS)
    {
        MICRO_INTERRUPT_FROM_INDEPENDENT_CLOCK_REACHED_THE_NUMBER_OF_MILLISECONDS(Micro_CAC_Count_In_MS / Micro_CAC_Ms_Divider);
		SRData__UpdateShort(&Micro_CAC_Count_In_MS, &N_Micro_CAC_Count_In_MS, 0);
    }
}
#endif

//---------------------------------------------------------------------------------------------------------------------
// Class B Only methods -----------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------

/**
 * @brief This method overwrites the default __low_level_init and in a class B project it calls the Micro__BootTest
 * @return always 1
 */
#if (MICRO_RELOCATABLE_VECTOR_TABLE == DISABLED)
#pragma optimize=none
int __low_level_init ( void )
{
    // If the memory doesn't contain the signature it assumes that this is a power up or reset with the system running
    // since in the end of Micro__BootTest we flush the signature.
    if (Micro_Execute_BootTest != MICRO_BOOT_TEST_CHECK)
    {

        // IT goes to Micro__BootTest and from this call it doesn't come back.
        Micro__BootTest();
    }
    // This code is only executed if Micro__BootTest is not called, since that function doesn't return
    Micro_Execute_BootTest = 0xFFFFFFFF;
    return (1);
}
#endif

//---------------------------------------------------------------------------------------------------------------------
/**
 * List all the generic API's used across different micro
 */

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method performs the Boot test during the system boot.
 *    @details  This method is the first function to be executed in the system and from this function the code
 *              goes to the main function.
 *
 *              This method is responsible for:
 *              CPU Register Boot Test,
 *              Watchdog Boot test,
 *              RAM MarchC test,
 *              Flash Boot test
 *              and writing stack test pattern at the boundaries of stack memory.
 *              After this it calls the system startup routine.
 *
 *
 *              Note-1. The Independent watchdog refresh time should be big enough to perform the boot test
 *                   2. The boot test should not be performed when the application is running.
 */
#pragma optimize=none
INTERRUPT_DIRECTIVE void Micro__BootTest(void)
{
    #if (MICRO_SR_FEATURE_TEST == ENABLED)
    // Byte 3 - RAM March C running keyword
    // Byte 2 - save_reset_status
    // Byte 1 - save_reset_sync
    // Byte 0 - counter
        register uint32 save_reset_value;
        register uint32 tmp_data;
        register uint32 counter;
        register uint32 mask;
    #endif


    MICRO_BOOTTEST_MICROHWINIT();
    #if (MICRO_SR_FEATURE_TEST == ENABLED)
        //-----------------------------------------------------------------------------------------------------------------
        // CLASSB Test : Full register test
        //
        //Its mandatory to test all the CPU register test
        //-----------------------------------------------------------------------------------------------------------------
        if (FALSE == MICRO_BOOTTEST_REGTEST())
        {
            MicroFailSafe();
        }
    #endif

    //This function realizes the reset mode
    MicroResetHandling();
    #if (MICRO_SR_FEATURE_TEST == ENABLED)
        save_reset_value = 1;
    #endif

    if (Micro__GetResetMode() == MICRO_RESET_MODE_COLD)
    {
        RAM_DATA_INITIALIZE();
    }

    #if (MICRO_SRPOWERMGR_FEATURE == ENABLED)
        SRPowerMgr__Initialize();
    #endif

    MICRO_CALLBACK_BEFORE_WATCHDOG_INIT();

    //Initialize the watchdog
    MICRO_BOOTTEST_WDTINIT();
    #if (MICRO_SR_FEATURE_TEST == ENABLED)
        save_reset_value++;
    #endif

    //Initializes the system clock
    MICRO_BOOTTEST_CLKINIT();

    #if (MICRO_SR_FEATURE_TEST == ENABLED)
        save_reset_value++;
        MicroValidateResetInfoDataCrc();
        if ((Micro_ResetInfo.Warm_Reset_Actions & MICRO_WARM_RESET_ACTION_SKIP_CLASSB_TEST) == 0)
        {

            if (save_reset_value != MICRO_BOOT_SEQUENCE_1)
            {
              MicroFailSafe();
            }

            //Skip storing the reset reason as this is the intended reset for test
            Micro__EnableWarmResetAction(MICRO_WARM_RESET_ACTION_SKIP_WATCHDOG_TEST);

            MICRO_BOOTTEST_WDTEST();
            save_reset_value++;
            SERVICE_WATCHDOG();

            MICRO_BOOTTEST_FLASHTEST();
            save_reset_value++;
            SERVICE_WATCHDOG();

            //Skip the ClassB test during warm reset
            Micro__EnableWarmResetAction(MICRO_WARM_RESET_ACTION_SKIP_CLASSB_TEST);
        }
        else
        {
            save_reset_value += 2;
        }

        if (save_reset_value != MICRO_BOOT_SEQUENCE_2)
        {
          MicroFailSafe();
        }
    #endif

    MicroValidateResetInfoDataCrc();
    if (Micro_ResetInfo.Mode == MICRO_RESET_MODE_COLD)
    {
        MicroValidateResetInfoDataCrc();

        #if (MICRO_SR_FEATURE_TEST == ENABLED)
            //Save reset status on Auto register as March C test will screw the all ram memory content
            save_reset_value   |=   (*(uint8 *)(&Micro_ResetInfo.Loop_Reset_Count)) << 8;
            save_reset_value   |=   ((*(uint8 *)(&Micro_ResetInfo.Reset)) << 16);

            //-----------------------------------------------------------------------------------------------------------------
            // CLASSB Test : RAM MARCH C Test
            //
            //This test is used to validate the volatile memory by using the MARCH C test
            //-----------------------------------------------------------------------------------------------------------------
            SERVICE_WATCHDOG();

            save_reset_value |= MICRO_BOOT_RAM_TEST_FLAG;

            //=>W0
            for (counter = MICRO_RAM_START_ADDRESS; counter <= MICRO_RAM_END_ADDRESS; counter++)
            {
                *((uint8 *)counter) = 0;
            }
            save_reset_value++;
            //=>(R0, W1)
            for (counter = MICRO_RAM_START_ADDRESS; counter <= MICRO_RAM_END_ADDRESS; counter++)
            {
                if (*((uint8 *)counter) != 0)
                {
                    save_reset_value &= ~MICRO_BOOT_RAM_TEST_FLAG;
                }
                *((uint8 *)counter) = 0xFF;
            }
            save_reset_value++;
            SERVICE_WATCHDOG();

            //=>(R1, W0)
            for (counter = MICRO_RAM_START_ADDRESS; counter <= MICRO_RAM_END_ADDRESS; counter++)
            {
                if (*((uint8 *)counter) != 0xFF)
                {
                    save_reset_value &= ~MICRO_BOOT_RAM_TEST_FLAG;
                }
                *((uint8 *)counter) = 0x0;
            }
            save_reset_value++;
            //<=(R0, W1)
            for (counter = MICRO_RAM_END_ADDRESS; counter >= MICRO_RAM_START_ADDRESS; counter--)
            {
                if (*((uint8 *)counter) != 0)
                {
                    save_reset_value &= ~MICRO_BOOT_RAM_TEST_FLAG;
                }
                *((uint8 *)counter) = 0xFF;
            }
            save_reset_value++;

            SERVICE_WATCHDOG();

            //<=(R1, W0)
            for (counter = MICRO_RAM_END_ADDRESS; counter >= MICRO_RAM_START_ADDRESS; counter--)
            {
                if (*((uint8 *)counter) != 0xFF)
                {
                    save_reset_value &= ~MICRO_BOOT_RAM_TEST_FLAG;
                }
                *((uint8 *)counter) = 0x0;
            }
            save_reset_value++;

            //=>R0
            for (counter = MICRO_RAM_START_ADDRESS; counter <= MICRO_RAM_END_ADDRESS; counter++)
            {
                if (*((uint8 *)counter) != 0)
                {
                    save_reset_value &= ~MICRO_BOOT_RAM_TEST_FLAG;
                }
            }
            save_reset_value++;
            if ((save_reset_value & MICRO_BOOT_RAM_TEST_MASK) != MICRO_BOOT_RAM_TEST_FLAG)
            {
                //If the test fails
                MicroFailSafe();
            }

            SERVICE_WATCHDOG();

            for (counter = MICRO_RAM_START_ADDRESS; counter <= MICRO_RAM_END_ADDRESS; counter += 4)
            {
                tmp_data = *((uint32 *) counter);
                SERVICE_WATCHDOG();

                for (mask = 1; mask > 0; mask = (mask << 1))
                {
                    *((uint32 *) counter) = mask;
                    if (*((uint32 *) counter) != mask)
                    {
                        MicroFailSafe();

                    }
                }
                *((uint32 *) counter) = tmp_data;
            }

            //refresh the watch dog
            SERVICE_WATCHDOG();
            if ((save_reset_value & MICRO_BOOT_RAM_TEST_SEQUENCE_MASK) != MICRO_BOOT_SEQUENCE_3)
            {
                MicroFailSafe();
            }

            //restore the reset status
            MicroClearResetData();
            (*(uint8 *)(&Micro_ResetInfo.Reset))        = (save_reset_value >> 16) & 0xFF;
            (*(uint8 *)(&Micro_ResetInfo.Loop_Reset_Count)) = (save_reset_value >> 8) & 0xFF;
            Micro_ResetInfo.Actual_Reset.WATCHDOG           = 1;

            MicroUpdateResetInfoDataCrc();

            Micro__EnableWarmResetAction(MICRO_WARM_RESET_ACTION_SKIP_CLASSB_TEST);
        #endif
		Micro_Execute_BootTest = MICRO_BOOT_TEST_CHECK;
        // Go to compiler startup
        _iar_program_start();
    }
    else
    {
        main();
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method performs volatile memory (CPU register, Stack) test periodically.
 *    @details  This method is responsible for:
 *              CPU Registers Test,
 *              Stack memory complete test
 *              Stack overflow and underflow test.
 *
 *              MICRO_NUM_BYTE_FOR_RAM_CONTINUOUS_TEST configuration macro defined in the SRMicro_prv.h file
 *              Defines how many bytes will be processed during each interaction of the Continuous stack memory Test.
 *
 *
 *              The time taken for complete stack memory test is calculated below-
 *              FULL RAM TEST (in ms) = (Stack Size/ MICRO_NUM_BYTE_FOR_RAM_CONTINUOUS_TEST) *
 *                                       Call rate(of Micro__RamTest())
 *
 *             For example-
 *              Stack memory  size is 2048bytes,  number of bytes processed in each call are 4 and the call rate is 100ms then,
 *              FULL  Stack memory(in ms) =  (2048/4)*100 ms
 *                                        =  51200 ms
 *
 *              Along with this it provides the flow control log and exception control for each tests.
 *
 *              This API is been called from ApplienceMgr Thread at every 100ms
 */
#pragma optimize=none
void Micro__SRRamTest(void)
{
    #if (MICRO_SR_FEATURE_TEST == ENABLED)
        //Maximum 4 variables can be assigned as register type. More than that could cause problem.
        //Used to point the Ram location and its adjacent location  on which DC coupling RAM test is performed
        register uint8 *stack_test_ptr;
        register uint8 *stack_next_location_ptr;
        register uint8 *stack_previous_location_ptr;

        //Used to hold the data of a RAM memory location on which the RAM test is conducted
        //Byte3 - ram_next_location_data
        //Byte2 - ram_current_location_data
        //Byte1 - ram_previous_location_data
        //Byte 0 - BIT7      - result - test result
        //       - BIT6-BIT0 - counter, number of bytes processed
	    register uint32 stack_test_data;

        MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();

        #if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
            SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_MICRO_SRRAMTEST_ENTER);
        #endif

        //-----------------------------------------------------------------------------------------------------------------
        // CLASSB Test : CPU run time Test
        //
        //Tests the R0-R7 registers
        //If any error is found an exception will be thrown.
        //-----------------------------------------------------------------------------------------------------------------
        MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();

        if (FALSE == MICRO_RUNTIME_REGISTER_TEST())
        {
            //If the test fails throw test fail exception
            SRException__Queue(SREXCEPTION_MICRO_CPU_REGISTER_TEST,0,0);
        }

        //Restore Interrupts
        MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();

        //-----------------------------------------------------------------------------------------------------------------
        // CLASSB Test : RAM periodic Test
        //
        // This test is used to validate the volatile memory
        //-----------------------------------------------------------------------------------------------------------------

        //Refresh the watchdog
        Micro__ServiceWatchdog();

        // Check if ram pointer is not corrupted
        if(SRData__CheckLong((uint32 PACKED *)&Run_Time_Stack_Pointer,(uint32 PACKED *)&N_Run_Time_Stack_Pointer)==SRDATA_OK)
        {
            //Disable the interrupt during test
            MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();

            stack_test_data       = RUN_TIME_STACK_TEST_TRUE;

            //assign the ram location to be tested to the register variable
            stack_test_ptr = (uint8 *)Run_Time_Stack_Pointer;
            stack_next_location_ptr = (uint8 *)stack_test_ptr+1;
            stack_previous_location_ptr = (uint8 *)(stack_test_ptr - 1);

            for(stack_test_data &= ~RUN_TIME_STACK_TEST_COUNT_MASK; (stack_test_data & RUN_TIME_STACK_TEST_COUNT_MASK) < MICRO_NUM_BYTE_FOR_RAM_CONTINUOUS_TEST; stack_test_data++)
            {
                //Check for the RAM boundaries
                if ( stack_test_ptr == (uint8 *)MICRO_STACK_TEST_START_ADDRESS)
                {
                    stack_next_location_ptr = (uint8 *)(stack_test_ptr + 1);
                    stack_previous_location_ptr = (uint8 *)(stack_test_ptr + 2);
                }

                if ( stack_test_ptr == (uint8 *)MICRO_STACK_TEST_END_ADDRESS)
                {
                    stack_next_location_ptr = (uint8 *)(stack_test_ptr - 2);
                    stack_previous_location_ptr = (uint8 *)(stack_test_ptr - 1);
                }

                //store the data value into registers on which RAM test is done
                stack_test_data = ((*stack_test_ptr) << 16)  | (((*stack_next_location_ptr) << 24)) | ((*stack_previous_location_ptr) << 8) | (stack_test_data & RUN_TIME_STACK_TEST_PROP_MASK);

                //========================================================================
                // Actual engine of calculation

                //Write the test location with 0x55 value and the neighbors by 0
                *(stack_test_ptr) = STACK_TEST_PATTERN;
                *(stack_next_location_ptr) = STACK_TEST_BKD;
                *(stack_previous_location_ptr) = STACK_TEST_BKD;

                //Check if the Ram test location is changed because of the neighborhood pattern
                if (*(stack_test_ptr) != STACK_TEST_PATTERN)
                {
                    stack_test_data  &= ~RUN_TIME_STACK_TEST_TRUE;
                }

                //change the neighborhood location value to 0xff and do not change the Ram test value
                *(stack_next_location_ptr) = STACK_TEST_BKD_INV;
                *(stack_previous_location_ptr) = STACK_TEST_BKD_INV;

                //Check if the Ram test location is changed because of the neighborhood pattern
                if (*(stack_test_ptr) != STACK_TEST_PATTERN)
                {
                    stack_test_data  &= ~RUN_TIME_STACK_TEST_TRUE;
                }

                //Write the test location with 0xAA value and the neighbors by 0
                *(stack_test_ptr) = STACK_TEST_PATTERN_INV;
                *(stack_next_location_ptr) = STACK_TEST_BKD;
                *(stack_previous_location_ptr) = STACK_TEST_BKD;

                //Check if the Ram test location is changed because of the neighborhood pattern
                if (*(stack_test_ptr) != STACK_TEST_PATTERN_INV)
                {
                    stack_test_data  &= ~RUN_TIME_STACK_TEST_TRUE;
                }

                //change the neighborhood location value to 0xff and do not change the Ram test value
                *(stack_next_location_ptr) = STACK_TEST_BKD_INV;
                *(stack_previous_location_ptr) = STACK_TEST_BKD_INV;

                //Check if the Ram test location is changed because of the neighborhood pattern
                if (*(stack_test_ptr) != STACK_TEST_PATTERN_INV)
                {
                    stack_test_data  &= ~RUN_TIME_STACK_TEST_TRUE;
                }

                //Restore the value
                *stack_next_location_ptr = (stack_test_data >> 24) & 0xFF;
                *stack_previous_location_ptr = (stack_test_data >> 8) & 0xFF;
                *stack_test_ptr = (stack_test_data >> 16) & 0xFF;;

               //Is the RAM test reached the end of the RAM memory
                if ( stack_test_ptr == (uint8 *)MICRO_STACK_TEST_END_ADDRESS)
                {
                    stack_test_ptr = (uint8 *)MICRO_STACK_TEST_START_ADDRESS;
                }
                else
                {
                    //or else go to the next memory location
                    stack_test_ptr++;
                    stack_next_location_ptr = (uint8 *)(stack_test_ptr + 1);
                    stack_previous_location_ptr = (uint8 *)(stack_test_ptr - 1);
                }
            }//End of for loop for RAM_CONTINUOUS_TEST

            //Restore the RAM test pointer
            Run_Time_Stack_Pointer = (uint32 *)stack_test_ptr;
            N_Run_Time_Stack_Pointer = ((uint32 *)~((uint32)stack_test_ptr));

            MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();
        }//End of if loop

        if ((stack_test_data & RUN_TIME_STACK_TEST_TRUE) == 0)
          {
              //If the test fails throw test fail exception
             SRException__Queue(SREXCEPTION_MICRO_RAM_INTEGRITY_TEST,0,0);
          }

        //-----------------------------------------------------------------------------------------------------------------
        // CLASSB Test : Stack Underflow and overflow test
        //
        //This is used to validate the Stack operation
        //-----------------------------------------------------------------------------------------------------------------
        //check Stack underflow pattern

        #define SREXCEPTION_DATA1               ((uint32)1)     //1 represents that the exception is from Micro module
        #define SREXCEPTION_DATA0_OVERFLOW      ((uint32)0)     //0 represents that the exception is because of the stack overflow
        #define SREXCEPTION_DATA0_UNDERFLOW     ((uint32)1)     //1 represents that the exception is because of the stack underflow

        //check Stack underflow pattern
        if ((((uint32*)MICRO_STACK_TEST_END_ADDRESS)[0] != STACK_TEST_PATTERN1) ||
            (((uint32*)MICRO_STACK_TEST_END_ADDRESS)[1] != STACK_TEST_PATTERN2) ||
            (((uint32*)MICRO_STACK_TEST_END_ADDRESS)[2] != STACK_TEST_PATTERN3) ||
            (((uint32*)MICRO_STACK_TEST_END_ADDRESS)[3] != STACK_TEST_PATTERN4))
        {
            SRException__Queue(SREXCEPTION_STACK_OVERFLOW, SREXCEPTION_DATA1, SREXCEPTION_DATA0_OVERFLOW);
        }

        //check Stack overflow pattern
        if ((((uint32*)MICRO_STACK_TEST_START_ADDRESS)[0] != STACK_TEST_PATTERN5) ||
            (((uint32*)MICRO_STACK_TEST_START_ADDRESS)[1] != STACK_TEST_PATTERN6) ||
            (((uint32*)MICRO_STACK_TEST_START_ADDRESS)[2] != STACK_TEST_PATTERN7) ||
            (((uint32*)MICRO_STACK_TEST_START_ADDRESS)[3] != STACK_TEST_PATTERN8))
        {
            SRException__Queue(SREXCEPTION_STACK_OVERFLOW, SREXCEPTION_DATA1, SREXCEPTION_DATA0_UNDERFLOW);
        }

        #if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
            SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_MICRO_SRRAMTEST_EXIT);
        #endif

    #endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method performs non-volatile memory (FLASH) test periodically.
 *    @details  This method is responsible for checking the FLASH memory consistency.
 *              Run time Flash Test which calculates CRC couple bytes each time and keeps on continuing until it
 *              reaches the FLASH memory end and compare the calculated CRC against a CRC value stored
 *              in FLASH memory.
 *
 *              INBUILT_FLASH_CRC_CALCULATOR macro defines the CRC calculation engine either Inbuilt or External.
 *
 *              MICRO_NUM_WORD_FOR_FLASH_CONTINUOUS_TEST configuration macro defined in the SRMicro_prv.h file
 *              Defines how many words will be processed each interaction of the Continuous Flash Test.
 *
 *              The time taken for complete FLASH test is calculated below-
 *              For the inbuilt CRC tool(IELF) -
 *              FULL FLASH TEST (in ms) =
 *                 (((FLASH Size in words)-4)/ MICRO_NUM_WORD_FOR_FLASH_CONTINUOUS_TEST) * Call rate(of Micro__FlashTest())
 *
 *              If the external CRC tool(IELF) is used-
 *              FULL FLASH TEST (in ms) =
 *                  (((FLASH Size in bytes)-4)/ MICRO_NUM_WORD_FOR_FLASH_CONTINUOUS_TEST) * Call rate(of Micro__FlashTest())
 *
 *              In the calculation FLASH Size-4 because the last 4- bytes of the flash memory is used to
 *              hold the calculated CRC value on which the Flash test is not performed.
 *
 *
 *              For example
 *              Flash size is 32768 in words,  number of bytes processed in each call are 4 and the call rate is 5ms
 *              then time taken by the inbuilt CRC calculator is-
 *              FULL FLASH TEST (in ms) =  ((32768-4) /4)  * 5 ms
 *                                      = 2047.75ms
 *
 *              Along with this it provides the flow control log and exception control for each tests.
 *              Note- Should be called at every 5ms or 25ms slot.
 */
#pragma optimize=none
void Micro__SRFlashTest(void)
{
    #if (MICRO_SR_FEATURE_TEST == ENABLED)
        uint16 count;
        uint16 new_crc;
        uint32 *new_ptr;

        #if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
            SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_MICRO_SRFLASHTEST_ENTER);
        #endif

        if((SRData__CheckShort(&Micro_Flash_Crc, &N_Micro_Flash_Crc) == SRDATA_OK) &&
            (SRData__CheckLong((void *) &Micro_Flash_Crc_Pt,(void *) &N_Micro_Flash_Crc_Pt) == SRDATA_OK))
        {
            new_crc = Micro_Flash_Crc;
            new_ptr = Micro_Flash_Crc_Pt;

            for (count=0; count< MICRO_NUM_WORD_FOR_FLASH_CONTINUOUS_TEST;count++)
            {
                //Calculate the CRC16 CCIT
                new_crc = Crc16__ConstRangeProcess((uint8 *)new_ptr,new_crc,4);
                new_ptr++;

                //If the test reached the end of memory
                if (new_ptr >= (uint32 *)MICRO_FLASH_END_ADDRESS)
                {
                    //compare the calculated CRC against a CRC value stored in FLASH memory by the IELF tool.
                    if ((uint16)MICRO_FLASH_CRC !=  new_crc)
                    {
                        //If the test fails throw test fail exception
                        SRException__Queue(SREXCEPTION_MICRO_FLASH_INTEGRITY_TEST, (uint32)new_crc, (uint32)MICRO_FLASH_CRC);
                    }
                    new_crc = MICRO_CRC_INITIAL;
                    new_ptr = (uint32 *)MICRO_FLASH_START_ADDRESS;
                }
            }

            SRData__UpdateShort(&Micro_Flash_Crc, &N_Micro_Flash_Crc, new_crc);
            SRData__UpdateLong((void *) &Micro_Flash_Crc_Pt,(void *) &N_Micro_Flash_Crc_Pt,(uint32) new_ptr);
        }

        #if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
            SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_MICRO_SRFLASHTEST_EXIT);
        #endif

    #endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method makes the controller to work at Normal speed or resumes the controller from Low Speed mode
 *    @details  This method provides a way to switch from slow to normal mode of operation
 */
void Micro__SetNormalSpeedMode(void)
{
    MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();

    //Save and Disable the Interrupts
    MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();

    MicroInitClk();

    //Restore Interrupts
    MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method puts the micro in WAIT mode
 *    @details  The CPU clock is stopped, reducing the power consumption of the microcontroller.
 *              When an internal or external interrupt request occurs,
 *              the CPU wakes-up from Wait mode and resumes processing
 */
void Micro__GoSleep(void)
{
    Micro__EnableWarmResetAction(MICRO_WARM_RESET_ACTION_ENTER_LOWPOWER);
    Micro__ForceReset(MICRO_RESET_MODE_WARM);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief   This method refreshes the watchdog
 * @details This method should be called periodically to refresh the WWDG (window watchdog)
 *          and/or IWDG (Independent watchdog) depending on the configuration.
 *
 *          Can be used to resolve processor malfunctions due to hardware or software failures.
 *          Watchdog should be refreshed at every 5ms
 */
void Micro__ServiceWatchdog(void)
{
	#if (MICRO_WATCHDOG_FEATURE == ENABLED)
		SERVICE_WATCHDOG();
	#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    It reset the micro when a not handled interruption occurs
 *    @details  This method is used to reset the micro when an interrupt appears which was not handled
 */
INTERRUPT_DIRECTIVE void Micro__Trap(void)
{
    SYSTEM_RESET();
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method provides information about the clocks
 *    @details  This method provides information about clocks such as
 *              System clock frequency (SYSCLK_Frequency),
 *              AHB Clock frequency (HCLK_Frequency),
 *              APB1 Clock frequency( PCLK1_Frequency),
 *              APB2 Clock frequency( PCLK2_Frequency),
 *              And HSE(High speed External) initialization status.
 *
 *    @return   MICRO_CLOCK_DEF* : pointer to the clock registers structure
 */
MICRO_CLOCK_DEF * Micro__GetClock(void)
{
    return (&Micro_ClocksStatus);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method adds the delay to the execution
 *    @details  Adds the delay by executing the NOP(No Operation)
 *    @param    delay : Defines the number times the NOP opcode is executed
 */
void Micro__DelayNumNops(uint16 delay)
{
    uint16 count;

    for(count =0; count < delay; count++)
    {
        NOP();
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method provides a reason for last system reset.
 *    @details  This method is used to provides information about the source from where reset to system occurs
 *    @return   MICRO_LAST_RESET_TYPE* : pointer to system reset status register structure
 *                                      Reset by Debugger,
 *                                      Reset by Low Voltage Detector (LVD),
 *                                      Reset by Clock failure,
 *                                      Reset by EMC,
 *                                      Reset by illegal opcode execution,
 *                                      Reset by watchdog,
 *                                      Reset by External,
 *                                      And Power on reset.
 */
MICRO_LAST_RESET_TYPE * Micro__GetLastResetstatus(void)
{
    MicroValidateResetInfoDataCrc();
    return (&(Micro_ResetInfo.Reset));
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This API assert the reset
 *
 * @param reset_mode
 *
 */
void Micro__ForceReset(MICRO_RESET_MODE_TYPE reset_mode)
{
    if (reset_mode == MICRO_RESET_MODE_WARM)
    {
        //warm reset
        SYSTEM_RESET();
    }
    else
    {
        //Cold reset
        //Corrupt the signature
        Micro_ResetInfo.Header[0] = 0;
        Micro_ResetInfo_Footer[0] = 0;

        SYSTEM_RESET();
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This API reads the reset mode
 * @return MICRO_RESET_MODE_TYPE:
 *
 */
MICRO_RESET_MODE_TYPE Micro__GetResetMode(void)
{
    MicroValidateResetInfoDataCrc();

    return(Micro_ResetInfo.Mode);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This API is used to Enable the warm reset action if the next reset is warn reset type
 * @param warm_reset_action
 */
void Micro__EnableWarmResetAction(MICRO_WARM_RESET_ACTION_TYPE warm_reset_action)
{
    //The reset signature shall be written or refreshed every time the warm reset actions are updated
    MicroSetRamSignature();

    MicroValidateResetInfoDataCrc();

    Micro_ResetInfo.Warm_Reset_Actions |= warm_reset_action;

    MicroUpdateResetInfoDataCrc();
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This API is used to Disable the warm reset action if the next reset is warn reset type
 * @param warm_reset_action
 */
void Micro__DisableWarmResetAction(MICRO_WARM_RESET_ACTION_TYPE warm_reset_action)
{
    //The reset signature shall be written or refreshed every time the warm reset actions are updated
    MicroSetRamSignature();

    MicroValidateResetInfoDataCrc();

    Micro_ResetInfo.Warm_Reset_Actions &= ~warm_reset_action;

    MicroUpdateResetInfoDataCrc();
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This API is used to read the warm reset actions set
 * @return MICRO_WARM_RESET_ACTION_TYPE
 */
MICRO_WARM_RESET_ACTION_TYPE Micro__GetWarmResetAction(void)
{
    if ((MicroIsResetSignatureValid() == TRUE) &&
    	(Micro_ResetInfo.Crc8_Data_Integrator == Crc8(0xFF,MICRO_RESETINFO_CLASSB_DATA_FROM, MICRO_RESETINFO_CLASSB_DATA_SIZE)))
    {
        return(Micro_ResetInfo.Warm_Reset_Actions);
    }
    else
    {
        return((MICRO_WARM_RESET_ACTION_TYPE)0);
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief Returns the Warm Reset Count
 * @details - We keep the count on how many times the Warm reset type occurred in the micro ranging from 0 to 20.
 * 			  After 20th Warm reset type we are forcing the cold reset which does clears the RAM memory
 *
 * @return uint8 : Returns the Current Warm reset counts
 * 	@retval
 */
uint8 Micro__GetWarmResetCount(void)
{
    if ((MicroIsResetSignatureValid() == TRUE) &&
        (Micro_ResetInfo.Crc8_Data_Integrator == Crc8(0xFF,MICRO_RESETINFO_CLASSB_DATA_FROM, MICRO_RESETINFO_CLASSB_DATA_SIZE))) //lint !e928 Suppress Info: cast from pointer to pointer [MISRA 2004 Rule 11.4]
    {
        return(Micro_ResetInfo.Warm_Reset_Count);
    }
    else
    {
        return(0);
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief Returns the Loop Reset Count
 * @details - We keep the count on how many times the Loop reset type occurred in the micro after a POR or a CRC check failure.
 *
 * @return uint8 : Returns the Current Loop reset counter
 *  @retval
 */
uint8 Micro__GetLoopResetCount(void)
{
    if (Micro_ResetInfo.Crc8_Data_Integrator == Crc8(0xFF,MICRO_RESETINFO_CLASSB_DATA_FROM, MICRO_RESETINFO_CLASSB_DATA_SIZE)) //lint !e928 Suppress Info: cast from pointer to pointer [MISRA 2004 Rule 11.4]
    {
        return(Micro_ResetInfo.Loop_Reset_Count);
    }
    else
    {
        return(0);
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief Reset the Loop Reset Count in a valid Micro_ResetInfo structure.
 *
 */
void Micro__ResetLoopResetCount(void)
{
    if ((Micro_ResetInfo.Loop_Reset_Count != 0) &&
        (Micro_ResetInfo.Crc8_Data_Integrator == Crc8(0xFF,MICRO_RESETINFO_CLASSB_DATA_FROM, MICRO_RESETINFO_CLASSB_DATA_SIZE))) //lint !e928 Suppress Info: cast from pointer to pointer [MISRA 2004 Rule 11.4]
    {
        Micro_ResetInfo.Loop_Reset_Count = 0;
        MicroUpdateResetInfoDataCrc();
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method returns the Flash size of microcontroller
 *    @return   uint16 : Returns the flash size
 */
uint32 Micro__GetFlashSize(void)
{
    return (MICRO_FLASH_SIZE());
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method returns the RAM size of microcontroller.
 *    @return   uint32 : It returns the ram size.
 */
uint32 Micro__GetRamSize(void)
{
    return (MICRO_RAM_SIZE());
}
//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      This method returns the revision of the microcontrollers core.
 *  @return     uint8 : Revision of the Microcontroller Core
 */
MICRO_ID_TYPE * Micro__GetCoreID(void)
{
    return (MICRO_CPU_ID());
}

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================
//---------------------------------------------------------------------------------------------------------------------

#pragma optimize=none
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method initializes system clock.
 *    @details  It uses the PLL as the system clock.
 *              This internal function is called from the Micro__Initialize() API.
 */
static void MicroInitClk(void)
{
    #if (MICRO_EXTERNAL_CRYSTAL == ENABLED)
        SYSTEM.PRCR.WORD = 0xA503;

        SYSTEM.MOSCCR.BIT.MOSTP = 1;                // disable external clock
        SYSTEM.PLLCR2.BIT.PLLEN = 1;
		SYSTEM.MEMWAIT.BYTE = (((MICRO_HIGH_SPEED_EXTERNAL_CLOCK / (2 *PLL_DIV)) * PLL_MULT_2) / (32000000 * SYSTEM_CLK_DIV));

        #if (MICRO_PLL_FEATURE == ENABLED)				//Enable Micro PLL feature
            SYSTEM.PLLCR.BIT.PLIDIV = MICRO_PLL_DIVIDER;
            SYSTEM.PLLCR.BIT.STC = MICRO_PLL_MULTIPLIER;
        #endif

        SYSTEM.MOSCCR.BIT.MOSTP = 0;                // enable external clock
        SYSTEM.MOSCWTCR.BIT.MSTS = MICRO_MAIN_OSCILLATOR_WAIT_COUNT;             // main oscillator wait time
        while(SYSTEM.OSCOVFSR.BIT.MOOVF == 0)
        {
        	NOP();
        }

        #if (MICRO_PLL_FEATURE == ENABLED)
           SYSTEM.PLLCR2.BIT.PLLEN = 0;
           while(SYSTEM.OSCOVFSR.BIT.PLOVF == 0)
           {
           	NOP();
           }
        #endif

   		SYSTEM.SCKCR.LONG = ((MICRO_FLASH_CLOCK_DIVIDER << 28) |
   			(MICRO_SYSTEM_CLOCK_DIVIDER << 24) |
   			(MICRO_PCKB_CLOCK_DIVIDER << 16) |
   			(MICRO_PCKA_CLOCK_DIVIDER << 12) |
   			(MICRO_PCKB_CLOCK_DIVIDER << 8) |
   			(MICRO_PCKD_CLOCK_DIVIDER));
        SYSTEM.SCKCR3.WORD = SCKCR3_VALUE;
        SYSTEM.PRCR.WORD = 0xA500;

        Micro_ClocksStatus.ClockSource = MICRO_HE_CLOCK;
        Micro_ClocksStatus.XTAL_Frequency = MICRO_HIGH_SPEED_EXTERNAL_CLOCK;
		Micro_ClocksStatus.SYSCLK_Frequency = (((MICRO_HIGH_SPEED_EXTERNAL_CLOCK / (2 *PLL_DIV)) * PLL_MULT_2) / SYSTEM_CLK_DIV);
		Micro_ClocksStatus.FLASH_Frequency  = (((MICRO_HIGH_SPEED_EXTERNAL_CLOCK / (2 *PLL_DIV)) * PLL_MULT_2) / FLASH_CLK_DIV);
		Micro_ClocksStatus.PCLKA_Frequency  = (((MICRO_HIGH_SPEED_EXTERNAL_CLOCK / (2 *PLL_DIV)) * PLL_MULT_2) / PCKA_CLK_DIV);
		Micro_ClocksStatus.PCLKB_Frequency  = (((MICRO_HIGH_SPEED_EXTERNAL_CLOCK / (2 *PLL_DIV)) * PLL_MULT_2) / PCKB_CLK_DIV);
		Micro_ClocksStatus.PCLKD_Frequency  = (((MICRO_HIGH_SPEED_EXTERNAL_CLOCK / (2 *PLL_DIV)) * PLL_MULT_2) / PCKD_CLK_DIV);

    #else

		Micro_ClocksStatus.ClockSource = MICRO_HI_CLOCK;
		Micro_ClocksStatus.XTAL_Frequency = MICRO_HIGH_SPEED_INTERNAL_CLOCK;
		SYSTEM.PRCR.WORD = 0xA505;

		SYSTEM.OPCCR.BYTE = 0x00;
		while(1 == SYSTEM.OPCCR.BIT.OPCMTSF){
		   NOP();
		}

		SYSTEM.MEMWAIT.BYTE = (PLL_MULT_2 / ( 2 * PLL_DIV * SYSTEM_CLK_DIV));
		SYSTEM.HOCOCR2.BIT.HCFRQ 	= HSI_HOCO;
		SYSTEM.HOCOWTCR.BYTE 		= HSI_HSTS;
		SYSTEM.HOCOCR.BYTE = 0x00;
		while (0 == SYSTEM.OSCOVFSR.BIT.HCOVF)
		{
		   NOP();
		}

		#if(MICRO_PLL_FEATURE == ENABLED)
			// Configure and enable PLL
			SYSTEM.PLLCR.BIT.PLIDIV = MICRO_PLL_DIVIDER;
			SYSTEM.PLLCR.BIT.PLLSRCSEL = 1;
			SYSTEM.PLLCR.BIT.STC = MICRO_PLL_MULTIPLIER;
			SYSTEM.PLLCR2.BYTE = 0x00;
			while (1 != SYSTEM.OSCOVFSR.BIT.PLOVF)
			{
			   NOP();
			}
		#endif

		SYSTEM.SCKCR.LONG = ((MICRO_FLASH_CLOCK_DIVIDER << 28) |
			(MICRO_SYSTEM_CLOCK_DIVIDER << 24) |
			(MICRO_PCKB_CLOCK_DIVIDER << 16) |
			(MICRO_PCKA_CLOCK_DIVIDER << 12) |
			(MICRO_PCKB_CLOCK_DIVIDER << 8) |
			(MICRO_PCKD_CLOCK_DIVIDER));
		SYSTEM.SCKCR3.WORD = SCKCR3_VALUE;

        SYSTEM.PRCR.WORD = 0xA500;

        Micro_ClocksStatus.SYSCLK_Frequency = (MICRO_HIGH_SPEED_INTERNAL_CLOCK * PLL_MULT_2 / ( 2 * PLL_DIV * SYSTEM_CLK_DIV));
        Micro_ClocksStatus.FLASH_Frequency = (MICRO_HIGH_SPEED_INTERNAL_CLOCK * PLL_MULT_2 / ( 2 * PLL_DIV * FLASH_CLK_DIV));
        Micro_ClocksStatus.PCLKA_Frequency = (MICRO_HIGH_SPEED_INTERNAL_CLOCK  * PLL_MULT_2 / ( 2 * PLL_DIV * PCKA_CLK_DIV));
        Micro_ClocksStatus.PCLKB_Frequency = (MICRO_HIGH_SPEED_INTERNAL_CLOCK  * PLL_MULT_2 / ( 2 * PLL_DIV * PCKB_CLK_DIV));
        Micro_ClocksStatus.PCLKD_Frequency = (MICRO_HIGH_SPEED_INTERNAL_CLOCK  * PLL_MULT_2 / ( 2 * PLL_DIV * PCKD_CLK_DIV));

    #endif

	#if((MICRO_GENERATE_PERIODIC_INTERRUPT_FROM_INDEPENDENT_CLOCK_EVERY_NUMBER_OF_MILLISECONDS > 0) && (MICRO_SR_FEATURE_TEST == ENABLED))
        SRData__UpdateShort(&Micro_CAC_Count_In_MS, &N_Micro_CAC_Count_In_MS, 0);
		SRData__UpdateShort(&Micro_CAC_Ms_Divider, &N_Micro_CAC_Ms_Divider, 1);

        //        CAC.CACR0.BIT.CFME = 1;
		//        CAC.CAICR.BIT.MENDIE = 1;

        SYSTEM.PRCR.WORD = 0xA502;
        MSTP_CAC = 0;
        SYSTEM.PRCR.WORD = 0xA500;

        /**
         * The CAC module is used only for the purpose of measuring the system clock with the independent clock for the purpose of ClassB check
         * CAC module is configured to use the IWDT clock which is independent and pre scale to /8192 with this the interrupt is generated every 65.536 milli seconds
         * We are discarding the count from the counter( as their is an limitation on using for 50MHz high speed internal clock)
         * The CAC module is only used for the purpose of generating the interrupt periodically
         */

        // Reference Clock configuration
        CAC.CACR2.BIT.RPS       = 1;               // internally generated signal
        CAC.CACR2.BIT.RSCS      = 4;               // reference clock : IWDT
        CAC.CACR2.BIT.RCDS      = 3;               // reference clock Pre scaler 1/8192

        // Frequency Measurement Clock configuration
        CAC.CACR1.BIT.FMCS      = 4;               // IWDT Clock
        CAC.CACR1.BIT.TCSS      = 3;               // IWDT Clock /32
        CAC.CACR1.BIT.EDGES     = 0;               // Rising edge only

        CAC.CAULVR = 0xFFFF;
        CAC.CALLVR = 0x0000;

        //Set only measurement end interrupt
        CAC.CAICR.BIT.MENDIE =1;

        IEN(CAC,MENDF) = 1;
        IPR(CAC, MENDF) = 1;

        //Enable the CAC module
        CAC.CACR0.BIT.CFME =1;
    #endif

}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This function tests the watchdog during boot time
 */
#if (MICRO_SR_FEATURE_TEST == ENABLED)
static void MicroBootWatchdogTest(void)
{
    //-----------------------------------------------------------------------------------------------------------------
    // CLASSB Test : Watchdog Test
    //
    //Its mandatory to use the Independent watchdog for the CLASSB test
    //-----------------------------------------------------------------------------------------------------------------
	MicroValidateResetInfoDataCrc();
    if (Micro_ResetInfo.Actual_Reset.WATCHDOG == FALSE)
    {
        while (1);
    }

    SERVICE_WATCHDOG();
}
#endif


//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief -Reads the actual reset value from the micro and clears it
 * @return
 */
static MICRO_LAST_RESET_TYPE MicroReadActualReset(void)
{
    MICRO_LAST_RESET_TYPE reset;

    *((uint8 *)(&reset)) = 0;

    //Independent watchdog or Window watchdog reset flag
    if (SYSTEM.RSTSR2.BIT.IWDTRF)
    {
        reset.WATCHDOG = TRUE;
    }

    //Low-power reset flag
    if (SYSTEM.RSTSR0.BIT.LVD1RF)
    {
        reset.LVD = TRUE;
    }

    //Software reset flag or Option byte loader reset flag
    if (SYSTEM.RSTSR2.BIT.SWRF)
    {
        // Software reset is reported as illegal opcode reset
        reset.ILLEGAL_OP = TRUE;
    }

    //POR/PDR reset flag
    if (SYSTEM.RSTSR0.BIT.PORF)
    {
        reset.POR = TRUE;
    }

    SYSTEM.RSTSR2.BYTE = 0;                                         // Clear all Reset status Flags
    SYSTEM.RSTSR0.BYTE = 0;

    return(reset);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This function initializes the micro hardware
 */
#pragma inline=forced
static void MicroHWInit(void)
{
    SYSTEM.PRCR.WORD = 0xA503;
    SYSTEM.SCKCR.LONG = 0;						// Set all clocks to 4MHz
    SYSTEM.SCKCR3.WORD = PDL_CGC_CLK_LOCO;		// Set LOCO clock
    SYSTEM.MOSCCR.BIT.MOSTP = 1;                // disable external clock
    SYSTEM.PLLCR2.BIT.PLLEN = 1;                // disable the PLL
    SYSTEM.PRCR.WORD = 0xA500;
}
//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This function tests the register at startup
 *
 * @return
 */
#if (MICRO_SR_FEATURE_TEST == ENABLED)
static BOOL_TYPE MicroStartupRegisterTest(void)
{
    BOOL_TYPE response;

    response = TRUE;

    CpuTestControl();           // CPU Tests
    CpuTestAccumulator();       // Accumulator Test
    CpuTestPC();                // Program counter test

    // Basic register test R0 to R15 Control Registers
    CpuTestGPRsCouplingPartA();
    CpuTestGPRsCouplingPartB();

    return(response);
}
#endif
//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This function tests the run time register test
 * @return TRUE - If the Run time register test is PASSED
 *         FALSE - If the Run time register test is FAILED
 */
#if (MICRO_SR_FEATURE_TEST == ENABLED)
#pragma optimize=none
static BOOL_TYPE MicroRunRegisterTest(void)
{
    //local variables shall not be defined for the status as local registers could be part of the micro resistors
    SRData__UpdateByte((uint8 *)&Micro_RunTimeRegisterTestStatus, (uint8 *)&NMicro_RunTimeRegisterTestStatus, FAIL);

    SRData__CheckShort(&Micro_Initial_Delay, &NMicro_Initial_Delay);

    if (Micro_Initial_Delay > 0)
    {
        SRData__UpdateShort(&Micro_Initial_Delay, &NMicro_Initial_Delay, (Micro_Initial_Delay -1));

        //Return the test as TRUE till we pass the initialization delay
        SRData__UpdateByte((uint8 *)&Micro_RunTimeRegisterTestStatus, (uint8 *)&NMicro_RunTimeRegisterTestStatus, TRUE);
    }
    else
    {
        //-----------------------------------------------------------------------------------------------------------------
        // CLASSB Test : CPU run time Test
        //
        //Tests the R0-R15 registers
        //If any error is found an exception will be thrown.
        //-----------------------------------------------------------------------------------------------------------------
        asm(
                "PUSH.L R1\n"
                "PUSH.L R2\n"
                "PUSH.L R3\n"
                "PUSH.L R4\n"
                "PUSH.L R5\n"
                "PUSH.L R6\n"
                "PUSH.L R7\n"
                "PUSH.L R8\n"
                "PUSH.L R9\n"
                "PUSH.L R10\n"
                "PUSH.L R11\n"
                "PUSH.L R12\n"
                "PUSH.L R13\n"
                "PUSH.L R14\n"
                "PUSH.L R15\n");

        SRData__UpdateByte((uint8 *)&Micro_RunTimeRegisterTestStatus, (uint8 *)&NMicro_RunTimeRegisterTestStatus, (uint8)RamrunCpuTestGPRsCouplingPartA());

        asm(
                "POP R15\n"
                "POP R14\n"
                "POP R13\n"
                "POP R12\n"
                "POP R11\n"
                "POP R10\n"
                "POP R9\n"
                "POP R8\n"
                "POP R7\n"
                "POP R6\n"
                "POP R5\n"
                "POP R4\n"
                "POP R3\n"
                "POP R2\n"
                "POP R1\n");
    }

    if (SRDATA_OK ==  SRData__CheckByte((uint8 *)&Micro_RunTimeRegisterTestStatus, (uint8 *)&NMicro_RunTimeRegisterTestStatus))
    {
        return(Micro_RunTimeRegisterTestStatus);
    }
    else
    {
        return(FALSE);
    }
}
#endif
//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief
 * @details Tests general purpose registers R0 to R15.
 *          Coupling faults between the registers are detected.
 *          This is PartA of a complete GPR test, use function
 *          CPU_Test_GPRsCouplingPartB to complete the test.
 *
 *          Registers are tested by
 *          1. Setting all to H'AAAAAAAA
 *          2. For each register in turn  H'55555555 is written and then
 *          other registers are read to check they haven't changed.
 *
 *          Initially R2 to R15 are tested using R1 as a utility register and preserving R0(SP).
 *          Then R0 and R15 are tested seperately against all other registers.
 *
 *          Note:
 *          The rules for register preservation state that
 *          registers R0,R6,R7,R8,R9,R10,R11,R12 and R13 must be preserved by a function.
 *          Hence this function does preserve the values of these registers.
 *          The stack is used for this purpose.
 *
 *          AN INTERRUPT MUST NOT OCCUR DURING THIS FUNCTION.
 *          IT IS THE CALLING FUNCTIONS RESPONSIBILITY TO ENSURE THIS.
 *
 *          If an error is detected then external function
 *          CPU_Test_ErrorHandler will be called.
 */
#if (MICRO_SR_FEATURE_TEST == ENABLED)
static void CpuTestGPRsCouplingPartA(void)
{
    // Preserve R6 to R13 on the stack
    asm(    "PUSH.L R6\n"
            "PUSH.L R7\n"
            "PUSH.L R8\n"
            "PUSH.L R9\n"
            "PUSH.L R10\n"
            "PUSH.L R11\n"
            "PUSH.L R12\n"
            "PUSH.L R13\n");
    // Set all register to 0xAAAAAAAA
    asm(    "MOV.L #0AAAAAAAAh, R1\n"
            "MOV.L R1, R2\n"
            "MOV.L R1, R3\n"
            "MOV.L R1, R4\n"
            "MOV.L R1, R5\n"
            "MOV.L R1, R6\n"
            "MOV.L R1, R7\n"
            "MOV.L R1, R8\n"
            "MOV.L R1, R9\n"
            "MOV.L R1, R10\n"
            "MOV.L R1, R11\n"
            "MOV.L R1, R12\n"
            "MOV.L R1, R13\n"
            "MOV.L R1, R14\n"
            "MOV.L R1, R15\n");

    // check if all registers read back 0xAAAAAAAA
    asm(
    		"CMP #0AAAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
    		"CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n");

    // Test R2
    asm(
            /*Set just R2 to h'5555555*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R2\n"
            /* Check value written is read back*/
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'AAAAAAAA.*/
            "MOV.L #0AAAAAAAAh, R1\n"
    		"CMP #0AAAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R2 back to h'AAAAAAAA*/
            "MOV.L R1, R2\n" );

    // Test R3
    asm(
            /*Set just R3 to h'5555555*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R3\n"
            /* Check value written is read back*/
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'AAAAAAAA.*/
            "MOV.L #0AAAAAAAAh, R1\n"
    		"CMP #0AAAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R3 back to h'AAAAAAAA*/
            "MOV.L R1, R3\n" );

    // Test R4
    asm(
            /*Set just R4 to h'5555555*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R4\n"
            /* Check value written is read back*/
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'AAAAAAAA.*/
            "MOV.L #0AAAAAAAAh, R1\n"
    		"CMP #0AAAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R4 back to h'AAAAAAAA*/
            "MOV.L R1, R4\n" );

    // Test R5
    asm(
            /*Set just R5 to h'5555555*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R5\n"
            /* Check value written is read back*/
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'AAAAAAAA.*/
            "MOV.L #0AAAAAAAAh, R1\n"
    		"CMP #0AAAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R5 back to h'AAAAAAAA*/
            "MOV.L R1, R5\n" );

    // Test R6
    asm(
            /*Set just R6 to h'5555555*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R6\n"
            /* Check value written is read back*/
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'AAAAAAAA.*/
            "MOV.L #0AAAAAAAAh, R1\n"
    		"CMP #0AAAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R6 back to h'AAAAAAAA*/
            "MOV.L R1, R6\n" );

    // Test R7
    asm(
            /*Set just R7 to h'5555555*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R7\n"
            /* Check value written is read back*/
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'AAAAAAAA.*/
            "MOV.L #0AAAAAAAAh, R1\n"
    		"CMP #0AAAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R7 back to h'AAAAAAAA*/
            "MOV.L R1, R7\n" );
    // Test R8
    asm(
            /*Set just R8 to h'5555555*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R8\n"
            /* Check value written is read back*/
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'AAAAAAAA.*/
            "MOV.L #0AAAAAAAAh, R1\n"
    		"CMP #0AAAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R8 back to h'AAAAAAAA*/
            "MOV.L R1, R8\n" );

    // Test R9
    asm(
            /*Set just R9 to h'5555555*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R9\n"
            /* Check value written is read back*/
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'AAAAAAAA.*/
            "MOV.L #0AAAAAAAAh, R1\n"
    		"CMP #0AAAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R9 back to h'AAAAAAAA*/
            "MOV.L R1, R9\n" );

    // Test R10
    asm(
            /*Set just R10 to h'5555555*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R10\n"
            /* Check value written is read back*/
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'AAAAAAAA.*/
            "MOV.L #0AAAAAAAAh, R1\n"
    		"CMP #0AAAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R10 back to h'AAAAAAAA*/
            "MOV.L R1, R10\n" );

    // Test R11
    asm(
            /*Set just R11 to h'5555555*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R11\n"
            /* Check value written is read back*/
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'AAAAAAAA.*/
            "MOV.L #0AAAAAAAAh, R1\n"
    		"CMP #0AAAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R11 back to h'AAAAAAAA*/
            "MOV.L R1, R11\n" );

    // Test R12
    asm(
            /*Set just R12 to h'5555555*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R12\n"
            /* Check value written is read back*/
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'AAAAAAAA.*/
            "MOV.L #0AAAAAAAAh, R1\n"
    		"CMP #0AAAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R12 back to h'AAAAAAAA*/
            "MOV.L R1, R12\n" );

    // Test R13
    asm(
            /*Set just R13 to h'5555555*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R13\n"
            /* Check value written is read back*/
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'AAAAAAAA.*/
            "MOV.L #0AAAAAAAAh, R1\n"
    		"CMP #0AAAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R13 back to h'AAAAAAAA*/
            "MOV.L R1, R13\n" );

    // Test R14
    asm(
            /*Set just R14 to h'5555555*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R14\n"
            /* Check value written is read back*/
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'AAAAAAAA.*/
            "MOV.L #0AAAAAAAAh, R1\n"
    		"CMP #0AAAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"

            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R14 back to h'AAAAAAAA*/
            "MOV.L R1, R14\n" );

    // Test R15
        asm(
                /*Set just R15 to h'5555555*/
                "MOV.L #055555555h, R1\n"
        		"CMP #055555555h,R1\n"
        		"BNE.W _MicroFailSafe\n"
                "MOV.L R1, R15\n"
                /* Check value written is read back*/
                "CMP R1,R15\n"
                "BNE.W _MicroFailSafe\n"

                /*Check other registers haven't been changed and are therefore*/
                /*are all h'AAAAAAAA.*/
                "MOV.L #0AAAAAAAAh, R1\n"
        		"CMP #0AAAAAAAAh,R1\n"
        		"BNE.W _MicroFailSafe\n"

                "CMP R1,R2\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R1,R3\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R1,R4\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R1,R5\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R1,R6\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R1,R7\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R1,R8\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R1,R9\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R1,R10\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R1,R11\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R1,R12\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R1,R13\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R1,R14\n"
                "BNE.W _MicroFailSafe\n"

                /*Set R15 back to h'AAAAAAAA*/
                "MOV.L R1, R15\n" );

    // Test R0 and R1
        asm(
            /*Preserve R0 by saving to R3*/
            "MOV.L R0, R3\n"
            /*Set R1 to h'AAAAAAAA so all registers in test are h'AAAAAAAA*/
            "MOV.L #0AAAAAAAAh, R1\n"
            /* Start R0 h'5555555 Test ***/
                /*Set just R0 to h'5555555*/
                "MOV.L #055555555h, R2\n"
                "MOV.L R2, R0\n"
                /* Check value written is read back*/
                "CMP R2,R0\n"
                "BNE.W _MicroFailSafe\n"
                /*Check other registers haven't been changed and are therefore*/
                /*are all h'AAAAAAAA.*/
                "MOV.L #0AAAAAAAAh, R2\n"
                "CMP R2,R1\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R4\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R5\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R6\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R7\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R8\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R9\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R10\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R11\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R12\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R13\n"
                "BNE.W _MicroFailSafe\n"
        		"CMP R2,R14\n"
        		"BNE.W _MicroFailSafe\n"
                "CMP R2,R15\n"
                "BNE.W _MicroFailSafe\n"
                /*Set R0 to h'AAAAAAAA*/
                "MOV.L R2, R0\n"
            /* End R0 h'55555555 Test ***/

            /* Start R1 h'5555555 Test ***/
                /*Set just R1 to h'5555555*/
                "MOV.L #055555555h, R2\n"
                "MOV.L R2, R1\n"
                /* Check value written is read back*/
                "CMP R2,R1\n"
                "BNE.W _MicroFailSafe\n"

                /*Check other registers haven't been changed and are therefore*/
                /*are all h'AAAAAAAA.*/
                "MOV.L #0AAAAAAAAh, R2\n"

                "CMP R2,R0\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R4\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R5\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R6\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R7\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R8\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R9\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R10\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R11\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R12\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R13\n"
                "BNE.W _MicroFailSafe\n"
        		"CMP R2,R14\n"
        		"BNE.W _MicroFailSafe\n"
                "CMP R2,R15\n"
                "BNE.W _MicroFailSafe\n"

                /*Set R1 back to h'AAAAAAAA*/
                "MOV.L R2, R1\n"
            /* End R1 h'55555555 Test ***/

            /*Restore R0*/
            "MOV.L R3, R0\n"

            /* NOW CHANGE UTILITY REGISTERS (to R4 and R5)
            AND TEST WITH OLD UTILTY REGISTERS (R2 and R3) */

            /*Preserve R0 by saving to R5*/
            "MOV.L R0, R5\n"

            /*Set R1,R2 and R3 to h'AAAAAAAA so all registers in test are h'AAAAAAAA*/
            "MOV.L #0AAAAAAAAh, R1\n"
            "MOV.L R1, R2\n"
            "MOV.L R1, R3\n"

            /* Start R0 h'5555555 Test against old utility registers***/
                /*Set just R0 to h'5555555*/
                "MOV.L #055555555h, R4\n"
                "MOV.L R4, R0\n"
                /* Check value written is read back*/
                "CMP R4,R0\n"
                "BNE.W _MicroFailSafe\n"

                /*Check R2 and R3 haven't been changed and are therefore h'AAAAAAAA.*/
                "MOV.L #0AAAAAAAAh, R4\n"

                "CMP R4,R2\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R4,R3\n"
                "BNE.W _MicroFailSafe\n"

                /*Set R0 to h'AAAAAAAA*/
                "MOV.L R4, R0\n"
            /* End R0 h'55555555 Test ***/

            /* Start R1 h'5555555 Test against old utility registers***/
                /*Set just R1 to h'5555555*/
                "MOV.L #055555555h, R4\n"
                "MOV.L R4, R1\n"
                /* Check value written is read back*/
                "CMP R4,R1\n"
                "BNE.W _MicroFailSafe\n"

                /*Check R2 and R3 haven't been changed and are therefore h'AAAAAAAA.*/
                "MOV.L #0AAAAAAAAh, R4\n"

                "CMP R4,R2\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R4,R3\n"
                "BNE.W _MicroFailSafe\n"

        /////////////////////////////////////////////////////////
            /* End R0 h'55555555 Test ***/
            /*Restore R0*/
            "MOV.L R5, R0\n"
        );
    asm(    "POP R13\n"
            "POP R12\n"
            "POP R11\n"
            "POP R10\n"
            "POP R9\n"
            "POP R8\n"
            "POP R7\n"
            "POP R6\n");
}
#endif

//-------------------------------------------------------------------------------------------------------------------------------------------
/**
 * @brief
 * @details Tests general purpose registers R0 to R15.
 *          Coupling faults between the registers are detected.
 *          This is PartB of a complete GPR test, use function
 *          CPU_Test_GPRsCouplingPartA to complete the test.
 *
 *          Registers are tested by
 *          1. Setting all to H'55555555
 *          2. For each register in turn  H'AAAAAAAA is written and then
 *          other registers are read to check they haven't changed.
 *
 *          Initially R2 to R15 are tested using R1 as a utility register and preserving R0(SP).
 *          Then R0 and R15 are tested seperately against all other registers.
 *
 *          Note:
 *          The rules for register preservation state that
 *          registers R0,R6,R7,R8,R9,R10,R11,R12 and R13 must be preserved by a function.
 *          Hence this function does preserve the values of these registers.
 *          The stack is used for this purpose.
 *
 *          AN INTERRUPT MUST NOT OCCUR DURING THIS FUNCTION.
 *          IT IS THE CALLING FUNCTIONS RESPONSIBILITY TO ENSURE THIS.
 *
 *          If an error is detected then external function
 *          CPU_Test_ErrorHandler will be called.
 */
#if (MICRO_SR_FEATURE_TEST == ENABLED)
static void CpuTestGPRsCouplingPartB(void)
{
    // Preserve R6 to R13 on the stack
    asm(    "PUSH.L R6\n"
            "PUSH.L R7\n"
            "PUSH.L R8\n"
            "PUSH.L R9\n"
            "PUSH.L R10\n"
            "PUSH.L R11\n"
            "PUSH.L R12\n"
            "PUSH.L R13\n");
    // Set all register to 0x55555555
    asm(    "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R2\n"
            "MOV.L R1, R3\n"
            "MOV.L R1, R4\n"
            "MOV.L R1, R5\n"
            "MOV.L R1, R6\n"
            "MOV.L R1, R7\n"
            "MOV.L R1, R8\n"
            "MOV.L R1, R9\n"
            "MOV.L R1, R10\n"
            "MOV.L R1, R11\n"
            "MOV.L R1, R12\n"
            "MOV.L R1, R13\n"
            "MOV.L R1, R14\n"
            "MOV.L R1, R15\n");

    // check if all registers read back 0x55555555
    asm(    "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n");

    // Test R2
    asm(
            /*Set just R2 to h'5555555*/
            "MOV.L #0AAAAAAAh, R1\n"
    		"CMP #0AAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R2\n"
            /* Check value written is read back*/
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'55555555.*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R2 back to h'55555555*/
            "MOV.L R1, R2\n" );

    // Test R3
    asm(
            /*Set just R3 to h'5555555*/
            "MOV.L #0AAAAAAAh, R1\n"
    		"CMP #0AAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R3\n"
            /* Check value written is read back*/
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'55555555.*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R3 back to h'55555555*/
            "MOV.L R1, R3\n" );

    // Test R4
    asm(
            /*Set just R4 to h'5555555*/
            "MOV.L #0AAAAAAAh, R1\n"
    		"CMP #0AAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R4\n"
            /* Check value written is read back*/
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'55555555.*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R4 back to h'55555555*/
            "MOV.L R1, R4\n" );

    // Test R5
    asm(
            /*Set just R5 to h'5555555*/
            "MOV.L #0AAAAAAAh, R1\n"
    		"CMP #0AAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R5\n"
            /* Check value written is read back*/
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'55555555.*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R5 back to h'55555555*/
            "MOV.L R1, R5\n" );

    // Test R6
    asm(
            /*Set just R6 to h'5555555*/
            "MOV.L #0AAAAAAAh, R1\n"
    		"CMP #0AAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R6\n"
            /* Check value written is read back*/
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'55555555.*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R6 back to h'55555555*/
            "MOV.L R1, R6\n" );

    // Test R7
    asm(
            /*Set just R7 to h'5555555*/
            "MOV.L #0AAAAAAAh, R1\n"
    		"CMP #0AAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R7\n"
            /* Check value written is read back*/
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'55555555.*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R7 back to h'55555555*/
            "MOV.L R1, R7\n" );
    // Test R8
    asm(
            /*Set just R8 to h'5555555*/
            "MOV.L #0AAAAAAAh, R1\n"
    		"CMP #0AAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R8\n"
            /* Check value written is read back*/
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'55555555.*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R8 back to h'55555555*/
            "MOV.L R1, R8\n" );

    // Test R9
    asm(
            /*Set just R9 to h'5555555*/
            "MOV.L #0AAAAAAAh, R1\n"
    		"CMP #0AAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R9\n"
            /* Check value written is read back*/
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'55555555.*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R9 back to h'55555555*/
            "MOV.L R1, R9\n" );

    // Test R10
    asm(
            /*Set just R10 to h'5555555*/
            "MOV.L #0AAAAAAAh, R1\n"
    		"CMP #0AAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R10\n"
            /* Check value written is read back*/
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'55555555.*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R10 back to h'55555555*/
            "MOV.L R1, R10\n" );

    // Test R11
    asm(
            /*Set just R11 to h'5555555*/
            "MOV.L #0AAAAAAAh, R1\n"
    		"CMP #0AAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R11\n"
            /* Check value written is read back*/
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'55555555.*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R11 back to h'55555555*/
            "MOV.L R1, R11\n" );

    // Test R12
    asm(
            /*Set just R12 to h'5555555*/
            "MOV.L #0AAAAAAAh, R1\n"
    		"CMP #0AAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R12\n"
            /* Check value written is read back*/
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'55555555.*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"

            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R12 back to h'55555555*/
            "MOV.L R1, R12\n" );

    // Test R13
    asm(
            /*Set just R13 to h'5555555*/
            "MOV.L #0AAAAAAAh, R1\n"
    		"CMP #0AAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"

            "MOV.L R1, R13\n"
            /* Check value written is read back*/
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'55555555.*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"

            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R13 back to h'55555555*/
            "MOV.L R1, R13\n" );

    // Test R14
    asm(
            /*Set just R14 to h'0AAAAAAAh*/
            "MOV.L #0AAAAAAAh, R1\n"
    		"CMP #0AAAAAAAh,R1\n"
    		"BNE.W _MicroFailSafe\n"
            "MOV.L R1, R14\n"
            /* Check value written is read back*/
            "CMP R1,R14\n"
            "BNE.W _MicroFailSafe\n"

            /*Check other registers haven't been changed and are therefore*/
            /*are all h'55555555.*/
            "MOV.L #055555555h, R1\n"
    		"CMP #055555555h,R1\n"
    		"BNE.W _MicroFailSafe\n"

            "CMP R1,R2\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R3\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R4\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R5\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R6\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R7\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R8\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R9\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R10\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R11\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R12\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R13\n"
            "BNE.W _MicroFailSafe\n"
            "CMP R1,R15\n"
            "BNE.W _MicroFailSafe\n"

            /*Set R14 back to h'55555555*/
            "MOV.L R1, R14\n" );

    // Test R15
       asm(
               /*Set just R15 to h'0AAAAAAAh*/
               "MOV.L #0AAAAAAAh, R1\n"
    		   "CMP #0AAAAAAAh,R1\n"
    		   "BNE.W _MicroFailSafe\n"
               "MOV.L R1, R15\n"
               /* Check value written is read back*/
               "CMP R1,R15\n"
               "BNE.W _MicroFailSafe\n"

               /*Check other registers haven't been changed and are therefore*/
               /*are all h'55555555.*/
               "MOV.L #055555555h, R1\n"
    		   "CMP #055555555h,R1\n"
    		   "BNE.W _MicroFailSafe\n"

               "CMP R1,R2\n"
               "BNE.W _MicroFailSafe\n"
               "CMP R1,R3\n"
               "BNE.W _MicroFailSafe\n"
               "CMP R1,R4\n"
               "BNE.W _MicroFailSafe\n"
               "CMP R1,R5\n"
               "BNE.W _MicroFailSafe\n"
               "CMP R1,R6\n"
               "BNE.W _MicroFailSafe\n"
               "CMP R1,R7\n"
               "BNE.W _MicroFailSafe\n"
               "CMP R1,R8\n"
               "BNE.W _MicroFailSafe\n"
               "CMP R1,R9\n"
               "BNE.W _MicroFailSafe\n"
               "CMP R1,R10\n"
               "BNE.W _MicroFailSafe\n"
               "CMP R1,R11\n"
               "BNE.W _MicroFailSafe\n"
               "CMP R1,R12\n"
               "BNE.W _MicroFailSafe\n"
               "CMP R1,R13\n"
               "BNE.W _MicroFailSafe\n"
               "CMP R1,R14\n"
               "BNE.W _MicroFailSafe\n"

               /*Set R14 back to h'55555555*/
               "MOV.L R1, R15\n" );

    // Test R0 and R1
        asm(
            /*Preserve R0 by saving to R3*/
            "MOV.L R0, R3\n"
            /*Set R1 to h'55555555 so all registers in test are h'55555555*/
            "MOV.L #055555555h, R1\n"
            /* Start R0 h'5555555 Test ***/
                /*Set just R0 to h'5555555*/
                "MOV.L #0AAAAAAAh, R2\n"
                "MOV.L R2, R0\n"
                /* Check value written is read back*/
                "CMP R2,R0\n"
                "BNE.W _MicroFailSafe\n"
                /*Check other registers haven't been changed and are therefore*/
                /*are all h'55555555.*/
                "MOV.L #055555555h, R2\n"
                "CMP R2,R1\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R4\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R5\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R6\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R7\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R8\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R9\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R10\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R11\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R12\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R13\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R15\n"
                "BNE.W _MicroFailSafe\n"
                /*Set R0 to h'55555555*/
                "MOV.L R2, R0\n"
            /* End R0 h'AAAAAAA Test ***/

            /* Start R1 h'5555555 Test ***/
                /*Set just R1 to h'5555555*/
                "MOV.L #0AAAAAAAh, R2\n"
                "MOV.L R2, R1\n"
                /* Check value written is read back*/
                "CMP R2,R1\n"
                "BNE.W _MicroFailSafe\n"

                /*Check other registers haven't been changed and are therefore*/
                /*are all h'55555555.*/
                "MOV.L #055555555h, R2\n"

                "CMP R2,R0\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R4\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R5\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R6\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R7\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R8\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R9\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R10\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R11\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R12\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R13\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R2,R15\n"
                "BNE.W _MicroFailSafe\n"

                /*Set R1 back to h'55555555*/
                "MOV.L R2, R1\n"
            /* End R1 h'AAAAAAA Test ***/

            /*Restore R0*/
            "MOV.L R3, R0\n"

            /* NOW CHANGE UTILITY REGISTERS (to R4 and R5)
            AND TEST WITH OLD UTILTY REGISTERS (R2 and R3) */

            /*Preserve R0 by saving to R5*/
            "MOV.L R0, R5\n"

            /*Set R1,R2 and R3 to h'55555555 so all registers in test are h'55555555*/
            "MOV.L #055555555h, R1\n"
            "MOV.L R1, R2\n"
            "MOV.L R1, R3\n"

            /* Start R0 h'5555555 Test against old utility registers***/
                /*Set just R0 to h'5555555*/
                "MOV.L #0AAAAAAAh, R4\n"
                "MOV.L R4, R0\n"
                /* Check value written is read back*/
                "CMP R4,R0\n"
                "BNE.W _MicroFailSafe\n"

                /*Check R2 and R3 haven't been changed and are therefore h'55555555.*/
                "MOV.L #055555555h, R4\n"

                "CMP R4,R2\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R4,R3\n"
                "BNE.W _MicroFailSafe\n"

                /*Set R0 to h'55555555*/
                "MOV.L R4, R0\n"
            /* End R0 h'AAAAAAA Test ***/

            /* Start R1 h'5555555 Test against old utility registers***/
                /*Set just R1 to h'5555555*/
                "MOV.L #0AAAAAAAh, R4\n"
                "MOV.L R4, R1\n"
                /* Check value written is read back*/
                "CMP R4,R1\n"
                "BNE.W _MicroFailSafe\n"

                /*Check R2 and R3 haven't been changed and are therefore h'55555555.*/
                "MOV.L #055555555h, R4\n"

                "CMP R4,R2\n"
                "BNE.W _MicroFailSafe\n"
                "CMP R4,R3\n"
                "BNE.W _MicroFailSafe\n"

            /* End R0 h'AAAAAAA Test ***/
            /*Restore R0*/
            "MOV.L R5, R0\n"
        );


    asm(    "POP R13\n"
            "POP R12\n"
            "POP R11\n"
            "POP R10\n"
            "POP R9\n"
            "POP R8\n"
            "POP R7\n"
            "POP R6\n");
}
#endif

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief CPU Test Control
 * @details Test control registers:
 *
 *          ISP,USP,INTB,PSW,BPC,BPSW,FINTV and FPSW.
 *
 *          The PC is not tested in this function.
 *          Use function CPU_Test_PC.
 *
 *          NOTE: The processor mode must be supevisor mode.
 *          In user mode this test will fail as some of the registers
 *          can not be written to in user mode.
 *
 *          Generally the test procedure for each register is as follows:
 *          For each register:-
 *          1. Write h'55555555 to.
 *          2. Read back and check value equals h'55555555.
 *          3. Write h'AAAAAAAA to.
 *          4. Read back and check value equals h'AAAAAAAA.
 *
 *          Note however that there are some cases where restrictions on
 *          certain bits within a register mean this can not be can followed exactly.
 *          Details will be given where this occurs.
 *
 *          This test assumes registers R1 to R5 are working.
 *
 *          This function follows the rules for register preservation.
 *
 *          AN INTERRUPT MUST NOT OCCUR DURING THIS FUNCTION.
 *          IT IS THE CALLING FUNCTIONS RESPONSIBILITY TO ENSURE THIS.
 *
 *          If an error is detected then external function
 *          CPU_Test_ErrorHandler will be called.
 */
#if (MICRO_SR_FEATURE_TEST == ENABLED)
static void CpuTestControl(void)
{
    asm
    (
    		"mov.l #080000000h,R1 \n"
    		"ROTL #1,R1\n"           		// Set C(arry) Flag
    		"BC.B TEST_S\n"
    		"BRA.A _MicroFailSafe\n"
        "TEST_S:"
    		"mov.l #0F000000Fh,R1 \n"
    		"ADD #-10,R1\n"          // Set S (Negative) Flag
    		"BN.B TEST_O\n"
    		"BRA.A _MicroFailSafe\n"
    	"TEST_O:"
    		"mov.l #000000001h,R2 \n" // Prepares Overflow test
    		"SHLL #31,R2 \n"
    		"BO.B TEST_Z\n"
    		"BRA.A _MicroFailSafe\n"
    	"TEST_Z:"
    		"mov.l #000000001h,R1 \n"       // ZERO FLAG CHECK
    		"ADD #1FFFFFFFFh, R1\n"			//  Set V(overflow) Flag
    		"BZ.B TEST_ISP\n"
    		"BRA.A _MicroFailSafe\n"

    	"TEST_ISP:"
    		"mov.l #055555555h,R1 \n"
            "mov.l #0AAAAAAAAh,R2 \n"
            /* Start Test ISP */
                 /*Preseve register to be tested by saving to another register*/
                 "MVFC ISP, R5;\n"
                 "MVTC R1, ISP                      ;/*Write test value 1*/\n"
                 "MVFC ISP, R3                      ;/*Read value back*/\n"
                 "CMP R1,R3                         ;/*Compare with value written*/\n"
                 "BNE.W _MicroFailSafe                     ;/*If not equall then branch to Failed label.*/\n"
                 "MVTC R2, ISP                      ;/*Write test value 2*/ \n"
                 "MVFC ISP, R3                      ;/*Read value back*/\n"
                 "CMP R2,R3                         ;/*Compare with value written*/\n"
                 "BNE.W _MicroFailSafe                     ;/*If not equall then branch to Failed label.*/\n"
                 /*Restore original value*/
                 "MVTC R5, ISP;\n"
            /* End Test ISP */

            /* Start Test USP */
                /*Preseve register to be tested by saving to another register*/
                "MVFC USP, R5;\n"
                "MVTC R1, USP                       ;/*Write test value 1*/\n"
                "MVFC USP, R3                       ;/*Read value back*/\n"
                "CMP R1,R3                          ;/*Compare with value written*/\n"
                "BNE.W _MicroFailSafe                      ;/*If not equall then branch to Failed label.*/\n"
                "MVTC R2, USP                       ;/*Write test value 2*/\n"
                "MVFC USP, R3                       ;/*Read value back*/\n"
                "CMP R2,R3                          ;/*Compare with value written*/\n"
                "BNE.W _MicroFailSafe                      ;/*If not equall then branch to Failed label.*/\n"
                /*Restore original value*/
                "MVTC R5, USP;\n"
//            /* End Test USP */
//
//            /* Start Test INTB ***/
//                /*Preseve register to be tested by saving to another register*/
                "MVFC INTB, R5;\n"
                "MVTC R1, INTB                      ;/*Write test value 1*/\n"
                "MVFC INTB, R3                      ;/*Read value back*/\n"
                "CMP R1,R3                          ;/*Compare with value written*/\n"
                "BNE.W _MicroFailSafe                      ;/*If not equall then branch to Failed label.*/\n"
                "MVTC R2, INTB                      ;/*Write test value 2*/ \n"
                "MVFC INTB, R3                      ;/*Read value back*/\n"
                "CMP R2,R3                          ;/*Compare with value written*/\n"
                "BNE.W _MicroFailSafe                      ;/*If not equall then branch to Failed label.*/\n"
                /*Restore original value*/
                "MVTC R5, INTB;\n"
//            /* End Test INTB ***/
//
//            /* Start Test BPC ***/
//                /*Preseve register to be tested by saving to another register*/
                "MVFC BPC, R5;\n"
                "MVTC R1, BPC                       ;/*Write test value 1*/\n"
                "MVFC BPC, R3                       ;/*Read value back*/\n"
                "CMP R1,R3                          ;/*Compare with value written*/\n"
                "BNE.W _MicroFailSafe                      ;/*If not equall then branch to Failed label.*/\n"
                "MVTC R2, BPC                       ;/*Write test value 2*/ \n"
                "MVFC BPC, R3                       ;/*Read value back*/\n"
                "CMP R2,R3                          ;/*Compare with value written*/\n"
                "BNE.W _MicroFailSafe ;                    /*If not equall then branch to Failed label.*/\n"
                /*Restore original value*/
                "MVTC R5, BPC;\n"
//            /* End Test BPC ***/
//
//            /* Start Test FINTV ***/
//                /*Preseve register to be tested by saving to another register*/
                "MVFC FINTV, R5;\n"
                "MVTC R1, FINTV                     ;/*Write test value 1*/\n"
                "MVFC FINTV, R3                     ;/*Read value back*/\n"
                "CMP R1,R3                          ;/*Compare with value written*/\n"
                "BNE.W _MicroFailSafe                      ;/*If not equall then branch to Failed label.*/\n"
                "MVTC R2, FINTV                     ;/*Write test value 2*/ \n"
                "MVFC FINTV, R3                     ;/*Read value back*/\n"
                "CMP R2,R3                          ;/*Compare with value written*/\n"
                "BNE.W _MicroFailSafe ;                    /*If not equall then branch to Failed label.*/\n"
                /*Restore original value*/
                "MVTC R5, FINTV;\n"
            /* End Test FINTV ***/

            /* Start Test PSW ***/
                /*Values to write to test registers.
                    Can't be h'55555555 and h'AAAAAAAA as not all bits are r/w.
                    The I bit is not tested to avoid potentially enabling interrupts
                    The Rx610 requires different test data patterns as it has only 3 IPL bits,
                        rather than the 4 bits that other Rx devices have.*/
                #ifdef RX610
                    "MOV.L #005000005h,R1 ;Test Value 1, as close to h'55555555 as possible.\n"
                    "MOV.L #00202000Ah,R2 ;Test Value 2, as close to h'AAAAAAAA as possible.\n"
                #else
                    "MOV.L #005000005h,R1 ;Test Value 1, as close to h'55555555 as possible.\n"
                    "MOV.L #00A02000Ah,R2 ;Test Value 2, as close to h'AAAAAAAA as possible.\n"
                #endif

                /*Preseve register to be tested by saving to another register*/
                "MVFC PSW, R5;\n"
                "MVTC R1, PSW                       ;/*Write test value 1*/\n"
                "MVFC PSW, R3                       ;/*Read value back*/\n"
                "CMP R1,R3                          ;/*Compare with value written*/\n"
                "BNE.W _MicroFailSafe                      ;/*If not equall then branch to Failed label.*/\n"

                "MVTC R2, PSW                       ;/*Write test value 2*/\n"
                "MVFC PSW, R3                       ;/*Read value back*/\n"
                "CMP R2,R3                          ;/*Compare with value written*/\n"
                "BNE.W _MicroFailSafe                      ;/*If not equall then branch to Failed label.*/\n"

                /*Restore original value*/
                "MVTC R5, PSW;\n");           /* End Test PSW ***/

}
#endif

//---------------------------------------------------------------------------------------------------------------------

/**
 * @brief
 * @details Test ACC register:
 *
 *          NOTE1: Bits 0-15 can not be read and are therefore not tested.
 *
 *          The test procedure is as follows:
 *          1. Write h'55555555 to high order 32 bits.
 *          2. Write h'55555555 to low order 32 bits.
 *          3. Read back high order and check value equals h'55555555.
 *          4. Read back middle order(bits 47 to 16) and check value
 *                  equals h'55555555.
 *          5. Write h'AAAAAAAA to high order 32 bits.
 *          6. Write h'AAAAAAAA to low order 32 bits.
 *          7. Read back high order and check value equals h'AAAAAAAA.
 *          8. Read back middle order(bits 47 to 16) and check value
 *                   equals h'AAAAAAAA.
 *
 *          This test assumes registers R1 to R5 are working.
 *
 *          If an error is detected then external function
 *          CPU_Test_ErrorHandler will be called.
 */
#if (MICRO_SR_FEATURE_TEST == ENABLED)
static void CpuTestAccumulator(void)
{

	asm (
            /*Note ACC is a 64 bit register.
            It is read and written to using two 32bit accesses.*/

            /*Preseve register to be tested by saving to other registers*/



    		"MVFACHI R14 ;/*High order*/\n"
            "MVFACMI R15 ;/*Middle order*/\n"

            /*Values to write to test registers*/
            "MOV.L #055555555h,R1 ;/*Test Value 1*/\n"
            "MOV.L #0AAAAAAAAh,R2 ;/*Test Value 2*/\n"

            /*Write test value 1*/
            "MVTACHI R1 ;/*High order*/\n"
            "MVTACLO R1 ;/*Low order*/\n"

            /*Read value back*/
            "MVFACHI R3 ;/*High order*/\n"
            "MVFACMI R4 ;/*Middle order*/\n"

            /*Compare with value expected*/
            "CMP R1,R3\n"
            /*If not equall then branch to Failed label.*/
            "BNE.W _MicroFailSafe\n"
            /*Compare with value expected*/
            "CMP R1,R4\n"
            /*If not equall then branch to Failed label.*/
            "BNE.W _MicroFailSafe\n"


            /*Write test value 2*/
            "MVTACHI R2 ;/*High order*/\n"
            "MVTACLO R2 ;/*Low order*/\n"

            /*Read value back*/
            "MVFACHI R3 ;/*High order*/\n"
            "MVFACMI R4 ;/*Middle order*/\n"

            /*Compare with value expected*/
            "CMP R2,R3\n"
            /*If not equall then branch to Failed label.*/
            "BNE.W _MicroFailSafe\n"
            /*Compare with value expected*/
            "CMP R2,R4\n"
            /*If not equall then branch to Failed label.*/
            "BNE.W _MicroFailSafe\n"

    		 /*Restore register*/
            "MVTACHI R14 ;/*High order*/\n"
            /*R15 contains middle order - so shift left 16 bits as have to write to low order.*/
            /*NOTE: It us safe to always set b0-b15 to zero.*/
            "SHLL #16, R15\n"
            "MVTACLO R15 ;/*Low order*/\n");
}
#endif

/***********************************************************************************
Function Name : CPU_Test_PC
Description   : Program Counter (PC) register test.
                This provides a confidence check that the PC is working.
                This tests that the PC is working by calling a function.
                The function is located in its own section so that it can
                be located away from this function - so that when it is called
                more of the PC Register bits are required for it to work.
                So that this function can be sure that the function
                has actually been executed it returns the inverse of
                the supplied parameter.

Parameters    : none
Return value  : void
***********************************************************************************/

/**
 * @brief
 * @details Program Counter (PC) register test.
 *          This provides a confidence check that the PC is working.
 *          This tests that the PC is working by calling a function.
 *          The function is located in its own section so that it can
 *          be located away from this function - so that when it is called
 *          more of the PC Register bits are required for it to work.
 *          So that this function can be sure that the function
 *          has actually been executed it returns the inverse of
 *          the supplied parameter.
 */

#if (MICRO_SR_FEATURE_TEST == ENABLED)
static void CpuTestPC(void)
{
    uint32 value = 0xAAAAAAAAUL;
    if(~value != TestPCTestFunction(value))
    {
        MicroFailSafe();
    }
}
#endif

//---------------------------------------------------------------------------------------------------------------------
/**
 *
 * @return
 */
#if (MICRO_SR_FEATURE_TEST == ENABLED)
static uint8 RamrunCpuTestGPRsCouplingPartA(void)
{
	asm(

        "MOV.L #0AAAAAAAAh, R1\n"
        "CMP #0AAAAAAAAh, R1\n"
        "BNE.W RamRunFail\n"
        "MOV.L #055555555h, R1\n"
        "CMP #055555555h, R1\n"
        "BNE.W RamRunFail\n"

         "MOV.L #000000001h, R1\n"         // Ramp test for R1

         "MOV.L #0AAAAAAAAh, R2\n"
         "CMP #0AAAAAAAAh, R2\n"
         "BNE.W RamRunFail\n"
         "MOV.L #055555555h, R2\n"
         "CMP #055555555h, R2\n"
         "BNE.W RamRunFail\n"

         "MOV.L #000000002h, R2\n"         // Ramp test for R2

         "MOV.L #0AAAAAAAAh, R3\n"
         "CMP #0AAAAAAAAh, R3\n"
         "BNE.W RamRunFail\n"
         "MOV.L #055555555h, R3\n"
         "CMP #055555555h, R3\n"
         "BNE.W RamRunFail\n"

         "MOV.L #000000003h, R3\n"         // Ramp test for R3

         "MOV.L #0AAAAAAAAh, R4\n"
         "CMP #0AAAAAAAAh, R4\n"
         "BNE.W RamRunFail\n"
         "MOV.L #055555555h, R4\n"
         "CMP #055555555h, R4\n"
         "BNE.W RamRunFail\n"

         "MOV.L #000000004h, R4\n"         // Ramp test for R4

         "MOV.L #0AAAAAAAAh, R5\n"
         "CMP #0AAAAAAAAh, R5\n"
         "BNE.W RamRunFail\n"
         "MOV.L #055555555h, R5\n"
         "CMP #055555555h, R5\n"
         "BNE.W RamRunFail\n"

         "MOV.L #000000005h, R5\n"         // Ramp test for R5

         "MOV.L #0AAAAAAAAh, R6\n"
         "CMP #0AAAAAAAAh, R6\n"
         "BNE.W RamRunFail\n"
         "MOV.L #055555555h, R6\n"
         "CMP #055555555h, R6\n"
         "BNE.W RamRunFail\n"

         "MOV.L #000000006h, R6\n"         // Ramp test for R6

         "MOV.L #0AAAAAAAAh, R7\n"
         "CMP #0AAAAAAAAh, R7\n"
         "BNE.W RamRunFail\n"
         "MOV.L #055555555h, R7\n"
         "CMP #055555555h, R7\n"
         "BNE.W RamRunFail\n"

         "MOV.L #000000007h, R7\n"         // Ramp test for R7

         "MOV.L #0AAAAAAAAh, R8\n"
         "CMP #0AAAAAAAAh, R8\n"
         "BNE.W RamRunFail\n"
         "MOV.L #055555555h, R8\n"
         "CMP #055555555h, R8\n"
         "BNE.W RamRunFail\n"

         "MOV.L #000000008h, R8\n"         // Ramp test for R8

         "MOV.L #0AAAAAAAAh, R9\n"
         "CMP #0AAAAAAAAh, R9\n"
         "BNE.W RamRunFail\n"
         "MOV.L #055555555h, R9\n"
         "CMP #055555555h, R9\n"
         "BNE.W RamRunFail\n"

         "MOV.L #000000009h, R9\n"         // Ramp test for R9

         "MOV.L #0AAAAAAAAh, R10\n"
         "CMP #0AAAAAAAAh, R10\n"
         "BNE.W RamRunFail\n"
         "MOV.L #055555555h, R10\n"
         "CMP #055555555h, R10\n"
         "BNE.W RamRunFail\n"

         "MOV.L #00000000Ah, R10\n"         // Ramp test for R10

         "MOV.L #0AAAAAAAAh, R11\n"
         "CMP #0AAAAAAAAh, R11\n"
         "BNE.W RamRunFail\n"
         "MOV.L #055555555h, R11\n"
         "CMP #055555555h, R11\n"
         "BNE.W RamRunFail\n"

         "MOV.L #00000000Bh, R11\n"         // Ramp test for R11

         "MOV.L #0AAAAAAAAh, R12\n"
         "CMP #0AAAAAAAAh, R12\n"
         "BNE.W RamRunFail\n"
         "MOV.L #055555555h, R12\n"
         "CMP #055555555h, R12\n"
         "BNE.W RamRunFail\n"

         "MOV.L #00000000Ch, R12\n"         // Ramp test for R12

         "MOV.L #0AAAAAAAAh, R13\n"
         "CMP #0AAAAAAAAh, R13\n"
         "BNE.W RamRunFail\n"
         "MOV.L #055555555h, R13\n"
         "CMP #055555555h, R13\n"
         "BNE.W RamRunFail\n"

         "MOV.L #00000000Dh, R13\n"         // Ramp test for R13

         "MOV.L #0AAAAAAAAh, R14\n"
         "CMP #0AAAAAAAAh, R14\n"
         "BNE.W RamRunFail\n"
         "MOV.L #055555555h, R14\n"
         "CMP #055555555h, R14\n"
         "BNE.W RamRunFail\n"

         "MOV.L #00000000Eh, R14\n"         // Ramp test for R14

         "MOV.L #0AAAAAAAAh, R15\n"
         "CMP #0AAAAAAAAh, R15\n"
         "BNE.W RamRunFail\n"
         "MOV.L #055555555h, R15\n"
         "CMP #055555555h, R15\n"
         "BNE.W RamRunFail\n"

         "MOV.L #00000000Fh, R15\n"         // Ramp test for R15

         "CMP #000000001h, R1\n"
         "BNE.W RamRunFail\n"
         "CMP #000000002h, R2\n"
         "BNE.W RamRunFail\n"
         "CMP #000000003h, R3\n"
         "BNE.W RamRunFail\n"
         "CMP #000000004h, R4\n"
         "BNE.W RamRunFail\n"
         "CMP #000000005h, R5\n"
         "BNE.W RamRunFail\n"
         "CMP #000000006h, R6\n"
         "BNE.W RamRunFail\n"
         "CMP #000000007h, R7\n"
         "BNE.W RamRunFail\n"
         "CMP #000000008h, R8\n"
         "BNE.W RamRunFail\n"
         "CMP #000000009h, R9\n"
         "BNE.W RamRunFail\n"
         "CMP #00000000Ah, R10\n"
         "BNE.W RamRunFail\n"
         "CMP #00000000Bh, R11\n"
         "BNE.W RamRunFail\n"
         "CMP #00000000Ch, R12\n"
         "BNE.W RamRunFail\n"
         "CMP #00000000Dh, R13\n"
         "BNE.W RamRunFail\n"
         "CMP #00000000Eh, R14\n"
         "BNE.W RamRunFail\n"
         "CMP #00000000Fh, R15\n"
         "BNE.W RamRunFail\n"
         "MOV.L #000000000h, R1\n"

        "BRA.B RamRunPass\n"

        "RamRunFail:"
            "MOV.L #000000000h, R1\n"         // Return Test status FALSE(0)
            "BRA.B AllDone\n"

        "RamRunPass:"
            "MOV.L #000000001h, R1\n"         // Return Test status TRUE(1)
            "BRA.B AllDone\n"

        "AllDone:"
               "RTS"        );

	//this return is to avoid the lint warning as return is made in above assembly code
	return(1);
}
#endif

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief
 * @param value
 * @details This function is called as part of the PC Test routine.
 *          It is located in its own section so that it can be located
 *          away from the PC Test routine - so that when it is called
 *          more of the PC Register bits are required for it to work.
 *          So that the PC Test routine is confident that this function
 *          has actually been executed it returns the inverse of
 *          the supplied parameter.
 * @return
 */
#if (MICRO_SR_FEATURE_TEST == ENABLED)
static uint32 TestPCTestFunction(uint32 value)
{
    value = (~value);
    return (value);
}
#endif

//---------------------------------------------------------------------------------------------------------------------
/**
 * List all the generic static functions used
 */
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This is the routine where the application will end up if a test fails during the boot time and perform the system reset.
 *    @details  This routine been called if any one of the below boot test fails-
 *              CPU Register test,
 *              MARCH C Ram test,
 *              FLASH CRC test
 *
 */
#if (MICRO_SR_FEATURE_TEST == ENABLED)
static void MicroFailSafe(void)
{
    SYSTEM_RESET();
}
#endif

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This function performs the flash boot test
 */
#if (MICRO_SR_FEATURE_TEST == ENABLED)
#pragma optimize=none
static void MicroBootFlashTest(void)
{
    //Maximum 12 variables can be assigned as register type. More than that could cause problem.
    //-----------------------------------------------------------------------------------------------------------------
    // CLASSB Test : Flash CRC test
    //
    //This test is used to validate the non-volatile memory consistency
    //-----------------------------------------------------------------------------------------------------------------
    Micro_Flash_Crc = MICRO_CRC_INITIAL;

    // for each word in the block
    for ( Micro_Flash_Crc_Pt = MICRO_FLASH_START_ADDRESS; Micro_Flash_Crc_Pt <= MICRO_FLASH_END_ADDRESS; Micro_Flash_Crc_Pt++ )
    {
        //Calculates the CRC over a range of memory
        Micro_Flash_Crc = Crc16__RangeProcess((uint8 *)Micro_Flash_Crc_Pt,Micro_Flash_Crc,4);

        //Refresh the independent watchdog
        SERVICE_WATCHDOG();
    }

    //compare the calculated CRC against a CRC value stored in FLASH memory by the IELF tool.
    if ((uint16)MICRO_FLASH_CRC !=  Micro_Flash_Crc)
    {
        MicroFailSafe();
    }
}
#endif

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This method handles the reset and realizes which reset method to be apply
 */
static void MicroResetHandling(void)
{
    uint8 loop_reset_counter;
    BOOL_TYPE is_watchdog_test;
    BOOL_TYPE is_signature_valid;
    MICRO_RESET_INFO_HEADER_TYPE local_reset_info;

    loop_reset_counter = 0;
    is_watchdog_test = FALSE;
    is_signature_valid = MicroIsResetSignatureValid();

    // If CRC value is valid, keep the Cold Reset counter
    if (Micro_ResetInfo.Crc8_Data_Integrator == Crc8(0xFF,MICRO_RESETINFO_CLASSB_DATA_FROM, MICRO_RESETINFO_CLASSB_DATA_SIZE)) //lint !e928 Suppress Info: cast from pointer to pointer [MISRA 2004 Rule 11.4]
    {
        loop_reset_counter = Micro_ResetInfo.Loop_Reset_Count;
    }
    else
    {
        is_signature_valid = FALSE;
    }

    //Is Signature not present
    if (is_signature_valid == FALSE)
    {
        MicroClearResetData();
    }

    //Validate and store the Micro_ResetInfo value into stack variable
    MicroValidateResetInfoDataCrc();
    memcpy(&local_reset_info, &Micro_ResetInfo, sizeof(Micro_ResetInfo));

    //Read the actual reset register content
    local_reset_info.Actual_Reset = MicroReadActualReset();

    //do not save the reset type if the previous reset was intentional. Intentional reset was done in watch dog testing
    if ((local_reset_info.Warm_Reset_Actions & MICRO_WARM_RESET_ACTION_SKIP_WATCHDOG_TEST) != MICRO_WARM_RESET_ACTION_SKIP_WATCHDOG_TEST)
    {
        local_reset_info.Reset = local_reset_info.Actual_Reset;
    }
    else
    {
        //clear the watch dog test
        local_reset_info.Warm_Reset_Actions &= ~MICRO_WARM_RESET_ACTION_SKIP_WATCHDOG_TEST;
        is_watchdog_test = TRUE;
    }

    //What is the reset type?Cold or Warm
    if ((local_reset_info.Reset.POR          == 1) ||
        (local_reset_info.Reset.LVD          == 1) ||
        (is_signature_valid == FALSE) ||
        (is_watchdog_test == TRUE) ||
        (Micro_ResetInfo.Warm_Reset_Count >= MICRO_WARM_RESET_COUNTER_LIMIT))
    {
        local_reset_info.Mode = MICRO_RESET_MODE_COLD;
        local_reset_info.Warm_Reset_Count = 0;
        if ((local_reset_info.Reset.POR          == 1) ||
            (local_reset_info.Reset.LVD          == 1))
        {
            loop_reset_counter = 0;
        }
        else if((Micro_ResetInfo.Warm_Reset_Count < MICRO_WARM_RESET_COUNTER_LIMIT) &&
            (loop_reset_counter < 0xFF) &&
            (is_watchdog_test == FALSE))
        {
            loop_reset_counter++;
        }
        local_reset_info.Loop_Reset_Count = loop_reset_counter;
    }
    else
    {
        local_reset_info.Warm_Reset_Count++;
        local_reset_info.Mode = MICRO_RESET_MODE_WARM;
    }

    //Restore and update the Crc of the Micro_ResetInfo
    memcpy(&Micro_ResetInfo, &local_reset_info, sizeof(Micro_ResetInfo));
    MicroUpdateResetInfoDataCrc();
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This function clears the reset data
 */
static void MicroClearResetData(void)
{
    MicroSetRamSignature();

    (*(uint8 *)&(Micro_ResetInfo.Reset))        = 0;
    (*(uint8 *)&(Micro_ResetInfo.Actual_Reset)) = 0;
    Micro_ResetInfo.Mode                        = MICRO_RESET_MODE_COLD;
    Micro_ResetInfo.Warm_Reset_Actions          = (MICRO_WARM_RESET_ACTION_TYPE)0;
    Micro_ResetInfo.Loop_Reset_Count            = 0;
    Micro_ResetInfo.Warm_Reset_Count            = 0;

    MicroUpdateResetInfoDataCrc();
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - sets the RAM signature
 */
static void MicroSetRamSignature(void)
{
    uint8 index;

    for (index = 0; index < MICRO_RESETINFO_STRING_SIZE; index++)
    {
        Micro_ResetInfo.Header[index] = MICRO_RESETINFO_HEADER[index];
        Micro_ResetInfo_Footer[index] = MICRO_RESETINFO_FOOTER[index];
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief This function validates the reset signature
 * @return
 */
static BOOL_TYPE MicroIsResetSignatureValid(void)
{
    BOOL_TYPE sign_valid;
    uint8 index;

    sign_valid = TRUE;

    for (index = 0; index < MICRO_RESETINFO_STRING_SIZE; index++)
    {
        if ((Micro_ResetInfo.Header[index] != MICRO_RESETINFO_HEADER[index]) ||
            (Micro_ResetInfo_Footer[index] != MICRO_RESETINFO_FOOTER[index]))
        {
            sign_valid = FALSE;
            break;
        }
    }

    return(sign_valid);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - Validates the Data integrity of the Micro_ResetInfo variable
 * @return
 */
static void MicroValidateResetInfoDataCrc(void)
{
    if (Micro_ResetInfo.Crc8_Data_Integrator != Crc8(0xFF,MICRO_RESETINFO_CLASSB_DATA_FROM, MICRO_RESETINFO_CLASSB_DATA_SIZE)) //lint !e928 Suppress Info: cast from pointer to pointer [MISRA 2004 Rule 11.4]
    {
        SRException__Queue(SREXCEPTION_HBL_DATA_NOT_CONSISTENT,0xFF,0xFF);
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - Update the Data integrity of the Micro_ResetInfo variable
 * @return
 */
static void MicroUpdateResetInfoDataCrc(void)
{
    Micro_ResetInfo.Crc8_Data_Integrator = Crc8(0xFF,MICRO_RESETINFO_CLASSB_DATA_FROM, MICRO_RESETINFO_CLASSB_DATA_SIZE); //lint !e928 Suppress Info: cast from pointer to pointer [MISRA 2004 Rule 11.4]
}


