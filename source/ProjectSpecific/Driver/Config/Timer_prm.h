/**
 *  @file       Timer_prm.h
 *
 *  @brief      Basic description of file contents
 *
 *  @details    Detailed description of the file contents
 *
 *  Port-bit for Timer channels  BELOW IS THE EXAMPLE FOR RX24T MICRO INput capture & output compare PORT PIN
 * -------- MTU0 --------
 *  TIMER0  CHANNEL0  MTIOC0A P31,PB3
 *  TIMER0  CHANNEL1  MTIOC0B P30.PB2
 *  TIMER0  CHANNEL2  MTIOC0C PB1
 *  TIMER0  CHANNEL3  MTIOC0D PB0
 *  -------- MTU1 --------
 *  TIMER1  CHANNEL0 MTIOC1A  PA5
 *  TIMER1  CHANNEL1 MTIOC1B  PA4
 *   -------- MTU2 --------
 *  TIMER2  CHANNEL0  MTIOC2A PA3
 *  TIMER2  CHANNEL1  MTIOC2B PA2
 *  -------- MTU3 --------
 *  TIMER3  CHANNEL0 MTIOC3A  P11,P33
 *  TIMER3  CHANNEL1 MTIOC3B  P71,
 *  TIMER3  CHANNEL2 MTIOC3C  P32
 *  TIMER3  CHANNEL3 MTIOC3D  P74
 *  -------- MTU4 --------
 *  TIMER4  CHANNEL0 MTIOC4A  P72
 *  TIMER4  CHANNEL1 MTIOC4B  P73
 *  TIMER4  CHANNEL2 MTIOC4C  P75
 *  TIMER4  CHANNEL3 MTIOC4D  P76
 **  -------- MTU6 --------
 *  TIMER6  CHANNEL0 MTIOC6A  PA1
 *  TIMER6  CHANNEL1 MTIOC6B  P95
 *  TIMER6  CHANNEL2 MTIOC6C  PA0
 *  TIMER6  CHANNEL3 MTIOC6D  P92
 **  -------- MTU7 --------
 *  TIMER7  CHANNEL0 MTIOC7A  P94
 *  TIMER7  CHANNEL1 MTIOC7B  P93
 *  TIMER7  CHANNEL2 MTIOC7C  P91
 *  TIMER7  CHANNEL3 MTIOC7D  P90
 **  -------- MTU9 --------
 *  TIMER9  CHANNEL0 MTIOC9A  P21,PD7
 *  TIMER9  CHANNEL1 MTIOC9B  P10,PE0
 *  TIMER9  CHANNEL2 MTIOC9C  P20,PD6
 *  TIMER9  CHANNEL3 MTIOC9D  P02,PE1
 *
 *    @note -   BELOW IS THE EXAMPLE FOR RX24T MICRO PWM PORT PIN
 *
 *              -------- MTU0 TIMER0 --------
 *              CHNL0   -   MTIOC0A (input/output)      P31,PB3
 *              CHNL2   -   MTIOC0C (input/output)      PB1
 *              -------- MTU1 TIMER1--------
 *              CHNL0   -   MTIOC1A (input/output)      PA5
 *              -------- MTU2 TIMER2--------
 *              CHNL0   -   MTIOC2A (input/output)      PA3
 *              -------- MTU3 TIMER3--------
 *              CHNL0   -   MTIOC3A (input/output)      P11,P33
 *              CHNL2   -   MTIOC3C (input/output)      P32
 *              -------- MTU4 TIMER4--------
 *              CHNL0   -   MTIOC4A (input/output)      P72
 *              CHNL2   -   MTIOC4C (input/output)      P75
 *              -------- MTU4 TIMER6--------
 *              CHNL0   -   MTIOC6A (input/output)      PA1
 *              CHNL2   -   MTIOC6C (input/output)      PA0
 *              -------- MTU4 TIMER7--------
 *              CHNL0   -   MTIOC7A (input/output)      P94
 *              CHNL2   -   MTIOC7C (input/output)      P91
 *              -------- MTU4 TIMER9--------
 *              CHNL0   -   MTIOC9A (input/output)      P21,PD7
 *              CHNL2   -   MTIOC9C (input/output)      P20,PD6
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
#ifndef TIMER_PRM_H_
#define TIMER_PRM_H_

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
//=====================================================================================================================
/**
 *    @brief  - This macro Enables or Disables the single Timer modules (TIMER0-TIMER7,TIMER9).
 *    @details- The macro must be Enabled to use that resource in the application.
 *
 *    @param  - ENABLED(1)  - Which Enables the Specified Timer
 *              DISABLED(0) – Which Disables the Specified Timer
 *
 *    @note   - Following are the Examples\n
 *              "#define TIMER0_FEATURE        ENABLED"
 *              "#define TIMER0_FEATURE        DISABLED"
 *              "#define TIMER1_FEATURE        ENABLED"
 *              "#define TIMER1_FEATURE        DISABLED"
 */
