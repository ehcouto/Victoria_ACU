/**
 *  @file       
 *
 *  @brief      Implimentation of the Timeout API's
 *
 *  @details    Detailed description of the file contents
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>	
 *
 *  $Header: Timeout.c 1.2 2015/03/30 06:01:08EDT Manoj  Mane (MANEM) Exp  $
 *
 *  @copyright  Copyright 2014-$Date: 2015/03/30 06:01:08EDT $. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "Timeout.h" 
#include "Micro.h"
#include "String.h"

//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
// definition of the upper limit value of the free running counter
#define TIM_COUNTER_HIGH_LIMIT_VALUE        0xFFFF

#if (NUM_OF_TIMEOUT_LABEL > 0xFF)
    #error: "The number of Timers is limited to 255 so please reduce within 255 in the TimerInterrupt_prm.h file"
#endif

#if (NUM_OF_TIMEOUT_LABEL > 0)
    typedef struct
    {
        uint16 timeout_value; // distance in timer ticks between T0 and T1
        uint16 timer_turns;   // collects n. of times that timer counter turned around
        uint16 timestamp_T0;  // initial time stamp
        uint16 timestamp_T1;  // time stamp get at each timeout verification
    }TIMEOUT_TYPE;

    static TIMEOUT_TYPE Timeout_Label[NUM_OF_TIMEOUT_LABEL];
#endif



//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
static uint32 GetTimeFromTicks(uint32 ticks);

//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method initializes the Timer module
 *    @details  Configures the timer to increment count on every 1ms resolution
 */
void Timeout__Initialize(void)
{
    #if (NUM_OF_TIMEOUT_LABEL > 0)
        memset(Timeout_Label, 0, sizeof(Timeout_Label));
    #endif


	SYSTEM.PRCR.WORD = 0xA502;
	ICU.IER[IER_CMT0_CMI0].BIT.IEN_CMT0_CMI0 = 0;
	while (ICU.IER[IER_CMT0_CMI0].BIT.IEN_CMT0_CMI0 != 0);
	MSTP_CMT0 = 0;
	CMT0.CMCNT = 0;											// Clear the counter
	CMT0.CMCOR = 0xFFFF;                  					// Set Max count for free run 65536 -16 bit timer
	CMT0.CMCR.WORD = 0x0083;								// Set prescaler to 512
	CMT.CMSTR0.BIT.STR0 = TRUE;								// Start Timer
	SYSTEM.PRCR.WORD = 0xA500;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief       It sets the time for the specified label
 *
 * @param TIMER_LABEL   - Labels defined in the TIMEOUT_LABEL enum
 * @param time_ms       - Time out time in milli second
 */
void Timeout__SetTime(TIMEOUT_LABEL tim, uint16 time_ms)
 {
	if (tim < NUM_OF_TIMEOUT_LABEL)
	{
        uint16 time_cnt = CMT0.CMCNT;
		Timeout_Label[tim].timeout_value = time_ms;
        Timeout_Label[tim].timer_turns     = 0;
		Timeout_Label[tim].timestamp_T0 = time_cnt;
		Timeout_Label[tim].timestamp_T1 = time_cnt;
	}
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief       It reads the current count of the free running timer
 *
 * @return current count of the free running timer
 */
uint16 Timeout__GetCount(void)
{
    return ((uint16)GetTimeFromTicks(CMT0.CMCNT));
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief       It reads the status of the specified label
 *
 * @param TIMER_LABEL   - Labels defined in the TIMEOUT_LABEL enum
 * @return BOOL_TYPE
 *      @retval TRUE(1) - Timer is expired//Idle Condition
 *      @retval FALSE(0)- Timer is running
 */
BOOL_TYPE Timeout__GetStatus(TIMEOUT_LABEL tim)
{
	uint16 time_cnt = CMT0.CMCNT;
    BOOL_TYPE status = FALSE;

	if (tim < NUM_OF_TIMEOUT_LABEL)
	{
	    uint16 timer_turns = Timeout_Label[tim].timer_turns;
	    uint32 diff_value;

		// calculation of the distance between time stamps
		if (Timeout_Label[tim].timestamp_T1 >= Timeout_Label[tim].timestamp_T0)
		{
			diff_value = Timeout_Label[tim].timestamp_T1 - Timeout_Label[tim].timestamp_T0;
		}
		else
		{
			diff_value = (TIM_COUNTER_HIGH_LIMIT_VALUE - Timeout_Label[tim].timestamp_T0) + Timeout_Label[tim].timestamp_T1;
			timer_turns--;
		}

        diff_value = GetTimeFromTicks((uint16) diff_value);
        if(Timeout_Label[tim].timer_turns > 0)
        {
            diff_value += GetTimeFromTicks(timer_turns << 16);
        }

        if (diff_value >= Timeout_Label[tim].timeout_value)
        {
            // if the distance between time stamps is enough, then timeout is elapsed
            status = TRUE;
        }
        else
        {
            // else, update timer turns and keep updating T1 time stamp
			if(time_cnt < Timeout_Label[tim].timestamp_T1)
			{
				Timeout_Label[tim].timer_turns++;
			}
			Timeout_Label[tim].timestamp_T1 = time_cnt;
		}
	}

    return(status);
}

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================
uint32 GetTimeFromTicks(uint32 ticks)
{
    uint32 bus_freq = Micro__GetClock()->PCLKB_Frequency / 1000;
    uint32 time_cnt = ticks * 512;
    time_cnt /= bus_freq;
    return(time_cnt);
}


