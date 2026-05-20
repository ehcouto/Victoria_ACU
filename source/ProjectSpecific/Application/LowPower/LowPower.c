/**
 *  @file       
 *
 *  @brief      Basic description of file contents
 *
 *  @details    Detailed description of the file contents
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>	
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2015-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------

//-------------------------------------- Include Files ----------------------------------------------------------------
#include "LowPower.h" 

#include "AtoD.h"
#include "GPio.h"
#include "Hbl.h"
#include "Mode.h"
#include "Timer.h"
#include "VirtualPin.h"
#include "Win.h"
//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------
static uint8 LowPower_Timeout;
static uint8 LowPower_Timeout_Float_Switch;
static uint8 LowPower_Timeout_Door_Open;
static BOOL_TYPE LowPower_Flow_Meter_Pulse;
static uint16 LP_Door_Old_Ad_Sample;
static BOOL_TYPE LP_Door_Open_Wake_Up_Enable;
//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
#define LOWPOWER_MAIN_THREAD_LONG_INTERVAL          50
#define LOWPOWER_VALID_WAKEUP_TIME                  (100/LOWPOWER_MAIN_THREAD_LONG_INTERVAL)
#define LOWPOWER_DOOR_CLOSED_LOWER_AD_LIMIT			300
#define LOWPOWER_DOOR_CLOSED_UPPER_AD_LIMIT			700

#define LOWPOWER_CHECK_TIMEOUT                0
//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
BOOL_TYPE GetWinWakeUp(void);
BOOL_TYPE GetFloatSwitchWakeUp(void);
BOOL_TYPE GetDoorOpenWakeUp(void);
BOOL_TYPE GetFlowMeterWakeUp(void);
extern const TIMER_LIST_TYPE TIMER_LIST[];
static void IntMgrProcessTimerInterruptLowPower(TIMER_TYPE tim);
//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      It Initializes the module LowPower and its variables
 *
 */
