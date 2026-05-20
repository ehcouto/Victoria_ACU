/**
 *  @file
 *  @brief       Motor Control Loop 3-phase motors.
 *  @details     This module implements the motor oriented control loop for 3-phase motors (DD, BPM, CIM).
 *  @author      alessio.beato/luigi.fagnano  (only temporary, since it is not integrated in MKS)
 *  $Header: FOC/Mcl.h 1.3 2015/11/05 11:53:55CET Marcelo Silva (SILVAMC) Exp  $
 * @copyright Copyright 2012 - $Date: 2015/11/05 11:53:55CET $. Whirlpool Corporation. All rights reserved � CONFIDENTIAL
*/
/*
 *
 *---------------------------------------------------------------------------------------------------------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
#ifndef MCL_H_
    #define MCL_H_


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"

#include "MclInputProc.h"
#include "MclObserver.h"
#include "MclSpeedCtrl.h"
#include "MclDqRef.h"
#include "MclDqCtrl.h"
#include "MclPwm.h"
#include "SpeedRefGen.h"

#include "MclCrossTypes.h"

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================

typedef enum
{
    MCL_READ_STARTING_FINISHED,
    MCL_READ_RUNNING_FINISHED,
    MCL_READ_STOPPING_FINISHED,
    MCL_READ_PARAMETERS_LOADED,
    MCL_READ_LOW_POWER_MOD_ENABLED,
} MCL_GET_DIGITAL_DATA_ENUM;


//! Error definition to application
typedef enum
{
    MCL_ERROR_ANY_ERROR_FOUND = 0,                  //!<  0 - [T/F] Any error found?
    MCL_ERROR_UNDER_CURRENT,                        //!<  1 - [T/F] DC bus link over current detected
    MCL_ERROR_LOCKED_ROTOR_AT_STARTUP,              //!<  2 - [T/F] Locked rotor detected at startup
    MCL_ERROR_LOCKED_ROTOR_IN_RUNNING,              //!<  3 - [T/F] Locked rotor detected in running
    MCL_ERROR_OBSERVER,                             //!<  4 - [T/F] Observer condition detected
    MCL_ERROR_MAX_SPEED,                            //!<  5 - [T/F] Observer condition detected
    MCL_ERROR_MIN_TORQUE_REF,                       //!<  6 - [T/F] Observer condition detected

    MCL_ERROR_NR_OF_DI                              //!< Total declared of digital inputs
} MCL_ERROR_TYPE;

typedef enum
{
    MCL_WRITE_STOP_COAST_DOWN_REQ,              //!< Request to stop motor using coast down (turn off all IGBTs)
    MCL_WRITE_STOP_LOWERS_ON_REQ,               //!< Request to stop motor using lowers on (turn on only lower IGBTs)
    MCL_WRITE_STOP_REQ,                         //!< Request to stop motor using using controllers
    MCL_WRITE_INJECTION_DC_VOLTAGE,             //!< Request to inject DC voltage
    MCL_WRITE_INJECTION_AC_VOLTAGE,             //!< Request to inject AC voltage
    MCL_WRITE_INJECTION_DC_CURRENT,             //!< Request to inject DC current
    MCL_WRITE_INJECTION_AC_CURRENT,             //!< Request to inject AC current
    MCL_WRITE_ALL_INJECTION_METHOD,             //!< Request to all methods of injection.
    MCL_WRITE_SET_FVT_MODE,                     //!< Request to enter FVT mode
    MCL_WRITE_SET_LOW_POWER_MOD,
} MCL_SET_DIGITAL_DATA_ENUM;


//! Analog outputs from application
typedef enum
{
    MCL_AO_SPEED_LOOP_GAIN_TABLE_INDEX = 0,     //!< 0 - Select index of speed loop gain table
    MCL_AO_SOFTSTART_COUNTER_INDEX,             //!< 1 - Select index of soft start counter
    MCL_AO_SPEED_LIMIT_INDEX,                   //!< 2 - Select index of speed controller limit
    MCL_AO_NR_OF_AO                             //!< Total of declared analog outputs
} MCL_AO_TYPE;


typedef enum
{
    MCL_AI_ROTOR_SHAFT_POSITION_DEG_X1024 = 0,      //!< 01 - Estimated rotor position in deg -x2^10A
    MCL_AI_ROTOR_SHAFT_SPEED_RPM_X1024,             //!< 02 - Estimated rotor shaft speed in RPM -x2A^10
    MCL_AI_ELETROMAGNETIC_TORQUE_NM_X1024,          //!< 03 - Rotor shaft speed reference in RPM -x2A^4
    MCL_AI_ROTOR_SHAFT_SPEED_REFERENCE_RPM_X16,     //!< 04 - Estimated Eletromagnetic torque in Nm A-x2^10
    MCL_AI_RMS_MOTOR_CURRENT,                       //!< 05 - RMS Motor current                     A
    MCL_AI_MEAN_ROTOR_SPEED,                        //!< 06 - Mean rotor speed calculation          A
    MCL_AI_GET_STATOR_TEMPERATURE_x10,              //!< 07 - Get stator temperature x10
    MCL_AI_ACTUAL_SPEED_RPM,                        //!< 08 - Get motor speed in RPM
    MCL_AI_SPEED_REFERENCE_RPM_X10,                 //!< 09 - Get reference speed in RPM x10
    MCL_AI_SPEED_REFERENCE_RPM,                     //!< 10 - Get reference speed in RPM
    MCL_AI_MAX_TORQUE_REF_Q15,
    MCL_AI_NR_OF_AI                                 //!< Total of declared analog outputs
} MCL_AI_TYPE;


typedef struct
{
    float32 I_Max_Motor_Current;        //!< [A]

} MCL_PROTECTIONS_PARAMS_TYPE;


// Mcl parameters definition
typedef struct
{
    //Input Processing Parameters
    MCL_INPUT_PROC_PARAMS_TYPE Input_Proc_Prm;

    //Observer Parameters
    MCL_OBSERVER_PARAMS_TYPE Observer_Prm;

    //Speed Controller Parameters
    MCL_SPEED_CTRL_PARAMS_TYPE Speed_Ctrl_Prm;

    //DQ Reference Generator Controller Parameters
    MCL_DQ_REF_PARAMS_TYPE DQ_Ref_Prm;

    //DQ Controllers Parameters
    MCL_DQ_CTRL_PARAMS_TYPE DQ_Ctrl_Prm;

    // Hardware Parameters
    MCL_PROTECTIONS_PARAMS_TYPE Hw_Prm;

} MCL_PARAMS_DISPL1_TYPE;

// Mcl field weakening parameters definition
typedef struct
{
    // DQ ref field weakening parameters
    float32 Prop_Gain_Voltage;           //!< voltage controller proportional gain
    float32 Integ_Gain_Voltage;

} MCL_PARAMS_DISPL2_TYPE;

typedef struct
{
    // Mcl Input
    ABC_COOR_SYST_F_TYPE  Is_ABC;                //!< Motor Phase Currents
    float32 Vdc;                                 //!< DC-Bus Voltage
    float32 Speed_Rot_Ref;                       //!< Speed Reference
  
    sint32 Manual_Injection_Level;              //!< define the peak level for manual injection according to the user request
    sint32 Manual_Injection_Level_Rate;         //!< Rate change of the level in level/s
    sint32 Manual_Injection_Param;              //!< Depends on user request
    sint32 Manual_Injection_Param_Rate;         //!< Rate change of the parameter in parameter/s

    // Mcl Output
    ABC_COOR_SYST_F_TYPE  Duty;                  //!< PWM Duties
    ABC_COOR_SYST_F_TYPE  Vs_ABC;                //!< Motor Phase voltages
    uint8 Lowers_On;                             //!< Turn on all lowers IGBTs
    uint8 All_Devices_Off;                       //!< Turn off all gates of IGBTs
    float32 Omega_Rot_Est;                       //!< Estimated Rotor Speed electrical
    float32 Omega_Rot_Est_Mech;                  //!< Estimated Rotor Speed mechanical
    float32 Theta_Rot_Est;                       //!< Estimated Rotor Position
    float32 Power_Mech;                          //!< Motor mechanical Power
    float32 Power_Mech_Filt;                     //!< Motor mechanical Power Filtered
    float32 Power_El;                            //!< Motor electrical Power
    float32 Torque;                              //!< Estimated Torque

} MCL_IO_TYPE;


// FOC parameters definition
typedef struct
{
    //! Mcl Input Processing Output
    ALPHA_BETA_COOR_SYST_F_TYPE    Is_Alpha_Beta;   //!< motor phase current in alpha-beta reference system
    ALPHA_BETA_COOR_SYST_F_TYPE    Vs_Alpha_Beta;   //!< motor phase voltage reconstructed in alpha-beta reference system
    DQ_COOR_SYST_F_TYPE  Is_Dq;                     //!< motor phase current in D-Q reference system
    DQ_COOR_SYST_F_TYPE  Vs_Dq;                     //!< motor phase voltage in D-Q reference system
    SIN_COS_F_TYPE    Sin_Cos_Theta_Flux_Voltage;   //!< sin/cos of rotor-flux position used in voltage inverse park transformation
    float32 Vs_Fw;                                  //!< DC-Bus Voltage Field Weakening value
    float32 Vdc_Sat;                                //!< DC-Bus Voltage Saturated value
    float32 Vs_Q_Max;                               //!< Vd voltage upperlimit
    float32 Omega_Rot_Abs;                          //!< Motor Speed Absolute value (CIM: From Tacho, BPM: From Observer)
    float32 Omega_Rot;                              //!< Motor Speed value (CIM: From Tacho, BPM: From Observer)
    float32 Omega_Rot_Ref_Abs;                      //!< Speed Reference Absolute value
    float32 Omega_Rot_Est_Mech_Abs;                 //!< Estimated rotor mechanical speed, absolute value
    float32 Omega_Flux_Est;                         //!< estimated rotor flux speed
    float32 Theta_Flux_Est;                         //!< estimated rotor-flux position
    float32 Theta_Flux_Est_Voltage;                 //!< estimated rotor-flux position compensated for voltage transformation
    float32 Torque_Ref;                             //!< Torque Reference value
    float32 D_Ref;                                  //!< (FOC: current Id, DTC: flux reference)
    float32 Q_Ref;                                  //!< (FOC: current Iq, DTC: torque reference)
    uint32 Sector;                                  //!< SVM Sector
    float32 Pi_State_D;                             //!< state of d-axis current regulator
    float32 Pi_State_Q;                             //!< state of q-axis current regulator
    float32 Is_Rms;                                 //!< [A] RMS motor current
} MCL_QUANTITIES_TYPE;


extern MCL_IO_TYPE Mcl_IO;
extern MCL_CS_TYPE Mcl_Cs;
extern MCL_QUANTITIES_TYPE Mcl_Quantities;
extern MCL_PARAMS_DISPL1_TYPE* Mcl_Params_Displ1;
//Input Output Structures declarations ------ end

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================


void Mcl__Initialize(void);
void Mcl__ParamsInitialize(void);
void Mcl__250usHandler(void);
void Mcl__1msHandler(void);
void Mcl__5msHandler(void);
void Mcl__25msHandler(void);
void Mcl__StartingInitialize(void);
void Mcl__StartingReset(void);
void Mcl__StartingHandler(void);
void Mcl__RunningReset(void);
void Mcl__RunningHandler(void);
void Mcl__StoppingReset(void);
void Mcl__StoppingHandler(void);
void Mcl__ManualReset(void);
void Mcl__ManualHandler(void);

void Mcl__ResetAll(void);

BOOL_TYPE Mcl__GetError(MCL_ERROR_TYPE read_error);
BOOL_TYPE Mcl__GetDigital(MCL_GET_DIGITAL_DATA_ENUM read_bit);
BOOL_TYPE Mcl__SetDigital(MCL_SET_DIGITAL_DATA_ENUM set_bit);
BOOL_TYPE Mcl__ResetDigital(MCL_SET_DIGITAL_DATA_ENUM reset_bit);
BOOL_TYPE Mcl__SetAnalog(MCL_AO_TYPE write_data, sint32 value);
sint32    Mcl__GetAnalog(MCL_AI_TYPE write_data);

BOOL_TYPE Mcl__SetParams(void*  mcl_params_address);

#endif // MCL_H_
