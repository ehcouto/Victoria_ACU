/*
 * MclCrossTypes.h
 *
 *  Created on: 12 apr 2018
 *      Author: lab.motori
 */

#ifndef MCLCROSSTYPES_H_
#define MCLCROSSTYPES_H_

#include "MclBasicTypes.h"
#include "MclSpecificTypes.h"

//! Motor control macro block - INPUT PROCESSING type definition - floating point
typedef struct
{
    //MclInputProcessing Input
    float32 *Vdc;                                    //!< [V] - DC-Bus Voltage
    ABC_COOR_SYST_F_TYPE *Is_ABC;                    //!< [A] - Motor phase currents
    float32 *Omega_Rot_Ref;                          //!< [rad_el/s] - rotor speed Reference

    //MclInputProcessing Output
    ALPHA_BETA_COOR_SYST_F_TYPE *Is_Alpha_Beta;       //!< [A] - Motor phase current in alpha-beta reference system
    float32 *Vs_Fw;                                  //!< [V] - Mininum Dc bus voltage filtered, used for field weakening
    float32 *Vdc_Sat;                                //!< [V] - Minimum Dc bus voltage, limited to avoid under-voltage
    float32 *Omega_Rot_Ref_Abs;                      //!< [rad_el/s] - Modulus of the rotor speed reference

    //Control specific
    MCL_CS_TYPE *ctrl_specific;                     //!< MCL control specific variables
} MCL_INPUT_PROC_IO_F_TYPE;



//! Motor control macro block - OBSERVER type definition
typedef struct
{
    // MclObserver Input
    ALPHA_BETA_COOR_SYST_F_TYPE *Is_Alpha_Beta;      //!< [A] - motor phase current in alpha-beta reference system
    ALPHA_BETA_COOR_SYST_F_TYPE *Vs_Alpha_Beta;      //!< [V] - motor phase voltage reconstructed in alpha-beta reference system
    float32 *Q_Ref;                                  //!< [A] - Q axis reference current
    float32 *Pi_State_D;                             //!< [V] - filtered output voltage on the D axis
    float32 *Pi_State_Q;                             //!< [V] - filtered output voltage on the Q axis
    float32 *Vdc;                                    //!< [V] - DC-Bus Voltage

    // MclObserver Output
    SIN_COS_F_TYPE *Sin_Cos_Theta_Flux_Voltage;      //!< sin/cos of rotor-flux position used in current park transformation
    DQ_COOR_SYST_F_TYPE *Is_Dq;                      //!< [A] - motor phase currents in dq reference system
    float32 *Omega_Flux_Est;                         //!< [rad/s] - observed rotor flux speed electrical
    float32 *Theta_Flux_Est_Voltage;                 //!< [rad] - observed rotor flux position
    float32 *Torque;                                 //!< [Nm] - estimated torque
    float32 *Power_Mech;                             //!< [W] - estimated mechanical power
    float32 *Power_Mech_Filt;                        //!< [W] - estimated mechanical power, low pass filtered
    float32 *Power_El;                               //!< [W] - estimated electrical power
    float32 *Omega_Rot_Est;                          //!< [rad/s] - observed rotor speed electrical
    float32 *Omega_Rot_Est_Mech;                     //!< [rad/s] - observed rotor speed mechanical
    float32 *Omega_Rot_Est_Mech_Abs;                 //!< [rad/s] - observed rotor speed mechanical, absolute value
    float32 *Theta_Rot_Est;                          //!< [rad] - Rotor Position
    float32 *Load_Angle;                             //!< [rad] - load angle

    MCL_CS_TYPE *ctrl_specific;                     //!< MCL control specific variables
} MCL_OBSERVER_IO_F_TYPE;



//! Motor control macro block - SPEED CONTROLLER type definition
typedef struct
{
    // MclSpeedCtrl Input
    float32 *Omega_Rot_Ref;                          //!< rotor speed reference value
    float32 *Omega_Rot;                              //!< rotor speed value

    // MclSpeedCtrl Output
    float32 *Torque_Ref;                             //!< Torque Reference value

    MCL_CS_TYPE *ctrl_specific;                    //!< MCL control specific variables
} MCL_SPEED_CTRL_IO_F_TYPE;



