/**
 *  @file
 *  @brief       Motor Control Loop 3-phase motors.
 *  @details     This module implements the motor oriented control loop for 3-phase motors (DD, BPM, CIM).
 *  @author      alessio.beato/luigi.fagnano  (only temporary, since it is not integrated in MKS)
 *  $Header: FOC/Mcl.h 1.3 2015/11/05 11:53:55CET Marcelo Silva (SILVAMC) Exp  $
 * @copyright Copyright 2012 - $Date: 2015/11/05 11:53:55CET $. Whirlpool Corporation. All rights reserved � CONFIDENTIAL
*/
/*
 *
 *---------------------------------------------------------------------------------------------------------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
#ifndef MCL_INPUT_PROC_H_
    #define MCL_INPUT_PROC_H_


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "MclCrossTypes.h"


//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================

typedef struct
{
    float32 Vdc_Abs_Min;  //!< bus voltage min value for space vector modulation
    uint32 Vdc_Period;    //!< voltage bus period (expressed in number of pwm interrupt)
    float32 OVM_Index;    //!< Overmodulation Index

} MCL_INPUT_PROC_PARAMS_TYPE;
//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================


void MclInputProc__ResetState(MCL_INPUT_PROC_IO_F_TYPE* io, MCL_INPUT_PROC_PARAMS_TYPE* params);
void MclInputProc__Initialize(MCL_INPUT_PROC_IO_F_TYPE* io, MCL_INPUT_PROC_PARAMS_TYPE* params);
void MclInputProc__RunningHandler(MCL_INPUT_PROC_IO_F_TYPE* io, MCL_INPUT_PROC_PARAMS_TYPE* params);


#endif // MCL_INPUT_PROC_H_
