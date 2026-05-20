/*
 * PlantModels_prm.h
 *
 *  Created on: 12 set 2019
 *      Author: BEATOA
 */

#ifndef PLANTMODELS_PRM_H_
#define PLANTMODELS_PRM_H_

#include "C_Extensions.h"

#define PLANTMODELS DISABLED


#define HIL_MIN_SPEED_TORQUE      0.0f

#define MC_VDC					  325.0f
//#define BASE_CURRENT			  8.22f
//#define BASE_VOLTAGE			  444.0f
#define ADC_OFFSET				  (sint32)(4096.0f/2.0f)
#define ADC_MAX                   4096


#define WASH_PUMP_MOTOR  0
#define DRAIN_PUMP_MOTOR 1

#define FILL_WATER_MODEL
#define PUMP_MECHANICS
  // Base Values
  // Name    Value
  // BaseCurrent    8.22
  // BaseVoltage    256
  // BaseBusVoltage    444
  // BaseSpeed    19800
  // BaseTorque    4
  // BaseTheta    3.142
  // Motor Parameters
  // Name    Value
  // Rs    1.88
  // Lq    0.0205
  // Ld    0.0147
  // LdSat    0.001
  // Phim    0.072
  // p    4
  // TsSlow    0.002
  // Ts    0.000125
  // Mechanical Motor Parameters
  // Name    Value
  // J    0.6899
  // Ad    3
  // TR    1
  // Ts    0.000125
  // Current Controller
  // Name    Value
  // Kp    64.75
  // Ki    8268.75
  // UpperLimit    190
  // LowerLimit    -190
  // Ts    0.000125
  // Speed Controller
  // Name    Value
  // Kp    0.005
  // Ki    0.025
  // UpperLimit    6

// PM Motor parameters
#define MOTOR_RS           24.000f
#define MOTOR_LD           0.0751f
#define MOTOR_LQ           0.0751f
#define MOTOR_TS           0.000100f
#define MOTOR_PHIM         0.082f
#define MOTOR_J            0.000689f
#define MOTOR_AD           0.00000145f    // based on 2400rpm - 90Nmm; 3200rpm - 160Nmm; 3400rpm - 190Nmm
#define MOTOR_POLE_PAIRS   3.0f


#define MOTORMODEL_PARAMS_FLOAT_0  (1.0f-(MOTOR_RS * MOTOR_TS)/MOTOR_LD)         //Idscaled
#define MOTORMODEL_PARAMS_FLOAT_1  (1.0f-(MOTOR_RS * MOTOR_TS)/MOTOR_LQ)         //Iqscaled
#define MOTORMODEL_PARAMS_FLOAT_2  (MOTOR_TS * MOTOR_LQ / MOTOR_LD)              //WIdScaled
#define MOTORMODEL_PARAMS_FLOAT_3  (MOTOR_TS * MOTOR_LD / MOTOR_LQ)              //WIqScaled
#define MOTORMODEL_PARAMS_FLOAT_4  (MOTOR_TS * MOTOR_PHIM / MOTOR_LQ)            //WPhimScaled
#define MOTORMODEL_PARAMS_FLOAT_5  (MOTOR_TS / MOTOR_LD)                         //Udscaled
#define MOTORMODEL_PARAMS_FLOAT_6  (MOTOR_TS / MOTOR_LQ)                         //Uqscaled
#define MOTORMODEL_PARAMS_FLOAT_7  (1.5f * MOTOR_POLE_PAIRS * MOTOR_PHIM)        //TorquePhimScaled
#define MOTORMODEL_PARAMS_FLOAT_8  (1.5f * MOTOR_POLE_PAIRS * MOTOR_PHIM * (MOTOR_LD - MOTOR_LQ))  //TorqueRelScaled
#define MOTORMODEL_PARAMS_FLOAT_9  (MOTOR_TS)                                    //ThetaScaled
#define MOTORMODEL_PARAMS_FLOAT_10 (MOTOR_TS / MOTOR_J)                          //KMeccScaled
#define MOTORMODEL_PARAMS_FLOAT_11 (MOTOR_AD)                                    //KAdScaled
#define MOTORMODEL_PARAMS_FLOAT_12 (MOTOR_POLE_PAIRS)



