/**
 *  @file       TriacFeedbackLLI.c
 *
 *  @brief      Module for TriacFeedbackLLI reading - detects a Nominal/Double grid frequency or a Digital level
 *
 *  @details    This module track an input and decode it as level (Low or High) or frequency (grid frequency or its double).
 *
 *              In order to detect a frequency two event must be measured without additional spurious event.
 *              After this, the module is capable of rejecting an arbitrary number of spurious event.
 *
 *              The read of the level at the end of this time window is performed via a simple read.
 *
 *              Macro used to configure the module:
 *
 *               SRTRIACFEEDBACKLLI_NUM_MAX_INVALID_IC_SAMPLE:
 *                  (Default 2) number of spurious event that the module suppress before unlock from current locked frequency
 *
 *
 *  Note-       If SRTRIACFEEDBACKLLI_NUM_MAX_INVALID_IC_SAMPLE is too high the module can have problem detecting double frequency when
 *              it is locked to standard grid frequency.
 *
 *  @copyright  Copyright 2019 Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "TriacFeedbackLLI.h"

#if (HBL_LLI_NUM_TRIACFEEDBACK > 0)
#include "VirtualPin.h"
#include "Gpio.h"
#include "string.h"
//#include "Log.h"

//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------


//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
#ifndef TRIACFEEDBACKLLI_NUM_MAX_INVALID_IC_SAMPLE                // # of samples
    #define TRIACFEEDBACKLLI_NUM_MAX_INVALID_IC_SAMPLE            (2)
#endif

// Minimum frequency allowed
#ifndef ZC_ALLOWED_MIN_FREQUENCY
#define ZC_ALLOWED_MIN_FREQUENCY        45
#endif

// Maximum frequency allowed
#ifndef ZC_ALLOWED_MAX_FREQUENCY
#define ZC_ALLOWED_MAX_FREQUENCY        65
#endif

#define TIME_USEC_IN_ONE_MSEC                            (1000)

#define MINIMUM_DURATION_ALLOWED            (TIME_USEC_IN_ONE_MSEC / ZC_ALLOWED_MAX_FREQUENCY)
#define MAXIMUM_DURATION_ALLOWED            ((TIME_USEC_IN_ONE_MSEC / ZC_ALLOWED_MIN_FREQUENCY) +1)

typedef enum TRIAC_FEEDBACK_LLI_STATE_ENUM
{
    TRIAC_FB_LLI_INIT = 0,
    TRIAC_FB_LLI_WAIT_4_IC,
    TRIAC_IC_DET_NOT_ACK,
    TRIAC_IC_DET_OK_ACK,
    TRIAC_UNKNOWN_FREQ_DET_NOT_ACK,
    TRIAC_UNKNOWN_FREQ_DET_OK_ACK,
}TRIAC_FEEDBACK_LLI_STATE_TYPE;

typedef enum TRIAC_FEEDBACK_LLI_GRID_TRACK_ENUM
{
    GRID_TRACK_FREQ_UNKNOWN_NO_EVENT = 0,
    GRID_TRACK_FREQ_UNKNOWN_1ST_EVENT,
    GRID_TRACK_FREQ_NOMINAL,
    GRID_TRACK_FREQ_DOUBLE,
}TRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE;

typedef enum TRIAC_FEEDBACK_LLI_GRID_OUTPUT_TYPE_ENUM
{
    GRID_FREQ_DET_UNKNOWN = 0,
    GRID_FREQ_DET_NOMINAL,
    GRID_FREQ_DET_DOUBLE,
}TRIAC_FEEDBACK_LLI_GRID_OUTPUT_TYPE_TYPE;

PACKED typedef union
{
    uint8 byte[2];
    struct
    {
        // Byte 0
        uint8 Nun_Read       : 3;
        uint8 Unused01       : 4;
        uint8 Automatic_Read : 1;

        // Byte 1
        uint8 Unused02       : 5;
        uint8 Pull_Up        : 1;
        uint8 Unused03       : 1;
        uint8 Inverted       : 1;
    } field;
} TRIACFEEDBACKLLI_PARAMETERS_TYPE;


PACKED typedef struct
{
    TRIACFEEDBACK_PUBLIC_TYPE Public_Data;
    TRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE Private_Freq_Tracking;
    TRIAC_FEEDBACK_LLI_GRID_OUTPUT_TYPE_TYPE Freq_Detected;
    uint16 Private_Gpio_Data;
    uint8 Private_IC_Cumulated_Duration;
    uint8 Private_Valid_Freq_Count;
    uint8 Private_Invalid_Freq_Count;
    uint8 Private_High_Count;
    uint8 Private_Low_Count;
    TRIAC_FEEDBACK_LLI_STATE_TYPE status;
}TRIACFEEDBACK_DATA_TYPE;

static TRIACFEEDBACK_DATA_TYPE TriacFeedbackLLI_Data[HBL_LLI_NUM_TRIACFEEDBACK];
static uint8 TriacFeedbackLLI_Allocation;

//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------

static BOOL_TYPE CheckICSample(uint8 index, uint32 duration, TRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE * grid_freq);
static void SetOutputAsLevel(uint8 pinval, uint8 index);
static void SetOutputAsFrequency(TRIAC_FEEDBACK_LLI_GRID_OUTPUT_TYPE_TYPE freq_value, uint8 index);
static TRIAC_FEEDBACK_LLI_GRID_OUTPUT_TYPE_TYPE DecodeDetectedFrequency(TRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE freq_value);

//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================


//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief      It Initializes the module TriacFeedbackLLI and its variables
 */
