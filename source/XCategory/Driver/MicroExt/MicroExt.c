/**
 *  @file       
 *
 *  @brief      Implementation of the MicroExt API's
 *
 *  @details    Detailed description of the file contents
 *
 *  @section    Applicable_Documents
 *                  List here all the applicable documents if needed. <tr>
 *
 *  $Header: MicroExt.c 1.1 2015/01/19 04:03:21EST Manoj  Mane (MANEM) Exp  $
 *
 *  @copyright  Copyright 2014-$Date: 2015/01/19 04:03:21EST $. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------

//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "MicroExt.h"
#include "uc.h"
#include "Micro.h"

//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------
//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
#define FLASH_EMPTY_VALUE                   0xFFFFFFFF
extern uint32 __ICFEDIT_APPLICATION_INTERRUPT_TABLE_start__;

//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      It Initializes the module MicroExt and its variables
 *
 */
void MicroExt__Initialize(void)
{
    Micro__SetNormalSpeedMode();
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      This API resets, disables all the peripheral of the micro-controller
 *  @details    1. Reset and Disables all the peripheral of the mirco
 *              2. Set the default system clock
 *              3. Disable all the interrupt sources
 */
void MicroExt__ResetAll(void)
{

}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      This API Switches from IAP mode to application mode
 *  @details    Watchdog is refreshed before the jump
 *              The Jump location value is verified
 *
 * @return
 *  @retval - TRUE(1)   -   if its able to jump to the application
 *  @retval - FALSE(0)  -   failed to launch the application, it may be blank
 */
BOOL_TYPE MicroExt__JumptoApplication(void)
{
	INTERRUPT_TABLE_TYPE *int_ptr = (void *)&__ICFEDIT_APPLICATION_INTERRUPT_TABLE_start__;
    BOOL_TYPE response = FALSE;

    if ((int_ptr[RESET_HANDLER_INDEX].__fun != Micro__Trap) &&
        (int_ptr[RESET_HANDLER_INDEX].__ptr != (void *) FLASH_EMPTY_VALUE))
    {
        //Refresh the Watchdog
        Micro__ServiceWatchdog();

        // Jump to application
        int_ptr[RESET_HANDLER_INDEX].__fun();
        NOP();

        response = TRUE;
    }

    return(response);
}

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================


