/**
 *    @file
 *    @brief    This module implements standard TimerInterrupt API(Application Programming
 *              Interface) for Renesas Rx24T family
 *    @details  The TimerInterrupt module for Renesas Rx24T gives the Timer interrupt service
 *              to the application, basically it’s initialized and after that every defined
 *              interval an interruption is generated which execute some methods from the
 *              Application.
 *              This feature uses the CMT0 peripheral ()
 *
 *  @copyright  Copyright 2016. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
*/

//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "Compiler_defs.h"
#include "TimerInterrupt.h"
#include "SRMicro.h"

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------

/**
 *    @brief  - Defines the Interrupt Interval in us
 *    @details- Due to the WIN/WIDE implementation it is strongly recommended to use the timer interrupt interval of 1000us.
 *              The macro value should not be changed
 *
 *    @param  - 1000 // Do not change the value
 *
 *    @note   - Following is the Example\n
 *              "#define INTERRUPT_INTERVAL   1000"
 */
//=====================================================================================================================

//Interrupt interval in us
#ifndef INTERRUPT_INTERVAL
    #define INTERRUPT_INTERVAL                  1000
#endif


//=====================================================================================================================
/**
 * @brief  - This macro defines long duration time interrupt
 * @details- The value should be in milli second.
 *            Long interval is configured only when the TimerInterrupt__SetLongInterval() is called during low power routine,
 *
 *           Note - User should take care of the long interval time and the watchdog time
 *
 * @param  - 1 to 1000
 *
 * @note   - Following are the Examples\n
 *           "#define TIMERINTERRUPT_LONG_INTERVAL_IN_MS 25"      //systik interval tick sets for every 25ms
 */
//=====================================================================================================================
#ifndef TIMERINTERRUPT_LONG_INTERVAL_IN_MS
    #define TIMERINTERRUPT_LONG_INTERVAL_IN_MS     25
#endif

//=====================================================================================================================
/**
 *    @brief    Defines the Interrupt priority.
 *
 *    @details  Interrupt priority must be assigned to interrupt as 0 priority means disable
 *              interrupt and 7 means highest priority for interrupt. This interrupt priority
 *              is for interrupt only.
 *
 *    @param    3
 *
 */
//=====================================================================================================================
#define TIMERINTERRUPT_PRIORITY                 1               // TimerInterruption Priority

/**
 * 1ms Service Timer Interrupt
 */
static BOOL_TYPE    Is_Long_Interval;

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
uint8 GetTimerDivider(uint32 timer_counter);
uint16 GetTimerCounter(uint32 timer_counter, uint8 timer_divider);


//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================
/**
 *    @brief    This method initializes TimerInterrupt module
 *    @details  It initializes Timer Interrupt and its variablesThis method should be called
 *              after initialization of micro clock.
 */
void TimerInterrupt__Initialize(void)
{
	// Skip if Micro is using Low Speed clock and Long Interval has been already set
	if(((Micro__GetWarmResetAction() & MICRO_WARM_RESET_ACTION_ENTER_LOWPOWER) == 0) ||
		(Is_Long_Interval != TRUE))
	{
		uint32 timer_counter;
		uint8 timer_divider;

		// Set Timer Counter and divider
		timer_counter = ((SRMicro__GetClock()->PCLKB_Frequency + (8000000/(INTERRUPT_INTERVAL*2))) / (8000000/INTERRUPT_INTERVAL));
		timer_divider = GetTimerDivider(timer_counter);
		timer_counter = GetTimerCounter(timer_counter, timer_divider);

	    //***************************************************************************************************************
	    // Disable Lock
	    //***************************************************************************************************************
	    SYSTEM.PRCR.WORD = 0xA502;

	    //***************************************************************************************************************
	    // Configure the System Tick
	    //***************************************************************************************************************
		ICU.IER[IER_CMT0_CMI0].BIT.IEN_CMT0_CMI0 = 0;
		while (ICU.IER[IER_CMT0_CMI0].BIT.IEN_CMT0_CMI0 != 0);
		MSTP_CMT0 = 0;
		ICU.IPR[IPR_CMT0_CMI0].BYTE = TIMERINTERRUPT_PRIORITY;
		ICU.DTCER[DTCE_CMT0_CMI0].BYTE = 0x00u;
		CMT.CMSTR0.BIT.STR0 = FALSE;                         		    // Stop CMT0 count
	    CMT0.CMCOR = (uint16)timer_counter; 							// set the compare register
		CMT0.CMCNT = 0;                                         		// clear the counter
		// Configure CMT as follows
		// 50MHz/8 -> 6.25 MHz count rate
		// Enable CMIE Interrupt
		//CMT0.CMCR.BIT.CMIE = TRUE;

		// 0 00 PCLK_DIV_8
		// 1 01 PCLK_DIV_32
		// 2 10 PCLK_DIV_128
		// 3 11 PCLK_DIV_512
		//CMT0.CMCR.BIT.CKS = 0;  //   div by 8

		CMT0.CMCR.WORD = 0x00C0 | timer_divider;
		ICU.IR[IR_CMT0_CMI0].BYTE = 0; 									/* Clear any spurious interrupt request */
		ICU.IER[IER_CMT0_CMI0].BIT.IEN_CMT0_CMI0 = 1;					// Enable interrupt
		while (ICU.IER[IER_CMT0_CMI0].BIT.IEN_CMT0_CMI0 != 1);
		CMT.CMSTR0.BIT.STR0 = TRUE;										// Start CMT0 count

	    //***************************************************************************************************************
	    // Lock the registers
	    //***************************************************************************************************************
	    SYSTEM.PRCR.WORD = 0xA500;
	    Is_Long_Interval = FALSE;
	}
}

