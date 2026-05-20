/**
 * @file        McuFaultManager.c
 *
 * @brief
 *
 * @copyright   Copyright 2017 Whirlpool Corporation.  All rights reserved - CONFIDENTIAL.
 *
 */

//-------------------------------------- Include Files ----------------------------------------------------------------

#include "McuFaultManager.h"
#include "SystemConfig.h"
#include "SRMotorSwitch.h"
#if (API221_CLIENT_FEATURE == DISABLED)
// dual micro architecture - SR Door is managed by MCU micro
#include "SRMCUDoorSensing.h"
#else
// single micro architecture
#include "Mode.h"
#endif
#include "SRCurrentUnbalance.h"
#include "CommandManager.h"

//---------------------------------------------------------------------------------------------------------------------
/*
 *  @brief      Get all MCU Errors list but force2stop in the case the door was open
 *
 *  @param      Motor indexer
 *
 */
uint32 McuFaultManager__GetMCUErrorList(MOTOR_ENUM_TYPE motor)
{
    uint32 mcu_errors;
    SRMOTORSWITCH_LOAD_TYPE current_load;
#if (API221_CLIENT_FEATURE == DISABLED)
    uint32 temp_u32;
#else
    if (Mode__GetMode() != MODE_NORMAL)
    {
        mcu_errors = 0;
    }
    else
#endif
    {
        // Get all errors from mci - for the current motor
        // or if CommandManager is in Fault state
        current_load = CommandManager__GetCurrentLoad();
        if (current_load == (SRMOTORSWITCH_LOAD_TYPE) motor ||
            current_load == SRMOTORSWITCH_LOAD_UNDEFINED)
        {
            mcu_errors = Mci__GetErrorList(MOTOR0);
            mcu_errors |= ((uint8) CommandManager__GetFault() << MCU_ERROR_PARAMS_LOAD_FAILURE);
            mcu_errors |= ((uint8) SRMotorSwitch__GetFault() << MCU_ERROR_MOTOR_SWITCH_FAILURE);
    #if (API221_CLIENT_FEATURE == DISABLED)
            mcu_errors |= ((uint8) SRMCUDoorSensing__GetFault() << MCU_ERROR_DOOR_SENSING_FAILURE);
    #endif
            mcu_errors |= ((uint8) SRCurrentUnbalance__GetFault() << MCI_ERROR_PHASE_LOST);
            if (BIT_TEST(mcu_errors, MCU_ERROR_MOTOR_SWITCH_FAILURE) ||
                BIT_TEST(mcu_errors, MCU_ERROR_DOOR_SENSING_FAILURE) ||
                BIT_TEST(mcu_errors, MCU_ERROR_PARAMS_LOAD_FAILURE)  ||
                BIT_TEST(mcu_errors, MCI_ERROR_PHASE_LOST))
            {
                BIT_SET(mcu_errors, MCI_ERROR_ANY_ERROR_FOUND);
            }
        }
        else
        {
            // no faults reported for not requested motor
            mcu_errors = 0;
        }

    #if (API221_CLIENT_FEATURE == DISABLED)
        // Wash pump is moving and door is open
        if (SRMotorSwitch__IsMotorRunning(SRMOTORSWITCH_LOAD_WASH_PUMP) && SRMCUDoorSensing__GetDoorStatus() == SRMCUDOORSENSING_OPEN)
        {
            if(mcu_errors)
            {
                // Return all errors from Mci but force2stop
                temp_u32 = mcu_errors & ((1UL<<MCI_ERROR_ANY_ERROR_FOUND) + (1UL<<MCI_ERROR_CLASS_B_FORCE2STOP));
                if(temp_u32 == mcu_errors)
                {
                    // Clears all errors in Mci in the case that force2stop here is the only fault
                    Mci__ClearError(MOTOR0);
                }

                // Clear bit in case, no need to check if it was set (save computing time)
                BIT_CLR(mcu_errors, MCI_ERROR_CLASS_B_FORCE2STOP);

                // Check if bit any error found was set due to force stop error
                if(mcu_errors == (1<<MCI_ERROR_ANY_ERROR_FOUND))
                {
                    // clear all error variable because the only error found
                    // was the force 2 stop which is already cleared in mci_error variable
                    mcu_errors = 0;
                }
            }
        }
        else // the motor is allowed to move
        {
            // left blank intentionally by doing nothing here, just let
            // the mci_error go thru with all errors read from mci
        }
    #endif
    }
    return(mcu_errors);
}




//---------------------------------------------------------------------------------------------------------------------
/*
 * @brief       Get a specific error
 *
 * @return      TRUE: specific error was found; FALSE: no error found
 *
 */
uint8 McuFaultManager__GetError(MOTOR_ENUM_TYPE motor, MCU_ERROR_TYPE error)
{
    uint32 mcu_error;
    uint32 all_mcu_errors;

    // Get all mci errors but force 2 stop according to srapi020 to disable
    all_mcu_errors = McuFaultManager__GetMCUErrorList(motor);

    mcu_error = FALSE;
    if(BIT_TEST(all_mcu_errors, error))
    {
        mcu_error = TRUE;
    }


    return(mcu_error);
}




//---------------------------------------------------------------------------------------------------------------------
/*
 * @brief   Request to clear all MCU internal errors
 *
 */
void McuFaultManager__ClearError(MOTOR_ENUM_TYPE motor)
{
    Mci__ClearError(MOTOR0);
    SRMotorSwitch__ClearFault();
#if (API221_CLIENT_FEATURE == DISABLED)
    SRMCUDoorSensing__ClearFault();
#endif
    CommandManager__ClearFault();
}

