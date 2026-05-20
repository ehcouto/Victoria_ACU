/**
 *  @file       BoardDebugging_prv.h
 *
 *  @brief      Configuration of the board debugging module
 *
 *  @details
 *
 *  @section
 *
 */


#ifndef BOARDDEBUGGING_PRV_H_
#define BOARDDEBUGGING_PRV_H_

#include "C_Extensions.h"
#include "CommandManager.h"


#define BD_ADC_NOISE_ASSESSMENT  DISABLED      // enabling\disabling the ADC noise assessment algorithm
#if (BD_ADC_NOISE_ASSESSMENT == ENABLED)

    #define BD_CURRENT(current)     ((current)/BASE_CURRENT * 32768.0f)
    #define BD_VOLTAGE(voltage)     ((voltage)/BASE_VOLTAGE_BUS * 32768.0f)

    #define BD_CURRENT_NOISE_THR    0
    #define BD_DC_BUS_NOISE_THR     0
    #define BD_NOISE_WINDOW         600       // @25ms rate
#endif



#define BD_MCI_CMD               ENABLED     // enabling\disabling mci commands from this module

#if (BD_MCI_CMD == ENABLED)
    #define BD_PWM_ACCESS           ENABLED     // enabling\disabling pwm manual generation from this module


    #define BD_MOTOR_INIT           MOTOR0

    #define BD_SPEED_INIT           1200
    #define BD_ACCEL_INIT           300
    #define BD_STOP_INIT            1000

    #define BD_MANUAL_METHOD_INIT   MCI_MANUAL_INJECTION_AC_CURRENT
    #define BD_LEVEL_INIT           1.0f
    #define BD_LEVEL_RATE_INIT      1.0f
    #define BD_PARAM_INIT           1.0f
    #define BD_PARAM_RATE_INIT      1.0f

    // section required in case of CUSTOM COMMANDS IMPLEMENTATION (not through MCI API)  // uncomment if needed
    #define BD_CUSTOM_CMD
    #ifdef BD_CUSTOM_CMD
        // define here macros for custom commands
        #define BD_RUN(motor_index, target_speed, target_accel)                                                 CommandManager__RunLoad(motor_index, target_speed, target_accel)
        #define BD_MANUAL_INJ(motor_index, method, level_x32, level_rate_x32, param_x32, param_rate_x32)        CommandManager__RunManualInjection(motor_index, method, level_x32, level_rate_x32, param_x32, param_rate_x32)
        #define BD_STOP(motor_index, target_stop)                                                               CommandManager__RunLoad(motor_index, 0, target_stop)
        #define BD_PLT_SPECIFIC(motor_index, buffer)                                               				CommandManager__DeblockingRunLoad(motor_index, *((sint16*)(buffer)),*((sint16*)(buffer)+1),*((sint16*)(buffer)+2))
    #endif
#endif


#define BD_RESET                 ENABLED     // enabling\disabling board reset from this module

#define BD_ADC_SYNCH_ADJUST      DISABLED     // enabling\disabling adjustment of ADC synchronization

#define BD_INTERRUPT_ANALYSIS    DISABLED




#if (BD_INTERRUPT_ANALYSIS == ENABLED)
// CPU processing time and overload
    #include "SRMCPwm_prm.h"
    #include "Micro.h"
    #include "SRMCPwm.h"
    #define BD_FAST_ISR_CNT_TICK_TO_US  8000/40000
    #define BD_PWM_ISR_CNT_TICK_TO_US   0.0125f
    #define BD_PWM_ISR_PERIOD_US        1000000.0f/SR_PWM_FREQUENCY_HZ

static float32 BD_Get_PWM_Duration_us(void);
static void BD_PWM_Overload(float32 overload_perc);
static uint16 BD_Get_Fast_Duration_us(void);
static void BD_Fast_Overload(float32 overload_perc);


#ifdef __IAR_SYSTEMS_ICC__
#pragma inline = forced
#endif
static float32 BD_Get_PWM_Duration_us(void)
{
    float32 cnt;
    cnt =  (uint16)(MTU4.TCNT * BD_PWM_ISR_CNT_TICK_TO_US);
    if (MTU4.TSR.BIT.TCFD == 0) // timer count down
    {
        cnt = BD_PWM_ISR_PERIOD_US - cnt;
    }
    return (cnt);
}

#ifdef __IAR_SYSTEMS_ICC__
#pragma inline = forced
#endif
static uint16 BD_Get_Fast_Duration_us(void)
{
    uint16 cnt;
    cnt = (uint16)(CMT0.CMCNT * BD_FAST_ISR_CNT_TICK_TO_US);
    return (cnt);
}

#ifdef __IAR_SYSTEMS_ICC__
#pragma inline = forced
#endif
static void BD_PWM_Overload(float32 overload_perc)
{
    uint16 cnt_thr;
    uint16 pwm_period_ticks;

    pwm_period_ticks = (SRMCPwm__GetMaxPwm() << 1);
    cnt_thr = (uint16)((float32) pwm_period_ticks * overload_perc);
    if (cnt_thr != 0)
    {
        if (cnt_thr < (pwm_period_ticks>>1))
        {
            // threshold is in the rising part
            if (MTU4.TSR.BIT.TCFD == 1)
            {
                // counter in rising part
                while (MTU4.TCNT < cnt_thr)
                {
                    NOP();
                }
            }
            else
            {
                // counter in falling part
                // threshold already passed
            }
        }
        else
        {
            // threshold is in the falling part
            // wait till the counter will be in the falling part
            while(MTU4.TSR.BIT.TCFD)
            {
                NOP();
            }

            while (MTU4.TCNT > (pwm_period_ticks - cnt_thr))
            {
                NOP();
            }
        }
    }

}


#ifdef __IAR_SYSTEMS_ICC__
#pragma inline = forced
#endif
static void BD_Fast_Overload(float32 overload_perc)
{
    uint16 cnt_thr;
    cnt_thr = (uint16)((float32)CMT0.CMCOR  * overload_perc);
    while (CMT0.CMCNT < cnt_thr)
    {
        NOP();
    }
}



#endif


#endif /* BOARDDEBUGGING_PRV_H_ */
