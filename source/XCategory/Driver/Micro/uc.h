/**
 *  @file
 *  @defgroup   CLASS_B
 *  @brief      This file contents Microcontroller port and register definitions.
 *
 *  @section    Applicable_Documents
 *                  List here all the applicable documents if needed. <tr>
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2015-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//-------------------------------------- Include Files ----------------------------------------------------------------
#ifndef UC_H_
	#define UC_H_

#include "uc_Rx24T_prm.h"
#include "uc_Rx24T.h"

#define EXSYSTEM (*(volatile ST_EXSYSTEM_TYPE  __sfr __evenaccess *)0xFF7FFFF8)

//Interrupt vector table type
typedef void( *interruptfunc )( void );

typedef union
{
    interruptfunc __fun;
    void * __ptr;
} INTERRUPT_TABLE_TYPE;

typedef enum
{
    NMI_IRQEXCEPTION_INDEX                  =   30,
    RESET_HANDLER_INDEX                     =   31
} IRQ_INDEX_TYPE;

// Timer list structure
typedef struct
{
    uint8 volatile __sfr *TCR;
    uint8 volatile __sfr *TIER;
    uint8 volatile __sfr *TIOR;
    uint8 volatile __sfr *TMDR1;
    uint8 volatile __sfr *TSR;
    uint16 volatile __sfr *TCNT;
}TIMER_LIST_TYPE;

typedef struct
{
    union
    {
        unsigned long LONG;
        struct
        {

            unsigned long MDE :3;
            unsigned long :29;
        } BIT;
    } MDEB;
    char wk0[8388484];
    union
    {
        unsigned long LONG;
        struct
        {

            unsigned long MDE :3;
            unsigned long :29;
        } BIT;
    } MDES;
    char wk1[4];
    union
    {
        unsigned long LONG;
        struct
        {

            unsigned long VDSEL :2;
            unsigned long LVDAS :1;
            unsigned long :5;
            unsigned long HOCOEN :1;
            unsigned long :23;
        } BIT;
    } OFS1;
    union
    {
        unsigned long LONG;
        struct
        {

            unsigned long IWDTSTRT :1;
            unsigned long IWDTTOPS :2;
            unsigned long IWDTCKS :4;
            unsigned long IWDTRPES :2;
            unsigned long IWDTRPSS :2;
            unsigned long IWDTRSTIRQS :1;
            unsigned long :1;
            unsigned long IWDTSLCSTP :1;
            unsigned long :2;
            unsigned long WDTSTRT :1;
            unsigned long WDTTOPS :2;
            unsigned long WDTCKS :4;
            unsigned long WDTRPES :2;
            unsigned long WDTRPSS :2;
            unsigned long WDTRSTIRQS :1;
            unsigned long :3;
        } BIT;
    } OFS0;
} ST_EXSYSTEM_TYPE;


#endif // UC_H_


