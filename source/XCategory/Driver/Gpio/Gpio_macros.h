/**
 *  @file
 *  @defgroup   CLASS_B
 *  @brief      Thre's a default for each register which is applied to the register when Gpio__Initialize and
 *              Gpio__RefreshConfig are called.
 *              -If the DEFAULT register is not defined, the specific register is not affected.
 *              -If the DEFAULT register is defined and the MASK is not defined for that specific port the register
 *               will be fully overwritten by the default.
 *              -If the DEFAULT register is defined and MASK is also defined for that specific port,
 *               the register will be affected by the DEFAULT value only on the bits set to 1 in the MASK define.
 *
 *  @section    Applicable_Documents
 *                  List here all the applicable documents if needed. <tr>
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2016. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
#ifndef GPIO_MACROS_H_
    #define GPIO_MACROS_H_
#include "uc.h"
//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
extern uint8 const GPIO_SET_MASK[];
extern uint8 const GPIO_CLR_MASK[];
extern volatile GPIO_TYPE __sfr * const GPIO_REG[];
extern volatile ODR_TYPE __sfr * const ODR_REG[];

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================
#define GPIO__PIN_SET(PORT, PORTBIT)                {((*(volatile GPIO_TYPE *)GPIO_REG[PORT]).PODR.BYTE) |=GPIO_SET_MASK[PORTBIT];}
#define GPIO__PIN_CLR(PORT, PORTBIT)                {((*(volatile GPIO_TYPE *)GPIO_REG[PORT]).PODR.BYTE) &=GPIO_CLR_MASK[PORTBIT];}
#define GPIO__PIN_TOGGLE(PORT, PORTBIT)                {((*(volatile GPIO_TYPE *)GPIO_REG[PORT]).PODR.BYTE) ^= GPIO_SET_MASK[PORTBIT];}


#define GPIO__PORT_SET(PORT,MASK)                   {((*(volatile GPIO_TYPE *)GPIO_REG[PORT]).PODR.BYTE) |= (MASK);}
#define GPIO__PORT_CLR(PORT,MASK)                   {((*(volatile GPIO_TYPE *)GPIO_REG[PORT]).PODR.BYTE) &= ~(MASK);}

#define GPIO__PIN_READ(PORT, PORTBIT)               (((*(volatile GPIO_TYPE *)GPIO_REG[PORT]).PIDR.BYTE & GPIO_SET_MASK[PORTBIT]) >> PORTBIT)
#define GPIO__PORT_READ(PORT)                       ((*(volatile GPIO_TYPE *)GPIO_REG[PORT]).PIDR.BYTE)

//((REGDEF_LO volatile __data13 *)PORT + 2)
#define GPIO__PIN_COFIG_I_FLOAT(PORT, PORTBIT)      {((*(volatile GPIO_TYPE *)GPIO_REG[PORT]).PDR.BYTE) &= GPIO_CLR_MASK[PORTBIT];  ((*(volatile GPIO_TYPE *)GPIO_REG[PORT]).PMR.BYTE) &= GPIO_CLR_MASK[PORTBIT];}
#define GPIO__PIN_COFIG_I_PULLUP(PORT, PORTBIT)     {((*(volatile GPIO_TYPE *)GPIO_REG[PORT]).PDR.BYTE) &= GPIO_CLR_MASK[PORTBIT];  ((*(volatile GPIO_TYPE *)GPIO_REG[PORT]).PMR.BYTE) &= GPIO_CLR_MASK[PORTBIT];}
#define GPIO__PIN_COFIG_O_PUSHPULL(PORT, PORTBIT)   {((*(volatile GPIO_TYPE *)GPIO_REG[PORT]).PDR.BYTE) |= GPIO_SET_MASK[PORTBIT];  ((*(volatile GPIO_TYPE *)GPIO_REG[PORT]).PMR.BYTE) &= GPIO_CLR_MASK[PORTBIT];}
#define GPIO__PIN_COFIG_O_OPENDRAIN(PORT, PORTBIT)  {((*(volatile GPIO_TYPE *)GPIO_REG[PORT]).PDR.BYTE) |= GPIO_SET_MASK[PORTBIT];  ((*(volatile GPIO_TYPE *)GPIO_REG[PORT]).PMR.BYTE) &= GPIO_CLR_MASK[PORTBIT];}

#endif // GPIO_MACROS_H_


