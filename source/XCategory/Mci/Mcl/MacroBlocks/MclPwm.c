/**
 *  @file
 *  @brief       Motor Control Loop Pwm.
 *  @details     This module implements the Pwm module.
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
#include "MclPwm.h"
#include "ClrkPark.h"
//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------
uint32 Debug_Disable_Dt;


//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------

static ABC_COOR_SYST_F_TYPE Vs_Abc_Line;           //!< output pwm duties from space vector modulation
static uint32 Sector;
static BOOL_TYPE Flat_Bottom_Request;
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
void MclPwm__ResetState(MCL_PWM_IO_F_TYPE* io)
{
    //Private variables reset

    //Voltage varaibles
    Vs_Abc_Line.A = 0.0f;
    Vs_Abc_Line.B = 0.0f;
    Vs_Abc_Line.C = 0.0f;


    //Output Reset
    io->Duty->A = 0.0f;
    io->Duty->B = 0.0f;
    io->Duty->C = 0.0f;

    io->Vs_ABC->A = 0.0f;
    io->Vs_ABC->B = 0.0f;
    io->Vs_ABC->C = 0.0f;

    Sector = 0;
    Flat_Bottom_Request = FALSE;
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
void MclPwm__Initialize(MCL_PWM_IO_F_TYPE* io)
{

	// reset MCL quantities
	MclPwm__ResetState(io);
	Debug_Disable_Dt = 0;
}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief     Pwm
 *  @details   Pwm:          DC voltage compensation
 *                           Deadtime compensation
 *                           PWM Duties generation
 *  @param[in]     
 *  @param[out]     
 *  @param[in]      
 *  @return        
 */
void MclPwm__RunningHandler(MCL_PWM_IO_F_TYPE* io)
{
    float32 temp32;


	// Speed Sign Current SWAP -begin
    if (io->ctrl_specific->Flags.bit.speed_sign != 0)
    {
       temp32 = io->Is_ABC->A;
       io->Is_ABC->A = io->Is_ABC->C;
       io->Is_ABC->C = temp32;
    }

	// Inverse Park Transform - transforms Alpha Beta stator voltage to ABC coordinate system
    ClrkPark__InverseClarkeF(io->Vs_Alpha_Beta, io->Vs_ABC);

    // Space Vector Modulation
    Sector = PwmModulation__SpaceVectorModulationF(*(io->Vdc_Sat), io->Vs_Alpha_Beta, &Vs_Abc_Line, Flat_Bottom_Request);

#ifndef COMPILE_4_SIMULINK
    if (Debug_Disable_Dt == 0)
    {
        // deadtime compensation
        PwmModulation__DeadtimeCompensationGradientF(io->Is_ABC, &Vs_Abc_Line);
    }
#endif

    // Speed Sign Duties SWAP
    io->Duty->B = Vs_Abc_Line.B;

    if (io->ctrl_specific->Flags.bit.speed_sign != 0)
    {
        io->Duty->A = Vs_Abc_Line.C;
        io->Duty->C = Vs_Abc_Line.A;

        temp32 = io->Vs_ABC->A;
        io->Vs_ABC->A = io->Vs_ABC->C;
        io->Vs_ABC->C = temp32;
    }
    else
    {
        io->Duty->A = Vs_Abc_Line.A;
        io->Duty->C = Vs_Abc_Line.C;
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief
 *
 *  @details
 */
void MclPwm__SetLowPowerMode(BOOL_TYPE request)
{
    Flat_Bottom_Request = request;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief
 *
 *  @details
 */
BOOL_TYPE MclPwm__IsLowPowerMode(void)
{
    return Flat_Bottom_Request;
}