void LowPower__Initialize(void)
{
	LowPower_Timeout = LOWPOWER_CHECK_TIMEOUT;
	LowPower_Timeout_Float_Switch = LOWPOWER_CHECK_TIMEOUT;
	LowPower_Timeout_Door_Open = LOWPOWER_CHECK_TIMEOUT;

	LP_Door_Old_Ad_Sample = 0;
	LP_Door_Open_Wake_Up_Enable = FALSE;

	LowPower_Flow_Meter_Pulse = FALSE;
	//Flow Meter Timer Interrup
	if (Mode__GetMode() == MODE_LOWPOWER)
	{
		PASS_FAIL_TYPE ret_val = FAIL;
		TIMER_POLARITY_TYPE polarity = TIMER_POLARITY_ACTIVE_LOW;
		TIMER_CAPTURE_EDGE_TYPE edge = TIMER_CAPTUREON_FALLING_EDGE;
		TIMER_PARAMETER_TYPE    timer_parameter;

		timer_parameter.Timer      = (TIMER_TYPE)VIRTUALPIN_TABLE[37].device;
		timer_parameter.Channel    = (TIMER_CHANNEL_TYPE)VIRTUALPIN_TABLE[37].param0;
		timer_parameter.Mode       = TIMER_MODE_INPUT_CAPTURE;
		timer_parameter.Port       = VIRTUALPIN_TABLE[37].port;
		timer_parameter.Pin        = VIRTUALPIN_TABLE[37].pin;
		timer_parameter.Pin_ReMap  = VIRTUALPIN_TABLE[37].pin_remap;
		timer_parameter.Polarity   = polarity;

		ret_val = Timer__Config(&timer_parameter);
		ret_val &= Timer__CaptureStart(&timer_parameter,
					TIMER_CAPTURE_PULSE,
					edge);
	}
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      It manage the LowPower WakeUp mode
 *
 * @return
 */
BOOL_TYPE LowPower__IsWakeupValid(void)
{
    BOOL_TYPE result;

    result = FALSE;

    if ((GetWinWakeUp() == TRUE) ||
    	(GetFloatSwitchWakeUp() == TRUE) ||
		(GetDoorOpenWakeUp() == TRUE) ||
		(GetFlowMeterWakeUp() == TRUE))
    {
    	result = TRUE;
    }

	return result;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief - Handles the Timer2 - MTU2_IRQ
 *  @details - This API manages the Timer1 InputCapture & Output Compare Interrupts.
 *
 *              For Example - TIMER2 ------ CHANNEL0 (TGRA) :PORTA.PIN3
 *                                    |---- CHANNEL1 (TGRB) :PORTA.PIN2
 *
 *              If the Input captured interrupt is configured for PORTA.PIN4 then the InterruptVector_prm.h.h file shall look like this -
 *              #define INTERRUPTVECTOR__MTU2_TGIB2       LowPower__Timer2IrqHandler   //This handles the TIMER2 - TGRB for PORTA.PIN2
 */
void LowPower__Timer2IrqHandler(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

	IntMgrProcessTimerInterruptLowPower(TIMER2);

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================
//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      It manage the LowPower WakeUp by WIN
 *
 * @return
 */
BOOL_TYPE GetWinWakeUp(void)
{
	if (Win__GetBusStatus(WIN_BUS_STATUS_RX_PIN) == 0)
	{
		LowPower_Timeout++;
	}
	else
	{
		if (LowPower_Timeout != 0)
		{
			LowPower_Timeout--;
		}
	}

	if (LowPower_Timeout > LOWPOWER_VALID_WAKEUP_TIME)
	{
		return (TRUE);
	}
	else
	{
		return (FALSE);
	}
}

/**
 *  @brief      It manage the LowPower WakeUp by FloatSwitch
 *
 * @return
 */
BOOL_TYPE GetFloatSwitchWakeUp(void)
{
	if (Gpio__PinRead(PORT9,4) == TRUE)
	{
		LowPower_Timeout_Float_Switch++;
	}
	else
	{
		if (LowPower_Timeout_Float_Switch != 0)
		{
			LowPower_Timeout_Float_Switch--;
		}
	}

	if (LowPower_Timeout_Float_Switch > LOWPOWER_VALID_WAKEUP_TIME)
	{
		return (TRUE);
	}
	else
	{
		return (FALSE);
	}
}

/**
 *  @brief      It manage the LowPower WakeUp by Door Open
 *
 * @return
 */
BOOL_TYPE GetDoorOpenWakeUp(void)
{
	uint16 new_ad_sample = Atod__Convert((ATOD_CHANNEL_DEF) ATOD_CH2, (ATOD_CHANNEL_RESOLUTION_DEF) ATOD_RESOLUTION_10BITS);

	if (((new_ad_sample < LOWPOWER_DOOR_CLOSED_LOWER_AD_LIMIT) || (new_ad_sample > LOWPOWER_DOOR_CLOSED_UPPER_AD_LIMIT)) &&
		((LP_Door_Old_Ad_Sample >= LOWPOWER_DOOR_CLOSED_LOWER_AD_LIMIT) && (LP_Door_Old_Ad_Sample <= LOWPOWER_DOOR_CLOSED_UPPER_AD_LIMIT)) )
	{
		// Transition Door Closed -> Door Open
		LP_Door_Open_Wake_Up_Enable = TRUE;
	}

	if (LP_Door_Open_Wake_Up_Enable == TRUE)
	{
		if ((new_ad_sample < LOWPOWER_DOOR_CLOSED_LOWER_AD_LIMIT) || (new_ad_sample > LOWPOWER_DOOR_CLOSED_UPPER_AD_LIMIT))
		{
			// Door Open
			LowPower_Timeout_Door_Open++;
		}
		else
		{
			// Door Closed
			if (LowPower_Timeout_Door_Open != 0)
			{
				LowPower_Timeout_Door_Open--;
			}
		}
	}

	LP_Door_Old_Ad_Sample = new_ad_sample;

	if (LowPower_Timeout_Door_Open > LOWPOWER_VALID_WAKEUP_TIME)
	{
		return (TRUE);
	}
	else
	{
		return (FALSE);
	}
}
/**
 *  @brief      It manage the LowPower WakeUp by Flow Meter
 *
 * @return
 */
BOOL_TYPE GetFlowMeterWakeUp(void)
{
	if (LowPower_Flow_Meter_Pulse == TRUE)
	{
		LowPower_Flow_Meter_Pulse = FALSE;
		return (TRUE);
	}
	else
	{
		return (FALSE);
	}
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *
 * @param tim
 *
 */
static void IntMgrProcessTimerInterruptLowPower(TIMER_TYPE tim)
{
    volatile uint8 irq_src;
    uint8 chnl;
    uint16 mode;
    uint8 tsr;
    uint8 tier;
    uint8 tiorl;
    uint8 tiorh;

    chnl = 0;
    mode = 0;

    tsr     = (*(TIMER_LIST[tim].TSR));
    tier    = (*(TIMER_LIST[tim].TIER));
    tiorh   = (TIMER_LIST[tim].TIOR[0]);
    tiorl   = (TIMER_LIST[tim].TIOR[1]);

    irq_src = tsr & (tier & 0xF);

    (*(TIMER_LIST[tim].TSR)) = 0;                                            //Clear Status flag by writing 0

    mode = ((tiorl << 8) | tiorh) & 0x8888;

    while (irq_src)
    {
        if (irq_src & 1)
        {
            if (mode & 8)                                                       //Check Interrupt is For Input Capture/OutputCompare
            {
                //For InputCapture mode
                if (Timer_ProcessCapture(tim, (TIMER_CHANNEL_TYPE)chnl) == TRUE)
                {
                	if (Mode__GetMode() == MODE_LOWPOWER)
                	{
                		LowPower_Flow_Meter_Pulse = TRUE;
                	}
#if (HBL_MAX_NUM_INPUTCAPTURES_USED > 0)
                	else if (Mode__GetMode() == MODE_NORMAL)
                	{
                		Hbl__ICIntHandler(tim, (TIMER_CHANNEL_TYPE)chnl);
                	}
                	else
                	{
                		// Do nothing
                	}
#endif
                 }
            }
            else
            {
                *(TIMER_LIST[tim].TIER) &= (uint8)(~(1 << (chnl)));         //Clear Interrupt

                //For OutputCompare mode
            }
        }

        irq_src = irq_src >> 1;
        mode = mode  >> 4;
        chnl++;
    }
}

