/**
 *  @file       
 *
 *  @brief      Basic description of file contents
 *
 *  @details    Detailed description of the file contents
 *
 *  @section    Applicable_Documents
 *              List here all the applicable documents if needed. <tr>
 *
 *  @copyright  Copyright 2016. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "SRSystemConfig.h"
#include "IntMgr.h"
#include "IntMgr_prv.h"

#include "ExtInterrupt.h"
#include "Timer.h"
#include "uc.h"

//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------
extern const TIMER_LIST_TYPE TIMER_LIST[];

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
#ifndef EXTERNAL_INTURRUPT_SERVICE
    #define EXTERNAL_INTURRUPT_SERVICE(external_interrupt_channel)
#endif

#ifndef TIMER_OUTPUT_COMPARE_INTERRUPT_SERVICE
    #define TIMER_OUTPUT_COMPARE_INTERRUPT_SERVICE(timer, timer_channel)
#endif

#ifndef TIMER_INPUT_CAPTURE_INTERRUPT_SERVICE
    #define TIMER_INPUT_CAPTURE_INTERRUPT_SERVICE(timer, timer_channel)
#endif

#ifndef TIMER_FAST_INTERRUPT_SERVICE
    #define TIMER_FAST_INTERRUPT_SERVICE()
#endif
//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
static void IntMgrProcessTimerInterrupt(TIMER_TYPE tim);

//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      It Initializes the module IntMgr and its variables
 *
 */
void IntMgr__Initialize(void)
{

}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      This API manages the External Interrupts IRQ0
 *              For Example - IRQ0 - A :PORT1.PIN0,
 *                            IRQ0 - B :PORTE.PIN5,
 *                            IRQ0 - C :PORTG.PIN0 ...all are connected to EXTI_IRQ0_CHANNEL
 *
 *              Based on the External interrupt pin index use the IntMgr__ExtInterruptINT0() function for handling the ISR's for example -
 *              If the external interrupt is configured for PORT1.PIN0, PORTE.PIN5, PORTG.PIN0 then the InterruptVector_prm.h.h file shall look like this -
 *              #define INTERRUPTVECTOR__ICU_IRQ0       ExtInterrupt__Ext   //This handles the EXT IRQ0 for PORTA.PIN0
 *
 */
