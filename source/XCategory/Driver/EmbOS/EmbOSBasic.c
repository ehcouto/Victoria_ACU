/**
 *  @file       
 *
 *  @brief      Basic description of file contents
 *
 *  @details    Detailed description of the file contents
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>	
 *
 *  $Header: EmbOSBasic.c 1.2 2015/06/26 15:20:13EDT MANOEL GARBUIO DE SOUZA (SOUZAMG) Exp  $
 *
 *  @copyright  Copyright 2015-$Date: 2015/06/26 15:20:13EDT $. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "EmbOSBasic.h" 
#include "RTOS.h"
#include "Micro.h"
#include "uc.h"
//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
#if(defined EXSYSTEM)
    #define     GO_TO_SLEEP_ON_IDLE       ((EXSYSTEM.OFS1.LONG >> 24) != 0xFE)
#else
    #define     GO_TO_SLEEP_ON_IDLE       (TRUE)
#endif
//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------


//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

/*********************************************************************
*
*       OS_Idle()
*
*       Please note:
*       This is basically the "core" of the idle loop.
*       This core loop can be changed, but:
*       The idle loop does not have a stack of its own, therefore no
*       functionality should be implemented that relies on the stack
*       to be preserved. However, a simple program loop can be programmed
*       (like toggeling an output or incrementing a counter)
*/
void OS_Idle(void)
{    // Idle loop: No task is ready to exec
    for (;;)
    {            // Nothing to do ... wait for interrupt
        if(GO_TO_SLEEP_ON_IDLE)
        {
            __wait_for_interrupt();             // Switch CPU into sleep mode
        }
    }
}



/*********************************************************************
*
*       OS_GetTime_Cycles()
*
*       This routine is required for task-info via OSView or high
*       resolution time measurement functions.
*       It returns the system time in timer clock cycles.
*/
OS_U32 OS_GetTime_Cycles(void)
{
    OS_U32 Time;
    OS_U32 Cnt;

    Time = (OS_U32)OS_GetTime32();
    Cnt  = CMT0.CMCNT;
    //
    // Check if timer interrupt pending ...
    //
    //IRR = ICU

    if (ICU.IR[IR_CMT0_CMI0].BYTE != 0)
    {
        Cnt = CMT0.CMCNT;      // Interrupt pending, re-read timer and adjust result
        Time++;
    }
    return ((Micro__GetClock()->PCLKB_Frequency/8/1000u) * Time) + Cnt;
}

/**
 *
 */
void EmbOSBasics__FlushOS(void)
{
    OS_Status = OS_OK;
    OS_InitialSuspendCnt = 0;
    OS_Running = 0;
    #if(DEBUG > 0)
        OS_InitCalled = 0;
    #endif
        OS_pEventRoot = NULL;
    OS_pDefaultTaskContextExtension = 0;
    OS_pTLS = 0;

    memset (&OS_Global,0,sizeof(OS_Global));
    OS_Ipl_DI = OS_IPL_DI_DEFAULT;   // Needs to be initialized in segment init so that OS_IncDI() can be used before OS_InitKern()
    OS_Ipl_EI = OS_IPL_EI_DEFAULT;
    OS_Global.TimeDex = 16384;
}
//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================


