/**
 *  @file       
 *
 *  @brief      Basic description of file contents
 *
 *  @section    Applicable_Documents
 *                  List here all the applicable documents if needed. <tr>
 *
 *  @copyright  Copyright 2015-$Date: 2015/07/23 09:47:24EDT $. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef INTMGR_DEFS_H_
#define INTMGR_DEFS_H_

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================
void IntMgr__ExtInterruptIRQ0(void);
void IntMgr__ExtInterruptIRQ1(void);
void IntMgr__ExtInterruptIRQ2(void);
void IntMgr__ExtInterruptIRQ3(void);
void IntMgr__ExtInterruptIRQ4(void);
void IntMgr__ExtInterruptIRQ5(void);
void IntMgr__ExtInterruptIRQ6(void);
void IntMgr__ExtInterruptIRQ7(void);

void IntMgr__Timer0IrqHandler(void);
void IntMgr__Timer1IrqHandler(void);
void IntMgr__Timer2IrqHandler(void);
void IntMgr__Timer3IrqHandler(void);
void IntMgr__Timer4IrqHandler(void);
void IntMgr__Timer5IrqHandler(void);
void IntMgr__Timer6IrqHandler(void);
void IntMgr__Timer7IrqHandler(void);
void IntMgr__Timer9IrqHandler(void);

#endif // INTMGR_DEFS_H_


