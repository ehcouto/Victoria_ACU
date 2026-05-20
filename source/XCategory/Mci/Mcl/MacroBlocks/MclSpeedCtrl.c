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
#include "MclSpeedCtrl.h"

//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------
// Pi controller parameters structures - public for LUT
PI_CONTROLLER_F_TYPE Pi_Speed; //!< Speed PI parameters

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
// TODO: need to define somewhere the "base quantities", at least to calculate some limits
#define HIGH_SPEED_THR                  (0.2f * 5500.0f / 60.0f * 2 * PI)

typedef struct
{
	float32 Prop_Gain; //!< proportional gain
	float32 Integ_Gain; //!< integral gain
}PI_PARAMS_STRUCTURE_TYPE;		// structure for Update Speed Regulator


// Counters
static uint16 SpeedCtrlLoop_Cnt;    //!< counter used to activate the speed-control loop

// Pi controller state
static float32 Pi_State_Speed_BckUp; //!< Speed PI state backup for antiwindup issue at high speed

//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------

//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================





//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Reset all Mcl Speed Controller quantities.
 *  @details    This routine reset all Speed Controller quantities, it has to be called at every time the pwm is switched off (motor stop or free down ramp).
 *
 *
 *  @param[in]     
 *  @param[out]
 *  @return        
 */
void MclSpeedCtrl__ResetState(MCL_SPEED_CTRL_IO_F_TYPE* io)
{
    //Private variables reset
    SpeedCtrlLoop_Cnt = 0;

    //Reset PI State
    Pi_Speed.Integ_K_1 = 0.0f;

    //Reset PI Error
    Pi_Speed.Err = 0.0f;

    //Output Reset
    *(io->Torque_Ref) = 0.0f;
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
void MclSpeedCtrl__Initialize(MCL_SPEED_CTRL_IO_F_TYPE* io, MCL_SPEED_CTRL_PARAMS_TYPE* params)
{
	// reset MCL quantities
    MclSpeedCtrl__ResetState(io);

    Pi_Speed.Kp = params->Prop_Gain_Speed;
    Pi_Speed.Ki = params->Integ_Gain_Speed;
    Pi_Speed.Upper_Limit = params->Torque_Ref_Max;
    Pi_Speed.Lower_Limit = params->Torque_Ref_Min;
}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief     Speed Controller
 *  @details   Speed Controller: speed PI execution
 *                              torque reference generation
 *  @param[in]     
 *  @param[out]     
 *  @param[in]      
 *  @return        
 */
void MclSpeedCtrl__RunningHandler(MCL_SPEED_CTRL_IO_F_TYPE* io, MCL_SPEED_CTRL_PARAMS_TYPE* params)
{
    float32 speed_reference;
    SpeedCtrlLoop_Cnt++;

    if(SpeedCtrlLoop_Cnt >= (params->Isr_Thr))
    {
        SpeedCtrlLoop_Cnt = 0;

        if (io->ctrl_specific->Control_Mode < INJECTION_STARTUP)
        {
            // IRP in execution -> speed control stopped
            Pi_Speed.Upper_Limit = params->Torque_Ref_Max;
            Pi_Speed.Lower_Limit = params->Torque_Ref_Min;

            if(io->ctrl_specific->Control_Mode == ALIGNMENT)
            {
                /* Alignment or OpenLoop */
               *(io->Torque_Ref) = *(io->Torque_Ref) + params->Torque_Delta;

               if(*(io->Torque_Ref)  > params->Torque_Startup)
               {
                   *(io->Torque_Ref)  = params->Torque_Startup;
               }
            }
            else if(io->ctrl_specific->Control_Mode == STARTUP_OBSERVER)
            {
                // Startup Observer
                if (io->ctrl_specific->Flags.bit.startup_failed != 0)
                {
                   *(io->Torque_Ref) = params->Torque_Boost;
                }
                else
                {
                   *(io->Torque_Ref) = params->Torque_Startup;
                }

                Pi_Speed.Integ_K_1 = *(io->Torque_Ref);
            }
        }
        else
        {
            // IRP done --> close loop
            speed_reference = *(io->Omega_Rot_Ref);
            if(speed_reference < (params->Close_Loop_Speed))
            {
                speed_reference = (params->Close_Loop_Speed);
            }

        	Pi_Speed.Err = speed_reference - *(io->Omega_Rot);
        	Pi__CalcPiBackCalcF(&Pi_Speed);
        	*(io->Torque_Ref) = Pi_Speed.Out;

            // High Speed Limitation Issue Fix - Speed Integral State is frozen when the output is limited
            if(*(io->Omega_Rot_Ref) > HIGH_SPEED_THR)
        	{
        		if(*(io->Torque_Ref) == Pi_Speed.Upper_Limit)
        		{
        			if(Pi_State_Speed_BckUp <= Pi_Speed.Upper_Limit)
        			{
                        Pi_Speed.Integ_K_1 = Pi_State_Speed_BckUp;
        			}
        		}
        	}
            Pi_State_Speed_BckUp = Pi_Speed.Integ_K_1;
        }
    }
}




//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Set speed controller gains.
 *  @details
 *
 * @return  TRUE - value accepted
 *          FALSE - value denied - default answer.
 */

BOOL_TYPE MclSpeedCtrl__SetSpeedRegGains(uint32 PiParams)
{
	BOOL_TYPE value_accepted;
	PI_PARAMS_STRUCTURE_TYPE *pi_params;

	pi_params = (PI_PARAMS_STRUCTURE_TYPE*) PiParams;

	value_accepted = FALSE;

	Pi_Speed.Kp = pi_params->Prop_Gain;
	Pi_Speed.Ki = pi_params->Integ_Gain;

	value_accepted = TRUE;

	return(value_accepted);
}




//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Set speed controller limitation.
 *  @details
 *
 * @return  TRUE - value accepted
 *          FALSE - value denied - default answer.
 */

BOOL_TYPE MclSpeedCtrl__SetSpeedRegLimit(MCL_SPEED_LIMITS_TYPE write_data, float32 value)
{
	BOOL_TYPE value_accepted;

    switch(write_data)
    {
        case MCL_SPEED_LIMITS_UPPER_TYPE:
            Pi_Speed.Upper_Limit = value;
            break;

        case MCL_SPEED_LIMITS_LOWER_TYPE:
            Pi_Speed.Lower_Limit = value;
            break;

        default:
            // Left blank intentionally
            break;
    }

	value_accepted = TRUE;

	return(value_accepted);
}








