/**
 *  @file
 *  @brief       Motor Control Loop 3-phase motors: DQ Reference Generation Macro Block.
 *  @details     This module implements theDQ Reference Generation  module.
 *  @author      alessio.beato/luigi.fagnano  (only temporary, since it is not integrated in MKS)
 *  $Header: FOC/Mcl.h 1.3 2015/11/05 11:53:55CET Marcelo Silva (SILVAMC) Exp  $
 * @copyright Copyright 2012 - $Date: 2015/11/05 11:53:55CET $. Whirlpool Corporation. All rights reserved � CONFIDENTIAL
*/
/*
 *
 *---------------------------------------------------------------------------------------------------------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
#ifndef MCL_DQ_REF_H_
    #define MCL_DQ_REF_H_


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "MclCrossTypes.h"
#include "Pi.h"


//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================

typedef struct
{
    uint16 IsrThr;          //!< ratio between fast control loop and slow control loop

    // Current reference limitations
    float32 IsQ_Ref_Max;    //!< maximum current Iq reference value
    float32 IsQ_Ref_Min;    //!< minumum current Iq reference value

    float32 IsD_Ref_Max;    //!< maximum current Id reference value
    float32 IsD_Ref_Min;    //!< minimum current Id reference value

	float32 K_Torque;     	//!< Constant to calculate the permanent magnet torque
	float32 K_Deflux;     	//!< Constant to calculate the reluctance torque

#if(DQREF__TORQUELIMITATIONS == ENABLED)
    // Overtorque controller
    float32 Prop_Gain_Ovt;    //!< Ovt controller proportional gain
    float32 Integ_Gain_Ovt;   //!< Ovt controller integral gain

    float32 Torque_Ref_Max;   //!< speed controller upper limit in - torque value

    float32 Is_Max_Spin;      //!< speed controller upper limit in - torque value
    float32 Is_Max_Thr_Speed; //!< speed controller lower limit in - torque value

    float32 Ovt_Margin;    	  //!< margin of Vd upperlimit from Vdc-BUS to avoid to go in overtorque

    float32 Torque_Isq_Ref_Max_Low;  //!< maximum torque reference allowed according  Iq max reference value
    float32 Torque_Isq_Ref_Max;      //!< maximum torque reference allowed according  Iq max reference value
    float32 Torque_Isq_Ref_Min;      //!< minimum torque reference allowed according  Iq min reference value
#endif
}MCL_DQ_REF_PARAMS_TYPE;

typedef struct{
    MCL_DQ_REF_PARAMS_TYPE  *DqRefPrm;

    BOOL_TYPE Field_Weakening_Enabled;
    float32 Prop_Gain_Voltage;           //!< voltage controller proportional gain
    float32 Integ_Gain_Voltage;          //!< voltage controller integral gain
} MCLDQREF_JOINT_PARAMS_TYPE;

// Pi controller parameters structures - public for LUT
extern CONTROLLER_PI_PARAMS_TYPE Pi_Params_Voltage; //!< Voltage PI parameters
extern CONTROLLER_PI_PARAMS_TYPE Pi_Params_Ovt;     //!< Overtorque PI parameters

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================

void MclDqRef__ResetState(MCL_DQ_REF_IO_F_TYPE* io);
void MclDqRef__Initialize(MCL_DQ_REF_IO_F_TYPE* io, MCLDQREF_JOINT_PARAMS_TYPE* params);
void MclDqRef__RunningHandler(MCL_DQ_REF_IO_F_TYPE* io, MCLDQREF_JOINT_PARAMS_TYPE* params);
#if(DQREF__TORQUELIMITATIONS == ENABLED)
BOOL_TYPE MclDqRef__SetTorqueLimit(float32  value);
#endif
#endif // MCL_DQ_REF_H_
