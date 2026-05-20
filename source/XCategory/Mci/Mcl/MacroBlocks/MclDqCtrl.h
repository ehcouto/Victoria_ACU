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
#ifndef MCL_DQ_CTRL_H_
    #define MCL_DQ_CTRL_H_


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "Pi.h"
#include "MclCrossTypes.h"

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================

typedef struct
{
    // D & Q current controllers
    float32 Prop_Gain_DQ;       //!< current controllers proportional gain
    float32 Integ_Gain_DQ;      //!< current controllers integral gain

    float32 Upper_Limit_D;     //!< current controllers upper limit - voltage value
    float32 Upper_Limit_Q;     //!< current controllers lower limit - voltage value

    float32 Vd_Lim_Margin;    //!< Margin of Vd upperlimit from Vdc-BUS to avoid to go in overtorque

}MCL_DQ_CTRL_PARAMS_TYPE;

// Pi controller parameters structures - public for LUT
extern CONTROLLER_PI_PARAMS_TYPE Pi_Params_D; //!< Current-D PI parameters
extern CONTROLLER_PI_PARAMS_TYPE Pi_Params_Q;   //!< Current-Q PI parameters
//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================

void MclDqCtrl__ResetState(MCL_DQ_CTRL_IO_F_TYPE* io);
void MclDqCtrl__Initialize(MCL_DQ_CTRL_IO_F_TYPE* io, MCL_DQ_CTRL_PARAMS_TYPE* params);
void MclDqCtrl__RunningHandler(MCL_DQ_CTRL_IO_F_TYPE* io, MCL_DQ_CTRL_PARAMS_TYPE* params);

#endif // MCL_DQ_CTRL_H_