//! Motor control macro block - DQ REFERENCE type definition
typedef struct
{
    // MclDqReference Input
    float32 *Torque_Ref;                            //!< [Nm] - Torque Reference value
    DQ_COOR_SYST_F_TYPE *Is_Dq;                     //!< [A] - motor phase currents in dq reference system
    DQ_COOR_SYST_F_TYPE *Vs_Dq;                     //!< [V] - motor phase voltage in dq reference system
    float32 *Force_Q_Ref;                           //!< Force q-axis reference value
    float32 *Force_D_Ref;                           //!< Force d-axis reference value
    float32 *Vs_Q_Max;                              //!< [V] - Voltage limitation on the Q axis controller
    float32 *Vs_Fw;                                 //!< [V] - Mininum Dc bus voltage filtered, used for field weakening
    float32 *Omega_Rot_Ref_Abs;                     //!< [rad_el/s] - Modulus of the rotor speed reference

    // MclDqReference Output
    float32 *Q_Ref;                                 //!< d axis reference value
    float32 *D_Ref;                                 //!< q axis reference value

    MCL_CS_TYPE *ctrl_specific;                   //!< MCL control specific variables
} MCL_DQ_REF_IO_F_TYPE;



//! Motor control macro block - DQ CONTROLLER type definition
typedef struct
{
    //MclDQController Input
    float32 *D_Ref;                              //!< [A] - d axis reference value
    float32 *D_Est;                              //!< [A] - d axis feedback value
    float32 *Q_Ref;                              //!< [A] - q axis reference value
    float32 *Q_Est;                              //!< [A] - q axis feedback value
    SIN_COS_F_TYPE *Sin_Cos_Theta_Flux_Voltage;  //!< sin/cos for inverse park transformation
    DQ_COOR_SYST_F_TYPE *Force_Out_Volt;         //!< [V]- force dq output voltage
    float32 *Omega_Rot;                          //!< [rad/s or rpm] - rotor speed value
    float32 *Vdc_Sat;                            //!< [V] - Minimum Dc bus voltage, limited to avoid under-voltage

    //MclDQController Output
    DQ_COOR_SYST_F_TYPE *Vs_DQ;                  //!< [V] - motor phase voltage in dq reference system
    ALPHA_BETA_COOR_SYST_F_TYPE *Vs_Alpha_Beta;  //!< [V] - motor phase voltage in alpha-beta reference system
    float32 *Vs_Q_Max;                           //!< [V] - Voltage limitation on the Q axis controller
    float32 *Pi_State_D;                         //!< [V] - filtered output voltage on the D axis
    float32 *Pi_State_Q;                         //!< [V] - filtered output voltage on the Q axis

    //Control specific
    MCL_CS_TYPE *ctrl_specific;                //!< MCL control specific variables
} MCL_DQ_CTRL_IO_F_TYPE;



//! Motor control macro block - PWM MODULATION type definition
typedef struct
{
    //MclPwm Input
    float32 *Vdc_Sat;                                   //!< [V] - Minimum Dc bus voltage, limited to avoid under-voltage
    ALPHA_BETA_COOR_SYST_F_TYPE *Vs_Alpha_Beta;         //!< [V] - Motor phase voltage in alpha-beta reference system
    ABC_COOR_SYST_F_TYPE *Is_ABC;                       //!< [A] - Stator currents

    //MclPwm Output
    ABC_COOR_SYST_F_TYPE *Duty;                         //!< [%] - PWM Duties
    ABC_COOR_SYST_F_TYPE *Vs_ABC;                       //!< [V] - Motor phase voltages

    MCL_CS_TYPE *ctrl_specific;                       //!< MCL control specific variables
} MCL_PWM_IO_F_TYPE;


#endif /* MCLCROSSTYPES_H_ */
