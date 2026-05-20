/**
 *  @file       
 *
 *  @brief      Provides macros for populating the VIRTUALPIN_LIST.
 *
 *  @copyright  Copyright 2017-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef SOURCE_PROJECTSPECIFIC_HBL_CONFIG_VIRTUALPINLISTDEFS_H_
#define SOURCE_PROJECTSPECIFIC_HBL_CONFIG_VIRTUALPINLISTDEFS_H_

#include "SystemConfig.h"
#include "Gpio.h"

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================

/**********************************************************************************************************************
    Macros for defining HBL LLIs.
**********************************************************************************************************************/

#if (HBL_LLI_NUM_ANALOG > 0)

    #include "Atod.h"

    /*
     *  Macro parameters define the project specific parameters for a Low Level Input AnalogLLI module.
     */
    #define ANALOG_LLI(port, pin, atod_channel_def, atod_resolution) \
    { \
        /*                  |         lli specific          */ \
        /* VIRTUALPIN_TYPE  |                               */ \
        /*------------------|-------------------------------*/ \
        /* port             |                               */   port \
        /* pin              |                               */  ,pin \
        /* pin_config       |                               */  ,INPUT_ANALOG \
        /* device           |   ATOD_CHANNEL_DEF            */  ,(uint8)atod_channel_def \
        /* pin_remap        |                               */  ,0 \
        /* param0           |   ATOD_CHANNEL_RESOLUTION_DEF */  ,(uint8)atod_resolution \
        /* param1           |                               */  ,0 \
        /* param2           |                               */  ,0 \
    }

#endif


#if (HBL_LLI_NUM_DIGITAL > 0)

    /*
     *  Macro parameters define the project specific parameters for an LLI DigitalLLI module.
     */
    #define DIGITAL_LLI(port, pin, gpio_pin_mode) \
    { \
        /* VIRTUALPIN_TYPE  */ \
        /* port             */   port \
        /* pin              */  ,pin \
        /* pin_config       */  ,gpio_pin_mode \
        /* device           */  ,0 \
        /* pin_remap        */  ,0 \
        /* param0           */  ,0 \
        /* param1           */  ,0 \
        /* param2           */  ,0 \
    }

#endif



#if (HBL_LLI_NUM_FEEDBACK > 0 )

    /*
     *  Macro parameters define the project specific parameters for an LLI FeedbackLLI module.
     */
    #define FEEDBACK_LLI(port, pin, gpio_pin_mode) \
    { \
        /* VIRTUALPIN_TYPE  */ \
        /* port             */   port \
        /* pin              */  ,pin \
        /* pin_config       */  ,gpio_pin_mode \
        /* device           */  ,0 \
        /* pin_remap        */  ,0 \
        /* param0           */  ,0 \
        /* param1           */  ,0 \
        /* param2           */  ,0 \
    }

#endif



#if (HBL_LLI_NUM_INPUTCAPTURE > 0)

    #include "Timer.h"

    /*
     *  Macro parameters define the project specific parameters for a Low Level Input InputCaptureLLI module.
     */
    #define INPUT_CAPTURE_LLI(port, pin, timer, channel) \
    { \
        /*                  |       lli specific            */ \
        /* VIRTUALPIN_TYPE  |   TIMER_PARAMETER_TYPE        */ \
        /*------------------|-------------------------------*/ \
        /* port             |                               */   port \
        /* pin              |                               */  ,pin \
        /* pin_config       |   not used                    */  ,PIN_TYPE_NUM  \
        /* device           |   TIMER_TYPE          Timer   */  ,(uint8)timer \
        /* pin_remap        |                               */  ,0 \
        /* param0           |   TIMER_CHANNEL_TYPE  Channel */  ,(uint8)channel \
        /* param1           |                               */  ,0 \
        /* param2           |                               */  ,0 \
    }

#endif


/**********************************************************************************************************************
    Macros for defining HBL Pilots.
**********************************************************************************************************************/


