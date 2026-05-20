/**
 *  @file       
 *  @defgroup   CLASS_B
 *
 *  @brief      Safety Relevant Current Unbalance detection module
 *
 *  @details    This module is used to calculate current unbalance indexes for each of the motor phases
 *              and to protect the system as requested by the Class B requirements.
 *
 *
 *  @copyright  Copyright 2019-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "SRCurrentUnbalance.h"
#include "SRCurrentUnbalance_prv.h"
#include "SRMotorSafetyMgr.h"
#include "SRData.h"
#include "Micro.h"
#include "SRMC_defs.h"
#include <math.h>
#if (SR_CURRENTUNBALANCE_SETTINGFILE_SUPPORT == ENABLED)
#include "SRException.h"
#include "Crc16.h"
#include "SettingFile.h"
#include <string.h>
#endif
//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------

static uint32 SR_Current_Unbalance_Counter;
static uint32 SR_Current_Unbalance_Fault_Timeout;
static BOOL_TYPE SR_Current_Unbalance_Fault_Holder;
static BOOL_TYPE SR_Current_Unbalance_Params_Loaded;

static uint32 NSR_Current_Unbalance_Counter;
static uint32 NSR_Current_Unbalance_Fault_Timeout;
static uint8 NSR_Current_Unbalance_Fault_Holder;
static uint8 NSR_Current_Unbalance_Params_Loaded;

#if (SR_CURRENTUNBALANCE_SETTINGFILE_SUPPORT == ENABLED)
static SRCURRENTUNBALANCE_PARAMS_DISPL_TYPE SR_Current_Unbalance_Params_Displ;
#endif

static float32 SR_Current_Unbalance_Perc_A;
static float32 SR_Current_Unbalance_Perc_B;
static float32 SR_Current_Unbalance_Perc_C;


// CHECK Macro defs
//lint -emacro( 928, SR_CURRENTUNBALANCE_CHECK_COUNTER )
#define SR_CURRENTUNBALANCE_CHECK_COUNTER()                             SRData__CheckLong(&SR_Current_Unbalance_Counter, &NSR_Current_Unbalance_Counter)
//lint -emacro( 928, SR_CURRENTUNBALANCE_CHECK_FAULT_TIMEOUT )
#define SR_CURRENTUNBALANCE_CHECK_FAULT_TIMEOUT()                       SRData__CheckLong(&SR_Current_Unbalance_Fault_Timeout, &NSR_Current_Unbalance_Fault_Timeout)
//lint -emacro( 928, SR_CURRENTUNBALANCE_CHECK_FAULT_HOLDER )
#define SR_CURRENTUNBALANCE_CHECK_FAULT_HOLDER()                        SRData__CheckByte((uint8*)&SR_Current_Unbalance_Fault_Holder, (uint8*)&NSR_Current_Unbalance_Fault_Holder)
//lint -emacro( 928, SR_CURRENTUNBALANCE_CHECK_PARAMS_LOADED )
#define SR_CURRENTUNBALANCE_CHECK_PARAMS_LOADED()                       SRData__CheckByte((uint8*)&SR_Current_Unbalance_Params_Loaded, (uint8*)&NSR_Current_Unbalance_Params_Loaded)


// UPDATE Macro defs
//lint -emacro( 928, SR_CURRENTUNBALANCE_UPDATE_COUNTER )
#define SR_CURRENTUNBALANCE_UPDATE_COUNTER(value)                       SRData__UpdateLong(&SR_Current_Unbalance_Counter, &NSR_Current_Unbalance_Counter, value)
//lint -emacro( 928, SR_CURRENTUNBALANCE_UPDATE_FAULT_TIMEOUT )
#define SR_CURRENTUNBALANCE_UPDATE_FAULT_TIMEOUT(value)                 SRData__UpdateLong(&SR_Current_Unbalance_Fault_Timeout, &NSR_Current_Unbalance_Fault_Timeout, value)
//lint -emacro( 928, SR_CURRENTUNBALANCE_UPDATE_FAULT_HOLDER )
#define SR_CURRENTUNBALANCE_UPDATE_FAULT_HOLDER(value)                  SRData__UpdateByte((uint8*)&SR_Current_Unbalance_Fault_Holder, (uint8*)&NSR_Current_Unbalance_Fault_Holder, value)
//lint -emacro( 928, SR_CURRENTUNBALANCE_UPDATE_PARAMS_LOADED )
#define SR_CURRENTUNBALANCE_UPDATE_PARAMS_LOADED(value)                 SRData__UpdateByte((uint8*)&SR_Current_Unbalance_Params_Loaded, (uint8*)&NSR_Current_Unbalance_Params_Loaded, value)

#ifndef ONE_THIRD
#define ONE_THIRD                   0.33333333333f
#endif
//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
#if (SR_CURRENTUNBALANCE_SETTINGFILE_SUPPORT == ENABLED)
static void LoadSafetyParameters(void);
static uint8 CheckSafetyParameters(void);
#endif
//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      It Initializes the module SRCurrentUnbalance and its variables
 *
 */
