/**
 *  @file       
 *
 *  @brief      Basic description of file contents
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>	
 *
 *  $Header: Debug.h 1.2 2015/07/22 14:01:38EDT MANOEL GARBUIO DE SOUZA (SOUZAMG) Exp  $
 *
 *  @copyright  Copyright 2015-$Date: 2015/07/22 14:01:38EDT $. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef DEBUG_H_
#define DEBUG_H_

#include "C_Extensions.h"
//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================


//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================
//void Debug__Initialize(void);
//void Debug__Set(uint8 id);
//void Debug__Clear(uint8 id);

void Debug__Func00(void);
void Debug__Func01(void);
void Debug__Func02(void);
void Debug__Func03(void);
void Debug__Func04(void);
void Debug__Func05(void);
void Debug__Func06(void);
void Debug__Func07(void);

void Debug__Initialize(void);
void Debug__Handler(void);


#endif // DEBUG_H_