#if (HBL_PILOT_NUM_CHARGEPUMP > 0)

    /*
     *  Macro parameters define the project specific parameters for a Pilot ChargePumpPilot module.
     */
    #define CHARGEPUMP_PILOT(port, pin) \
    { \
        /* VIRTUALPIN_TYPE  */ \
        /* port             */   port \
        /* pin              */  ,pin \
        /* pin_config       */  ,OUTPUT_PUSHPULL \
        /* device           */  ,0 \
        /* pin_remap        */  ,0 \
        /* param0           */  ,0 \
        /* param1           */  ,0 \
        /* param2           */  ,0 \
    }

#endif



#if (HBL_PILOT_NUM_DIGITALOUTPUT > 0)

    /*
     *  Macro parameters define the project specific parameters for a Pilot DigitalOutputPilot module.
     */
    #define DIGITAL_OUTPUT_PILOT(port, pin, gpio_pin_mode) \
    { \
        /* VIRTUALPIN_TYPE  */ \
        /* port             */   port \
        /* pin              */  ,pin \
        /* pin_config       */  ,gpio_pin_mode \
        /* device           */  ,0 \
        /* pin_remap        */  ,0 \
        /* param0           */  ,0 \
        /* param1           */  ,0 \
        /* param2           */  ,0 \
    }

#endif


/**********************************************************************************************************************
    Macros for defining HMI signals.
**********************************************************************************************************************/


#if (SYSTEM_HMI_HANDLING == ENABLED)

    /*
     *  Use to configure pins that are
     */
    #define HMI_ENCODER_PIN(hmi_virtual_pin_number) \
    { \
        /*                  |       HMI specific            */ \
        /* VIRTUALPIN_TYPE  |                               */ \
        /*------------------|-------------------------------*/ \
        /* port             |                               */   PORT_NULL \
        /* pin              |                               */  ,0 \
        /* pin_config       |                               */  ,PIN_TYPE_NUM \
        /* device           |                               */  ,0 \
        /* pin_remap        |                               */  ,0 \
        /* param0           | ViewMgr buffer index          */  ,hmi_virtual_pin_number \
        /* param1           |                               */  ,0 \
        /* param2           |                               */  ,0 \
    }

#endif


/**********************************************************************************************************************
    Other Macros.
**********************************************************************************************************************/



#if (HBL_ZC_FEATURE == ENABLED)

    #include "ExtInterrupt.h"
    #include "Timer.h"

    /*
     *  Use the Zero Cross pin input
     */
    #define ACU_ZERO_CROSS(port, pin, gpio_pin_mode, ext_int_chnl, timer_type, timer_channel) \
    { \
        /*                  |       ZeroCross specific      */ \
        /* VIRTUALPIN_TYPE  |                               */ \
        /*------------------|-------------------------------*/ \
        /* port             |                               */   port \
        /* pin              |                               */  ,pin \
        /* pin_config       |                               */  ,gpio_pin_mode \
        /* device           |   EXTINT_CHNL_TYPE            */  ,(uint8)ext_int_chnl \
        /* pin_remap        |                               */  ,0 \
        /* param0           |   TIMER_TYPE          Timer   */  ,(uint8)timer_type \
        /* param1           |   TIMER_CHANNEL_TYPE  Channel */  ,(uint8)timer_channel \
        /* param2           |                               */  ,0 \
    }

#endif


/*
 *  Use to configure pins that should not be configured, only listed for reference.
 */
#define DO_NOT_CONFIGURE_PIN() \
{ \
    /* VIRTUALPIN_TYPE  */ \
    /* port             */   PORT_NULL \
    /* pin              */  ,0 \
    /* pin_config       */  ,PIN_TYPE_NUM \
    /* device           */  ,0 \
    /* pin_remap        */  ,0 \
    /* param0           */  ,0 \
    /* param1           */  ,0 \
    /* param2           */  ,0 \
}


/*
 *  Used to configure unused io pins.
 */
#define UNUSED_IO(port, pin) \
{ \
    /* VIRTUALPIN_TYPE  */ \
    /* port             */   port \
    /* pin              */  ,pin \
    /* pin_config       */  ,OUTPUT_PUSHPULL \
    /* device           */  ,0 \
    /* pin_remap        */  ,0 \
    /* param0           */  ,0 \
    /* param1           */  ,0 \
    /* param2           */  ,0 \
}


#endif // SOURCE_PROJECTSPECIFIC_HBL_CONFIG_VIRTUALPINLISTDEFS_H_


