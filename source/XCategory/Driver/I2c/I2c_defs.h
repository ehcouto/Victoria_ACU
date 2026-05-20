/**
 *  @file
 *  @brief      Contains controller specific definition for Rx24T
 *  
 *  @copyright  *****  Copyright 2011-  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL  *****
 *
 *---------------------------------------------------------------------------------------------------------------------
 */
#ifndef I2C_DEFS_H_
#define I2C_DEFS_H_

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================


//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================
void I2c0__RxInterruptHandler(void);
void I2c0__TxInterruptHandler(void);
void I2c0__ErrInterruptHandler(void);

void I2c1__RxInterruptHandler(void);
void I2c1__TxInterruptHandler(void);
void I2c1__TeiInterruptHandler(void);

void I2c5__RxInterruptHandler(void);
void I2c5__TxInterruptHandler(void);
void I2c5__TeiInterruptHandler(void);

void I2c6__RxInterruptHandler(void);
void I2c6__TxInterruptHandler(void);
void I2c6__TeiInterruptHandler(void);

#endif // I2C_DEFS_H_

