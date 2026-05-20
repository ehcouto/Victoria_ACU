/*
 * PlantModels.h
 *
 *  Created on: 12 set 2019
 *      Author: BEATOA
 */

#ifndef PLANT_MODELS_H_
#define PLANT_MODELS_H_

#include "C_Extensions.h"
#include "MclBasicTypes.h"
#include "PlantModels_prm.h"
//#include "McMathCalc_macros.h"

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================


typedef struct {
    //Model parameters - Electrical
    float32  IdScaled;
    float32  IqScaled;
    float32  WIdScaled;
    float32  WIqScaled;
    float32  WPhimScaled;
    float32  UdScaled;
    float32  UqScaled;
    float32  TorquePhimScaled;
    float32  TorqueRelScaled;
    float32  PolePairs;
} MOTOR_MODEL_ELECTRICAL_PM_PARAMETERS_TYPE;

typedef struct {

    DQ_COOR_SYST_F_TYPE  Idq;     //!< Current on dq-axis
    float32  Phird;               //!< rotor flux module in Q17.15 notation
    float32  ThetaFlux;           //!< rotor flux position in Q1.15 notation
    float32  OmegaFlux;           //!< rotor flux speed in Q17.15 notation
    SIN_COS_F_TYPE  SinCosFlux;   //!< sin/cos of rotor-flux position used in park trasformation
    float32  TorqueM;
} MOTOR_MODEL_ELECTRICAL_STATE_TYPE;


typedef struct {
    //Model parameters - Mechanical
    // Mechanical parameters
    float32 IntegOmega;
    float32  AdScaled;
    float32 IntegTheta;
} MOTOR_MODEL_MECHANICAL_PARAMETERS_TYPE;


typedef struct {
    float32  TorqueR;     //!< load torque in Q17.15 notation
    float32  ThetaRot;    //!< rotor flux position in Q1.15 notation
    float32  OmegaRot;    //!< rotor flux speed in Q17.15 notation
} MOTOR_MODEL_MECHANICAL_STATE_TYPE;

typedef struct {
    BOOL_TYPE PWMFailure;  //HW Overcurrent
}MOTOR_MODEL_HWMOCKUP_TYPE;


typedef struct {
    ABC_COOR_SYST_TYPE IsABC;
    sint32 Vdc;
}MOTOR_MODEL_ADCSAT_TYPE;

typedef MOTOR_MODEL_ELECTRICAL_PM_PARAMETERS_TYPE MOTOR_MODEL_ELECTRICAL_PARAMETERS_TYPE;


typedef struct
{
    // INPUT -- Motor Model
    ABC_COOR_SYST_F_TYPE  Duty;
    ALPHA_BETA_COOR_SYST_F_TYPE    StatorVoltages;   //!< Stator Voltages - alpha beta
    // State -- Motor Model
    MOTOR_MODEL_ELECTRICAL_STATE_TYPE ElectricalState;
    MOTOR_MODEL_MECHANICAL_STATE_TYPE MechanicalState;

    // OUTPUT -- Motor Model
    ABC_COOR_SYST_F_TYPE  IsABC;      //!< motor phase current in ABC reference used in FOC loop
    float32 Vdc;                     //!< dc-bus voltage in Q17.15 notation

    //Parameters
    MOTOR_MODEL_ELECTRICAL_PARAMETERS_TYPE ElectricalParams;
    MOTOR_MODEL_MECHANICAL_PARAMETERS_TYPE MechanicalParams;

    MOTOR_MODEL_HWMOCKUP_TYPE Hw_Mockup;
    uint8 PwmFlag;
    MOTOR_MODEL_ADCSAT_TYPE ADC_sat;
} MOTOR_MODEL_TYPE;


extern MOTOR_MODEL_TYPE Motor_Model;
extern sint16 Inverter_Model_Temp_ADC;


//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================


void PlantModels__Initialize(void);
void PlantModels__Loop(void);
void PlantModels__SetDuty(uint16 pwm_a, uint16 pwm_b, uint16 pwm_c);
void PlantModels__SetPwmStatus(uint8 status);
void PlantModels__25msHandler(void);
void PlantModels__FastIsrAnalysis(void);


#endif /* PLANT_MODELS_H_ */
