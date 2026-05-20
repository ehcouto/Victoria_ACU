/**
 *  @file
 *  @brief       Motor Control Loop 3-phase motors: DQ Reference Controllers Macro Block.
 *  @details     This module implements theDQ Reference Controllers  module.
 *  @author      alessio.beato/luigi.fagnano  (only temporary, since it is not integrated in MKS)
 *  $Header: FOC/Mcl.h 1.3 2015/11/05 11:53:55CET Marcelo Silva (SILVAMC) Exp  $
 * @copyright Copyright 2012 - $Date: 2015/11/05 11:53:55CET $. Whirlpool Corporation. All rights reserved � CONFIDENTIAL
*/
/*
 *
 *---------------------------------------------------------------------------------------------------------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
#ifndef MCL_PWM_H_
    #define MCL_PWM_H_


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "MclCrossTypes.h"
#include "PwmModulation.h"

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================

void MclPwm__ResetState(MCL_PWM_IO_F_TYPE* io);
void MclPwm__Initialize(MCL_PWM_IO_F_TYPE* io);
void MclPwm__RunningHandler(MCL_PWM_IO_F_TYPE* io);
void MclPwm__SetLowPowerMode(BOOL_TYPE request);
BOOL_TYPE MclPwm__IsLowPowerMode(void);

#endif // MCL_PWM_H_
