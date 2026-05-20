/**
 *  @file        MotorSr_Wash_prm.h
 *  @brief       Safety Parameters WASH PUMP for 3-phase motors.
 *
 *               ==== AUTOMATIC GENERATED FILE! DO NOT TOUCH IT, USE EXCEL MACRO! ====
 *
 *  @details     This module defines all parameters of the field oriented control loop for WASH PUMP BLAC motors. Created in 28/02/2018 18:15:16
 *               Setting File Parameters for WASH PUMP HANNING NAR param
 *  @copyright   Copyright 2016.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL
 *
 */

#ifndef MOTORSR_WASH_PRM_H
#define MOTORSR_WASH_PRM_H


//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================


#include "Mci_prm.h" 


#if defined(INTERNAL_PARAMS_MCI_BD) || defined(MCI_PARAMETERS_LOADER_INTERNAL)
//FOC WASH PUMP Phisical Motor Control Parameters
//Motor Safety Table =  
//Motor ID =  
//Parameter = Typical Value Unit
//Motor ID = 0 n.a.
//Motor Safety Themal Model =  
//Motor Temperatures =  
//Parameter = Typical Value Unit
//OH Period = 1 s
//Init Value = 35 °C
//Low Temp Threshold = 110 °C
//High Temp Threshold = 140 °C
//Room Temperature = 25 °C
//Motor Thermal Capacitance = 1330 J/°C
//Iron Losses =  
//Parameter = Typical Value Unit
//a1 = 0 W/Speed
//a2 = 0 W/Speed^2
//Joule Losses =  
//Parameter = Typical Value Unit
//R winding = 6 Ohm
//Alpha winding = 0 Ohm/ °C
//Motor Thermal Conductance =  
//Parameter = Typical Value Unit
//Spin Speed Threshold = 20000 rpm
//G Tumbling = 1 W/°C
//G Tumbling 1 = 0 W/°C^2
//G Spinning = 0 W/°C




signed short int Motor_Sr_Params_SF[26] =
{
/*SafetyParamsCrc = Crc16 Calculated from Low Byte to High Byte*/                     0,\
/*SR_PARAM_MOTOR_USED = MOTOR_ID=*/                     0,\
/*OverHeating_Temp_Init = OHMotor Initi Value =*/                     35,\
/*OverHeating_Temp_Low = OHMotor Low Temp Thr =*/                     110,\
/*OverHeating_Temp_High = OHMotor HighTemp Thr =*/                     140,\
/*Dummy = 0 =*/                     0,\
/*Tamb = Room Temperature =*/                     25,\
/*SSpeed = Spin Speed Threshold =*/                     20000,\
/*Cmot_Inv = 1 / Motor Thermal Capacitance =*/                     6603,\
/* = */                     14917,\
/*Dt = OH Period =*/                     0,\
/* = */                     16256,\
/*A1 = A1 =*/                     0,\
/* = */                     0,\
/*A2 = A2 =*/                     0,\
/* = */                     0,\
/*Rwind = R winding=*/                     0,\
/* = */                     16576,\
/*Alfa_Wind = R winding=*/                     0,\
/* = */                     0,\
/*Gtumb = G Tumbling=*/                     0,\
/* = */                     16256,\
/*Gtumb1 = G Tumbling=*/                     0,\
/* = */                     0,\
/*Gtspin = G Spinning=*/                     0,\
/* = */                     0,\
};


#endif //


#endif //MOTORSR_WASH_PRM_H
