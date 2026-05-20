/**
 *  @file       
 *  @defgroup   CLASS_B
 *
 *  @brief      Private parameters for the SRCurrentUnbalance module
 *
 *
 *  @copyright  Copyright 2019-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef SRCURRENTUNBALANCE_PRV_H_
#define SRCURRENTUNBALANCE_PRV_H_

//-------------------------------------- Include Files ----------------------------------------------------------------
#include "SRMotorSafetyMgr.h"
#include "SRTaskSequence.h"

//=====================================================================================================================
//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
//=====================================================================================================================
#define SR_CURRENTUNBALANCE_SETTINGFILE_SUPPORT         ENABLED

#define SR_CURRENTUNBALANCE_SETTINGFILE_PTR             SF_PTR_MCU_CLASSB_ALGORITHMS
#define SR_CURRENTUNBALANCE_SETTINGFILE_DISPL           SF_DISPL_MOTOR_SR_PARAMS_CURRENT_UNBALANCE

#if (SR_CURRENTUNBALANCE_SETTINGFILE_SUPPORT == ENABLED)
#define SR_CURRENTUNBALANCE_SQUARED_CURR_THR            SR_Current_Unbalance_Params_Displ.Squared_Current_Thr
#define SR_CURRENTUNBALANCE_THRESHOLD_PERC              SR_Current_Unbalance_Params_Displ.Unbalance_Perc_Thr
#define SR_CURRENTUNBALANCE_COUNTER_THRESHOLD           (SR_Current_Unbalance_Params_Displ.Counter_Thr / 4)          // from 40 Hz to 10 Hz
#define SR_CURRENTUNBALANCE_FAULT_TIMEOUT               (SR_Current_Unbalance_Params_Displ.Fault_Timeout_Thr / 4)    // from 40 Hz to 10 Hz
#else
#define SR_CURRENTUNBALANCE_SQUARED_CURR_THR            (0.02f) // A^2
#define SR_CURRENTUNBALANCE_THRESHOLD_PERC              (0.40f) // 40 %
#define SR_CURRENTUNBALANCE_COUNTER_THRESHOLD           400     // 10s @ 40 Hz
#define SR_CURRENTUNBALANCE_FAULT_TIMEOUT               120     // 3s @ 40 Hz
#endif
// SRFlow macros
#define SR_CURRENTUNBALANCE_FLOW_INITIALIZE_BEGIN()
#define SR_CURRENTUNBALANCE_FLOW_INITIALIZE_END()       SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_INIT, SRTASKSEQUENCE_APPL_INIT_SRCURRENTUNBALANCE)

#define SR_CURRENTUNBALANCE_MAIN_FLOW_HANDLER_BEGIN()   
#define SR_CURRENTUNBALANCE_MAIN_FLOW_HANDLER_END()     SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_SRCURRENTUNBALANCE_EXECUTED)

#endif // SRCURRENTUNBALANCE_PRV_H_
