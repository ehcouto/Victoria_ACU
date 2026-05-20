/**
 *  @file       SRMCPwm_prm.h
 *  @defgroup   CLASS_B
 *  @brief      Basic description of file contents
 *
 *---------------------------------------------------------------------------------------------------------------------
 *------------------- Copyright 2012.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL ---------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
#ifndef SRMCPWM_PRM_H_
    #define SRMCPWM_PRM_H_

#include "SRMC_defs.h"
#include "Mci.h"
#include "Mci_prm.h"
#ifndef COMPILE_4_SIMULINK
#include "PlantModels.h"
#endif

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
#ifdef SR_THIRD_CURRENT_RECONSTRUCTION
// This value is used to fine tune conversion trigger event in order to avoid ringing cross talk
#define SR_MCPWM_ADC_START_DELAY			    130 //0x06    // 6 is used in case of standard 3 current reading. This constant ADC start delay 3PCLK + 3ADCLK (in peripheral cycles)
#else
#define SR_MCPWM_ADC_START_DELAY                0x06    // 6 is used in case of standard 3 current reading. This constant ADC start delay 3PCLK + 3ADCLK (in peripheral cycles)
#endif

#if(SR_PWM_ENABLE_IRQ == 1)
    #define SR_PWM_DELAY_ENABLE                 1       //!< 1 - Application of duties is delayed of 1 Pwm period
#endif

#define SRMCPWM_DIAG_ACTIVE                     1       //!< 1: enabled 0: disabled. This defines if diagnostic on shutdown pin is required */

#define SR_PWM_HIGH_CHANNELS_ACTIVE_LEVEL       1       //!< 1 = active level high; 0 = active level low
#define SR_PWM_LOW_CHANNELS_ACTIVE_LEVEL        1       //!< 1 = active level high; 0 = active level low

#define SR_PWM_FREQUENCY_HZ                     10000   //!< [Hz] Switching frequency
#define SR_PWM_DEADTIME_NS                      1500    //!< [ns] Dead time inserted when changing the states of same inverter leg

#define SR_PWM_INIT_STATE                       ENABLED // Disabled: pwm is off at startup
                                                        // Enabled: pwm if on at startup, lower Igbts are forced on

#define PIN_OF_HIGHERS_PWM_IDLE_STATE           0       //!< Upper side state when peripheral is disconnected from the pin
#define PIN_OF_LOWERS_PWM_IDLE_STATE            0       //!< Low side state when peripheral is disconnected from the pin

// output mapping
#define SR_PWM_A_PHASE                          0
#define SR_PWM_B_PHASE                          2
#define SR_PWM_C_PHASE                          1

#define MTU_BUF_A_PHASE                         MTU3.TGRD
#define MTU_BUF_B_PHASE                         MTU4.TGRD
#define MTU_BUF_C_PHASE                         MTU4.TGRC

#define SR_PWM_FAULT_0_CMP_LEV                  140     // (Vref/256) * (SR_PWM_FAULT_0_CMP_LEV)	    2734 mV //!< [mV] Comparator threshold
#define SR_PWM_FAULT_0_CMP_LEV_TEST             32 	    // (Vref/256) * (SR_PWM_FAULT_0_CMP_LEV_TEST)	625 mV  //!< [mV] Comparator threshold

#define SR_COMPARATOR_CHANNEL_0                 1       // Channel used for OC protection for current Iw
#define SR_COMPARATOR_CHANNEL_1                 2       // Channel used for OC protection for current Iv
#define SR_COMPARATOR_CHANNEL_2                 3       // Channel used for OC protection for current Iu

#define SR_COMPARATOR_INVERTED_INPUT_0          1       // Selected inverted input of comparator 1 -> On-chip D/A converter 0 output voltage selected
#define SR_COMPARATOR_INVERTED_INPUT_1          1       // Selected inverted input of comparator 2 -> On-chip D/A converter 0 output voltage selected
#define SR_COMPARATOR_INVERTED_INPUT_2          1       // Selected inverted input of comparator 3 -> On-chip D/A converter 0 output voltage selected

#define SR_COMPARATOR_NONINVERTED_INPUT_0       0       // Selected non invert input of comparator 1 -> CMPC1 -> AN100 -> Iw
#define SR_COMPARATOR_NONINVERTED_INPUT_1       0       // Selected non invert input of comparator 2 -> CMPC2 -> AN101 -> Iv
#define SR_COMPARATOR_NONINVERTED_INPUT_2       0       // Selected non invert input of comparator 3 -> CMPC3 -> AN102 -> Iu

#define SR_COMPARATOR_MODE                      1       // Operation mode of comparator -> mode continuous


#define SR_TRANSMIT_AT_CREST (0)                        // 1 for transmit at crest
                                                        // 0 for transmit at trough


#define SR_MCPWM_SD_PULSE_WIDTH_BASE250US       1       // At least 3ms at low level

#define SR_MCPWM_SHUTDOWN_ACTIVE_POLARITY       1       // define the level which the shut down circuit is active LEVEL 0

#define SR_MCPWM_DIAG_TOTAL_SAMPLES_NR          25      // this is equivalent to ~1.56ms @62.5us
#define SR_MCPWM_DIAG_SAMPLES_4_DECISION        15      // 60% of the samples in this level defines a decision shift,
                                                        // 966.8us as worst low level case to read the shut down as zero


#define SR_MCPWM_DEBUG_ADSM_PIN                 DISABLED  //!< Enable the debug ADSM0/1 pin output to monitor the AD synchronization signal

//#define FORCE_SHUTDOWN_FAILURE_ALREADY_ACTIVE
//#define FORCE_SHUTDOWN_FAILURE_STUCK_AT_1
//#define FORCE_SHUTDOWN_FAILURE_STUCK_AT_0
#if (PLANTMODELS==ENABLED)
    #define PLANT_PWM_ON()                          PlantModels__SetPwmStatus(1)
    #define PLANT_PWM_OFF()                         PlantModels__SetPwmStatus(0)
    #define PLANT_LOAD_PWM(pwm_a, pwm_b, pwm_c)     PlantModels__SetDuty(pwm_a,pwm_b,pwm_c)
#else
    #define PLANT_PWM_ON()
    #define PLANT_PWM_OFF()
    #define PLANT_LOAD_PWM(pwm_a, pwm_b, pwm_c)
#endif
//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================

#endif // SRMCPWM_PRM_H_