void SRCurrentUnbalance__Initialize(void)
{
    SR_CURRENTUNBALANCE_FLOW_INITIALIZE_BEGIN();

    SR_Current_Unbalance_Perc_A = 0;
    SR_Current_Unbalance_Perc_B = 0;
    SR_Current_Unbalance_Perc_C = 0;
    SR_CURRENTUNBALANCE_UPDATE_COUNTER(0);
    SR_CURRENTUNBALANCE_UPDATE_FAULT_HOLDER((uint8)FALSE);
    SR_CURRENTUNBALANCE_UPDATE_PARAMS_LOADED((uint8)FALSE);
    SR_CURRENTUNBALANCE_UPDATE_FAULT_TIMEOUT(120);
#if (SR_CURRENTUNBALANCE_SETTINGFILE_SUPPORT == ENABLED)
    memset(&SR_Current_Unbalance_Params_Displ, 0, sizeof(SR_Current_Unbalance_Params_Displ));
#endif
    SR_CURRENTUNBALANCE_FLOW_INITIALIZE_END();
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      SRCurrentUnbalance handler
 *
 */
void SRCurrentUnbalance__Handler(void)
{
    uint8  temp_u8;
    uint8  temp_u8_2;
    uint32 temp_u32;
    float32 temp_curr_a;
    float32 temp_curr_b;
    float32 temp_curr_c;
    float32 squared_curr_avg;

    SR_CURRENTUNBALANCE_MAIN_FLOW_HANDLER_BEGIN();

    SR_CURRENTUNBALANCE_CHECK_FAULT_HOLDER();
    SR_CURRENTUNBALANCE_CHECK_FAULT_TIMEOUT();
    SR_CURRENTUNBALANCE_CHECK_COUNTER();
    SR_CURRENTUNBALANCE_CHECK_PARAMS_LOADED();

#if (SR_CURRENTUNBALANCE_SETTINGFILE_SUPPORT == ENABLED)
    // parameters handling
    temp_u8_2 = SR_Current_Unbalance_Params_Loaded;
    if (temp_u8_2)
    {
        CheckSafetyParameters();
    }
    else
    {
        LoadSafetyParameters();
    }
#else
    SR_CURRENTUNBALANCE_UPDATE_PARAMS_LOADED(TRUE);
    temp_u8_2 = SR_Current_Unbalance_Params_Loaded;
#endif

    temp_u8 = SR_Current_Unbalance_Fault_Holder;
    if (temp_u8 == FALSE && temp_u8_2 == TRUE)
    {
        // Normal operation state
        if (SRMotorSafetyMgr__GetFlag(SR_FLAG_CLASS_A_PWM_ACCESS))
        {
            // Get the currents
            temp_curr_a = SRMC__IQ2REALF(SRMotorSafetyMgr__SR_SquaredCurrentRmsA(), BASE_CURRENT*BASE_CURRENT, 15);
            temp_curr_b = SRMC__IQ2REALF(SRMotorSafetyMgr__SR_SquaredCurrentRmsB(), BASE_CURRENT*BASE_CURRENT, 15);
            temp_curr_c = SRMC__IQ2REALF(SRMotorSafetyMgr__SR_SquaredCurrentRmsC(), BASE_CURRENT*BASE_CURRENT, 15);
            // calculate average
            squared_curr_avg = temp_curr_a;
            squared_curr_avg += temp_curr_b;
            squared_curr_avg += temp_curr_c;
            squared_curr_avg = squared_curr_avg * ONE_THIRD;

            // Calculate the deviation percentage
            if (squared_curr_avg > SR_CURRENTUNBALANCE_SQUARED_CURR_THR)
            {
                temp_curr_a = fabsf(temp_curr_a - squared_curr_avg) / squared_curr_avg;
                temp_curr_b = fabsf(temp_curr_b - squared_curr_avg) / squared_curr_avg;
                temp_curr_c = fabsf(temp_curr_c - squared_curr_avg) / squared_curr_avg;
            }
            else
            {
                temp_curr_a = 0.0f;
                temp_curr_b = 0.0f;
                temp_curr_c = 0.0f;
            }

            SR_Current_Unbalance_Perc_A = temp_curr_a;
            SR_Current_Unbalance_Perc_B = temp_curr_b;
            SR_Current_Unbalance_Perc_C = temp_curr_c;
            temp_u32 = SR_Current_Unbalance_Counter;

            if ((SR_Current_Unbalance_Perc_A > SR_CURRENTUNBALANCE_THRESHOLD_PERC) ||
                (SR_Current_Unbalance_Perc_B > SR_CURRENTUNBALANCE_THRESHOLD_PERC) ||
                (SR_Current_Unbalance_Perc_C > SR_CURRENTUNBALANCE_THRESHOLD_PERC))
            {
                if(temp_u32 > SR_CURRENTUNBALANCE_COUNTER_THRESHOLD)
                {
                    SR_CURRENTUNBALANCE_UPDATE_FAULT_HOLDER((uint8) TRUE);
                    SR_CURRENTUNBALANCE_UPDATE_FAULT_TIMEOUT(SR_CURRENTUNBALANCE_FAULT_TIMEOUT);
                }
                else
                {
                    temp_u32++;
                    SR_CURRENTUNBALANCE_UPDATE_COUNTER(temp_u32);
                }
            }
            else
            {
                if(temp_u32 > 0)
                {
                    temp_u32--;
                    SR_CURRENTUNBALANCE_UPDATE_COUNTER(temp_u32);
                }
            }
        }
        else
        {
            // No running state
            SR_CURRENTUNBALANCE_UPDATE_COUNTER(0);
        }
    }
    else
    {
        // Fault state or parameters not loaded
        SRMotorSafetyMgr__ForceStop();

        temp_u32 = SR_Current_Unbalance_Fault_Timeout;
        if (temp_u32 > 0)
        {
            temp_u32--;
            SR_CURRENTUNBALANCE_UPDATE_FAULT_TIMEOUT(temp_u32);
        }
        else
        {
            // Clear the fault
            SR_CURRENTUNBALANCE_UPDATE_FAULT_HOLDER((uint8)FALSE);
        }
    }

    SR_CURRENTUNBALANCE_MAIN_FLOW_HANDLER_END();
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Get the module fault condition
 *
 *  @return     TRUE: if the module is in a fault state
 *              FALSE: if the module is not in a fault state
 *
 */
BOOL_TYPE SRCurrentUnbalance__GetFault(void)
{
    MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();
    BOOL_TYPE temp = FALSE;

    SR_CURRENTUNBALANCE_CHECK_FAULT_HOLDER();

    MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
    temp = SR_Current_Unbalance_Fault_Holder;
    MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();

    return temp;
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Get parameters loaded status.
 *  @details
 *
 * @return  TRUE - parameters are loaded
 *          FALSE - parameters not loaded
 */
BOOL_TYPE SRCurrentUnbalance__GetParameterLoaded(void)
{
    BOOL_TYPE temp = FALSE;

    SR_CURRENTUNBALANCE_CHECK_PARAMS_LOADED();
    temp = SR_Current_Unbalance_Params_Loaded;
    return temp;
}


//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================

#if (SR_CURRENTUNBALANCE_SETTINGFILE_SUPPORT == ENABLED)
/**
 *  @brief      Tries to load the safety parameters for this module
 *
 *  @details    Parameters will be copied from flash to RAM. Then the CRC will be calculated and
 *              compared with the one stored in the displacement
 */
static void LoadSafetyParameters(void)
{
    uint16 crc_calc;
    uint16 crc_sf;
    SETTINGFILE_LOADER_TYPE loader;

    if (SettingFile__IsValid() == TRUE)
    {
        // Get the VWI parameters from the setting file.
        if (SettingFile__BasicLoader(SR_CURRENTUNBALANCE_SETTINGFILE_PTR,
                                     SR_CURRENTUNBALANCE_SETTINGFILE_DISPL,
                                     &loader) == FAIL)
        {
            SR_CURRENTUNBALANCE_UPDATE_PARAMS_LOADED(FALSE);
        }
        else
        {
            // Read the setting file data into local variables for convenience.
            // copy from Flash to RAM
            memcpy(&SR_Current_Unbalance_Params_Displ, loader.Data, sizeof(SR_Current_Unbalance_Params_Displ));

            crc_calc = Crc16__RangeProcess((uint8 *)&(SR_Current_Unbalance_Params_Displ.Squared_Current_Thr), 0xFFFF, (SR_CURRENTUNBALANCE_PARAMETERS_NUM-4));

            crc_sf = (uint16)(((loader.Data[1])<<8) + (uint8)(loader.Data[0]));

            if(crc_calc == crc_sf)
            {
                //calculated crc is equal to the one from setting file
                SR_CURRENTUNBALANCE_UPDATE_PARAMS_LOADED(TRUE);
            }
            else
            {
                SR_CURRENTUNBALANCE_UPDATE_PARAMS_LOADED(FALSE);
            }
        }
    }
}

/**
 *  @brief      Check the safety parameters integrity
 *
 *  @details    CRC16 algorithm is used to for integrity check. The calculated value is compared
 *              with the value stored in the settings file displacement. In case of mismatch SRException__Queue is called.
 */
static uint8 CheckSafetyParameters(void)
{
    sint16 check = SRDATA_OK;
    uint16 crc;

    crc = Crc16__RangeProcess((uint8 *)&(SR_Current_Unbalance_Params_Displ.Squared_Current_Thr), 0xFFFF, (SR_CURRENTUNBALANCE_PARAMETERS_NUM-4)); //lint !e928

    if( crc !=  SR_Current_Unbalance_Params_Displ.Sr_Crc)
    {
        SRException__Queue(SREXCEPTION_SRDATA_NOISE, 0, 0);
        check = 1;
    }

    return((uint8)check);
}
#endif