//=====================================================================================================================
#define TIMER0_FEATURE                                        ENABLED
#define TIMER1_FEATURE                                        ENABLED
#define TIMER2_FEATURE                                        ENABLED
#define TIMER3_FEATURE                                        DISABLED
#define TIMER4_FEATURE                                        ENABLED
#define TIMER5_FEATURE                                        DISABLED
#define TIMER6_FEATURE                                        DISABLED
#define TIMER7_FEATURE                                        ENABLED
#define TIMER9_FEATURE                                        DISABLED

//=====================================================================================================================
/**
 * @brief  - Configure the maximum capture channels used.
 * @details- Only TIMER1, TIMER2, TIMER3, TIMER4 can be used as capture channels
 *
 * @param  - 0 -        Disable
 *           1 to 16 -  Total capture channels available in the RX130
 *
 *
 * @note   - Following are the Examples\n
 *           "#define TIMER_MAX_CAPTURE_CHNL        2"        2 capture channels are used
 *           "#define TIMER_MAX_CAPTURE_CHNL        0"        Capture feature is disabled
 */
#define TIMER_MAX_CAPTURE_CHNL            4

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief  - Configure the maximum counters are used
 * @details-
 *
 * @param  - 0 -        Disable
 *           1 to 255
 *
 *
 * @note   - Following are the Examples\n
 *           "#define TIMER_MAX_COUNTER_USED              2"        2 counters are created
 *           "#define TIMER_MAX_COUNTER_USED              0"        No counters are created
 */
#define TIMER_MAX_COUNTER_USED              2

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief  - This macro defines the Timer interrupt group priority.
 * @details- Consists of 4 interrupt groups
 *           Only the group priority determines preemption of interrupt exceptions.
 *           When the processor is executing an interrupt exception handler, another interrupt with the
 *           same group priority as the interrupt being handled does not preempt the handler.
 *           If multiple pending interrupts have the same group priority, the sub-priority field determines
 *           the order in which they are processed. If multiple pending interrupts have the same group priority
 *           and sub-priority, the interrupt with the lowest IRQ number is processed first.
 *           The lower the Group priority the greater the priority of the corresponding interrupt group.
 *           The lower the sub-priority the greater the priorities of the corresponding interrupt within the group.
 *
 * @param  - 0/1/2/3
 *
 * @note   - Following are the Examples\n
 *           "#define MTU0_TIMER_PRIORITY   15"         The TIMER1 is in interrupt group 15 having highest priority
 *           "#define MTU0_TIMER_PRIORITY   0"          The TIMER1 is in interrupt group 0 having priority less than the UART1
 */
//=====================================================================================================================
#define MTU0_TIMER_PRIORITY            10

#define MTU1_TIMER_PRIORITY            10

#define MTU2_TIMER_PRIORITY            10

#define MTU3_TIMER_PRIORITY            10

#define MTU4_TIMER_PRIORITY            10

#define MTU5_TIMER_PRIORITY            10

#define MTU6_TIMER_PRIORITY            10

#define MTU7_TIMER_PRIORITY            10

#define MTU9_TIMER_PRIORITY            10

#endif // TIMER_PRM_H_
