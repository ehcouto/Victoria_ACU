/**
 *  @file
 *  @brief       Motor Control Loop Speed Controller .
 *  @details     This module implements the Speed Control module.
 *  @author      alessio.beato/luigi.fagnano  (only temporary, since it is not integrated in MKS)
 *  $Header: FOC/Mcl.c 1.12 2015/11/25 18:36:02CET Luigi Fagnano (FAGNAL) Exp  $
 * @copyright Copyright 2012 - $Date: 2015/11/25 18:36:02CET $. Whirlpool Corporation. All rights reserved � CONFIDENTIAL
*/
/*
 *
 *---------------------------------------------------------------------------------------------------------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
//-------------------------------------- Include Files ----------------------------------------------------------------
#include "MclDqCtrl.h"
#include "Pi.h"
#include "ClrkPark.h"

//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------
// Pi controller parameters structures - public for LUT
PI_CONTROLLER_F_TYPE Pi_D;   //!< Current-D PI parameters
PI_CONTROLLER_F_TYPE Pi_Q;   //!< Current-Q PI parameters

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
#ifndef SQRT3_INV
    #define SQRT3_INV     (float32) (1.0f/1.7320508075688772935274463415059f)
#endif

#ifndef DQCTRL_M_INDEX
    #define DQCTRL_M_INDEX 1.0f
#endif
//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------

//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================





//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Reset all Mcl Dq Reference Controllers quantities.
 *  @details    This routine reset all q Reference Controllers quantities, it has to be called at every time the pwm is switched off (motor stop or free down ramp).
 *
 *
 *  @param[in]     
 *  @param[out]
 *  @return        
 */
void MclDqCtrl__ResetState(MCL_DQ_CTRL_IO_F_TYPE* io)
{
    //Private variables reset

    //Reset PI State
    Pi_D.Integ_K_1 = 0.0f;
    Pi_Q.Integ_K_1 = 0.0f;

    //Reset PI Error
    Pi_D.Err = 0.0f;
    Pi_Q.Err = 0.0f;

    //Output Reset
    io->Vs_DQ->D = 0.0f;
    io->Vs_DQ->Q = 0.0f;
    io->Vs_Alpha_Beta->Alpha = 0.0f;
    io->Vs_Alpha_Beta->Beta = 0.0f;
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Motor Control Loop initialization.
 *  @details    In this routine are called all initialization functions.
 *
 *
 *  @param[in]     
 *  @param[out]     
 *  @param[in]      
 *  @return        
 */
void MclDqCtrl__Initialize(MCL_DQ_CTRL_IO_F_TYPE* io, MCL_DQ_CTRL_PARAMS_TYPE* params)
{
	// reset MCL quantities
	MclDqCtrl__ResetState(io);

    //-------D current control loop params init  - begin ------
    Pi_D.Kp = params->Prop_Gain_DQ;
    Pi_D.Ki = params->Integ_Gain_DQ;
    Pi_D.Upper_Limit = params->Upper_Limit_D;
    Pi_D.Lower_Limit = -(params->Upper_Limit_D);
    //-------D current control loop params init  - end ------

    //-------Q current control loop params init  - begin ------
    Pi_Q.Kp = params->Prop_Gain_DQ;
    Pi_Q.Ki = params->Integ_Gain_DQ;
    Pi_Q.Upper_Limit = params->Upper_Limit_Q;
    Pi_Q.Lower_Limit = -(params->Upper_Limit_Q);
    //-------Q current control loop params init  - end ------
}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief     Dq Reference Controllers
 *  @details   Dq Controller:   DQ PI execution (FOC: current PI, DTC: flux/torque PI)
 *                              alpha-beta voltage reference generation
 *  @param[in]     
 *  @param[out]     
 *  @param[in]      
 *  @return        
 */
void MclDqCtrl__RunningHandler(MCL_DQ_CTRL_IO_F_TYPE* io, MCL_DQ_CTRL_PARAMS_TYPE* params)
{
    float32 vdc_ph;
    vdc_ph = *(io->Vdc_Sat) * SQRT3_INV * DQCTRL_M_INDEX;

    Pi_D.Err = *(io->D_Ref) - *(io->D_Est);
    Pi_Q.Err = *(io->Q_Ref) - *(io->Q_Est);

     // D - current controller limit update
    Pi_D.Upper_Limit = vdc_ph * params->Vd_Lim_Margin;
    Pi_D.Lower_Limit = -(Pi_D.Upper_Limit);

    // D - current regulator
    Pi__CalcPiF(&Pi_D);
    io->Vs_DQ->D = Pi_D.Out;

    // Q - current controller limit update
    Pi_Q.Upper_Limit = MC_SQRT_F((vdc_ph * vdc_ph) - ((io->Vs_DQ->D) * (io->Vs_DQ->D)));
    Pi_Q.Lower_Limit = -(Pi_Q.Upper_Limit);

    // Q - current regulator
    Pi__CalcPiF(&Pi_Q);

    io->Vs_DQ->Q = Pi_Q.Out;

    *(io->Vs_Q_Max) = Pi_Q.Upper_Limit;

    *(io->Pi_State_D) = Pi_D.Integ_K_1;
    *(io->Pi_State_Q) = Pi_Q.Integ_K_1;

    // inverse Park transformation - transforms rotor voltage D,Q --> Alpha,Beta
    ClrkPark__InverseParkF(io->Vs_DQ, io->Vs_Alpha_Beta, io->Sin_Cos_Theta_Flux_Voltage);
}