// PM Motor parameters
#define DRAIN_RS           40.500f
#define DRAIN_LD           0.140f
#define DRAIN_LQ           0.140f
#define DRAIN_TS           0.000100f
#define DRAIN_PHIM         0.089f
#define DRAIN_J            0.0000689f
#define DRAIN_AD           0.0000004185435613f // based on 2400rpm --> 47Nmm
#define DRAIN_POLE_PAIRS   1.0f


#define DRAINMODEL_PARAMS_FLOAT_0  (1.0f-(DRAIN_RS * DRAIN_TS)/DRAIN_LD)         //Idscaled
#define DRAINMODEL_PARAMS_FLOAT_1  (1.0f-(DRAIN_RS * DRAIN_TS)/DRAIN_LQ)         //Iqscaled
#define DRAINMODEL_PARAMS_FLOAT_2  (DRAIN_TS * DRAIN_LQ / DRAIN_LD)              //WIdScaled
#define DRAINMODEL_PARAMS_FLOAT_3  (DRAIN_TS * DRAIN_LD / DRAIN_LQ)              //WIqScaled
#define DRAINMODEL_PARAMS_FLOAT_4  (DRAIN_TS * DRAIN_PHIM / DRAIN_LQ)            //WPhimScaled
#define DRAINMODEL_PARAMS_FLOAT_5  (DRAIN_TS / DRAIN_LD)                         //Udscaled
#define DRAINMODEL_PARAMS_FLOAT_6  (DRAIN_TS / DRAIN_LQ)                         //Uqscaled
#define DRAINMODEL_PARAMS_FLOAT_7  (1.5f * DRAIN_POLE_PAIRS * DRAIN_PHIM)        //TorquePhimScaled
#define DRAINMODEL_PARAMS_FLOAT_8  (1.5f * DRAIN_POLE_PAIRS * DRAIN_PHIM * (DRAIN_LD - DRAIN_LQ))  //TorqueRelScaled
#define DRAINMODEL_PARAMS_FLOAT_9  (DRAIN_TS)                                    //ThetaScaled
#define DRAINMODEL_PARAMS_FLOAT_10 (DRAIN_TS / DRAIN_J)                          //KMeccScaled
#define DRAINMODEL_PARAMS_FLOAT_11 (DRAIN_AD)                                    //KAdScaled
#define DRAINMODEL_PARAMS_FLOAT_12 (DRAIN_POLE_PAIRS)

#define DRAIN_FLOW_RATE                 1.92e-5f  // based on 16 sec for draining 4.5l at 3500rpm (including sampling time coefficient - 25ms)
#define DRAIN_FLOW_RATE_THRESHOLD_SPEED 1000.0f/60.0f*6.28f
#define DRAIN_AD_ZERO_WATER       DRAIN_AD/3.0f
#define MOTOR_AD_ZERO_WATER       MOTOR_AD/10.0f

#define LITERS_IN_TUB_ACTIVATION_THR   100

// DIVERTER MODEL
#define COEFF_POS_0     1.0f
#define COEFF_POS_1     0.5f
#define COEFF_POS_2     0.2f
#define COEFF_POS_3     0.8f
#define COEFF_POS_4     0.3f
#define COEFF_POS_5     0.25f

// INVERTER TEMPERATURE MODEL

#define INVERTER_MODEL_TEMP_M     -29.437f
#define INVERTER_MODEL_TEMP_Q     4810.831f
#define INVERTER_MODEL_TEMP_LOW   1249
#define INVERTER_MODEL_TEMP_HI    3339
#define INVERTER_MODEL_TEMP_DEGREE_TO_ADC(temp)   MATHCALC__SATURATE(INVERTER_MODEL_TEMP_LOW, (sint16)(INVERTER_MODEL_TEMP_M * temp + INVERTER_MODEL_TEMP_Q), INVERTER_MODEL_TEMP_HI)

#define INVERTER_MODEL_TEMP_RLOSSES 37.0f
#define INVERTER_MODEL_TEMP_G       0.05f
#define INVERTER_MODEL_TEMP_C_INV   0.05f
#define INVERTER_MODEL_TEMP_DT      0.025f
#define INVERTER_MODEL_TAMB         25.0f


// CPU processing time and overload
#define FAST_ISR_CNT_TICK_TO_US  8000/40000
#define PWM_ISR_CNT_TICK_TO_US   0.0125f
#include "SRMCPwm_prm.h"
#define PWM_ISR_PERIOD_US        1000000.0f/SR_PWM_FREQUENCY_HZ

#endif /* PLANTMODELS_PRM_H_ */
