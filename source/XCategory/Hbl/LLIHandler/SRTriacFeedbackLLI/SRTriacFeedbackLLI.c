/**
 *  @file       SRTriacFeedbackLLI.c
 *
 *  @brief      Module for SRTriacFeedbackLLI reading - detects a Nominal/Double grid frequency or a Digital level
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
 *	@defgroup	CLASS_B
 *
 *  @copyright  Copyright 2019 Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "SRTriacFeedbackLLI.h"

#if (HBL_LLI_NUM_SRTRIACFEEDBACK > 0)
#include "VirtualPin.h"
#include "Gpio.h"
#include "Micro.h"
#include "SRData.h"
#include "SRException.h"
#include "SRTaskSequence.h"
//#include "Log.h"

//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------


//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
#ifndef SRTRIACFEEDBACKLLI_NUM_MAX_INVALID_IC_SAMPLE                // # of samples
    #define SRTRIACFEEDBACKLLI_NUM_MAX_INVALID_IC_SAMPLE            (2)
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

typedef enum SRTRIAC_FEEDBACK_LLI_STATE_ENUM
{
    TRIAC_FB_LLI_INIT = 0,
    TRIAC_FB_LLI_WAIT_4_IC,
    TRIAC_IC_DET_NOT_ACK,
}SRTRIAC_FEEDBACK_LLI_STATE_TYPE;

typedef enum SRTRIAC_FEEDBACK_LLI_GRID_TRACK_ENUM
{
    GRID_TRACK_FREQ_UNKNOWN_NO_EVENT = 0,
    GRID_TRACK_FREQ_UNKNOWN_1ST_EVENT,
    GRID_TRACK_FREQ_NOMINAL,
    GRID_TRACK_FREQ_DOUBLE,
}SRTRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE;

typedef enum SRTRIAC_FEEDBACK_LLI_GRID_OUTPUT_TYPE_ENUM
{
    GRID_FREQ_DET_UNKNOWN = 0,
    GRID_FREQ_DET_NOMINAL,
    GRID_FREQ_DET_DOUBLE,
}SRTRIAC_FEEDBACK_LLI_GRID_OUTPUT_TYPE_TYPE;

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
} SRTRIACFEEDBACKLLI_PARAMETERS_TYPE;


PACKED typedef struct
{
    SRTRIACFEEDBACK_PUBLIC_TYPE Public_Data;
    SRTRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE Private_Freq_Tracking;
    SRTRIAC_FEEDBACK_LLI_GRID_OUTPUT_TYPE_TYPE Freq_Detected;
    uint16 Private_Gpio_Data;
    uint8 Private_IC_Cumulated_Duration;
    uint8 Private_Valid_Freq_Count;
    uint8 Private_Invalid_Freq_Count;
    uint8 Private_High_Count;
    uint8 Private_Low_Count;
    SRTRIAC_FEEDBACK_LLI_STATE_TYPE State;
    GPIO_PIN_MODE_TYPE Pin_type;
}SRTRIACFEEDBACK_DATA_TYPE;

static SRTRIACFEEDBACK_DATA_TYPE SRTriacFeedbackLLI_Data[HBL_LLI_NUM_SRTRIACFEEDBACK];
static uint8 SRTriacFeedbackLLI_Allocation;
static SRTRIACFEEDBACK_DATA_TYPE N_SRTriacFeedbackLLI_Data[HBL_LLI_NUM_SRTRIACFEEDBACK];
static uint8 N_SRTriacFeedbackLLI_Allocation;

//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------

static SRTRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE CheckICSample(uint32 duration, SRTRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE grid_freq);
static SRTRIAC_FEEDBACK_LLI_OUTPUT_TYPE GetOutputLevel(uint8 pinval);
static SRTRIAC_FEEDBACK_LLI_OUTPUT_TYPE GetFrequencyOutput(SRTRIAC_FEEDBACK_LLI_GRID_OUTPUT_TYPE_TYPE freq_value);
static SRTRIAC_FEEDBACK_LLI_GRID_OUTPUT_TYPE_TYPE DecodeDetectedFrequency(SRTRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE freq_value);

//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================


//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief      It Initializes the module SRTriacFeedbackLLI and its variables
 */
