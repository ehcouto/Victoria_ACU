
/**
 *  @file
 *
 *  @defgroup   CLASS_B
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
 *  TIMER3  CHANNEL1 MTIOC3B  P71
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
 *  @section    Applicable_Documents
 *                  List here all the applicable documents if needed. <tr>
 *
 *  $Header: Timer.c 1.14 2015/08/05 11:31:46EDT Natak Rahul (NATAKRB) Exp  $
 *
 *  @copyright  Copyright 2015-$Date: 2015/08/05 11:31:46EDT $. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------

//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "SRSystemConfig.h"
#include "Timer.h"
#include "uc.h"
#include "Micro.h"
#include "Gpio.h"
#include "string.h"

#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
    #include "SRTaskSequence.h"
#endif

//Class B related modules
#include "SRException.h"
#include "SRData.h"
//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------
#define TIMER_MAX_TIMER_INDEX                   TIMER9
#define TIMER_MAX_TIMER_CHNL_INDEX              4
#define TIMER_TOTAL_TIMERS                      9
#define TIMER_MAX_COUNT_VALUE                   0xFFFF
#define NUM_OF_PWM_CHANNELS                     20
#define INVALID_MEM_INDEX                       0xFF
#define INVALID_MEM_ID                          0x00

#ifndef TIMER_MAX_CAPTURE_CHNL
    #define TIMER_MAX_CAPTURE_CHNL      4
#endif

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
#if (CLASSB_FEATURE == ENABLED)
    #ifndef TIMER_SR_FEATURE_TEST
        #define TIMER_SR_FEATURE_TEST                               ENABLED
    #endif
#else
    #ifndef TIMER_SR_FEATURE_TEST
        #define TIMER_SR_FEATURE_TEST                               DISABLED
    #endif
#endif

#define PWM_F1_HE               (Micro__GetClock()->PCLKA_Frequency)
#define PWM_F2_HE               (PWM_F1_HE/4)
#define PWM_F4_HE               (PWM_F1_HE/16)
#define PWM_F8_HE               (PWM_F1_HE/PWM_FREQUENCY_F_64_DIVIDER)
#define PSEL_ENABLE_VALUE_ONE    1
#define PSEL_ENABLE_VALUE_TWO    2


#define TIMER_RESOLUTION        (1000000000 / PWM_F8_HE)    // 1  tick time =  50mhz/64 =0.000000128 *1000000000 =1280nsec that meance 1.28usec for 1 tick

// PWM Configuration --------------------------------------------------
#define START_PWM_TIMER             1
#define STOP_PWM_TIMER              0
#define DUTY_CYCLE_DIVIDER          100
#define FREQUENCY_COMPARE_COUNT     1600

#define MIN_FREQUENCY               40
#define MAX_FREQUENCY               Micro__GetClock()->PCLKA_Frequency
#define PORT_PIN_BASE               0x8C140

#define SREXCEPTION_DATA_TIMER          ((uint32)4)     //4 represents that the exception is from Timer module

typedef enum
{
    PWM_STATE_STOP,
    PWM_STATE_START,
    PWM_STATE_RESUME,
    PWM_MIN_MAX_DUTY_STATE
}PWM_STATE;

// OutPutCompare Configuration ------ --------------------------------------------
#define TIMER_1US_TICK                          1000000

// Keepout time to protect OutputCompareStartFromLast function to ensure next scheduled event would happen in the future
#define GUARD_TICK_VALUE						2u

// Input Capture Configuration --------------------------------------------------
typedef enum
{
    TIMER_0 = 0,
    TIMER_1,
    TIMER_2,
    TIMER_3,
    TIMER_4,
    TIMER_5,
	TIMER_6,
	TIMER_7,
	TIMER_9,
    TIMER_NULL = 0xFF
}TIMERS_INDEX_DEF;

typedef union
{
    uint8 Byte;
    struct
    {
        uint8 remain_edge:4;
        uint8 initial_edge :1;
        uint8 cycle_mode:1;
        uint8 :2;
    } Bit;
} TIMER_CAPTURE_CONFIG_TYPE;

typedef struct
{
    uint16 id;
    TIMER_CAPTURE_CONFIG_TYPE config;
    uint32 prev_cnt;
    uint32 pos_dur;
    uint32 neg_dur;
    uint32 saved_duration;
    uint16 saved_pos_dur;
}TIMER_CAPTURE_TIME_TYPE;

typedef struct
{
    uint8 id;
    uint32 stamp_t0;
}TIMER_COUNT_TYPE;

typedef struct
{
    uint16 volatile __sfr *TGR;
}TIMER_TGR_LIST_TYPE;

#define MTU_TIOR_IO_OUTPUT_STATE_PROHOBITED             ((uint8)0x00)
#define MTU_TIOR_IO_OUTPUT_STATE_HIGH                   ((uint8)0x67)
#define MTU_TIOR_IO_OUTPUT_STATE_LOW                    ((uint8)0x13)

#define MTU_TIOR_IO_INPUT_CAPTURE_AT_RISING_EDGE        ((uint8)0x08)
#define MTU_TIOR_IO_INPUT_CAPTURE_AT_FALLING_EDGE       ((uint8)0x09)

#define MTU_TIOR_IO_OUPUT_COMPARE_LOW_AT_MATCH          ((uint8)0x01)
#define MTU_TIOR_IO_OUPUT_COMPARE_HIGH_AT_MATCH         ((uint8)0x02)

#define MTU5_TIOR_IO_OUPUT_COMPARE_MATCH                ((uint8)0x00)
#define MTU5_TIOR_IO_INPUT_CAPTURE_AT_RISING_EDGE        ((uint8)0x11)
#define MTU5_TIOR_IO_INPUT_CAPTURE_AT_FALLING_EDGE       ((uint8)0x12)

#define MTU_TIOR_IO_OUTPUT_STOP_STATE_HIGH              ((uint8)0x66)
#define MTU_TIOR_IO_OUTPUT_STOP_STATE_LOW               ((uint8)0x11)


#define MTU_TCR_CCLR_CLEAR_TGRA                         ((uint8)0x20)
#define MTU_TCR_CCLR_CLEAR_TGRC                         ((uint8)0xA0)

#define MTU_TMDR_MD_PWM_MODE_1                          ((uint8)0x02)

#define MTU_TCR_TPSC_PCLK_BY_1                          ((uint8)0x00)
#define MTU_TCR_TPSC_PCLK_BY_64                         ((uint8)0x03)
#define PWM_FREQUENCY_F_64_DIVIDER                      64L

#define MTUCORE_TOER_OE3B_6B                             ((uint8)0x01)
#define MTUCORE_TOER_OE4A_7A                             ((uint8)0x02)
#define MTUCORE_TOER_OE4B_7B                             ((uint8)0x04)
#define MTUCORE_TOER_OE3D_6D                             ((uint8)0x08)
#define MTUCORE_TOER_OE4C_7C                             ((uint8)0x10)
#define MTUCORE_TOER_OE4D_7D                             ((uint8)0x20)

 TIMER_LIST_TYPE const TIMER_LIST[TIMER_TOTAL_TIMERS+3] =
{
    {&MTU0.TCR.BYTE    ,&MTU0.TIER.BYTE   ,MTU0.TIOR     		,&MTU0.TMDR1.BYTE       ,NULL               ,&MTU0.TCNT},       /*lint !e923 cast from int to pointer */
    {&MTU1.TCR.BYTE    ,&MTU1.TIER.BYTE   ,MTU1.TIOR     		,&MTU1.TMDR1.BYTE       ,&MTU1.TSR.BYTE     ,&MTU1.TCNT},       /*lint !e923 cast from int to pointer */
    {&MTU2.TCR.BYTE    ,&MTU2.TIER.BYTE   ,MTU2.TIOR     		,&MTU2.TMDR1.BYTE       ,&MTU2.TSR.BYTE     ,&MTU2.TCNT},       /*lint !e923 cast from int to pointer */
    {&MTU3.TCR.BYTE    ,&MTU3.TIER.BYTE   ,MTU3.TIOR     		,&MTU3.TMDR1.BYTE       ,&MTU3.TSR.BYTE     ,&MTU3.TCNT},       /*lint !e923 cast from int to pointer */
    {&MTU4.TCR.BYTE    ,&MTU4.TIER.BYTE   ,MTU4.TIOR     		,&MTU4.TMDR1.BYTE       ,&MTU4.TSR.BYTE     ,&MTU4.TCNT},       /*lint !e923 cast from int to pointer */
    {&MTU5.TCRU.BYTE   ,&MTU5.TIER.BYTE   ,&MTU5.TIORU.BYTE    	,NULL                   ,&MTU5.TSTR.BYTE    ,&MTU5.TCNTU},      /*lint !e923 cast from int to pointer */
    {&MTU5.TCRV.BYTE   ,&MTU5.TIER.BYTE   ,&MTU5.TIORV.BYTE    	,NULL                   ,&MTU5.TSTR.BYTE    ,&MTU5.TCNTV},      /*lint !e923 cast from int to pointer */
    {&MTU5.TCRW.BYTE   ,&MTU5.TIER.BYTE   ,&MTU5.TIORW.BYTE    	,NULL                   ,&MTU5.TSTR.BYTE    ,&MTU5.TCNTW},      /*lint !e923 cast from int to pointer */
    {&MTU6.TCR.BYTE    ,&MTU6.TIER.BYTE   ,MTU6.TIOR     		,&MTU6.TMDR1.BYTE       ,&MTU6.TSR.BYTE     ,&MTU6.TCNT},       /*lint !e923 cast from int to pointer */
    {&MTU7.TCR.BYTE    ,&MTU7.TIER.BYTE   ,MTU7.TIOR     		,&MTU7.TMDR1.BYTE       ,&MTU7.TSR.BYTE     ,&MTU7.TCNT},       /*lint !e923 cast from int to pointer */
    {NULL              ,NULL              ,NULL          		,NULL              		,NULL               ,NULL      },       /*lint !e923 cast from int to pointer */
    {&MTU9.TCR.BYTE    ,&MTU9.TIER.BYTE   ,MTU9.TIOR     		,&MTU9.TMDR1.BYTE       ,NULL               ,&MTU9.TCNT}        /*lint !e923 cast from int to pointer */
};

