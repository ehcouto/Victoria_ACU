/**
 *  @file       MclFvt.h
 *  @brief      Macroblock Functional Verification Test - FVT
 *  @details    Define the basic commands to interface the application with the MclFvt
 *
 *---------------------------------------------------------------------------------------------------------------------
 *------------------- Copyright 2017.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL ---------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
#ifndef MCLFVT_H_
    #define MCLFVT_H_
#include "C_Extensions.h"
#include "MclCrossTypes.h"
#include "Mci.h"
#include "Mcl.h"

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
typedef struct
{
    // Adc Idle test parameters
    uint32 ADC_Idle_Average_Time;               //!< [s*Fc] averaging time of adc samples

    // Adc Injection test parameters
    float32 ADC_Injection_Current_Level;        //!< [A] Current level to inject in adc sensors test
    float32 ADC_Injection_Current_Rate;         //!< [A/s] Current rate to inject in adc sensors test
    float32 ADC_Injection_Position_Init;        //!< [deg] Injection initial position in adc sensors test
    float32 ADC_Injection_Position_Delta;       //!< [deg] Injection position increment in adc sensors test
    float32 ADC_Injection_Position_Rate;        //!< [deg/s] Injection position rate in adc sensors test
    uint32 ADC_Injection_Steps;                //!< [NA] Number of injection steps in adc sensors test

    uint32 ADC_Injection_Steady_Waiting_Time;   //!< [s*Fc] waiting time before starting the average of adc samples
    uint32 ADC_Injection_Average_Time;          //!< [s*Fc] averaging time of adc samples

    // Surge relay test parameters
    float32 Surge_Relay_Inj_Current_Level;      //!< [A] Current level to inject in surge relay test
    float32 Surge_Relay_Inj_Current_Rate;       //!< [A/s] Current rate to inject in surge relay test
    float32 Surge_Relay_Inj_Position_Init;      //!< [deg] Injection initial position in surge relay test
    float32 Surge_Relay_Inj_Position_Rate;      //!< [deg] Injection initial position in surge relay test

    uint32 Surge_Relay_Open_Waiting_Time;       //!< [s*Fc] waiting time before starting the average when relay is open
    uint32 Surge_Relay_Close_Waiting_Time;      //!< [s*Fc] waiting time before starting the average when relay is closed
    uint32 Surge_Relay_Average_Time;            //!< [s*Fc] averaging time of adc samples

    // Overcurrent test parameters
    float32 OC_Injection_Current_Level;         //!< [A] Current level to inject in overcurrent test
    float32 OC_Injection_Current_Rate;          //!< [A/s] Current rate to inject in overcurrent test
    float32 OC_Injection_Position_Init;         //!< [deg] Injection initial position in overcurrent test
    float32 OC_Injection_Position_Delta;        //!< [deg] Injection position increment in overcurrent test
    float32 OC_Injection_Position_Rate;         //!< [deg/s] Injection position rate in overcurrent test
    uint32 OC_Injection_Steps;                 //!< [NA] Number of injection steps in overcurrent test

    uint32 OC_Starting_Waiting_Time;            //!< [s*Fc] waiting time before starting the overcurrent test
    uint32 OC_Detection_Timeout;                //!< [s*Fc] timeout to detect the overcurrent failure
    uint32 OC_Restore_Timeout;                  //!< [s*Fc] timeout to detect the overcurrent failure

    uint32 OC_Overcurrent_Thr;                  //!< [adc] Overcurrent threshold to use during the fvt test

} MCL_FVT_PARAMS_TYPE;

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================

void MclFvt__Initialize(void);
void MclFvt__Entry(void);
void MclFvt__Exit(void);
void MclFvt__PwmHandler(void);
uint8 MclFvt__GuardCondition(void);
uint8 MclFvt__GetStatus(MCI_FVT_STATUS_TYPE this_status);
void MclFvt__GetResult(MCI_FVT_TEST_RESULT_TYPE *fvt_result);
BOOL_TYPE MclFvt__SetPending(void);
BOOL_TYPE MclFvt__SetParams(void*  fvt_params_address);
BOOL_TYPE MclFvt__GetParameterLoaded(void);
MCL_FVT_PARAMS_TYPE * MclFvt__GetParameters(void);


#endif /* MCLFVT_H_ */