void SRTriacFeedbackLLI__Initialize(void)
{
	SRData__Fill(&SRTriacFeedbackLLI_Data, &N_SRTriacFeedbackLLI_Data, 0, sizeof(SRTriacFeedbackLLI_Data));
    SRData__UpdateByte(&SRTriacFeedbackLLI_Allocation, &N_SRTriacFeedbackLLI_Allocation, 0);
#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
	SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_INIT, SRTASKSEQUENCE_APPL_INIT_SRTRIACFEEDBACK_LLI);
#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief   Checks if there is free space and reserve a new instance
 * @return  index of SRTriacFeedbackLLI instance, 0xFF if all HBL_LLI_NUM_SRTRIACFEEDBACK are already allocated
 */
uint8 SRTriacFeedbackLLI__Allocate(void)
{
    uint8 retval;

    retval = 0xFF;

    if (SRData__CheckByte(&SRTriacFeedbackLLI_Allocation, &N_SRTriacFeedbackLLI_Allocation) == SRDATA_OK)
    {
        if (SRTriacFeedbackLLI_Allocation < HBL_LLI_NUM_SRTRIACFEEDBACK)
		{
			retval = SRTriacFeedbackLLI_Allocation;
			SRData__UpdateByte(&SRTriacFeedbackLLI_Allocation, &N_SRTriacFeedbackLLI_Allocation, SRTriacFeedbackLLI_Allocation+1);
		}
    }
    else
    {
		SRException__Queue(SREXCEPTION_HBL_DATA_NOT_CONSISTENT, 0, 0xFF);
    }
    return (retval);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief      Initializes a new instance of SRTriacFeedbackLLI
 * @param   input     pointer to HBL_LLI_TYPE structure reserved for that instance
 * @return  PASS if initialize succeed, FAIL if there were any error
 */
PASS_FAIL_TYPE SRTriacFeedbackLLI__InitializeInstance(HBL_LLI_TYPE * input)
{
    PASS_FAIL_TYPE ret_status = FAIL;

    if ((SRData__CheckByte(&SRTriacFeedbackLLI_Allocation, &N_SRTriacFeedbackLLI_Allocation) == SRDATA_OK) &&
        (input->Data_Index < SRTriacFeedbackLLI_Allocation))
    {
        SRTRIACFEEDBACK_DATA_TYPE *data = &SRTriacFeedbackLLI_Data[input->Data_Index];
        SRTRIACFEEDBACK_DATA_TYPE *n_data = &N_SRTriacFeedbackLLI_Data[input->Data_Index];

        if (SRDATA_OK == SRData__CheckArrayNonBlocking(data, n_data, sizeof(SRTriacFeedbackLLI_Data[0])))
        {
            GPIO_PIN_MODE_TYPE type = INPUT_FLOAT;
            uint8 virtual_pin = input->Pin_Ptr[0];

            Gpio__PinConfig(VIRTUALPIN_TABLE[virtual_pin].port, VIRTUALPIN_TABLE[virtual_pin].pin, type);

            SRData__UpdateByte((void *) &data->State, (void *) &n_data->State, TRIAC_FB_LLI_INIT);
            SRData__UpdateByte((void *) &data->Freq_Detected, (void *) &n_data->Freq_Detected, GRID_FREQ_DET_UNKNOWN);
            SRData__UpdateByte((void *) &data->Private_Freq_Tracking, (void *) &n_data->Private_Freq_Tracking, GRID_TRACK_FREQ_UNKNOWN_NO_EVENT);

            SRData__UpdateByte(&data->Private_IC_Cumulated_Duration, &n_data->Private_IC_Cumulated_Duration, 0);

            SRData__UpdateByte(&data->Private_High_Count, &n_data->Private_High_Count, 0);
            SRData__UpdateByte(&data->Private_Low_Count, &n_data->Private_Low_Count, 0);
            SRData__UpdateByte(&data->Private_Valid_Freq_Count, &n_data->Private_Valid_Freq_Count, 0);
            SRData__UpdateByte(&data->Private_Invalid_Freq_Count, &n_data->Private_Invalid_Freq_Count, 0);

            SRData__UpdateByte((void *) &data->Pin_type, (void *) &n_data->Pin_type , type);
            SRData__UpdateByte((void *)&data->State, (void *)&n_data->State, TRIAC_FB_LLI_WAIT_4_IC);

            if(Gpio__CheckConfig(VIRTUALPIN_TABLE[virtual_pin].port,VIRTUALPIN_TABLE[virtual_pin].pin,data->Pin_type, FALSE) == TRUE)
            {
                ret_status = PASS;
            }
            else
            {
                ret_status = FAIL;
            }
        }
        else
        {
            SRException__Queue(SREXCEPTION_HBL_DATA_NOT_CONSISTENT, 0, 0xFF);
        }
    }
    else
    {
		SRException__Queue(SREXCEPTION_HBL_DATA_NOT_CONSISTENT, 0, 0xFF);
    }

    return (ret_status);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Provides current SRTriacFeedbackLLI value
 * @param   input     pointer to HBL_LLI_TYPE structure reserved for that instance
 * @return  Pointer to LLI Data structure (Public_Data.Output) or NULL if input points to an invalid item
 */
void * SRTriacFeedbackLLI__Get(HBL_LLI_TYPE * input)
{
    void *dataptr;

    dataptr = NULL;
    if (input->Data_Index < SRTriacFeedbackLLI_Allocation)
    {
    	dataptr = ((void *)&SRTriacFeedbackLLI_Data[input->Data_Index].Public_Data.Output);
    }

    return (dataptr);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief    Handler for SRTriacFeedbackLLI execution; this call (and sequence) checks SRTriacFeedbackLLI_Data and SRTriacFeedbackLLI_Allocation integrity
 * @detail
 */
void SRTriacFeedbackLLI__Handler(void)
{
	if ((SRData__CheckByte(&SRTriacFeedbackLLI_Allocation, &N_SRTriacFeedbackLLI_Allocation) == SRDATA_OK) == FALSE)
	{
		SRException__Queue(SREXCEPTION_HBL_DATA_NOT_CONSISTENT, 0, 0xFF);
	}
	else
	{
	    for (uint8 index = 0; index < HBL_LLI_NUM_SRTRIACFEEDBACK; index++)
		{
			if (SRDATA_OK != SRData__CheckArray(&SRTriacFeedbackLLI_Data[index], &N_SRTriacFeedbackLLI_Data[index], sizeof(SRTriacFeedbackLLI_Data[0]))) //lint !e928 Suppress Info: cast from pointer to pointer [MISRA 2004 Rule 11.4]
			{
				SRException__Queue(SREXCEPTION_HBL_DATA_NOT_CONSISTENT, 0, index);
				break;
			}
		}
	#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
	    SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_SRTRIACFEEDBACK_CHECKS);
	#endif
	}
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief   Process function to read on Asynch Process (5ms) - it detects High or Low values if no Frequency event occurs and updates LLI
 * @param input     pointer to HBL_LLI_TYPE structure instance
 * @return  TRUE if a new sample is ready, FALSE otherwise
 */
BOOL_TYPE SRTriacFeedbackLLI__AsynchProcess(HBL_LLI_TYPE * input)
{
    MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();
    BOOL_TYPE update_level = FALSE;
	BOOL_TYPE ret_status = FALSE;
    BOOL_TYPE pinval = FALSE;

    if (SRData__CheckByte(&SRTriacFeedbackLLI_Allocation, &N_SRTriacFeedbackLLI_Allocation) == SRDATA_OK)
    {
		if (input->Data_Index < SRTriacFeedbackLLI_Allocation)
		{
		    SRTRIACFEEDBACK_DATA_TYPE *data = &SRTriacFeedbackLLI_Data[input->Data_Index];
            SRTRIACFEEDBACK_DATA_TYPE *n_data = &N_SRTriacFeedbackLLI_Data[input->Data_Index];
            uint8 virtual_pin = input->Pin_Ptr[0];

            if (SRDATA_OK == SRData__CheckArray((void *) data, (void *) n_data, sizeof(SRTRIACFEEDBACK_DATA_TYPE)))
			{
			    MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
				if (data->State == TRIAC_IC_DET_NOT_ACK)
				{
					// Set output as frequency
                    SRData__UpdateByte((void *) &data->Public_Data.Output, (void *) &n_data->Public_Data.Output,
					    GetFrequencyOutput(data->Freq_Detected));
                    SRData__UpdateByte((void *) &data->State, (void *) &n_data->State , TRIAC_FB_LLI_WAIT_4_IC);
					ret_status = TRUE;
				}
				else
				{
				    // Double samples to compensate IC timing (around quad of asynch reading)
                    uint8 n_read_expanded = 1 << (((SRTRIACFEEDBACKLLI_PARAMETERS_TYPE *)input->Parameter_Ptr.Data)->field.Nun_Read + 2);       //lint !e927 Suppress Info: cast from pointer to pointer [MISRA 2004 Rule 11.4]

                    if(Gpio__CheckConfig(VIRTUALPIN_TABLE[virtual_pin].port,VIRTUALPIN_TABLE[virtual_pin].pin, data->Pin_type, FALSE) == FALSE)
                    {
                        SRException__Queue(SREXCEPTION_GPIO_CONFIGURATION_CORRUPTION, VIRTUALPIN_TABLE[virtual_pin].port,VIRTUALPIN_TABLE[virtual_pin].pin);
                    }

                    // Read pin value
                    pinval = Gpio__PinRead(VIRTUALPIN_TABLE[virtual_pin].port, VIRTUALPIN_TABLE[virtual_pin].pin);

                    if (((SRTRIACFEEDBACKLLI_PARAMETERS_TYPE *)input->Parameter_Ptr.Data)->field.Inverted)        //lint !e927 Suppress Info: cast from pointer to pointer [MISRA 2004 Rule 11.4]
                    {
                        pinval = TRUE == pinval ? FALSE : TRUE;
                    }

                    if (pinval == TRUE)
                    {
                        SRData__UpdateByte(&data->Private_High_Count, &n_data->Private_High_Count , data->Private_High_Count+1);
                        if (data->Private_High_Count >= SRTRIACFEEDBACKLLI_NUM_MAX_INVALID_IC_SAMPLE)
                        {
                            SRData__UpdateByte(&data->Private_Low_Count, &n_data->Private_Low_Count , 0);
                        }

                        if (data->Private_High_Count >= n_read_expanded)
                        {
                            update_level = TRUE;
                        }
                    }
                    else
                    {
                        SRData__UpdateByte(&data->Private_Low_Count, &n_data->Private_Low_Count , data->Private_Low_Count+1);
                        if (data->Private_Low_Count >= SRTRIACFEEDBACKLLI_NUM_MAX_INVALID_IC_SAMPLE)
                        {
                            SRData__UpdateByte(&data->Private_High_Count, &n_data->Private_High_Count , 0);
                        }

                        if (data->Private_Low_Count >= n_read_expanded)
                        {
                            update_level = TRUE;
                        }
                    }

				}

				if (update_level == TRUE)
				{
                    //Set output as level
		            SRData__UpdateByte((void *) &data->Freq_Detected, (void *) &n_data->Freq_Detected, GRID_FREQ_DET_UNKNOWN);
		            SRData__UpdateByte((void *) &data->Private_Freq_Tracking, (void *) &n_data->Private_Freq_Tracking, GRID_TRACK_FREQ_UNKNOWN_NO_EVENT);
					SRData__UpdateByte(&data->Private_IC_Cumulated_Duration, &n_data->Private_IC_Cumulated_Duration, 0);
		            SRData__UpdateByte(&data->Private_High_Count, &n_data->Private_High_Count, 0);
		            SRData__UpdateByte(&data->Private_Low_Count, &n_data->Private_Low_Count, 0);
		            SRData__UpdateByte(&data->Private_Valid_Freq_Count, &n_data->Private_Valid_Freq_Count, 0);
		            SRData__UpdateByte(&data->Private_Invalid_Freq_Count, &n_data->Private_Invalid_Freq_Count, 0);
		            SRData__UpdateByte((void *)&data->State, (void *)&n_data->State, TRIAC_FB_LLI_WAIT_4_IC);
		            SRData__UpdateByte((void *)&data->Public_Data.Output, (void *)&n_data->Public_Data.Output,
		                GetOutputLevel(pinval));
					ret_status = TRUE;
				}
				MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();
			}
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
BOOL_TYPE SRTriacFeedbackLLI__OneMsProcess(HBL_LLI_TYPE * input)
{
    if (input->Data_Index < SRTriacFeedbackLLI_Allocation)
    {
        SRTRIACFEEDBACK_DATA_TYPE *data = &SRTriacFeedbackLLI_Data[input->Data_Index];
        SRTRIACFEEDBACK_DATA_TYPE *n_data = &N_SRTriacFeedbackLLI_Data[input->Data_Index];

        if (SRDATA_OK == SRData__CheckShort((void *) &data->Private_Gpio_Data, (void *) &n_data->Private_Gpio_Data))
        {
            uint8 virtual_pin = input->Pin_Ptr[0];
            BOOL_TYPE pin_value = FALSE;

            uint16 gpio_buffer = data->Private_Gpio_Data;
            if(Gpio__CheckConfig(VIRTUALPIN_TABLE[virtual_pin].port,VIRTUALPIN_TABLE[virtual_pin].pin, data->Pin_type, FALSE) == TRUE)
            {
                pin_value = Gpio__PinRead(VIRTUALPIN_TABLE[virtual_pin].port,VIRTUALPIN_TABLE[virtual_pin].pin);
            }
            else
            {
                SRException__Queue(SREXCEPTION_GPIO_CONFIGURATION_CORRUPTION, VIRTUALPIN_TABLE[virtual_pin].port,VIRTUALPIN_TABLE[virtual_pin].pin);
            }

            if (((SRTRIACFEEDBACKLLI_PARAMETERS_TYPE *)input->Parameter_Ptr.Data)->field.Inverted)        //lint !e927 Suppress Info: cast from pointer to pointer [MISRA 2004 Rule 11.4]
            {
                pin_value = (TRUE == pin_value) ? FALSE : TRUE;
            }

            gpio_buffer <<= 1;
            gpio_buffer |= ((uint8)pin_value & 0x01);

            SRData__UpdateShort(&data->Private_Gpio_Data, &n_data->Private_Gpio_Data , gpio_buffer);
        }

        if ((SRDATA_OK == SRData__CheckByte(&data->Private_IC_Cumulated_Duration, &n_data->Private_IC_Cumulated_Duration)) &&
            (data->Private_IC_Cumulated_Duration < (2*MAXIMUM_DURATION_ALLOWED)))
        {
            SRData__UpdateByte(&data->Private_IC_Cumulated_Duration, &n_data->Private_IC_Cumulated_Duration , data->Private_IC_Cumulated_Duration + 1);
        }

        if ( ((data->Private_Gpio_Data & 0x0F) == 0x0C) ||     // Check if a falling edge event occur with 2ms debounce (2 ON - 2 OFF)
            ((data->Private_Gpio_Data & 0x3F) == 0x34) ||      // Check if a falling edge event occur with 2ms debounce and 1 ms spike (2 ON, 1 OFF, 1 ON, 2 OFF)
            ((data->Private_Gpio_Data & 0x1F) == 0x1B) ||      // Check if a single OFF sample with 2+2ms debounce (2 ON, 1 OFF, 2 ON)
            ((data->Private_Gpio_Data & 0xFF) == 0xD4) ||      // Check if a falling edge event occur with 2ms debounce and 1 ms spikes (2 ON, 1 OFF, 1 ON, 1 OFF, 1 ON, 2 OFF)
            ((data->Private_Gpio_Data & 0x1F) == 0x04))        // Check if a single ON sample with 2+2ms debounce (2 OFF, 1 ON, 2 OFF)
        {
            if ((SRDATA_OK == SRData__CheckByte((void *)&data->Private_Freq_Tracking, (void *)&n_data->Private_Freq_Tracking)) &&
                (SRDATA_OK == SRData__CheckByte(&data->Private_Valid_Freq_Count, &n_data->Private_Valid_Freq_Count)) &&
                (SRDATA_OK == SRData__CheckByte(&data->Private_High_Count, &n_data->Private_High_Count)) &&
                (SRDATA_OK == SRData__CheckByte(&data->Private_Low_Count, &n_data->Private_Low_Count)) &&
                (SRDATA_OK == SRData__CheckByte(&data->Private_Invalid_Freq_Count, &n_data->Private_Invalid_Freq_Count)) &&
                (SRDATA_OK == SRData__CheckByte((void *) &data->State, (void *) &n_data->State)) &&
                (SRDATA_OK == SRData__CheckByte((void *) &data->Freq_Detected, (void *) &n_data->Freq_Detected)))
            {
                uint8 n_read_expanded = 1 << (((SRTRIACFEEDBACKLLI_PARAMETERS_TYPE *)input->Parameter_Ptr.Data)->field.Nun_Read);       //lint !e927 Suppress Info: cast from pointer to pointer [MISRA 2004 Rule 11.4]
                SRTRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE new_freq_tracking = CheckICSample(data->Private_IC_Cumulated_Duration, data->Private_Freq_Tracking);

                // Check if the recv event is acceptable
                if (new_freq_tracking != GRID_TRACK_FREQ_UNKNOWN_NO_EVENT)
                {
                    SRData__UpdateByte(&data->Private_IC_Cumulated_Duration, &n_data->Private_IC_Cumulated_Duration , 0);
                    SRData__UpdateByte((void *)&data->Private_Freq_Tracking, (void *)&n_data->Private_Freq_Tracking, new_freq_tracking);
                    SRData__UpdateByte(&data->Private_Valid_Freq_Count, &n_data->Private_Valid_Freq_Count , data->Private_Valid_Freq_Count+1);
                    SRData__UpdateByte(&data->Private_High_Count, &n_data->Private_High_Count, 0);
                    SRData__UpdateByte(&data->Private_Low_Count, &n_data->Private_Low_Count, 0);

                    if (data->Private_Valid_Freq_Count >= n_read_expanded)
                    {
                        SRData__UpdateByte(&data->Private_Valid_Freq_Count, &n_data->Private_Valid_Freq_Count, 0);
                        SRData__UpdateByte(&data->Private_Invalid_Freq_Count, &n_data->Private_Invalid_Freq_Count, 0);
                        SRData__UpdateByte((void *)&data->State, (void *)&n_data->State, TRIAC_IC_DET_NOT_ACK);
                        SRData__UpdateByte((void *)&data->Freq_Detected, (void *)&n_data->Freq_Detected,
                            DecodeDetectedFrequency(data->Private_Freq_Tracking));
                    }
                }
                else // (new_freq_tracking == GRID_TRACK_FREQ_UNKNOWN_NO_EVENT)
                {
                    // NOK
                    SRData__UpdateByte(&data->Private_Invalid_Freq_Count, &n_data->Private_Invalid_Freq_Count, data->Private_Invalid_Freq_Count+1);

                    if (data->Private_Invalid_Freq_Count >= SRTRIACFEEDBACKLLI_NUM_MAX_INVALID_IC_SAMPLE)
                    {
                        // Too many invalid event. Restart calculation

                        SRData__UpdateByte(&data->Private_Invalid_Freq_Count, &n_data->Private_Invalid_Freq_Count, 0);
                        SRData__UpdateByte(&data->Private_Valid_Freq_Count, &n_data->Private_Valid_Freq_Count, 0);
                        SRData__UpdateByte(&data->Private_IC_Cumulated_Duration, &n_data->Private_IC_Cumulated_Duration , 0);
                        SRData__UpdateByte((void *)&data->State, (void *)&n_data->State, TRIAC_FB_LLI_INIT);
                        SRData__UpdateByte((void *)&data->Private_Freq_Tracking, (void *)&n_data->Private_Freq_Tracking, GRID_TRACK_FREQ_UNKNOWN_NO_EVENT);
                    }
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
SRTRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE CheckICSample(uint32 duration, SRTRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE grid_freq)
{
    SRTRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE new_grid_track = GRID_TRACK_FREQ_UNKNOWN_NO_EVENT;

    switch (grid_freq)
    {
        case GRID_TRACK_FREQ_UNKNOWN_NO_EVENT:
        {
            new_grid_track = GRID_TRACK_FREQ_UNKNOWN_1ST_EVENT;
            break;
        }
        case GRID_TRACK_FREQ_UNKNOWN_1ST_EVENT:
        {
            // Unknown frequency. Check grid frequency and its double.

            // Check grid frequency
            if ((duration >= MINIMUM_DURATION_ALLOWED) && (duration <= MAXIMUM_DURATION_ALLOWED))
            {
                new_grid_track = GRID_TRACK_FREQ_NOMINAL;
            }

            // Check the double grid frequency
            if (duration >= (MINIMUM_DURATION_ALLOWED/2) && (duration <= (MAXIMUM_DURATION_ALLOWED/2)))
            {
                new_grid_track = GRID_TRACK_FREQ_DOUBLE;
            }

            break;
        }
        case GRID_TRACK_FREQ_NOMINAL:
        {
            // Check grid frequency
            if ((duration >= MINIMUM_DURATION_ALLOWED) && (duration <= MAXIMUM_DURATION_ALLOWED))
            {
                new_grid_track = GRID_TRACK_FREQ_NOMINAL;
            }

            break;
        }
        case GRID_TRACK_FREQ_DOUBLE:
        {
            // Check the double grid frequency
            if (duration >= (MINIMUM_DURATION_ALLOWED/2) && (duration <= (MAXIMUM_DURATION_ALLOWED/2)))
            {
                new_grid_track = GRID_TRACK_FREQ_DOUBLE;
            }

            break;
        }
        default:
        {
            break;
        }
    }

    return (new_grid_track);

}

/**
 *  @brief      Get the output value as level
 */
SRTRIAC_FEEDBACK_LLI_OUTPUT_TYPE GetOutputLevel(uint8 pinval)
{
    SRTRIAC_FEEDBACK_LLI_OUTPUT_TYPE out_level = SRTRIAC_FB_LLI_0_VALUE;
    if (pinval == TRUE)
    {
        out_level = SRTRIAC_FB_LLI_1_VALUE;
    }

    return(out_level);
}


/**
 *  @brief      Get the output value as frequency
 */
SRTRIAC_FEEDBACK_LLI_OUTPUT_TYPE GetFrequencyOutput(SRTRIAC_FEEDBACK_LLI_GRID_OUTPUT_TYPE_TYPE freq_value)
{
    SRTRIAC_FEEDBACK_LLI_OUTPUT_TYPE out_freq = SRTRIAC_UNKNOWN_UNKNOWN_VALUE;
    switch (freq_value)
    {
        case GRID_FREQ_DET_NOMINAL:
        {
            out_freq = SRTRIAC_FB_LLI_NOMINAL_GRID_FREQ;
            break;
        }
        case GRID_FREQ_DET_DOUBLE:
        {
            out_freq = SRTRIAC_FB_LLI_DOUBLE_GRID_FREQ;
            break;
        }
        default:
            break;
    }
    return(out_freq);
}

/**
 *  @brief      Decode the detected frequency to the type exported from the module
 */
static SRTRIAC_FEEDBACK_LLI_GRID_OUTPUT_TYPE_TYPE DecodeDetectedFrequency(SRTRIAC_FEEDBACK_LLI_GRID_TRACK_TYPE freq_value)
{
    SRTRIAC_FEEDBACK_LLI_GRID_OUTPUT_TYPE_TYPE ret_val = GRID_FREQ_DET_UNKNOWN;

    switch (freq_value)
    {
        case GRID_TRACK_FREQ_NOMINAL:
        {
            ret_val = GRID_FREQ_DET_NOMINAL;
            break;
        }
        case GRID_TRACK_FREQ_DOUBLE:
        {
            ret_val = GRID_FREQ_DET_DOUBLE;
            break;
        }
        default:
            break;
    }

    return (ret_val);
}

#endif
