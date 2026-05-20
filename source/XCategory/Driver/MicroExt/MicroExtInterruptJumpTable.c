/**
 *  @file       
 *
 *  @brief      This file consists of interrupt vector table which acts as an Jump table from IAP area to Application
 *
 *  @details    Release project excludes inclusion of this file during linking process
 *              This file is added only for the debug projects
 *
 *              Release Projects - Expects the actual IAP in the IAP location
 *              Debug Project - Does not need IAP. Mainly used by developer
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>	
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2020-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "Micro.h"
#include "uc.h"

//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------

//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------


//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

#ifdef  ENABLE_JUMP_TO_APPLICATION_WITHOUT_IAP_FIRMWARE

extern const uint32 _OFS0;
extern const uint32 _OFS1;
extern const uint32 _MDES;
extern const uint32 _ID_BYTES_1_4;
extern const uint32 _ID_BYTES_5_8;
extern const uint32 _ID_BYTES_9_12;
extern const uint32 _ID_BYTES_13_16;

//Non Mask able Jump Table
extern uint32 __ICFEDIT_INTERRUPT_TABLE_start__;
__root static void MicroJumptoResetHandler(void);
__root static void MicroJumptoNMIHandler(void);


//=====================================================================================================================
/**
 * @brief -     Allocates the Non maskable interrupt table for RX210 micro
 * @details -   This table is allocated at the 0xFFFFFF80 location
 *              __root forces to populate the table in the output file
 */
#pragma location = "Non_Maskable_Jump_interrupt_table"
__root const INTERRUPT_TABLE_TYPE NON_MASKABLE_JUMP_INTERRUPT_TABLE[] =
{
    (interruptfunc)(&_MDES),           // MDES               FFFF FF80
    NULL,                              // Reserved1          FFFF FF84
    (interruptfunc)(&_OFS1),           // OFS1               FFFF FF88
    (interruptfunc)(&_OFS0),           // OFS2               FFFF FF8c
    NULL,                              // Reserved4          FFFF FF90
    NULL,                              // Reserved5          FFFF FF94
    NULL,                              // Reserved6          FFFF FF98
    (interruptfunc)0xFFFFFFFF,         // Reserved7          FFFF FF9c
    (interruptfunc)(&_ID_BYTES_1_4),   // _ID_BYTES_1_4      FFFF FFA0
    (interruptfunc)(&_ID_BYTES_5_8),   // _ID_BYTES_5_8      FFFF FFA4
    (interruptfunc)(&_ID_BYTES_9_12),  // _ID_BYTES_9_12     FFFF FFA8
    (interruptfunc)(&_ID_BYTES_13_16), // _ID_BYTES_13_16    FFFF FFAC
    NULL,                              // Reserved12         FFFF FFB0
    NULL,                              // Reserved13         FFFF FFB4
    NULL,                              // Reserved14         FFFF FFB8
    NULL,                              // Reserved15         FFFF FFBC
    NULL,                              // Reserved16         FFFF FFC0
    NULL,                              // Reserved17         FFFF FFC4
    NULL,                              // Reserved18         FFFF FFC8
    NULL,                              // Reserved19         FFFF FFCC
    Micro__Trap,                       //20 Privileged instruction exception   FFFFFFD0
    NULL,                              // Reserved21         FFFF FFD4
    NULL,                              // Reserved22         FFFF FFD8
    Micro__Trap,                       //23 Undefined   instruction  FFFF FFDC
    NULL,                              // Reserved24         FFFF FFE0
    Micro__Trap,                       //25 Floating point instruction FFFF FFE4
    NULL,                              // Reserved26         FFFF FFE8
    NULL,                              // Reserved27         FFFF FFEC
    NULL,                              // Reserved28         FFFF FFF0
    NULL,                              // Reserved29         FFFF FFF4
    MicroJumptoNMIHandler,             //30 NMI Interrupt    FFFF FFF8
    MicroJumptoResetHandler            //31 Reset            FFFF FFFC
};

#pragma optimize=low
__root static void MicroJumptoResetHandler(void)
{
    ((interruptfunc)*(((uint32 *)&__ICFEDIT_INTERRUPT_TABLE_start__ + RESET_HANDLER_INDEX)))();
}

#pragma optimize=low
__root static void MicroJumptoNMIHandler(void)
{
    ((interruptfunc)*(((uint32 *)&__ICFEDIT_INTERRUPT_TABLE_start__ + NMI_IRQEXCEPTION_INDEX)))();
}

#endif

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================


