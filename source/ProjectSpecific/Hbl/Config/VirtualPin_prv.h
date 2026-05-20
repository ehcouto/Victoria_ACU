/**
 *  @file       VirtualPin_prv.h
 *
 *  @brief      Private declarations for the VirtualPin module.
 *
 *	@defgroup	CLASS_B
 *
 *  @copyright  Copyright 2015-$Date: 2015/07/02 08:59:52EDT $. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef VIRTUALPIN_PRV_H_
#define VIRTUALPIN_PRV_H_

#include "Atod.h"
#include "Gpio.h"
#include "Timer.h"
#include "ExtInterrupt.h"
//=====================================================================================================================
//-------------------------------------- PRIVATE (Extern Variables, Constants & Defines) ------------------------------
//=====================================================================================================================

//! project specific pcb pin configuration.
#define VIRTUALPIN_LIST \
    { \
        /*  port        pin     pin_config          device                pin_remap   param0           param1                      param2      GESE Virtual Pin Number - 1 based index */ \
         { PORTE        ,5      ,OUTPUT_PUSHPULL    ,0                    ,0          ,0                               ,0                          ,0  }       /* 1    FILL */ \
        ,{ PORT0        ,2      ,OUTPUT_PUSHPULL    ,0                    ,0          ,0                               ,0                          ,0  }       /* 2    DIVERTER */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 3    VSS */ \
        ,{ PORT0        ,0      ,OUTPUT_PUSHPULL    ,0                    ,0          ,0                               ,0                          ,0  }       /* 4    DISPENSER */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 5    VCL */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 6    FINED */ \
        ,{ PORT0        ,1      ,OUTPUT_PUSHPULL    ,0                    ,0          ,0                               ,0                          ,0  }       /* 7    VENT_REGEN_VALVE */ \
        ,{ PORTE        ,4      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 8    unused */ \
        ,{ PORTE        ,3      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 9    unused */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 10   RESET */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 11   XTAL */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 12   VSS */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 13   EXTAL */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 14   VCC */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 15   unused */ \
        ,{ PORTE        ,1      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 16   unused */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 17   WIN_RX */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 18   WIN_TX */ \
        ,{ PORTD        ,6      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 19   unused */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 20   COM DBG RX */ \
        ,{ PORTD        ,4      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 21   unused */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 22   COM DBG RX */ \
        ,{ PORTD        ,2      ,OUTPUT_PUSHPULL    ,0                    ,0          ,0                               ,0                          ,0  }       /* 23   DIAGNOSTIC_LED */ \
        ,{ PORTD        ,1      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 24   unused */ \
        ,{ PORTD        ,0      ,OUTPUT_PUSHPULL    ,0                    ,0          ,0                               ,0                          ,0  }       /* 25   LITT */ \
        ,{ PORTB        ,7      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 26   unused */ \
        ,{ PORTB        ,6      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 27   unused */ \
        ,{ PORTB        ,5      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 28   unused */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 29   VCC */ \
        ,{ PORTB        ,4      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 30   unused */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 31   VSS */ \
        ,{ PORTB        ,3      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 32   unused */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 33   DBG_TX */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 34   DBG_RX */ \
        ,{ PORTB        ,0      ,OUTPUT_PUSHPULL    ,0                    ,0          ,0                               ,0                          ,0  }       /* 35   DOS */ \
        ,{ PORTA        ,5      ,OUTPUT_PUSHPULL    ,(uint8)TIMER1        ,0          ,(uint8)TIMER_CHANNEL0           ,0                          ,0  }       /* 36   TURB_PWM */ \
        ,{ PORTA        ,4      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 37   unused */ \
        ,{ PORTA        ,3      ,INPUT_FLOAT        ,(uint8)TIMER2        ,0          ,(uint8)TIMER_CHANNEL0           ,0                          ,0  }       /* 38   FLOW_METER */ \
        ,{ PORTA        ,2      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 39   unused */ \
        ,{ PORTA        ,1      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 40   unused */ \
        ,{ PORTA        ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 41   unused */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 42   VCC */ \
        ,{ PORT9        ,6      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 43   unused */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 44   VSS */ \
        ,{ PORT9        ,5      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 45   unused */ \
        ,{ PORT9        ,4      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 46   FLOAT_SWITCH_SIG_LEAK_PAN_SIG */ \
        ,{ PORT9        ,3      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 47   unused */ \
        ,{ PORT9        ,2      ,OUTPUT_PUSHPULL    ,0                    ,0          ,0                               ,0                          ,0  }       /* 48   WIN 12.7V SWITCHED */ \
        ,{ PORT9        ,1      ,OUTPUT_PUSHPULL    ,0                    ,0          ,0                               ,0                          ,0  }       /* 49   RA_EMPTY_MSA_SENS_DRV */ \
        ,{ PORT9        ,0      ,OUTPUT_PUSHPULL    ,0                    ,0          ,0                               ,0                          ,0  }       /* 50   DIV_CLSA_SALT_SENS_VCC */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 51   LIN_W */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 52   LIN_V */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 53   LIN_U */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 54   HIN_W */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 55   HIN_V */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 56   HIN_U */ \
        ,{ PORT7        ,0      ,OUTPUT_PUSHPULL    ,0                    ,0          ,0                               ,0                          ,0  }       /* 57   DRAIN */ \
        ,{ PORT3        ,3      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 58   unused */ \
        ,{ PORT3        ,2      ,OUTPUT_PUSHPULL    ,0                    ,0          ,0                               ,0                          ,0  }       /* 59   HW_TIMER_DRIVE */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 60   VCC */ \
        ,{ PORT3        ,1      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 61   unused */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 62   VSS */ \
        ,{ PORT3        ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 63   unused */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 64   MOTOR SW FB */ \
        ,{ PORT2        ,3      ,OUTPUT_PUSHPULL    ,0                    ,0          ,0                               ,0                          ,0  }       /* 65   MCU_EN */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 66   MOTOR_SW */ \
        ,{ PORT2        ,1      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 67   unused */ \
        ,{ PORT2        ,0      ,INPUT_ANALOG       ,(uint8)ATOD_CH20     ,0          ,(uint8)ATOD_RESOLUTION_10BITS   ,0                          ,0  }       /* 68   HW_TIMER_SENSE */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 69   IPM_TEMP_SENS */ \
        ,{ PORT6        ,4      ,INPUT_ANALOG		,(uint8)ATOD_CH12     ,0          ,(uint8)ATOD_RESOLUTION_10BITS   ,0                          ,0  }       /* 70   LVD */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 71   AVCC2 */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 72   VREF */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 73   AVSS2 */ \
        ,{ PORT6        ,3      ,INPUT_ANALOG       ,(uint8)ATOD_CH11     ,0          ,(uint8)ATOD_RESOLUTION_10BITS   ,0                          ,0  }       /* 74   DRAIN_I_SENSE */ \
        ,{ PORT6        ,2      ,INPUT_ANALOG       ,(uint8)ATOD_CH10     ,0          ,(uint8)ATOD_RESOLUTION_10BITS   ,0                          ,0  }       /* 75   HEATER_FB */ \
        ,{ PORT6        ,1      ,INPUT_ANALOG       ,(uint8)ATOD_CH9      ,0          ,(uint8)ATOD_RESOLUTION_10BITS   ,0                          ,0  }       /* 76   V_DIAGNOSTIC */ \
        ,{ PORT6        ,0      ,INPUT_ANALOG       ,(uint8)ATOD_CH8      ,0          ,(uint8)ATOD_RESOLUTION_10BITS   ,0                          ,0  }       /* 77   DC_FAN_I_SENS */ \
        ,{ PORT5        ,5      ,INPUT_ANALOG       ,(uint8)ATOD_CH19     ,0          ,(uint8)ATOD_RESOLUTION_10BITS   ,0                          ,0  }       /* 78   I_DIAGNOSTIC */ \
        ,{ PORT5        ,4      ,INPUT_ANALOG       ,(uint8)ATOD_CH18     ,0          ,(uint8)ATOD_RESOLUTION_10BITS   ,0                          ,0  }       /* 79   CLSA_SALT_LOW_SIG */ \
        ,{ PORT5        ,3      ,INPUT_ANALOG       ,(uint8)ATOD_CH17     ,0          ,(uint8)ATOD_RESOLUTION_10BITS   ,0                          ,0  }       /* 80   RA_EMPTY_SIG */ \
        ,{ PORT5        ,2      ,INPUT_ANALOG       ,(uint8)ATOD_CH16     ,0          ,(uint8)ATOD_RESOLUTION_10BITS   ,0                          ,0  }       /* 81   OPT_SIG */ \
        ,{ PORT5        ,1      ,INPUT_ANALOG       ,(uint8)ATOD_CH15     ,0          ,(uint8)ATOD_RESOLUTION_10BITS   ,0                          ,0  }       /* 82   HEATER CURRENT */ \
        ,{ PORT5        ,0      ,INPUT_ANALOG       ,(uint8)ATOD_CH14     ,0          ,(uint8)ATOD_RESOLUTION_10BITS   ,0                          ,0  }       /* 83   NTC1 */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 84   HVDC_BUS_SENSE */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 85   I_PHASE_U */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 86   I_PHASE_V */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 87   I_PHASE_W */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 88   unused */ \
        ,{ PORT4        ,2      ,INPUT_ANALOG       ,(uint8)ATOD_CH2      ,0          ,(uint8)ATOD_RESOLUTION_10BITS   ,0                          ,0  }       /* 89   DOOR_SWITCH AN */ \
        ,{ PORT_NULL  	,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 90   unused */ \
        ,{ PORT4    	,0      ,INPUT_ANALOG       ,(uint8)ATOD_CH0      ,0          ,(uint8)ATOD_RESOLUTION_10BITS   ,0                          ,0  }       /* 91   DIVERTER_FBK */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 92   AVCC1 */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 93   AVCC0 */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 94   AVSS0 */ \
        ,{ PORT_NULL    ,0      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 95   AVSS1 */ \
        ,{ PORT8        ,2      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 96   unused */ \
        ,{ PORT8        ,1      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 97   unused */ \
        ,{ PORT8        ,0      ,OUTPUT_PUSHPULL    ,0                    ,0          ,0                               ,0                          ,0  }       /* 98   HEATER_N */ \
        ,{ PORT1        ,1      ,INPUT_FLOAT        ,0                    ,0          ,0                               ,0                          ,0  }       /* 99   unused */ \
        ,{ PORT1        ,0      ,OUTPUT_PUSHPULL    ,0                    ,0          ,0                               ,0                          ,0  }       /* 100   HEATER_L */ \
    }

#endif // VIRTUALPIN_PRV_H_