//=====================================================================================================================
/**
 *    @brief    It sets the timer interrupt for long duration
 *    @details  It sets Timer Interruption to maximum of 50ms to be used in low power mode.
 *
 */
void TimerInterrupt__SetLongInterval(void)
{
	// Execute if Micro is using Low Speed clock
	if((Micro__GetWarmResetAction() & MICRO_WARM_RESET_ACTION_ENTER_LOWPOWER) != 0)
	{
		uint32 timer_counter;
		uint8 timer_divider;

		// Set Timer Counter and divider
		timer_counter = ((SRMicro__GetClock()->PCLKB_Frequency + (8000/(TIMERINTERRUPT_LONG_INTERVAL_IN_MS*2))) / (8000/TIMERINTERRUPT_LONG_INTERVAL_IN_MS));
		timer_divider = GetTimerDivider(timer_counter);
		timer_counter = GetTimerCounter(timer_counter, timer_divider);

		//***************************************************************************************************************
		// Disable Lock
		//***************************************************************************************************************
		SYSTEM.PRCR.WORD = 0xA502;
		//***************************************************************************************************************
		// Configure the System Tick
		//***************************************************************************************************************
		 MSTP_CMT0 = 0;
		ICU.IER[IER_CMT0_CMI0].BIT.IEN_CMT0_CMI0 = 0;
		while (ICU.IER[IER_CMT0_CMI0].BIT.IEN_CMT0_CMI0 != 0);
		ICU.IPR[IPR_CMT0_CMI0].BYTE = TIMERINTERRUPT_PRIORITY;
		ICU.DTCER[DTCE_CMT0_CMI0].BYTE = 0x00u;
		CMT.CMSTR0.BIT.STR0 = FALSE;                            // Stop CMT0 count
		CMT0.CMCOR = (uint16) timer_counter; 					// set the compare register
		CMT0.CMCNT = 0;                                         // clear the counter
		CMT0.CMCR.WORD = 0x00C0 | timer_divider;
		ICU.IR[IR_CMT0_CMI0].BYTE = 0;
		ICU.IER[IER_CMT0_CMI0].BIT.IEN_CMT0_CMI0 = 1;           // Enable interrupt
		while (ICU.IER[IER_CMT0_CMI0].BIT.IEN_CMT0_CMI0 != 1);
		CMT.CMSTR0.BIT.STR0 = TRUE;                             // Start CMT0 count
		//***************************************************************************************************************
		// Lock the registers
		//***************************************************************************************************************
		SYSTEM.PRCR.WORD = 0xA500;
		Is_Long_Interval = TRUE;
	}
}


//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================

//=====================================================================================================================
/**
 *    @brief    It returns correct Timer Divider register value for the Timer counter
 *    @return   Divider register value to use
 *
 */
uint8 GetTimerDivider(uint32 timer_counter)
{
	uint8 timer_divider;

	if(timer_counter > 0x3fffff)
	{
		timer_divider = 3;
	}
	else if(timer_counter > 0xfffff)
	{
		timer_divider = 2;
	}
	else if(timer_counter > 0xffff)
	{
		timer_divider = 1;
	}
	else
	{
		timer_divider = 0;
	}
	return(timer_divider);
}

//=====================================================================================================================
/**
 *    @brief    It rescales Timer counter with the timer_divider
 *    @return   Timer counter divided according to timer_divider
 *
 */
uint16 GetTimerCounter(uint32 timer_counter, uint8 timer_divider)
{
	while(timer_divider > 0)
	{
		timer_counter /= 4;
		timer_divider--;
	}

	return((uint16)timer_counter);
}