typedef enum
{
    TIMER_0_NUM_CHANNELS = 4,
    TIMER_1_NUM_CHANNELS = 2,
    TIMER_2_NUM_CHANNELS = 2,
    TIMER_3_NUM_CHANNELS = 4,
    TIMER_4_NUM_CHANNELS = 4,
    TIMER_5_NUM_CHANNELS = 3,
    TIMER_6_NUM_CHANNELS = 4,
    TIMER_7_NUM_CHANNELS = 4,
    TIMER_9_NUM_CHANNELS = 4

}TIMERS_NUM_CHANNELS_DEF;

static const uint8 TIMERS_CHANNEL_RELATIVE_INDEX[] =
{
    0,
    TIMER_0_NUM_CHANNELS,
    TIMER_0_NUM_CHANNELS + TIMER_1_NUM_CHANNELS,
    TIMER_0_NUM_CHANNELS + TIMER_1_NUM_CHANNELS + TIMER_2_NUM_CHANNELS,
    TIMER_0_NUM_CHANNELS + TIMER_1_NUM_CHANNELS + TIMER_2_NUM_CHANNELS + TIMER_3_NUM_CHANNELS,
    TIMER_0_NUM_CHANNELS + TIMER_1_NUM_CHANNELS + TIMER_2_NUM_CHANNELS + TIMER_3_NUM_CHANNELS + TIMER_4_NUM_CHANNELS,
    TIMER_0_NUM_CHANNELS + TIMER_1_NUM_CHANNELS + TIMER_2_NUM_CHANNELS + TIMER_3_NUM_CHANNELS + TIMER_4_NUM_CHANNELS+TIMER_5_NUM_CHANNELS,
    TIMER_0_NUM_CHANNELS + TIMER_1_NUM_CHANNELS + TIMER_2_NUM_CHANNELS + TIMER_3_NUM_CHANNELS + TIMER_4_NUM_CHANNELS+TIMER_5_NUM_CHANNELS+TIMER_6_NUM_CHANNELS,
    TIMER_0_NUM_CHANNELS + TIMER_1_NUM_CHANNELS + TIMER_2_NUM_CHANNELS + TIMER_3_NUM_CHANNELS + TIMER_4_NUM_CHANNELS+TIMER_5_NUM_CHANNELS+TIMER_6_NUM_CHANNELS+TIMER_7_NUM_CHANNELS,
    TIMER_0_NUM_CHANNELS + TIMER_1_NUM_CHANNELS + TIMER_2_NUM_CHANNELS + TIMER_3_NUM_CHANNELS + TIMER_4_NUM_CHANNELS+TIMER_5_NUM_CHANNELS+TIMER_6_NUM_CHANNELS+TIMER_7_NUM_CHANNELS
};

static TIMER_TGR_LIST_TYPE const MTU_TGR_LIST[] =
{
    //MTU0
    &MTU0.TGRA,      /*lint !e923 cast from int to pointer */
    &MTU0.TGRB,      /*lint !e923 cast from int to pointer */
    &MTU0.TGRC,      /*lint !e923 cast from int to pointer */
    &MTU0.TGRD,      /*lint !e923 cast from int to pointer */

    //MTU1
    &MTU1.TGRA,      /*lint !e923 cast from int to pointer */
    &MTU1.TGRB,      /*lint !e923 cast from int to pointer */

    //MTU2
    &MTU2.TGRA,      /*lint !e923 cast from int to pointer */
    &MTU2.TGRB,      /*lint !e923 cast from int to pointer */

    //MTU3
    &MTU3.TGRA,      /*lint !e923 cast from int to pointer */
    &MTU3.TGRB,      /*lint !e923 cast from int to pointer */
    &MTU3.TGRC,      /*lint !e923 cast from int to pointer */
    &MTU3.TGRD,      /*lint !e923 cast from int to pointer */

    //MTU4
    &MTU4.TGRA,      /*lint !e923 cast from int to pointer */
    &MTU4.TGRB,      /*lint !e923 cast from int to pointer */
    &MTU4.TGRC,      /*lint !e923 cast from int to pointer */
    &MTU4.TGRD,      /*lint !e923 cast from int to pointer */

    //MTU5
    &MTU5.TGRU,      /*lint !e923 cast from int to pointer */
    &MTU5.TGRV,      /*lint !e923 cast from int to pointer */
    &MTU5.TGRW,       /*lint !e923 cast from int to pointer */

    //MTU6
    &MTU6.TGRA,      /*lint !e923 cast from int to pointer */
    &MTU6.TGRB,      /*lint !e923 cast from int to pointer */
    &MTU6.TGRC,      /*lint !e923 cast from int to pointer */
    &MTU6.TGRD,      /*lint !e923 cast from int to pointer */

    //MTU7
    &MTU7.TGRA,      /*lint !e923 cast from int to pointer */
    &MTU7.TGRB,      /*lint !e923 cast from int to pointer */
    &MTU7.TGRC,      /*lint !e923 cast from int to pointer */
    &MTU7.TGRD,      /*lint !e923 cast from int to pointer */

    //MTU9
    &MTU9.TGRA,      /*lint !e923 cast from int to pointer */
    &MTU9.TGRB,      /*lint !e923 cast from int to pointer */
    &MTU9.TGRC,      /*lint !e923 cast from int to pointer */
    &MTU9.TGRD      /*lint !e923 cast from int to pointer */

};

static TIMER_CAPTURE_TIME_TYPE Timer_CatchTimer[TIMER_MAX_CAPTURE_CHNL];
static TIMER_COUNT_TYPE Timer_Count[TIMER_MAX_COUNTER_USED];

static TIMER_CAPTURE_TIME_TYPE N_Timer_CatchTimer[TIMER_MAX_CAPTURE_CHNL];
static TIMER_COUNT_TYPE N_Timer_Count[TIMER_MAX_COUNTER_USED];


//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
static void TimerInit(TIMER_PARAMETER_TYPE *timer_parameter);
static PASS_FAIL_TYPE TimerValidate(TIMER_PARAMETER_TYPE *timer_parameter);
static PASS_FAIL_TYPE AllocateCatchTimer(TIMER_PARAMETER_TYPE *timer_parameter);
static void DeAllocateMemory(TIMER_PARAMETER_TYPE *timer_parameter);
static uint8 GetCatchTimerIndex(TIMER_TYPE tim, TIMER_CHANNEL_TYPE chnl);
static void OutputCompareStart(TIMER_PARAMETER_TYPE *timer_parameter, TIMER_ONCOMPARE_TYPE action, uint16 new_tgr);
static void TimerStartCounter(TIMER_PARAMETER_TYPE *timer_parameter,ON_OFF_TYPE state);
static void TimerConfigInterrupt(TIMER_PARAMETER_TYPE *timer_parameter);

static void TimerConfigTIER(TIMER_TYPE tim, TIMER_CHANNEL_TYPE chnl, ON_OFF_TYPE state);
static void TimerConfigTIOR(TIMER_PARAMETER_TYPE *timer_parameter, uint8 tior);
static void TimerConfigTOER(TIMER_PARAMETER_TYPE *timer_parameter, ON_OFF_TYPE output_enable);

// Private interfaces used for PWM
static void PwmConfig(TIMER_PARAMETER_TYPE *timer_parameter, PWM_STATE state );
static void TimerConfigurePwmDuty(TIMER_PARAMETER_TYPE *timer_parameter ,uint16 duty );
static void TimerConfigurePwmFrequency(TIMER_PARAMETER_TYPE *timer_parameter,TIMER_PWM_FREQUENCY_TYPE frequency);
static uint16 PwmGetFrequency(TIMER_PARAMETER_TYPE *timer_parameter);

//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================
//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      It Initializes the module Timer and its variables
 *
 */
