/**
 *  @file        Mci_Gese_prm.h
 *  @brief       DTC Loop Parameters for 3-phase motors.
 *
 *               ==== AUTOMATIC GENERATED FILE! DO NOT TOUCH IT, USE EXCEL MACRO! ====
 *
 *  @details     This module defines all parameters MCI 2.0
 *  @copyright   Copyright 2022.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL
 *
 */

#ifndef MCI_GESE_PRM_H
#define MCI_GESE_PRM_H


//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================

// -----------  MCI PARAMETERS - WASH PUMP ---------------
//MAX_SPEED_RPM  =5500 rpm
//MIN_SPEED_RPM  = 1000 rpm
//MAX_RPM_PER_SEC_ACCEL  = 10000 rpm/s
//MAX_RPM_PER_SEC_DECEL  = 10000 rpm/s
//MIN_RPM_PER_SEC_ACCEL = 1 rpm/s
//MIN_RPM_PER_SEC_DECEL = 1 rpm/s

// -----------  MCI PARAMETERS - DRAIN PUMP ---------------
//MAX_SPEED_RPM  =5500 rpm
//MIN_SPEED_RPM  = 1000 rpm
//MAX_RPM_PER_SEC_ACCEL  = 10000 rpm/s
//MAX_RPM_PER_SEC_DECEL  = 10000 rpm/s
//MIN_RPM_PER_SEC_ACCEL = 1 rpm/s
//MIN_RPM_PER_SEC_DECEL = 1 rpm/s


/* --- Parameters table --- */

signed long int Mcl_Params_SF[12] =
{
// ----- WASH MOTOR
/*MIN_SPEED_RPM  = =MIN_SPEED_RPM */                     1000L,\
/*MAX_SPEED_RPM  = =MAX_SPEED_RPM */                     5500L,\
/*MIN_RPM_PER_SEC_ACCEL = =MIN_RPM_PER_SEC_ACCEL*/       1L,\
/*MAX_RPM_PER_SEC_ACCEL  = =MAX_RPM_PER_SEC_ACCEL */     10000L,\
/*MIN_RPM_PER_SEC_DECEL = =MIN_RPM_PER_SEC_DECEL*/       1L,\
/*MAX_RPM_PER_SEC_DECEL  = =MAX_RPM_PER_SEC_DECEL */     10000L,\

// ----- DRAIN MOTOR
/*MIN_SPEED_RPM  = =MIN_SPEED_RPM */                     1000L,\
/*MAX_SPEED_RPM  = =MAX_SPEED_RPM */                     5500L,\
/*MIN_RPM_PER_SEC_ACCEL = =MIN_RPM_PER_SEC_ACCEL*/       1L,\
/*MAX_RPM_PER_SEC_ACCEL  = =MAX_RPM_PER_SEC_ACCEL */     10000L,\
/*MIN_RPM_PER_SEC_DECEL = =MIN_RPM_PER_SEC_DECEL*/       1L,\
/*MAX_RPM_PER_SEC_DECEL  = =MAX_RPM_PER_SEC_DECEL */     10000L,\
};
#endif //MCI_GESE_PRM_H