void TriacFeedbackLLI__Initialize(void)
{
    memset(&TriacFeedbackLLI_Data,0,sizeof(TriacFeedbackLLI_Data));
    TriacFeedbackLLI_Allocation = 0;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief   Checks if there is free space and reserve a new instance
 * @return  index of TriacFeedbackLLI instance, 0xFF if all HBL_LLI_NUM_TRIACFEEDBACK are already allocated
 */
uint8 TriacFeedbackLLI__Allocate(void)
{
    uint8 retval;

    retval = 0xFF;

    if (TriacFeedbackLLI_Allocation < HBL_LLI_NUM_TRIACFEEDBACK)
    {
        retval = TriacFeedbackLLI_Allocation;
        TriacFeedbackLLI_Allocation++;

    }
    return (retval);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief      Initializes a new instance of TriacFeedbackLLI
 * @param   input     pointer to HBL_LLI_TYPE structure reserved for that instance
 * @return  PASS if initialize succeed, FAIL if there were any error
 */
PASS_FAIL_TYPE TriacFeedbackLLI__InitializeInstance(HBL_LLI_TYPE * input)
{
    PASS_FAIL_TYPE ret_status = FAIL;
    uint8 virtual_pin;


    if (input->Data_Index < TriacFeedbackLLI_Allocation)
    {
        TRIACFEEDBACK_DATA_TYPE *data = &TriacFeedbackLLI_Data[input->Data_Index];
        virtual_pin = input->Pin_Ptr[0];
		Gpio__PinConfig(VIRTUALPIN_TABLE[virtual_pin].port, VIRTUALPIN_TABLE[virtual_pin].pin, INPUT_FLOAT);

        data->status = TRIAC_FB_LLI_INIT;
        data->Freq_Detected = GRID_FREQ_DET_UNKNOWN;
        data->Private_Freq_Tracking = GRID_TRACK_FREQ_UNKNOWN_NO_EVENT;
        data->Private_IC_Cumulated_Duration = 0;
        data->Private_High_Count = 0;
        data->Private_Low_Count = 0;
        data->Private_Valid_Freq_Count = 0;
        data->Private_Invalid_Freq_Count = 0;
        data->status = TRIAC_FB_LLI_WAIT_4_IC;


        ret_status =  PASS;

    }

    return (ret_status);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Provides current TriacFeedbackLLI value
 * @param   input     pointer to HBL_LLI_TYPE structure reserved for that instance
 * @return  Pointer to LLI Data structure (Public_Data.Output) or NULL if input points to an invalid item
 */
void * TriacFeedbackLLI__Get(HBL_LLI_TYPE * input)
{
    if (input->Data_Index < TriacFeedbackLLI_Allocation)
    {
        return ((void *)&TriacFeedbackLLI_Data[input->Data_Index].Public_Data.Output);
    }
    else
    {
        return (NULL);
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief   Process function to read on Asynch Process (5ms) - it detects High or Low values if no Frequency event occurs and updates LLI
 * @param input     pointer to HBL_LLI_TYPE structure instance
 * @return  TRUE if a new sample is ready, FALSE otherwise
 */
BOOL_TYPE TriacFeedbackLLI__AsynchProcess(HBL_LLI_TYPE * input)
{
    BOOL_TYPE update_level = FALSE;
	BOOL_TYPE ret_status = FALSE;
    BOOL_TYPE pinval = FALSE;


    if (input->Data_Index < TriacFeedbackLLI_Allocation)
    {
        TRIACFEEDBACK_DATA_TYPE *data = &TriacFeedbackLLI_Data[input->Data_Index];
        uint8 virtual_pin = input->Pin_Ptr[0];

        if (data->status == TRIAC_IC_DET_NOT_ACK)
        {
            // Set output as frequency
            SetOutputAsFrequency(TriacFeedbackLLI_Data[input->Data_Index].Freq_Detected,input->Data_Index);
            data->status = TRIAC_FB_LLI_WAIT_4_IC;
            ret_status = TRUE;
        }
        else
        {
	        // Double samples to compensate IC timing (around quad of asynch reading)
            uint8 n_read_expanded = 1 << (((TRIACFEEDBACKLLI_PARAMETERS_TYPE *)input->Parameter_Ptr.Data)->field.Nun_Read + 2);       //lint !e927 Suppress Info: cast from pointer to pointer [MISRA 2004 Rule 11.4]

            // Read pin value
            pinval = Gpio__PinRead(VIRTUALPIN_TABLE[virtual_pin].port, VIRTUALPIN_TABLE[virtual_pin].pin);

            if (((TRIACFEEDBACKLLI_PARAMETERS_TYPE *)input->Parameter_Ptr.Data)->field.Inverted)        //lint !e927 Suppress Info: cast from pointer to pointer [MISRA 2004 Rule 11.4]
            {
                pinval = TRUE == pinval ? FALSE : TRUE;
            }

            if (pinval == TRUE)
            {
                data->Private_High_Count++;
                if (data->Private_High_Count >= TRIACFEEDBACKLLI_NUM_MAX_INVALID_IC_SAMPLE)
                {
                    data->Private_Low_Count = 0;

                }

                if (data->Private_High_Count >= n_read_expanded)
                {
                    update_level = TRUE;
                }
            }
            else
            {
                data->Private_Low_Count++;
                if (data->Private_Low_Count >= TRIACFEEDBACKLLI_NUM_MAX_INVALID_IC_SAMPLE)
                {
                    data->Private_High_Count = 0;
                }

                if (data->Private_Low_Count >= n_read_expanded)
                {
                    update_level = TRUE;
                }
            }

        }

        if (update_level == TRUE)
        {
            // Set as level output
            data->Freq_Detected = GRID_FREQ_DET_UNKNOWN;
            data->Private_Freq_Tracking = GRID_TRACK_FREQ_UNKNOWN_NO_EVENT;
            data->Private_Valid_Freq_Count = 0;
            data->Private_IC_Cumulated_Duration = 0;
            data->Private_High_Count = 0;
            data->Private_Low_Count = 0;
            data->status = TRIAC_FB_LLI_WAIT_4_IC;

            //Set output as level
            SetOutputAsLevel(pinval, input->Data_Index);

            ret_status = TRUE;
        }
    }

    return(ret_status);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief   Process function to read on 1 ms Process - it detects if a Frequency event (Nominal / Double) occurs
 * @param input     pointer to HBL_LLI_TYPE structure instance
 * @return  FALSE because LLI update will be performed on Asynch process only
 */
BOOL_TYPE TriacFeedbackLLI__OneMsProcess(HBL_LLI_TYPE * input)
{

    if (input->Data_Index < TriacFeedbackLLI_Allocation)
    {
        uint8 virtual_pin = input->Pin_Ptr[0];
        BOOL_TYPE pin_value =  Gpio__PinRead(VIRTUALPIN_TABLE[virtual_pin].port,VIRTUALPIN_TABLE[virtual_pin].pin);
        TRIACFEEDBACK_DATA_TYPE *data = &TriacFeedbackLLI_Data[input->Data_Index];

        data->Private_Gpio_Data <<= 1;
		data->Private_Gpio_Data |= ((uint8)pin_value & 0x01);
        if(data->Private_IC_Cumulated_Duration < (2*MAXIMUM_DURATION_ALLOWED))
		{
		    data->Private_IC_Cumulated_Duration++;
		}

        if ( ((data->Private_Gpio_Data & 0x0F) == 0x0C) ||     // Check if a rising edge event occur with 2ms debounce (2 OFF - 2 ON)
            ((data->Private_Gpio_Data & 0x3F) == 0x04) ||      // Check if a single ON sample with 3+2ms debounce (3 OFF, 1 ON, 3 OFF)
            ((data->Private_Gpio_Data & 0x3F) == 0x3B))        // Check if a single OFF sample with 3+2ms debounce (3 ON, 1 OFF, 3 ON)
        {
            // Check if the recv event is acceptable
            if (CheckICSample(input->Data_Index, data->Private_IC_Cumulated_Duration, &data->Private_Freq_Tracking) == TRUE)
            {
                uint8 n_read_expanded = 1 << (((TRIACFEEDBACKLLI_PARAMETERS_TYPE *)input->Parameter_Ptr.Data)->field.Nun_Read);       //lint !e927 Suppress Info: cast from pointer to pointer [MISRA 2004 Rule 11.4]
                // OK
                data->Private_Valid_Freq_Count++;
                data->Private_IC_Cumulated_Duration = 0;
                data->Private_High_Count = 0;
                data->Private_Low_Count = 0;

                if (data->Private_Valid_Freq_Count >= n_read_expanded )
                {
                    data->Private_Invalid_Freq_Count = 0;
                    data->Private_Valid_Freq_Count = 0;
                    data->status = TRIAC_IC_DET_NOT_ACK;
                    data->Freq_Detected = DecodeDetectedFrequency(data->Private_Freq_Tracking);
                }
            }
            else // (CheckICSample(input->Data_Index, captured_duration, &TriacFeedbackLLI_Data[input->Data_Index].Private_Freq_Tracking) == TRUE)
            {
                // NOK
                data->Private_Invalid_Freq_Count ++;

                if (data->Private_Invalid_Freq_Count >= TRIACFEEDBACKLLI_NUM_MAX_INVALID_IC_SAMPLE)
                {
                    // Too many invalid event. Restart calculation

                    data->Private_Invalid_Freq_Count = 0;
                    data->Private_Valid_Freq_Count = 0;

                    data->status = TRIAC_FB_LLI_INIT;
                    data->Private_Freq_Tracking = GRID_TRACK_FREQ_UNKNOWN_NO_EVENT;
                }
            }
		}
    }

    return(FALSE);
}

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================


/**
 *  @brief      Check the timing for the current IC Sample
 */
static BOOL_TYPE CheckICSample(uint8 index, uint32 duration, TRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE * grid_freq)
{
    BOOL_TYPE Ret_Value = FALSE;

    switch (*grid_freq)
    {
        case GRID_TRACK_FREQ_UNKNOWN_NO_EVENT:
        {
            *grid_freq = (TRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE) GRID_TRACK_FREQ_UNKNOWN_1ST_EVENT;
            Ret_Value = TRUE;

            break;
        }
        case GRID_TRACK_FREQ_UNKNOWN_1ST_EVENT:
        {
            // Unknown frequency. Check grid frequency and its double.

            // Check grid frequency
            if ((duration >= MINIMUM_DURATION_ALLOWED) && (duration <= MAXIMUM_DURATION_ALLOWED))
            {
                *grid_freq = (TRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE) GRID_TRACK_FREQ_NOMINAL;
                Ret_Value = TRUE;
            }

            // Check the double grid frequency
            if (duration >= (MINIMUM_DURATION_ALLOWED/2) && (duration <= (MAXIMUM_DURATION_ALLOWED/2)))
            {
                *grid_freq = (TRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE) GRID_TRACK_FREQ_DOUBLE;
                Ret_Value = TRUE;
            }

            break;
        }
        case GRID_TRACK_FREQ_NOMINAL:
        {
            // Check grid frequency
            if ((duration >= MINIMUM_DURATION_ALLOWED) && (duration <= MAXIMUM_DURATION_ALLOWED))
            {
                Ret_Value = TRUE;
            }

            break;
        }
        case GRID_TRACK_FREQ_DOUBLE:
        {
            // Check the double grid frequency
            if (duration >= (MINIMUM_DURATION_ALLOWED/2) && (duration <= (MAXIMUM_DURATION_ALLOWED/2)))
            {
                Ret_Value = TRUE;
            }

            break;
        }
        default:
        {
            TriacFeedbackLLI_Data[index].Private_Freq_Tracking = GRID_TRACK_FREQ_UNKNOWN_NO_EVENT;
            break;
        }
    }

    return (Ret_Value);

}

/**
 *  @brief      Set the output as level
 */
static void SetOutputAsLevel(uint8 pinval, uint8 index)
{
    if (pinval == FALSE)
    {
        TriacFeedbackLLI_Data[index].Public_Data.Output = TRIAC_FB_LLI_0_VALUE;
    }
    else
    {
        TriacFeedbackLLI_Data[index].Public_Data.Output = TRIAC_FB_LLI_1_VALUE;
    }
}


/**
 *  @brief      Set the output as frequency
 */
static void SetOutputAsFrequency(TRIAC_FEEDBACK_LLI_GRID_OUTPUT_TYPE_TYPE freq_value, uint8 index)
{
    switch (freq_value)
    {
        case GRID_FREQ_DET_NOMINAL:
        {
            TriacFeedbackLLI_Data[index].Public_Data.Output = TRIAC_FB_LLI_NOMINAL_GRID_FREQ;
            break;
        }
        case GRID_FREQ_DET_DOUBLE:
        {
            TriacFeedbackLLI_Data[index].Public_Data.Output = TRIAC_FB_LLI_DOUBLE_GRID_FREQ;
            break;
        }
        default:
        {
            TriacFeedbackLLI_Data[index].Public_Data.Output = TRIAC_UNKNOWN_UNKNOWN_VALUE;
            break;
        }
    }

}

/**
 *  @brief      Decode the detected frequency to the type exported from the module
 */
static TRIAC_FEEDBACK_LLI_GRID_OUTPUT_TYPE_TYPE DecodeDetectedFrequency(TRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE freq_value)
{
    TRIAC_FEEDBACK_LLI_GRID_OUTPUT_TYPE_TYPE Ret_Val;

    switch (freq_value)
    {
        case GRID_TRACK_FREQ_NOMINAL:
        {
            Ret_Val = GRID_FREQ_DET_NOMINAL;
            break;
        }
        case GRID_TRACK_FREQ_DOUBLE:
        {
            Ret_Val = GRID_FREQ_DET_DOUBLE;
            break;
        }
        default:
        {
            Ret_Val = GRID_FREQ_DET_UNKNOWN;
            break;
        }
    }

    return (Ret_Val);
}

#endif