void Timer__Initialize(void)
{
    SRData__Fill(Timer_CatchTimer, N_Timer_CatchTimer, INVALID_MEM_ID, sizeof(Timer_CatchTimer));
    SRData__Fill(Timer_Count, &N_Timer_Count, TIMER_INVALID_COUNTER_ID, sizeof(Timer_Count));
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This module configures the Timer channel into desired modes
 * @param tim
 * @param chnl
 * @param mode
 * @param port
 * @param pin
 * @param remap
 * @return
 */
PASS_FAIL_TYPE Timer__Config(TIMER_PARAMETER_TYPE *timer_parameter)
{
    PASS_FAIL_TYPE result;
    volatile GPIO_TYPE * port_ptr;
    uint8* port_pin_access;
    port_pin_access = (uint8 *) PORT_PIN_BASE;


    result = FAIL;

    if (TimerValidate(timer_parameter))
    {
        result = PASS;
        TimerInit(timer_parameter);

        port_ptr = (volatile GPIO_TYPE *)GPIO_REG[timer_parameter->Port];       /*lint !e929 cast from pointer to pointer8*/

        // Enable write to PFSWE bit
        MPC.PWPR.BIT.B0WI = 0;          /*lint !e923 cast from int to pointer */

        // Enable write to PFS register
        MPC.PWPR.BIT.PFSWE = 1;         /*lint !e923 cast from int to pointer */

        switch (timer_parameter->Mode)
        {
            case TIMER_MODE_DISABLE:
                if (Gpio__Validate(timer_parameter->Port, timer_parameter->Pin) == PASS)
                {
                    port_pin_access[timer_parameter->Port * 8 + timer_parameter->Pin] = 0; /*lint !e923 cast from int to pointer */

                }
                TimerConfigTIER(timer_parameter->Timer, timer_parameter->Channel, OFF);

                Gpio__PinConfig(timer_parameter->Port, timer_parameter->Pin, INPUT_FLOAT);

                TimerStartCounter(timer_parameter, OFF);

                DeAllocateMemory(timer_parameter);
                break;

            case TIMER_MODE_PWM:
                if (Gpio__Validate(timer_parameter->Port, timer_parameter->Pin) == PASS)
                {
                    port_ptr->PMR.BYTE |= GPIO_SET_MASK[timer_parameter->Pin];

                    port_pin_access[timer_parameter->Port * 8 + timer_parameter->Pin] = PSEL_ENABLE_VALUE_ONE;

                    PwmConfig(timer_parameter, PWM_STATE_STOP);
                }
                break;

            case TIMER_MODE_OUTPUT_COMPARE:
            case TIMER_MODE_INPUT_CAPTURE:
                if (Gpio__Validate(timer_parameter->Port, timer_parameter->Pin) == PASS)
                {
                    port_ptr->PMR.BYTE |= GPIO_SET_MASK[timer_parameter->Pin];

                    port_pin_access[timer_parameter->Port * 8 + timer_parameter->Pin] = PSEL_ENABLE_VALUE_ONE;
                }

                TimerStartCounter(timer_parameter, ON);

                if (timer_parameter->Mode == TIMER_MODE_INPUT_CAPTURE)
                {
                    result = AllocateCatchTimer(timer_parameter);

                }
                break;
            default:
                break;
        }

        MPC.PWPR.BIT.PFSWE = 0; /*lint !e923 cast from int to pointer */
        MPC.PWPR.BIT.B0WI = 1;  /*lint !e923 cast from int to pointer */
    }

    return (result);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - Allocate the counter and starts counting
 * @param tim
 * @return
 */
uint8 Timer__StartCount(TIMER_PARAMETER_TYPE *timer_parameter)
{
    uint8 id;
    uint8 index;

    id = TIMER_INVALID_COUNTER_ID;

    if (TimerValidate(timer_parameter))
    {
        for (index = 0; index < TIMER_MAX_COUNTER_USED; index++)
        {
            if (Timer_Count[index].id == TIMER_INVALID_COUNTER_ID)
            {
                //allocate the memory
                if ((SRData__CheckByte(&Timer_Count[index].id, &N_Timer_Count[index].id) == SRDATA_OK)&&
                    (SRData__CheckLong(&Timer_Count[index].stamp_t0, &N_Timer_Count[index].stamp_t0) == SRDATA_OK))

                {
                    uint8 timer_index = (uint8) timer_parameter->Timer;
                    if(timer_index > (uint8) TIMER5)
                    {
                        timer_index += 2;
                    }
                    SRData__UpdateByte(&Timer_Count[index].id, &N_Timer_Count[index].id, index + (timer_parameter->Timer << 4));
                    SRData__UpdateLong(&Timer_Count[index].stamp_t0, &N_Timer_Count[index].stamp_t0, (*(TIMER_LIST[timer_index].TCNT)));
                    id = Timer_Count[index].id;
                    break;
                }
                else
                {
                	SRException__Queue(SREXCEPTION_TIMER_DATA_CORRUPTION, SREXCEPTION_DATA_TIMER, 0);
                }
            }
        }
    }

    return (id);
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - Allocate the counter and starts counting
 * @param tim
 * @return
 */
uint32 Timer__ReStartCount(uint8 count_id)
{
    uint32 elapsed_time;
    uint32 time_stamp1;
    uint8 id;
    uint8 tim;

    elapsed_time = 0;
    id = count_id & 0x0F;

    if ((id < TIMER_MAX_COUNTER_USED) &&
		(Timer_Count[id].id == count_id))
	{
		tim = ((count_id >> 4) & 0x0F);
		if(tim > (uint8) TIMER5)
		{
			tim += 2;
		}
		time_stamp1 = (*(TIMER_LIST[tim].TCNT));

		if (SRData__CheckLong(&Timer_Count[id].stamp_t0, &N_Timer_Count[id].stamp_t0) == SRDATA_OK)
		{
			// calculation of the distance between time stamps
			if (time_stamp1 >= Timer_Count[id].stamp_t0)
			{
				elapsed_time = time_stamp1 - Timer_Count[id].stamp_t0;
			}
			else
			{
				elapsed_time = time_stamp1 + (TIMER_MAX_COUNT_VALUE - Timer_Count[id].stamp_t0);
			}
			SRData__UpdateLong(&Timer_Count[id].stamp_t0, &N_Timer_Count[id].stamp_t0, time_stamp1);
		}
		else
		{
			SRException__Queue(SREXCEPTION_TIMER_DATA_CORRUPTION, SREXCEPTION_DATA_TIMER, 0 );
		}

            elapsed_time = (TIMER_RESOLUTION * elapsed_time) / 1000;
	}

    return (elapsed_time);
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - returns the elapsed time in micro-second
 * @param watch_id
 * @return
 */
uint32 Timer__GetCount(uint8 count_id)
{
    uint32 elapsed_time;
    uint32 time_stamp1;
    uint8 tim;
    uint8 id;

    id = count_id & 0x0F;
    elapsed_time = 0;

    if ((id < TIMER_MAX_COUNTER_USED) &&
    		(Timer_Count[id].id == count_id))
    {
		tim = ((count_id >> 4) & 0x0F);
		if(tim > (uint8) TIMER5)
		{
			tim += 2;
		}
		time_stamp1 = (*(TIMER_LIST[tim].TCNT));

		if (SRData__CheckLong(&Timer_Count[id].stamp_t0, &N_Timer_Count[id].stamp_t0) == SRDATA_OK)
		{
			// calculation of the distance between time stamps
			if (time_stamp1 >= Timer_Count[id].stamp_t0)
			{
				elapsed_time = time_stamp1 - Timer_Count[id].stamp_t0;
			}
			else
			{
				elapsed_time = time_stamp1 + (TIMER_MAX_COUNT_VALUE - Timer_Count[id].stamp_t0);
			}
		}
		else
		{
			SRException__Queue(SREXCEPTION_TIMER_DATA_CORRUPTION, SREXCEPTION_DATA_TIMER, 0);
		}
    }

    elapsed_time = (TIMER_RESOLUTION * elapsed_time) / 1000;

    return (elapsed_time);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - Deallocates the counter and returns the elapsed time in micro-second
 * @param watch_id
 * @return
 */
uint32 Timer__StopCount(uint8 count_id)
{
    uint32 elapsed_time;
    uint32 time_stamp1;
    uint8 id;
    uint8 tim;

    id = count_id & 0x0F;
    elapsed_time = 0;

    if ((id < TIMER_MAX_COUNTER_USED) &&
    		(Timer_Count[id].id == count_id))
    {
		tim = ((count_id >> 4) & 0x0F);
		if(tim > (uint8) TIMER5)
		{
			tim += 2;
		}
		time_stamp1 = (*(TIMER_LIST[tim].TCNT));

		if (SRData__CheckLong(&Timer_Count[id].stamp_t0, &N_Timer_Count[id].stamp_t0) == SRDATA_OK)
		{
			// calculation of the distance between time stamps
			if (time_stamp1 >= Timer_Count[id].stamp_t0)
			{
				elapsed_time = time_stamp1 - Timer_Count[id].stamp_t0;
			}
			else
			{
				elapsed_time = (TIMER_MAX_COUNT_VALUE - Timer_Count[id].stamp_t0) + time_stamp1;
			}

			//Deallocate the counter
			SRData__UpdateByte(&Timer_Count[id].id, &N_Timer_Count[id].id, TIMER_INVALID_COUNTER_ID);
		}
		else
		{
			SRException__Queue(SREXCEPTION_TIMER_DATA_CORRUPTION, SREXCEPTION_DATA_TIMER, 0);
		}
    }

    elapsed_time = (TIMER_RESOLUTION * elapsed_time) / 1000;

    return (elapsed_time);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This API Starts the Output compare of mentioned micro second time
 * @param timer_parameter	: timer configuration
 * @param action			: desired compare action
 * @param timeout_usec		: timeout in us for the compare action
 * @return
 */
PASS_FAIL_TYPE Timer__OutputCompareStart(TIMER_PARAMETER_TYPE *timer_parameter, TIMER_ONCOMPARE_TYPE action, uint32 timeout_usec)
{
    PASS_FAIL_TYPE result = FAIL;

    if (TimerValidate(timer_parameter) &&
       (TIMER5 != timer_parameter->Timer))
    {
        uint8 tim = timer_parameter->Timer;
        uint16 new_tgr_value;

        if(tim > (uint8) TIMER5)
        {
            tim += 2;
        }

        new_tgr_value = *(TIMER_LIST[tim].TCNT);
        new_tgr_value += ((timeout_usec * 1000) / TIMER_RESOLUTION);
        OutputCompareStart(timer_parameter, action, new_tgr_value);
        result = PASS;
    }

    return (result);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This API Starts the Output compare of mentioned micro second time since last event
 * @param timer_parameter
 * @param action
 * @param timeout_usec
 * @return
 */
PASS_FAIL_TYPE Timer__OutputCompareStartFromLast(TIMER_PARAMETER_TYPE *timer_parameter, TIMER_ONCOMPARE_TYPE action, uint32 timeout_usec)
{
    PASS_FAIL_TYPE result = FAIL;

    if (TimerValidate(timer_parameter) &&
       (TIMER5 != timer_parameter->Timer))
    {
        uint8 tim = timer_parameter->Timer;
    	uint16 timeout_tick = ((timeout_usec * 1000) / TIMER_RESOLUTION);
        uint16 new_tgr_value = *(MTU_TGR_LIST[TIMERS_CHANNEL_RELATIVE_INDEX[timer_parameter->Timer] + timer_parameter->Channel].TGR);
        uint16 tcnt_current;
        if(tim > (uint8) TIMER5)
        {
            tim += 2;
        }
        tcnt_current = (uint16) *(TIMER_LIST[tim].TCNT);

        // Check if the scheduled event can be properly set; if not, fallback to OutputCompareStart
        if(((uint16) (tcnt_current  + GUARD_TICK_VALUE - new_tgr_value)) < timeout_tick)
        {
        	new_tgr_value += timeout_tick;
        }
        else
        {
        	new_tgr_value = tcnt_current + timeout_tick;
        }
        OutputCompareStart(timer_parameter, action, new_tgr_value);
        result = PASS;
    }

    return (result);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This API is used to capture the time duration from the specified edge transition
 * @param tim
 * @param chnl
 * @param mode
 * @param catch_on
 * @return
 */
PASS_FAIL_TYPE Timer__CaptureStart(TIMER_PARAMETER_TYPE *timer_parameter, TIMER_CAPTURE_TYPE mode, TIMER_CAPTURE_EDGE_TYPE catch_on)
{
    PASS_FAIL_TYPE result;
    uint8 index;

    TIMER_CAPTURE_CONFIG_TYPE timer_catch_timer_config;

    result = FAIL;

    if (TimerValidate(timer_parameter))
    {
        index = GetCatchTimerIndex(timer_parameter->Timer, timer_parameter->Channel);

        if (index != INVALID_MEM_INDEX)
        {

            if ((SRData__CheckByte(&Timer_CatchTimer[index].config.Byte, &N_Timer_CatchTimer[index].config.Byte) == SRDATA_OK)&&
                (SRData__CheckLong(&Timer_CatchTimer[index].prev_cnt, &N_Timer_CatchTimer[index].prev_cnt) == SRDATA_OK)&&
                (SRData__CheckLong(&Timer_CatchTimer[index].pos_dur, &N_Timer_CatchTimer[index].pos_dur)== SRDATA_OK)&&
                (SRData__CheckLong(&Timer_CatchTimer[index].neg_dur, &N_Timer_CatchTimer[index].neg_dur) == SRDATA_OK)&&
                (SRData__CheckLong(&Timer_CatchTimer[index].saved_duration, &N_Timer_CatchTimer[index].saved_duration) == SRDATA_OK)&&
                (SRData__CheckShort(&Timer_CatchTimer[index].saved_pos_dur, &N_Timer_CatchTimer[index].saved_pos_dur) == SRDATA_OK))

            {
            	timer_catch_timer_config.Byte=0;
            	timer_catch_timer_config.Bit.remain_edge = 2;
            	timer_catch_timer_config.Bit.initial_edge = 1;
                SRData__UpdateLong(&Timer_CatchTimer[index].prev_cnt,&N_Timer_CatchTimer[index].prev_cnt,0);
                SRData__UpdateLong(&Timer_CatchTimer[index].pos_dur,&N_Timer_CatchTimer[index].pos_dur,0);
                SRData__UpdateLong(&Timer_CatchTimer[index].neg_dur,&N_Timer_CatchTimer[index].neg_dur,0);
                SRData__UpdateLong(&Timer_CatchTimer[index].saved_duration,&N_Timer_CatchTimer[index].saved_duration,0);
                SRData__UpdateShort(&Timer_CatchTimer[index].saved_pos_dur,&N_Timer_CatchTimer[index].saved_pos_dur,0);

            }
            else
            {
                SRException__Queue(SREXCEPTION_TIMER_DATA_CORRUPTION, SREXCEPTION_DATA_TIMER, 0);

            }

            if (mode == TIMER_CAPTURE_CYCLE)
            {
                if (SRData__CheckByte(&Timer_CatchTimer[index].config.Byte, &N_Timer_CatchTimer[index].config.Byte) == SRDATA_OK)
                {
                	timer_catch_timer_config.Bit.remain_edge = 3;
                	timer_catch_timer_config.Bit.cycle_mode = 1;
                }
                else
                {
                    SRException__Queue(SREXCEPTION_TIMER_DATA_CORRUPTION, SREXCEPTION_DATA_TIMER, 0);
                }

           }

            SRData__UpdateByte(&Timer_CatchTimer[index].config.Byte,&N_Timer_CatchTimer[index].config.Byte,timer_catch_timer_config.Byte);

            if (catch_on != TIMER_CAPTUREON_RISING_EDGE)
            {
                TimerConfigTIOR(timer_parameter,
                	(timer_parameter->Timer == TIMER5) ?
                	MTU5_TIOR_IO_INPUT_CAPTURE_AT_FALLING_EDGE :
                	MTU_TIOR_IO_INPUT_CAPTURE_AT_FALLING_EDGE);
            }
            else
            {
                TimerConfigTIOR(timer_parameter,
					(timer_parameter->Timer == TIMER5) ?
					MTU5_TIOR_IO_INPUT_CAPTURE_AT_RISING_EDGE :
					MTU_TIOR_IO_INPUT_CAPTURE_AT_RISING_EDGE);
            }

            TimerConfigTIER(timer_parameter->Timer, timer_parameter->Channel, ON);

            TimerConfigInterrupt(timer_parameter);

            result = PASS;
        }
    }
    return (result);

}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - Read the duration of the Capture signal
 * @param tim
 * @param chnl
 * @return
 */
uint32 Timer__GetCaptureDuration(TIMER_PARAMETER_TYPE *timer_parameter)
{
    uint8 id;
    uint32 dur;

    dur = 0;

    if (TimerValidate(timer_parameter))
    {
        id = GetCatchTimerIndex(timer_parameter->Timer, timer_parameter->Channel);

        if (id != INVALID_MEM_INDEX)
        {
        	if (SRData__CheckLong(&Timer_CatchTimer[id].saved_duration, &N_Timer_CatchTimer[id].saved_duration) == SRDATA_OK)
        	{
        	dur = Timer_CatchTimer[id].saved_duration;
            dur = (TIMER_RESOLUTION * dur) / 1000;//Multiple with 640(0.64usec) with 'saved_duration' to get exact pulse or cycle duration
        	}
        }
        else
        {
        	SRException__Queue(SREXCEPTION_TIMER_DATA_CORRUPTION, SREXCEPTION_DATA_TIMER, 0);
        }


    }
    return (dur);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - Read the frequency of the captured signal cycle
 * @param tim
 * @param chnl
 * @return
 */
uint32 Timer__GetCaptureFrequcncy(TIMER_PARAMETER_TYPE *timer_parameter)
{
    uint32 freq;
    uint16 dur;

    freq = 0;

    if (TimerValidate(timer_parameter))
    {
        dur = Timer__GetCaptureDuration(timer_parameter);

        if (dur != 0)
        {
            freq = TIMER_1US_TICK / dur;
        }
    }

    return (freq);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - Read the duty of the captured signal
 * @param tim
 * @param chnl
 * @return
 */
uint16 Timer__GetCaptureDuty(TIMER_PARAMETER_TYPE *timer_parameter)
{
    uint8 id;
    uint16 duty;
    uint32 dur;

    duty = 0;

    if (TimerValidate(timer_parameter))
    {
        id = GetCatchTimerIndex(timer_parameter->Timer, timer_parameter->Channel);

        if (id != INVALID_MEM_INDEX)
        {
            dur = Timer__GetCaptureDuration(timer_parameter);
            dur = ((dur * 1000) / TIMER_RESOLUTION);

        	if (SRData__CheckLong(&Timer_CatchTimer[id].pos_dur, &N_Timer_CatchTimer[id].pos_dur) == SRDATA_OK)
        	{
                if (dur != 0)
                {
                    duty = (Timer_CatchTimer[id].pos_dur * 10000) / dur;
                }
        	}
            else
            {
            	SRException__Queue(SREXCEPTION_TIMER_DATA_CORRUPTION, SREXCEPTION_DATA_TIMER, 0 );
            }
        }
    }

    return (duty);
}
//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This API is used to  start PWM mode
 * @param tim
 * @param chnl
 * @param polarity
 * @param frequency
 * @param duty
 * @return
 */
PASS_FAIL_TYPE Timer__PwmStart(TIMER_PARAMETER_TYPE *timer_parameter, TIMER_PWM_FREQUENCY_TYPE frequency, uint16 duty)
{
    PASS_FAIL_TYPE response;

    response = FAIL;

    if (TimerValidate(timer_parameter))
    {
        if ((frequency >= MIN_FREQUENCY) && (frequency <= MAX_FREQUENCY))
        {
            //stop the timer
            PwmConfig(timer_parameter, PWM_STATE_STOP);

            //configure the polarity
            PwmConfig(timer_parameter, PWM_STATE_START);

            //configure the duty
            TimerConfigurePwmFrequency(timer_parameter, frequency);

            //configure the duty
            TimerConfigurePwmDuty(timer_parameter, duty);

            response = PASS;
        }
    }

    return (response);
}
//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This API is used to set desired duty cycle
 * @param tim
 * @param chnl
 * @param duty
 * @return
 */
PASS_FAIL_TYPE Timer__PwmSetDutyCycle(TIMER_PARAMETER_TYPE *timer_parameter, uint16 duty)
{
    PASS_FAIL_TYPE response;

    response = FAIL;

    if (TimerValidate(timer_parameter))
    {
        PwmConfig(timer_parameter, PWM_STATE_STOP);

        TimerConfigurePwmDuty(timer_parameter, duty);

        PwmConfig(timer_parameter, PWM_STATE_RESUME);

        response = PASS;
    }

    return (response);
}
//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This API is used to get duty cycle
 * @param tim
 * @param chnl
 * @return
 */
uint16 Timer__PwmGetDutyCycle(TIMER_PARAMETER_TYPE *timer_parameter)
{
    uint32 long_aux;

    long_aux = 0;

    if (TimerValidate(timer_parameter))
    {
        // Get the current duty cycle in a Pwm based on the content of the registers.
        //+1 is because the duty is stored in the TGRB or TGRD register
        long_aux = (uint32)(*(MTU_TGR_LIST[TIMERS_CHANNEL_RELATIVE_INDEX[timer_parameter->Timer] + timer_parameter->Channel + 1].TGR));

        long_aux++;

        long_aux *= 10000;
        long_aux /= (uint32) PwmGetFrequency(timer_parameter);
    }

    return ((uint16) long_aux);
}
//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This API is used to get frequency
 * @param tim
 * @param chnl
 * @return
 */
TIMER_PWM_FREQUENCY_TYPE Timer__PwmGetFrequency(TIMER_PARAMETER_TYPE *timer_parameter)
{
	uint8 tim;
    uint32 clock_source;
    TIMER_PWM_FREQUENCY_TYPE pwm_frequency;

    pwm_frequency = 0;

    if (TimerValidate(timer_parameter))
    {
        clock_source = MAX_FREQUENCY;
        tim = timer_parameter->Timer;
        if(tim > (uint8) TIMER5)
        {
        	tim += 2;
        }
        else if(tim == (uint8) TIMER5)
        {
        	tim += timer_parameter->Channel;
        }

        //Configure the timer frequency, count at rising edge and clear the counter
        if (((*(TIMER_LIST[tim].TCR)) & MTU_TCR_TPSC_PCLK_BY_64) == MTU_TCR_TPSC_PCLK_BY_64)
        {
            clock_source /= PWM_FREQUENCY_F_64_DIVIDER;
        }

        pwm_frequency = (uint16) (clock_source / (uint32) PwmGetFrequency(timer_parameter));
    }
    return (pwm_frequency);
}
//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This API is used to stop the PWM mode
 * @param tim
 * @param chnl
 * @param port
 * @param pin
 * @param map
 * @param stop_state
 * @return
 */
BOOL_TYPE Timer__PwmStop(TIMER_PARAMETER_TYPE *timer_parameter, BOOL_TYPE stop_state)
{
    BOOL_TYPE response;

    response = FALSE;

    if (TimerValidate(timer_parameter))
    {
        PwmConfig(timer_parameter, PWM_STATE_STOP);

        if (stop_state == TRUE)
        {
            TimerConfigTIOR(timer_parameter, MTU_TIOR_IO_OUTPUT_STOP_STATE_HIGH);
        }
        else
        {
            TimerConfigTIOR(timer_parameter, MTU_TIOR_IO_OUTPUT_STOP_STATE_LOW);
        }


        response = TRUE;
    }

    return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This API is used to resume the PWM mode
 * @param tim
 * @param chnl
 * @param port
 * @param pin
 * @param map
 * @return
 */
PASS_FAIL_TYPE Timer__PwmResume(TIMER_PARAMETER_TYPE *timer_parameter)
{
    PASS_FAIL_TYPE response;

    response = FAIL;

    if (TimerValidate(timer_parameter))
    {
        PwmConfig(timer_parameter, PWM_STATE_RESUME);

        response = PASS;
    }

    return (response);
}

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================
//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This function initializes the timer
 * @param tim
 * @param chnl
 * @param port
 * @param pin
 * @param remap
 */
static void TimerInit(TIMER_PARAMETER_TYPE *timer_parameter)
{
    SYSTEM.PRCR.WORD = 0xA502;                  /*lint !e923 cast from int to pointer */ //Register Write Protection , value= 0xA502 to write enable
    MSTP_MTU         = 0;                       /*lint !e923 cast from int to pointer */
    uint8 tcr_index;

    //Internal clock: counts on ICLK/3 = 100/64 = 1.562Mhz
    //Count at rising edges

    tcr_index = (uint8) timer_parameter->Timer;
    if (timer_parameter->Timer > TIMER5)
    {
        tcr_index += 2;
    }
    else if(timer_parameter->Timer == TIMER5)
    {
        tcr_index += (uint8)timer_parameter->Channel;
    }

    *(TIMER_LIST[tcr_index].TCR) = MTU_TCR_TPSC_PCLK_BY_64;


    SYSTEM.PRCR.WORD = 0xA500;                  /*lint !e923 cast from int to pointer */ //Register Write Protection , value= 0xA500 to write disable
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - Validates the requested timer and channels
 * @param tim
 * @param chnl
 * @return
 */
static PASS_FAIL_TYPE TimerValidate(TIMER_PARAMETER_TYPE *timer_parameter)
{
    if ((timer_parameter->Channel <= TIMER_MAX_TIMER_CHNL_INDEX) &&
        (timer_parameter->Timer <= TIMER_MAX_TIMER_INDEX) &&
		(timer_parameter->Timer != TIMER8))
    {
        return (PASS);
    }
    else
    {
        return (FAIL);
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This function configures the times tick to 1us
 * @param tim_pt
 * @param chnl
 */
static void TimerStartCounter(TIMER_PARAMETER_TYPE *timer_parameter, ON_OFF_TYPE state)
{
    uint8 config_tstr_bit;

    if (timer_parameter->Timer ==TIMER9)
    {
        config_tstr_bit = (state << 4);
    }
    else if (timer_parameter->Timer == TIMER5)
    {
        config_tstr_bit = (state << (2- timer_parameter->Channel));

        MTU5.TSTR.BYTE |= config_tstr_bit;       /*lint !e923 cast from int to pointer */
    }
    else if( (timer_parameter->Timer == TIMER3) || (timer_parameter->Timer == TIMER4))
    {
        config_tstr_bit = (state << (timer_parameter->Timer + 3));
    }
    else
    {
        config_tstr_bit = (state << timer_parameter->Timer);
    }

    if( (timer_parameter->Timer == TIMER6)||(timer_parameter->Timer == TIMER7))
    {
        MTU.TSTRB.BYTE |= config_tstr_bit;        /*lint !e923 cast from int to pointer */
    }
    else
    {
        MTU.TSTRA.BYTE |= config_tstr_bit;        /*lint !e923 cast from int to pointer */
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - Allocate Catch Timer
 * @param tim
 * @param chnl
 * @return
 */
static PASS_FAIL_TYPE AllocateCatchTimer(TIMER_PARAMETER_TYPE *timer_parameter)
{
    PASS_FAIL_TYPE retval;
    uint8 index;

    retval = FAIL;
    for (index = 0; index < TIMER_MAX_CAPTURE_CHNL; index++)
    {
    	if (SRData__CheckShort(&Timer_CatchTimer[index].id, &N_Timer_CatchTimer[index].id) == SRDATA_OK)
    	{
			if (INVALID_MEM_ID == Timer_CatchTimer[index].id)
			{
				SRData__UpdateShort(&Timer_CatchTimer[index].id, &N_Timer_CatchTimer[index].id, TIMERS_CHANNEL(timer_parameter->Timer, timer_parameter->Channel));
				retval = PASS;
				break;
			}
    	}
        else
        {
        	SRException__Queue(SREXCEPTION_TIMER_DATA_CORRUPTION, SREXCEPTION_DATA_TIMER, 0);
        }
    }

    return (retval);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - Deallocate catch timer
 * @param tim
 * @param chnl
 */
static void DeAllocateMemory(TIMER_PARAMETER_TYPE *timer_parameter)
{
    uint8 index;

    index = GetCatchTimerIndex(timer_parameter->Timer, timer_parameter->Channel);

    if (index != INVALID_MEM_INDEX)
    {
    	SRData__UpdateShort(&Timer_CatchTimer[index].id, &N_Timer_CatchTimer[index].id, INVALID_MEM_ID);
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - Get Catch timer index
 * @param tim
 * @param chnl
 * @return
 */
static uint8 GetCatchTimerIndex(TIMER_TYPE tim, TIMER_CHANNEL_TYPE chnl)
{
    uint8 index;
    uint16 id;

    id = TIMERS_CHANNEL(tim, chnl);

    for (index = 0; index < TIMER_MAX_CAPTURE_CHNL; index++)
    {
        if (id == Timer_CatchTimer[index].id)
        {
            break;
        }
    }

    if (index >= TIMER_MAX_CAPTURE_CHNL)
    {
        index = INVALID_MEM_INDEX;
    }

    return (index);

}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method configures the Input Capture mode.
 *    @param    tim : Defines the specific timer channel 1,2,3,14,15,16,17
 *    @param    chnl  : Specific Timer (Timer0, Timer1, Timer2....Timer10 )
 *    @param    edge : Defines the specific channel edge
 *    @param    offstate : Channel mode either in PWM_MODE1 or in off state
 */
static void TimerConfigTIOR(TIMER_PARAMETER_TYPE *timer_parameter, uint8 tior)
{
	uint8 tim;
    uint8 tior_index;
    uint8 new_tior_value;

    tior_index = 0;

    if (timer_parameter->Channel >= TIMER_CHANNEL2)
    {
        tior_index = 1;
    }

    tim = (uint8)timer_parameter->Timer;

    //Input Capture Edge type
    if (tim == (uint8) TIMER5)
    {
       TIMER_LIST[tim + (uint8)timer_parameter->Channel].TIOR[0]  = tior;
    }
    else
    {
    	if(tim > (uint8) TIMER5)
    	{
    		tim += 2;
    	}
    	new_tior_value = TIMER_LIST[tim].TIOR[tior_index];
        new_tior_value  &= ~(0x0F << (4 * (timer_parameter->Channel & 0x01)));
        new_tior_value  |= (tior << (4 * (timer_parameter->Channel & 0x01)));
        TIMER_LIST[tim].TIOR[tior_index] = new_tior_value;
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - Manages the capture event
 * @param tim
 * @param chnl
 */
BOOL_TYPE Timer_ProcessCapture(TIMER_TYPE tim, TIMER_CHANNEL_TYPE chnl)
{
    volatile uint16 irq_src;
    volatile uint8 index;
    uint32 dur;
    uint16 ccr;
    uint8 aux_uint8;
    uint8 timer_index;
    uint8 edge;
    BOOL_TYPE assert_interrupt;
    uint8 tior_index;
    TIMER_CAPTURE_CONFIG_TYPE timer_catch_timer_config;
    timer_catch_timer_config.Byte=0;

    tior_index = 0;

    if (chnl >= TIMER_CHANNEL2)
    {
        tior_index = 1;
    }

    assert_interrupt = FALSE;
    edge = 0;

    index = GetCatchTimerIndex(tim, chnl);
    timer_index = (uint8) tim;
    if(timer_index > (uint8)TIMER5)
    {
    	timer_index += 2;
    }

    if (index < TIMER_MAX_CAPTURE_CHNL)
    {
        ccr = *(MTU_TGR_LIST[TIMERS_CHANNEL_RELATIVE_INDEX[tim] + chnl].TGR);

        if (tim == TIMER5)
        {
            edge  = TIMER_LIST[timer_index + (uint8)chnl].TIOR[0];
            if (edge == MTU5_TIOR_IO_INPUT_CAPTURE_AT_RISING_EDGE)
            {
                edge = MTU_TIOR_IO_INPUT_CAPTURE_AT_RISING_EDGE;
            }
            else if (edge == MTU5_TIOR_IO_INPUT_CAPTURE_AT_FALLING_EDGE)
            {
                edge = MTU_TIOR_IO_INPUT_CAPTURE_AT_FALLING_EDGE;
            }
            else
            {
                edge = 0;
            }
        }
        else
        {
            edge    = (TIMER_LIST[timer_index].TIOR[tior_index] >> (4 * (chnl & 0x01))) & MTU_TIOR_IO_INPUT_CAPTURE_AT_FALLING_EDGE;
        }


        if (Timer_CatchTimer[index].config.Bit.initial_edge == 0)
        {
        	if(SRData__CheckLong(&Timer_CatchTimer[index].prev_cnt,&N_Timer_CatchTimer[index].prev_cnt)==SRDATA_OK)
			{
				if (ccr < Timer_CatchTimer[index].prev_cnt)
				{
					dur = ccr + (TIMER_MAX_COUNT_VALUE - Timer_CatchTimer[index].prev_cnt);
				}
				else
				{
					dur = ccr - Timer_CatchTimer[index].prev_cnt;
				}
			}
        	else
        	{
              	SRException__Queue(SREXCEPTION_TIMER_DATA_CORRUPTION, SREXCEPTION_DATA_TIMER, 0 );
        	}

            if (edge == MTU_TIOR_IO_INPUT_CAPTURE_AT_FALLING_EDGE)
            {
                if(SRData__CheckLong(&Timer_CatchTimer[index].pos_dur,&N_Timer_CatchTimer[index].pos_dur)==SRDATA_OK)
                {
                    //Falling edge event
//                  Timer_CatchTimer[index].pos_dur = dur;
                    SRData__UpdateLong(&Timer_CatchTimer[index].pos_dur,&N_Timer_CatchTimer[index].pos_dur,dur);

                }
                else
                {
                    SRException__Queue(SREXCEPTION_TIMER_DATA_CORRUPTION, SREXCEPTION_DATA_TIMER, 0);
                }


            }
            else if (edge == MTU_TIOR_IO_INPUT_CAPTURE_AT_RISING_EDGE)
            {
                //Rising edge event
                if(SRData__CheckLong(&Timer_CatchTimer[index].neg_dur,&N_Timer_CatchTimer[index].neg_dur)==SRDATA_OK)
                {
                    SRData__UpdateLong(&Timer_CatchTimer[index].neg_dur,&N_Timer_CatchTimer[index].neg_dur,dur);
                }
                else
                {
                    SRException__Queue(SREXCEPTION_TIMER_DATA_CORRUPTION, SREXCEPTION_DATA_TIMER, 0);
                }

            }

        }
        else
        {
            if(SRData__CheckByte(&Timer_CatchTimer[index].config.Byte,&N_Timer_CatchTimer[index].config.Byte)==SRDATA_OK)
            {
            	timer_catch_timer_config.Byte = Timer_CatchTimer[index].config.Byte;
            	timer_catch_timer_config.Bit.initial_edge = 0;
	            SRData__UpdateByte(&Timer_CatchTimer[index].config.Byte,&N_Timer_CatchTimer[index].config.Byte,timer_catch_timer_config.Byte);
            }
            else
            {
                SRException__Queue(SREXCEPTION_TIMER_DATA_CORRUPTION, SREXCEPTION_DATA_TIMER, 0);
            }

        }

        SRData__UpdateLong(&Timer_CatchTimer[index].prev_cnt,&N_Timer_CatchTimer[index].prev_cnt,ccr);

        //Configure Input Capture mode i.e compliment mode of input capture mode.
        if (tim == TIMER5)
        {
            TIMER_LIST[timer_index + (uint8)chnl].TIOR[0]  ^=  0x03; //(MTU_TIOR_IO_INPUT_CAPTURE_AT_FALLING_EDGE);
        }
        else
        {
            TIMER_LIST[timer_index].TIOR[tior_index]  ^= (0x01 << ((chnl&0x01) * 4));//(MTU_TIOR_IO_INPUT_CAPTURE_AT_FALLING_EDGE << (4 * (chnl & 0x01)));
        }
    	timer_catch_timer_config.Byte = Timer_CatchTimer[index].config.Byte;

        aux_uint8 = timer_catch_timer_config.Bit.remain_edge - 1;
        timer_catch_timer_config.Bit.remain_edge = aux_uint8;

        SRData__UpdateByte(&Timer_CatchTimer[index].config.Byte,&N_Timer_CatchTimer[index].config.Byte,timer_catch_timer_config.Byte);

        if (Timer_CatchTimer[index].config.Bit.remain_edge == 0)
        {

            //save the data after the capture in every continuous cycle
            dur = Timer_CatchTimer[index].pos_dur;
            dur += Timer_CatchTimer[index].neg_dur;

            if((SRData__CheckLong(&Timer_CatchTimer[index].saved_duration,&N_Timer_CatchTimer[index].saved_duration)==SRDATA_OK)&&
               (SRData__CheckShort(&Timer_CatchTimer[index].saved_pos_dur,&N_Timer_CatchTimer[index].saved_pos_dur)==SRDATA_OK))
            {
                SRData__UpdateLong(&Timer_CatchTimer[index].saved_duration,&N_Timer_CatchTimer[index].saved_duration,dur);
            }

            dur = Timer_CatchTimer[index].pos_dur;
            SRData__UpdateShort(&Timer_CatchTimer[index].saved_pos_dur,&N_Timer_CatchTimer[index].saved_pos_dur,dur);

            //Disable the interrupt
            if (Timer_CatchTimer[index].config.Bit.cycle_mode == 1)
            {
                timer_catch_timer_config.Byte=Timer_CatchTimer[index].config.Byte;
                timer_catch_timer_config.Bit.remain_edge = 3;
                timer_catch_timer_config.Bit.initial_edge = 1;
                SRData__UpdateByte(&Timer_CatchTimer[index].config.Byte,&N_Timer_CatchTimer[index].config.Byte,timer_catch_timer_config.Byte);
           }
            else
            {
                TimerConfigTIER(tim, chnl, OFF);
            }

            assert_interrupt = TRUE;
        }
    }
    else
    {
        //Disable the interrupt
        TimerConfigTIER(tim, chnl, OFF);
    }

    return (assert_interrupt);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - Disables Timer module Interrupt
 * @param tim
 * @param chnl
 */
static void TimerConfigTIER(TIMER_TYPE tim ,TIMER_CHANNEL_TYPE chnl ,ON_OFF_TYPE state )
{
    //Clear the bit
    if (tim == TIMER5)
    {
        *(TIMER_LIST[tim].TIER) &= (uint8)(~(1 << (2 - chnl)));     //Clear Interrupt
        *(TIMER_LIST[tim].TIER) |= state << (2 - chnl);              //Configure Interrupt
    }
    else
    {
    	if(tim > TIMER5)
    	{
    		tim += 2;
    	}
        *(TIMER_LIST[tim].TIER) &= (uint8)(~(1 << (chnl)));         //Clear Interrupt
        *(TIMER_LIST[tim].TIER) |= state << (chnl);                  //Configure Interrupt
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method provide a specific register value for duty cycle calculation
 *    @details  This method is called from Pwm__SetDutyCycle()
 *    @param    pwm  : Specific channel (pwm0, pwm1, pwmd2....pwm7)
 *
 */

static uint16 PwmGetFrequency(TIMER_PARAMETER_TYPE *timer_parameter)
{
    return((uint32)(*(MTU_TGR_LIST[TIMERS_CHANNEL_RELATIVE_INDEX[timer_parameter->Timer] + timer_parameter->Channel].TGR)));
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method initializes a specific channel of PWM also configure the stop state & resume state of PWM
 *    @details
 *    @param    pwm  : Specific channel (pwm0, pwm1, pwmd2....pwm7)
 *    @param    state : Defines the initial state, stop or resume state PWM shall work.
 *
 */
static void PwmConfig(TIMER_PARAMETER_TYPE *timer_parameter, PWM_STATE state)
{
    uint8 index;
    uint8 tim;

    index = 0;
    tim = (uint8) timer_parameter->Timer;
    if(tim > TIMER5)
    {
    	tim += 2;
    }

    if (timer_parameter->Channel == TIMER_CHANNEL2)
    {
        index = 1;
    }

    if (state == PWM_STATE_STOP)
    {
        TimerConfigTOER(timer_parameter, OFF);
        TIMER_LIST[tim].TIOR[index] = MTU_TIOR_IO_OUTPUT_STATE_PROHOBITED;
    }
    else
    {
        //Turn off the Timer Counter
        TimerStartCounter(timer_parameter, OFF);

        //Output Master Enable
        TimerConfigTOER(timer_parameter, ON);

        //configure the polarity
        if (timer_parameter->Polarity == TIMER_POLARITY_ACTIVE_HIGH)
        {
            TIMER_LIST[tim].TIOR[index] = MTU_TIOR_IO_OUTPUT_STATE_LOW;
        }
        else
        {
            TIMER_LIST[tim].TIOR[index] = MTU_TIOR_IO_OUTPUT_STATE_HIGH;
        }

        if (state == PWM_STATE_RESUME)
        {
            TimerStartCounter(timer_parameter, ON);
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method initializes a specific channel of a Timer "D" TIMdD to operate as PWM at defined duty cycle
 *    @details  This method is called from Pwm__Start()
 *    @param    pwm  : Specific channel (pwm0, pwm1, pwm2 ----pwm7)
 *    @param    duty : Defines the duty cycle with which the PWM shall work.
 *                     The duty cycle consider 0 up to 10000, where each unit means 0,01%
 */
static void TimerConfigurePwmFrequency(TIMER_PARAMETER_TYPE *timer_parameter,TIMER_PWM_FREQUENCY_TYPE frequency)
{
    uint32 clock_source;
    uint8 tcr;
    uint8 tim;

    tim = (uint8) timer_parameter->Timer;
    if(tim > TIMER5)
    {
    	tim += 2;
    }

    clock_source = MAX_FREQUENCY;

    // frequency use PCLK/1
    tcr = MTU_TCR_TPSC_PCLK_BY_1;

    if (frequency < FREQUENCY_COMPARE_COUNT)
    {
        // frequency use PCLK/64
        tcr = MTU_TCR_TPSC_PCLK_BY_64;
        clock_source /= PWM_FREQUENCY_F_64_DIVIDER;
    }

    if (timer_parameter->Channel == TIMER_CHANNEL0)
    {
        tcr |= MTU_TCR_CCLR_CLEAR_TGRA;
    }
    else
    {
        tcr |= MTU_TCR_CCLR_CLEAR_TGRC;
    }

    //turn off the channel
    TimerStartCounter(timer_parameter, OFF);

    //Configure the timer frequency, count at rising edge and clear the counter
    *(TIMER_LIST[tim].TCR) = tcr;

    //configure frequency which is stored in the TGRA or TGRC
    *(MTU_TGR_LIST[TIMERS_CHANNEL_RELATIVE_INDEX[timer_parameter->Timer] + timer_parameter->Channel].TGR) = (uint16) (clock_source / ((uint32) frequency));;

    //Clear the counter
    *(TIMER_LIST[tim].TCNT) = 0;

    //Configure the Pwm mode
    *(TIMER_LIST[tim].TMDR1) = MTU_TMDR_MD_PWM_MODE_1;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *
 * @param timer_parameter
 * @param duty
 */
static void TimerConfigurePwmDuty(TIMER_PARAMETER_TYPE *timer_parameter ,uint16 duty )
{
    uint16 aux;
    uint32 long_aux;

    long_aux = PwmGetFrequency(timer_parameter);
    long_aux *= (uint32)duty;
    long_aux /= (DUTY_CYCLE_DIVIDER * 100); // multiplication done for < 0.1% precision
    aux = long_aux;

    if (aux > 0)
    {
        aux--;
    }

    //set the duty
    TimerStartCounter(timer_parameter, OFF);

    // Get the current duty cycle in a Pwm based on the content of the registers.
    //+1 is because the duty is stored in the TGRB or TGRD register
    *(MTU_TGR_LIST[TIMERS_CHANNEL_RELATIVE_INDEX[timer_parameter->Timer] + timer_parameter->Channel + 1].TGR) = aux;

    TimerStartCounter(timer_parameter, ON);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *
 * @param timer_parameter
 */
static void TimerConfigTOER(TIMER_PARAMETER_TYPE *timer_parameter, ON_OFF_TYPE output_enable)
{
    uint8 toera;

    toera = 0;

    if ((timer_parameter->Timer == TIMER3)||(timer_parameter->Timer == TIMER6))
    {
        if (timer_parameter->Channel == TIMER_CHANNEL1)
        {
            toera   =   MTUCORE_TOER_OE3B_6B;
        }
        else if (timer_parameter->Channel == TIMER_CHANNEL3)
        {
            toera   =   MTUCORE_TOER_OE3D_6D;
        }
    }
    else if((timer_parameter->Timer == TIMER4)||(timer_parameter->Timer == TIMER7))
    {
        if (timer_parameter->Channel < TIMER_CHANNEL2)
        {
            toera = (1 << timer_parameter->Channel + 1);             // output enable
        }
        else
        {
            toera = (1 << timer_parameter->Channel + 2);             // output enable
        }
    }

    //clear the bit
    if ((timer_parameter->Timer == TIMER3)||(timer_parameter->Timer == TIMER4))
    {
        MTU.TOERA.BYTE &= (~toera);     /*lint !e923 cast from int to pointer */
    }
    if ((timer_parameter->Timer == TIMER6)||(timer_parameter->Timer == TIMER7))
    {
        MTU.TOERB.BYTE &= (~toera);     /*lint !e923 cast from int to pointer */
    }

    //set the bit
    if (output_enable != 0)
    {
        if ((timer_parameter->Timer == TIMER3)||(timer_parameter->Timer == TIMER4))
        {
            MTU.TOERA.BYTE |= toera;        /*lint !e923 cast from int to pointer */
        }
        if ((timer_parameter->Timer == TIMER6)||(timer_parameter->Timer == TIMER7))
        {
            MTU.TOERB.BYTE |= toera;        /*lint !e923 cast from int to pointer */
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *
 * @param tim
 */
static void TimerConfigInterrupt(TIMER_PARAMETER_TYPE *timer_parameter )
{
    uint8 ier_index;
    uint8 ipr_index;
    uint8 timer_priority;
    uint8 ien_bit;

    ier_index = 0;
    ipr_index = 0;
    timer_priority = 0;
    ien_bit = 0;

    switch (timer_parameter->Timer)
    {
        case TIMER0:
            ier_index = IER_MTU0_TGIA0;
            ipr_index = IPR_MTU0_TGIA0;
            timer_priority = MTU0_TIMER_PRIORITY;
            ien_bit = 1 << (timer_parameter->Channel + 2);
            break;

        case TIMER1:
            ier_index = IER_MTU1_TGIA1;
            ipr_index = IPR_MTU1_TGIA1;
            timer_priority = MTU1_TIMER_PRIORITY;
            ien_bit = 1 << (timer_parameter->Channel + 1);
            break;

        case TIMER2:
            ier_index = IER_MTU2_TGIA2;
            ipr_index = IPR_MTU2_TGIA2;
            timer_priority = MTU2_TIMER_PRIORITY;
            ien_bit = 1 << (timer_parameter->Channel + 5);
            break;

        case TIMER3:
            ier_index = IER_MTU3_TGIA3;
            ipr_index = IPR_MTU3_TGIA3;
            timer_priority = MTU3_TIMER_PRIORITY;
            ien_bit = 1 << (timer_parameter->Channel + 1);
            break;

        case TIMER4:
            ipr_index = IPR_MTU4_TGIA4;
            timer_priority = MTU4_TIMER_PRIORITY;
            ien_bit = 1 << (timer_parameter->Channel + 1);

            if (timer_parameter->Channel < TIMER_CHANNEL2)
            {
                ien_bit = 1 << (timer_parameter->Channel + 6);
                ier_index = IER_MTU4_TGIA4;
            }
            else
            {
                ien_bit = 1 << (timer_parameter->Channel - 2);
                ier_index = IER_MTU4_TGIC4;
            }
            break;

        case TIMER5:
            ier_index           = IER_MTU5_TGIU5;
            ipr_index           = IPR_MTU5_TGIU5;
            timer_priority      = MTU5_TIMER_PRIORITY;
            ien_bit             = 1 << (timer_parameter->Channel + 3);
            break;

        case TIMER6:
            ipr_index = IPR_MTU6_TGIA6;
            timer_priority = MTU6_TIMER_PRIORITY;

            if (timer_parameter->Channel < TIMER_CHANNEL2)
            {
                ien_bit = 1 << (timer_parameter->Channel + 6);
                ier_index = IER_MTU6_TGIA6;
            }
            else
            {
                ien_bit = 1 << (timer_parameter->Channel - 2);
                ier_index = IER_MTU6_TGIC6;
            }
            break;

        case TIMER7:
            if (timer_parameter->Channel < TIMER_CHANNEL2)
            {
                ipr_index = IPR_MTU7_TGIA7;
            }
            else
            {
                ipr_index = IPR_MTU7_TGIC7;
            }
            timer_priority = MTU7_TIMER_PRIORITY;
            if (timer_parameter->Channel < TIMER_CHANNEL3)
            {
                ien_bit = 1 << (timer_parameter->Channel + 5);
                ier_index = IER_MTU7_TGIA7;
            }
            else
            {
                ien_bit = 1 << (timer_parameter->Channel - 3);
                ier_index = IER_MTU7_TGID7;
            }
            break;

        case TIMER9:
            ipr_index = IPR_MTU9_TGIA9;
            timer_priority = MTU9_TIMER_PRIORITY;
            if (timer_parameter->Channel < TIMER_CHANNEL1)
            {
                ien_bit = 1 << (timer_parameter->Channel + 7);
                ier_index = IER_MTU9_TGIA9;
            }
            else
            {
                ien_bit = 1 << (timer_parameter->Channel - 1);
                ier_index = IER_MTU9_TGIB9;
            }
            break;

        default:
            break;
    }

    //Enable the Timer Interrupt
    ICU.IER[ier_index].BYTE |= ien_bit; /*lint !e923 cast from int to pointer */
    ICU.IPR[ipr_index].BIT.IPR = timer_priority; /*lint !e923 cast from int to pointer */
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This static function starts the Output compare at a given register vaule
 * @param timer_parameter
 * @param action
 * @param timeout_usec
 * @return
 */
static void OutputCompareStart(TIMER_PARAMETER_TYPE *timer_parameter, TIMER_ONCOMPARE_TYPE action, uint16 new_tgr)
{
    uint8 tior = 0;

    //Enable Master output
    TimerConfigTOER(timer_parameter, ON);

    //ProcessCompare
    *(MTU_TGR_LIST[TIMERS_CHANNEL_RELATIVE_INDEX[timer_parameter->Timer] + timer_parameter->Channel].TGR) = new_tgr;

	if ((action == TIMER_ONCOMPARE_PIN_HIGH) || (action == TIMER_ONCOMPARE_PIN_HIGH_INTERRUPT))
	{
		tior = MTU_TIOR_IO_OUPUT_COMPARE_HIGH_AT_MATCH;
	}
	else
	{
		tior = MTU_TIOR_IO_OUPUT_COMPARE_LOW_AT_MATCH;
	}

    TimerConfigTIOR(timer_parameter, tior);

    if ((action == TIMER_ONCOMPARE_PIN_HIGH_INTERRUPT)
        || (action == TIMER_ONCOMPARE_PIN_LOW_INTERRUPT)
        || (action == TIMER_ONCOMPARE_INTERRUPT))
    {
        TimerConfigTIER(timer_parameter->Timer, timer_parameter->Channel, ON);

        TimerConfigInterrupt(timer_parameter);
    }
    TimerStartCounter(timer_parameter, ON);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This module configures the Timer channel into desired modes
 * @param tim
 * @param chnl
 * @param mode
 * @param port
 * @param pin
 * @param remap
 * @return
 */
#pragma optimize=none
PASS_FAIL_TYPE Timer__ConfigCheck(TIMER_PARAMETER_TYPE *timer_parameter)
 {
	PASS_FAIL_TYPE result;
	result = FAIL;

	#if (TIMER_SR_FEATURE_TEST == ENABLED)

	uint8 tim;
		uint8 tior_index;
		uint8 channel_clear_index;

		tior_index = 0;
		channel_clear_index = 0;

		if (TimerValidate(timer_parameter))
		{
			if (timer_parameter->Channel >= TIMER_CHANNEL2)
			{
				tior_index = 1;
			}

			switch (timer_parameter->Channel)
			{
			case TIMER_CHANNEL0:
			case TIMER_CHANNEL2:
				channel_clear_index = 0x0F;
				break;

			case TIMER_CHANNEL1:
			case TIMER_CHANNEL3:
				channel_clear_index = 0xF0;
				break;

			default:
				break;
			}

			tim = (uint8) timer_parameter->Timer;
			if(tim == (uint8) TIMER5)
			{
				tim += timer_parameter->Channel;
				tior_index = 0;
			}
			else if(tim > (uint8) TIMER5)
			{
				tim += 2;
			}

			switch (timer_parameter->Mode)
			{
			case TIMER_MODE_PWM:

				if (timer_parameter->Polarity == TIMER_POLARITY_ACTIVE_HIGH)
				{
					if (TIMER_LIST[tim].TIOR[tior_index]== MTU_TIOR_IO_OUTPUT_STATE_LOW)
					{
						result = PASS;
					}
					else
					{
						result = FAIL;
						//generate an exception if the configuration is mismatched
						SRException__Queue(SREXCEPTION_TIMER_CONFIGURATION_CORRUPTION,timer_parameter->Mode, 0);
					}
				}

				if (timer_parameter->Polarity == TIMER_POLARITY_ACTIVE_LOW)
				{
					if (TIMER_LIST[tim].TIOR[tior_index]== MTU_TIOR_IO_OUTPUT_STATE_HIGH)
					{
						result = PASS;
					}
					else
					{
						result = FAIL;
						//generate an exception if the configuration is mismatched
						SRException__Queue(SREXCEPTION_TIMER_CONFIGURATION_CORRUPTION,timer_parameter->Mode, 0);
					}
				}


				break;

			case TIMER_MODE_OUTPUT_COMPARE:
				if (timer_parameter->Timer == TIMER5)
				{
					if (TIMER_LIST[tim].TIOR[0] == MTU5_TIOR_IO_OUPUT_COMPARE_MATCH)
					{
						result = PASS;
					}
					else
					{
						result = FAIL;
						//generate an exception if the configuration is mismatched
						SRException__Queue(SREXCEPTION_TIMER_CONFIGURATION_CORRUPTION,timer_parameter->Mode, 0);
					}

				}
				else if (((TIMER_LIST[tim].TIOR[tior_index] & (channel_clear_index)) == (MTU_TIOR_IO_OUPUT_COMPARE_HIGH_AT_MATCH << (4 * (timer_parameter->Channel & 0x01)))) ||
							((TIMER_LIST[tim].TIOR[tior_index] & (channel_clear_index)) == (MTU_TIOR_IO_OUPUT_COMPARE_LOW_AT_MATCH << (4 * (timer_parameter->Channel & 0x01)))))
				{
					result = PASS;
				}
				else
				{
					result = FAIL;
					//generate an exception if the configuration is mismatched
					SRException__Queue(SREXCEPTION_TIMER_CONFIGURATION_CORRUPTION,timer_parameter->Mode, 0);
				}

				break;

			case TIMER_MODE_INPUT_CAPTURE:
				if (timer_parameter->Timer == TIMER5)
				{
					if ((TIMER_LIST[tim].TIOR[0] == MTU5_TIOR_IO_INPUT_CAPTURE_AT_RISING_EDGE) ||
							(TIMER_LIST[tim].TIOR[0] == MTU5_TIOR_IO_INPUT_CAPTURE_AT_FALLING_EDGE))
					{
						result = PASS;
					}

					else
					{
						result = FAIL;
						//generate an exception if the configuration is mismatched
						SRException__Queue(SREXCEPTION_TIMER_CONFIGURATION_CORRUPTION,timer_parameter->Mode, 0);
					}

				}
				else if (((TIMER_LIST[tim].TIOR[tior_index] & (channel_clear_index)) == (MTU_TIOR_IO_INPUT_CAPTURE_AT_RISING_EDGE << (4 * (timer_parameter->Channel & 0x01)))) ||
							((TIMER_LIST[tim].TIOR[tior_index] & (channel_clear_index)) == (MTU_TIOR_IO_INPUT_CAPTURE_AT_FALLING_EDGE << (4 * (timer_parameter->Channel & 0x01)))))
				{
					result = PASS;
				}
				else
				{
					result = FAIL;
					//generate an exception if the configuration is mismatched
					SRException__Queue(SREXCEPTION_TIMER_CONFIGURATION_CORRUPTION,timer_parameter->Mode, 0);
				}
				break;

			default:
				break;
			}

		}

	#endif

	return (result);
}
