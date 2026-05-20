/**
 *  @file       SRMCPwm_macros.h
 *  @brief      Basic description of file contents
 *
 *---------------------------------------------------------------------------------------------------------------------
 *------------------- Copyright 2012.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL ---------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
#ifndef SRMCPWM_MACROS_H_
#define SRMCPWM_MACROS_H_
//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================

#define SRMCPWM__LOADALLPWMVALUES(pwm_a, pwm_b, pwm_c)    {SRMCPwm__LoadAllPwmValues(pwm_a, pwm_b, pwm_c);}

#define SRMCPWM__GETMAXPWM()                              MTU.TCDRA
#define SRMCPWM__GET_DEAD_TIME()                          MTU.TDDRA
#define SRMCPWM__GET_LOWERS_ON_PWM()                      (0)

#define SRMCPWM__GET_PWM_A()                              (MTU.TCDRA - (MTU_BUF_A_PHASE))
#define SRMCPWM__GET_PWM_B()                              (MTU.TCDRA - (MTU_BUF_B_PHASE))
#define SRMCPWM__GET_PWM_C()                              (MTU.TCDRA - (MTU_BUF_C_PHASE))

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================
#endif // SRMCPWM_MACROS_H_


