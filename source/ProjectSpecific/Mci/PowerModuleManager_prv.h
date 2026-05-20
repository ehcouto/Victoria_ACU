/**
 *  @file       
 *
 *  @brief      Basic description of file contents
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>	
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2019-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef _POWERMODULEMANAGER_PRV_H_
#define _POWERMODULEMANAGER_PRV_H_

#include "MathCalc.h"
#include "Mci.h"
#include "Mcl.h"
//=====================================================================================================================
//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
//=====================================================================================================================

#define POWERMODULEMGR_INV_TEMP_THR_LOW          PowerModuleMgr_Params_Displ->Inv_Temp_Thr_Low  //65
#define POWERMODULEMGR_INV_TEMP_THR_HIGH         PowerModuleMgr_Params_Displ->Inv_Temp_Thr_High //90

#define POWERMODULEMGR_MODULATION_WINDOW         ((PowerModuleMgr_Params_Displ->Modulation_Window * 5) / 4)//200 // 5s @ 40 Hz -> 50 Hz

#define POWERMODULEMGR_I_RMS_THR_LOW             0.8f
#define POWERMODULEMGR_I_RMS_THR_HIGH            1.1f
#define POWERMODULEMGR_I_RMS_THR_LOW_S16         PowerModuleMgr_Params_Displ->I_Rms_Thr_Low     //IQMATH__IQ16(POWERMODULEMGR_I_RMS_THR_LOW)
#define POWERMODULEMGR_I_RMS_THR_HIGH_S16        PowerModuleMgr_Params_Displ->I_Rms_Thr_High    //IQMATH__IQ16(POWERMODULEMGR_I_RMS_THR_HIGH)

#define POWERMODULEMGR__GET_INVERTER_TEMP()      (Mci__GetAnalog(MOTOR0, MCI_AI_INVERTER_TEMP_S16)>>16)
#define POWERMODULEMGR__GET_I_RMS_S16()          Mci__GetAnalog(MOTOR0, MCI_AI_RMS_MOTOR_CURRENT_S16)

#define POWERMODULEMGR__IS_STABLE()              Mci__GetDigital(MOTOR0, MCI_DI_REACHED_TARGET_SPEED)
#define POWERMODULEMGR__IS_MOTOR_RUNNING()       Mci__GetDigital(MOTOR0, MCI_DI_MOTOR_RUNNING)
#define POWERMODULEMGR__IS_LOW_POWER()           Mcl__GetDigital(MCL_READ_LOW_POWER_MOD_ENABLED)
#define POWERMODULEMGR__ENTER_LOW_POWER()        Mcl__SetDigital(MCL_WRITE_SET_LOW_POWER_MOD)
#define POWERMODULEMGR__EXIT_LOW_POWER()         Mcl__ResetDigital(MCL_WRITE_SET_LOW_POWER_MOD)

#endif // _POWERMODULEMANAGER_PRV_H_