void IntMgr__ExtInterruptIRQ0(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

    ICU.IR[IR_ICU_IRQ0].BIT.IR = FALSE;

    EXTERNAL_INTURRUPT_SERVICE(EXTINT_CH0);

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      This API manages the External Interrupts IRQ1
 *              For Example - IRQ1 - A :PORT1.PIN1,
 *                            IRQ1 - B :PORTE.PIN4,
 *                            IRQ1 - C :PORTG.PIN1 ...all are connected to EXTI_IRQ0_CHANNEL
 *
 *              Based on the External interrupt pin index use the IntMgr__ExtInterruptINT0() function for handling the ISR's for example -
 *              If the external interrupt is configured for PORT1.PIN0, PORTE.PIN5, PORTG.PIN0 then the InterruptVector_prm.h.h file shall look like this -
 *              #define INTERRUPTVECTOR__ICU_IRQ1       IntMgr__ExtInterruptIRQ1   //This handles the EXT IRQ0 for PORTA.PIN0
 *
 */
void IntMgr__ExtInterruptIRQ1(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

    ICU.IR[IR_ICU_IRQ1].BIT.IR = FALSE;

    EXTERNAL_INTURRUPT_SERVICE(EXTINT_CH1);

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      This API manages the External Interrupts IRQ2
 *              For Example - IRQ2 - A :PORTE.PIN3,
 *                            IRQ2 - B :PORTG.PIN2 ...all are connected to EXTI_IRQ0_CHANNEL
 *
 *              Based on the External interrupt pin index use the IntMgr__ExtInterruptINT0() function for handling the ISR's for example -
 *              If the external interrupt is configured for PORTE.PIN3, PORTG.PIN2 then the InterruptVector_prm.h.h file shall look like this -
 *              #define INTERRUPTVECTOR__ICU_IRQ2       IntMgr__ExtInterruptIRQ2   //This handles the EXT IRQ0 for PORTA.PIN0
 *
 */
void IntMgr__ExtInterruptIRQ2(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

    ICU.IR[IR_ICU_IRQ2].BIT.IR = FALSE;

    EXTERNAL_INTURRUPT_SERVICE(EXTINT_CH2);

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      This API manages the External Interrupts IRQ1
 *              For Example - IRQ3 :PORTB.PIN4.. connected to EXTI_IRQ0_CHANNEL
 *
 *              Based on the External interrupt pin index use the IntMgr__ExtInterruptINT0() function for handling the ISR's for example -
 *              If the external interrupt is configured for PORTB.PIN4 then the InterruptVector_prm.h.h file shall look like this -
 *              #define INTERRUPTVECTOR__ICU_IRQ3       IntMgr__ExtInterruptIRQ3   //This handles the EXT IRQ0 for PORTA.PIN0
 *
 */
void IntMgr__ExtInterruptIRQ3(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

    ICU.IR[IR_ICU_IRQ3].BIT.IR = FALSE;

    EXTERNAL_INTURRUPT_SERVICE(EXTINT_CH3);

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      This API manages the External Interrupts IRQ1
 *              For Example - IRQ4: PORT9.PIN6 connected to EXTI_IRQ0_CHANNEL
 *
 *              Based on the External interrupt pin index use the IntMgr__ExtInterruptINT0() function for handling the ISR's for example -
 *              If the external interrupt is configured for PORT9.PIN6 then the InterruptVector_prm.h.h file shall look like this -
 *              #define INTERRUPTVECTOR__ICU_IRQ4       IntMgr__ExtInterruptIRQ4   //This handles the EXT IRQ0 for PORTA.PIN0
 *
 */
void IntMgr__ExtInterruptIRQ4(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

    ICU.IR[IR_ICU_IRQ4].BIT.IR = FALSE;

    EXTERNAL_INTURRUPT_SERVICE(EXTINT_CH4);

    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      This API manages the External Interrupts IRQ1
 *              For Example - IRQ5: PORT7.PIN0 connected to EXTI_IRQ0_CHANNEL
 *
 *              Based on the External interrupt pin index use the IntMgr__ExtInterruptINT0() function for handling the ISR's for example -
 *              If the external interrupt is configured for PORT7.PIN0 then the InterruptVector_prm.h.h file shall look like this -
 *              #define INTERRUPTVECTOR__ICU_IRQ5       IntMgr__ExtInterruptIRQ5   //This handles the EXT IRQ0 for PORTA.PIN0
 *
 */
void IntMgr__ExtInterruptIRQ5(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

    ICU.IR[IR_ICU_IRQ5].BIT.IR = FALSE;

    EXTERNAL_INTURRUPT_SERVICE(EXTINT_CH5);

    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      This API manages the External Interrupts IRQ1
 *              For Example - IRQ6 :PORT2.PIN1 connected to EXTI_IRQ0_CHANNEL
 *
 *              Based on the External interrupt pin index use the IntMgr__ExtInterruptINT0() function for handling the ISR's for example -
 *              If the external interrupt is configured for PORT2.PIN1 then the InterruptVector_prm.h.h file shall look like this -
 *              #define INTERRUPTVECTOR__ICU_IRQ6       IntMgr__ExtInterruptIRQ6   //This handles the EXT IRQ0 for PORTA.PIN0
 *
 */
void IntMgr__ExtInterruptIRQ6(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

    ICU.IR[IR_ICU_IRQ6].BIT.IR = FALSE;

    EXTERNAL_INTURRUPT_SERVICE(EXTINT_CH6);

    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      This API manages the External Interrupts IRQ7
 *              For Example - IRQ7 :PORT2.PIN0 ...all are connected to EXTI_IRQ0_CHANNEL
 *
 *              Based on the External interrupt pin index use the IntMgr__ExtInterruptINT0() function for handling the ISR's for example -
 *              If the external interrupt is configured for PORT2.PIN0 then the InterruptVector_prm.h.h file shall look like this -
 *              #define INTERRUPTVECTOR__ICU_IRQ7       IntMgr__ExtInterruptIRQ7   //This handles the EXT IRQ0 for PORT2.PIN0
 *
 */
void IntMgr__ExtInterruptIRQ7(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

    ICU.IR[IR_ICU_IRQ7].BIT.IR = FALSE;

    EXTERNAL_INTURRUPT_SERVICE(EXTINT_CH7);

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}
//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief - Handles the Timer0 - MTU0 IRQ
 *  @details - This API manages the Timer0 InputCapture & Output Compare Interrupts.
 *
 *              For Example - TIMER0 ------ CHANNEL0 (TGRA) :PORT3.PIN1,PORTB.PIN3
 *                                    |---- CHANNEL1 (TGRB) :PORT3.PIN0,PORTB.PIN2
 *                                    |---- CHANNEL2 (TGRC) :PORTB.PIN1
 *                                    |---- CHANNEL3 (TGRD) :PORTB.PIN0
 *
 *              If the Input captured interrupt is configured for PORT3.PIN1,PORT3.PIN0 & PORTB.PIN1then the InterruptVector_prm.h.h file shall look like this -
 *              #define INTERRUPTVECTOR__MTU0_TGIA0       IntMgr__Timer0IrqHandler   //This handles the TIMER0 - TGRA for PORT3.PIN1,PORT3.PIN0
 *              #define INTERRUPTVECTOR__MTU0_TGIC0       IntMgr__Timer0IrqHandler   //This handles the TIMER0 - TGRC for PORTB.PIN1
 *
 */
void IntMgr__Timer0IrqHandler(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

    IntMgrProcessTimerInterrupt(TIMER0);

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief - Handles the Timer1 - MTU1 IRQ
 *  @details - This API manages the Timer1 InputCapture & Output Compare Interrupts.
 *
 *              For Example - TIMER1 ------ CHANNEL0 (TGRA) :PORTA.PIN5
 *                                    |---- CHANNEL1 (TGRB) :PORTA.PIN4
 *
 *              If the Input captured interrupt is configured for PORTA.PIN4 then the InterruptVector_prm.h.h file shall look like this -
 *              #define INTERRUPTVECTOR__MTU1_TGIB1       IntMgr__Timer1IrqHandler   //This handles the TIMER1 - TGRB for PORTA.PIN4
 */
void IntMgr__Timer1IrqHandler(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

    IntMgrProcessTimerInterrupt(TIMER1);

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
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
 *              #define INTERRUPTVECTOR__MTU2_TGIB2       IntMgr__Timer2IrqHandler   //This handles the TIMER2 - TGRB for PORTA.PIN2
 */
void IntMgr__Timer2IrqHandler(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

    IntMgrProcessTimerInterrupt(TIMER2);

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief - Handles the Timer3 - MTU3_IRQ
 *  @details - This API manages the Timer0 InputCapture & Output Compare Interrupts.
 *
 *              For Example - TIMER3 ------ CHANNEL0 (TGRA) :PORT3.PIN3,PORT1,PIN1
 *                                    |---- CHANNEL1 (TGRB) :PORT7.PIN1
 *                                    |---- CHANNEL2 (TGRC) :PORT3.PIN2
 *                                    |---- CHANNEL3 (TGRD) :PORT7.PIN4
 *
 *              If the Input captured interrupt is configured for CHANNEL0 (TGRA) :PORT3.PIN3 & CHANNEL3 (TGRD) :PORT7.PIN4 then the InterruptVector_prm.h.h file shall look like this -
 *              #define INTERRUPTVECTOR__MTU3_TGIA3       IntMgr__Timer3IrqHandler   //This handles the TIMER3 - TGRA for PORT3.PIN3
 *              #define INTERRUPTVECTOR__MTU3_TGIC3       IntMgr__Timer3IrqHandler   //This handles the TIMER3 - TGRC for PORT3.PIN2
 */
void IntMgr__Timer3IrqHandler(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

    IntMgrProcessTimerInterrupt(TIMER3);

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif

}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief - Handles the Timer4 - MTU4_IRQ
 *  @details - This API manages the Timer0 InputCapture & Output Compare Interrupts.
 *
 *              For Example - TIMER4 ------ CHANNEL0 (TGRA) :PORT7.PIN2
 *                                    |---- CHANNEL1 (TGRB) :PORT7.PIN3
 *                                    |---- CHANNEL2 (TGRC) :PORT7.PIN5
 *                                    |---- CHANNEL3 (TGRD) :PORT7.PIN6
 *
 *              If the Input captured interrupt is configured for CHANNEL1 (TGRB) :PORT7.PIN3 then the InterruptVector_prm.h.h file shall look like this -
 *              #define INTERRUPTVECTOR__MTU4_TGIB4       IntMgr__Timer4IrqHandler   //This handles the TIMER4 - TGRA for PORT7.PIN2
 */
void IntMgr__Timer4IrqHandler(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

    IntMgrProcessTimerInterrupt(TIMER4);

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief Handles the Timer5 - MTU5_IRQ
 *  @details - This API manages the Timer0 InputCapture & Output Compare Interrupts.
 *
 *              For Example - TIMER5 ------ CHANNEL0 (TGRU) :PORT9.PIN6
 *                                    |---- CHANNEL1 (TGRV) :PORT9.PIN7
 *                                    |---- CHANNEL2 (TGRW) :PORT9.PIN8
 *
 *              If the Input captured interrupt is configured for CHANNEL1 (TGRB) :PORT7.PIN3 then the InterruptVector_prm.h.h file shall look like this -
 *              #define INTERRUPTVECTOR__MTU4_TGIB4       IntMgr__Timer4IrqHandler   //This handles the TIMER0 - TGRA for PORT7.PIN2
 */
void IntMgr__Timer5IrqHandler(void)
{
    volatile uint8 irq_src;
    uint8 chnl;
    uint8 tsr;
    uint8 tier;

    chnl    = 0;
    tsr     = (*(TIMER_LIST[TIMER5].TSR));
    tier    = (*(TIMER_LIST[TIMER5].TIER));

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

    irq_src = tsr & (tier & 0x1F);

    while(irq_src)
    {
        if (irq_src & 1)
        {
            if (TIMER_LIST[(uint8)TIMER5 + 2 - chnl].TIOR[0])                                                               //Check Interrupt is For Input Capture/OutputCompare
            {
                //For InputCapture mode
                if (Timer_ProcessCapture(TIMER5, (TIMER_CHANNEL_TYPE)(2 - chnl)) == TRUE)
                {
                    TIMER_INPUT_CAPTURE_INTERRUPT_SERVICE(TIMER5, (TIMER_CHANNEL_TYPE)(2 - chnl));
                }
            }
            else
            {
                //clear the bit
                MTU5.TIER.BYTE &= (uint8)(~((1 << chnl)));       /*lint !e923 cast from int to pointer */

                TIMER_OUTPUT_COMPARE_INTERRUPT_SERVICE(TIMER5, (TIMER_CHANNEL_TYPE)(2 - chnl));
            }
        }
        irq_src = irq_src >> 1;
        chnl++;
    }
	
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}
//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief - Handles the Timer6 - MTU6 IRQ
 *  @details - This API manages the Timer6 InputCapture & Output Compare Interrupts.
 *
 *              For Example - TIMER6 ------ CHANNEL0 (TGRA) :PORTA.PIN1
 *                                    |---- CHANNEL1 (TGRB) :PORT9,PIN5
 *                                    |---- CHANNEL2 (TGRC) :PORTA.PIN0
 *                                    |---- CHANNEL3 (TGRD) :PORT9.PIN2
 *
 *              If the Input captured interrupt is configured for PORTA.PIN1 & PORTA.PIN0 then the InterruptVector_prm.h.h file shall look like this -
 *              #define INTERRUPTVECTOR__MTU6_TGIA6       IntMgr__Timer6IrqHandler   //This handles the TIMER6 - TGRA for PORTA.PIN1
 *              #define INTERRUPTVECTOR__MTU6_TGIC6       IntMgr__Timer6IrqHandler   //This handles the TIMER6 - TGRC for PORTA.PIN0
 *
 */
void IntMgr__Timer6IrqHandler(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

    IntMgrProcessTimerInterrupt(TIMER6);

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief - Handles the Timer7 - MTU7 IRQ
 *  @details - This API manages the Timer6 InputCapture & Output Compare Interrupts.
 *
 *              For Example - TIMER7 ------ CHANNEL0 (TGRA) :PORT9.PIN4
 *                                    |---- CHANNEL1 (TGRB) :PORT9,PIN3
 *                                    |---- CHANNEL2 (TGRC) :PORT9.PIN1
 *                                    |---- CHANNEL3 (TGRD) :PORT9.PIN0
 *
 *              If the Input captured interrupt is configured for PORT9.PIN4 & PORT9.PIN1 then the InterruptVector_prm.h.h file shall look like this -
 *              #define INTERRUPTVECTOR__MTU7_TGIA7       IntMgr__Timer7IrqHandler   //This handles the TIMER7 - TGRA for PORT9.PIN4
 *              #define INTERRUPTVECTOR__MTU7_TGIC7       IntMgr__Timer7IrqHandler   //This handles the TIMER7 - TGRC for PORT9.PIN1
 *
 */
void IntMgr__Timer7IrqHandler(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

    IntMgrProcessTimerInterrupt(TIMER7);

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}
//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief - Handles the Timer9 - MTU9 IRQ
 *  @details - This API manages the Timer6 InputCapture & Output Compare Interrupts.
 *
 *              For Example - TIMER9 ------ CHANNEL0 (TGRA) :PORT2.PIN1,PORTD.PIN7
 *                                    |---- CHANNEL1 (TGRB) :PORT1.PIN0,PORTE.PIN0
 *                                    |---- CHANNEL2 (TGRC) :PORT2.PIN0,PORTD.PIN6
 *                                    |---- CHANNEL3 (TGRD) :PORT0.PIN2,PORTE.PIN1
 *
 *              If the Input captured interrupt is configured for PORT2.PIN1,PORTD.PIN7 & PORT2.PIN0,PORTD.PIN6 then the InterruptVector_prm.h.h file shall look like this -
 *              #define INTERRUPTVECTOR__MTU9_TGIA9       IntMgr__Timer9IrqHandler   //This handles the TIMER9 - TGRA for PORT2.PIN1,PORTD.PIN7
 *              #define INTERRUPTVECTOR__MTU9_TGIC9       IntMgr__Timer9IrqHandler   //This handles the TIMER9 - TGRC for PORT2.PIN0,PORTD.PIN6
 *
 */
void IntMgr__Timer9IrqHandler(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

    IntMgrProcessTimerInterrupt(TIMER9);

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 * @param tim
 * @param chnl
 */
static void IntMgrProcessTimerInterrupt(TIMER_TYPE tim)
{
    volatile uint8 irq_src;
    uint8 tim_index;
    uint8 chnl;
    uint16 mode;
    uint8 tsr;
    uint8 tier;
    uint8 tiorl;
    uint8 tiorh;

    chnl = 0;
    mode = 0;
    tim_index = (uint8) tim;

    if(tim > TIMER5)
    {
        tim_index += 2;
    }

    tsr     = (*(TIMER_LIST[tim_index].TSR));
    tier    = (*(TIMER_LIST[tim_index].TIER));
    tiorh   = (TIMER_LIST[tim_index].TIOR[0]);
    tiorl   = (TIMER_LIST[tim_index].TIOR[1]);

    irq_src = tsr & (tier & 0xF);

    (*(TIMER_LIST[tim_index].TSR)) = 0;                                            //Clear Status flag by writing 0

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
                    TIMER_INPUT_CAPTURE_INTERRUPT_SERVICE(tim, (TIMER_CHANNEL_TYPE)chnl);
                }
            }
            else
            {
                *(TIMER_LIST[tim_index].TIER) &= (uint8)(~(1 << (chnl)));         //Clear Interrupt

                //For OutputCompare mode
                TIMER_OUTPUT_COMPARE_INTERRUPT_SERVICE(tim, (TIMER_CHANNEL_TYPE)chnl);
            }
        }

        irq_src = irq_src >> 1;
        mode = mode  >> 4;
        chnl++;
    }
}
