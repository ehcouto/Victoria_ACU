/*
 * PlantModels.c
 *
 *  Created on: 12 set 2019
 *      Author: BEATOA
 */



//-------------------------------------- Include Files ----------------------------------------------------------------
#include "PlantModels.h"
#include <Math.h>
#include "ClrkPark.h"
#include "MotorSafetyMgr.h"
#include "Mcl.h"
#include "Mci.h"
#include "SRMCPWM.h"

#ifdef FILL_WATER_MODEL
#include "DishAuxVar.h"
#include "Variable.h"
#endif

//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------





//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
volatile static uint16 converge_delay_flag;
volatile static uint16 converge_delay_cnt;

static uint8 Motor_Type;
static float32 Water_In_Dish; //expressed in dl
static uint8 Fill_Status;
static uint8 Diverter_Pos;
static float32 Diverter_Coeff[6] = { COEFF_POS_0,COEFF_POS_1,COEFF_POS_2,COEFF_POS_3,COEFF_POS_4,COEFF_POS_5};
static float32 Inverter_Model_Temp_Degree;

static volatile float32 Inverter_Model_RLosses = INVERTER_MODEL_TEMP_RLOSSES;
static volatile float32 Inverter_Model_G = INVERTER_MODEL_TEMP_G;
static volatile float32 Inverter_Model_InvC = INVERTER_MODEL_TEMP_C_INV;

#define HIL_ADC_CURRENT_OFFSET    4096/2

#define CONVERGE_DELAY_THR 1000
#define MAX_ADC_VALUE  4095
#define MIN_ADC_VALUE  0

MOTOR_MODEL_TYPE Motor_Model;
sint16 Inverter_Model_Temp_ADC;

const float32 DOUBLE_MOTOR_PARAMETERS[2][13] = {\
        {MOTORMODEL_PARAMS_FLOAT_0,MOTORMODEL_PARAMS_FLOAT_1,MOTORMODEL_PARAMS_FLOAT_2, MOTORMODEL_PARAMS_FLOAT_3, MOTORMODEL_PARAMS_FLOAT_4 , \
        MOTORMODEL_PARAMS_FLOAT_5, MOTORMODEL_PARAMS_FLOAT_6, MOTORMODEL_PARAMS_FLOAT_7, MOTORMODEL_PARAMS_FLOAT_8, MOTORMODEL_PARAMS_FLOAT_9, \
        MOTORMODEL_PARAMS_FLOAT_10, MOTORMODEL_PARAMS_FLOAT_11,MOTORMODEL_PARAMS_FLOAT_12}, \
        {DRAINMODEL_PARAMS_FLOAT_0,DRAINMODEL_PARAMS_FLOAT_1,DRAINMODEL_PARAMS_FLOAT_2, DRAINMODEL_PARAMS_FLOAT_3, DRAINMODEL_PARAMS_FLOAT_4 , \
        DRAINMODEL_PARAMS_FLOAT_5, DRAINMODEL_PARAMS_FLOAT_6, DRAINMODEL_PARAMS_FLOAT_7, DRAINMODEL_PARAMS_FLOAT_8, DRAINMODEL_PARAMS_FLOAT_9, \
        DRAINMODEL_PARAMS_FLOAT_10, DRAINMODEL_PARAMS_FLOAT_11,DRAINMODEL_PARAMS_FLOAT_12} \
};

// CPU processing time and overload
static volatile float32 Fast_Isr_Ovl_Perc;
static volatile uint16 Fast_Isr_Max_us;
static volatile float32 Pwm_Isr_Ovl_Perc;
static volatile float32 Pwm_Isr_Max_us;
static volatile float32 Pwm_Isr_Duration_us;


//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
static void InitializePm(uint8 motor_id);
static void ElectricalPmModel(DQ_COOR_SYST_F_TYPE v_dq);
static void MotorTypeManager(void);

static ABC_COOR_SYST_F_TYPE InverterModel(ABC_COOR_SYST_F_TYPE duty,  float32 vdc);
static void MechanicalModel(void);
static void MotorModelResetStates(void);
static void WaterModel(void);
static void InverterTempModel(void);



//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================
void PlantModels__Initialize()
{
#if (PLANTMODELS == ENABLED)
    Motor_Type = 0;  // default is wash pump
    InitializePm(Motor_Type);

    Water_In_Dish = 0.0f;
    Fill_Status = ENABLED;
    Diverter_Pos = 0;

    Inverter_Model_Temp_Degree = INVERTER_MODEL_TAMB;
    Inverter_Model_Temp_ADC = INVERTER_MODEL_TEMP_DEGREE_TO_ADC(Inverter_Model_Temp_Degree);
#endif

    //CPU processing time and overload simulator
    Fast_Isr_Ovl_Perc = 0.0f;
    Fast_Isr_Max_us = 0;

    Pwm_Isr_Max_us = 0.0f;
    Pwm_Isr_Ovl_Perc = 0.0f;
}


void PlantModels__Loop()
{
#if (PLANTMODELS == ENABLED)
    ABC_COOR_SYST_F_TYPE        v_phase_abc;
    DQ_COOR_SYST_F_TYPE         v_phase_dq;         // motor phase current in d-q reference system
    ALPHA_BETA_COOR_SYST_F_TYPE i_phase_alphabeta;  // motor phase current in alpha-beta reference system
    float32 temp;

   MotorTypeManager();

    // It emulates switched off pwm */
    if (Motor_Model.PwmFlag == 0)
    {
        converge_delay_flag = 0;
        converge_delay_cnt = 0;
        Motor_Model.Duty.A = 0.5f;
        Motor_Model.Duty.B = 0.5f;
        Motor_Model.Duty.C = 0.5f;
    }


    // Input is directly alpha beta voltage --> can skip inverter model and abc\alpha-beta transformation

    //motor voltage phase calculation
    v_phase_abc = InverterModel(Motor_Model.Duty, Motor_Model.Vdc);

    // Forward Clarke Transform - transforms ABC voltage to Alpha/Beta coordinate system
    ClrkPark__DirectClarkeF(&v_phase_abc,&Motor_Model.StatorVoltages);

    // Forward Park Transform - transforms stator voltages to DQ coordinate system using rotor-flux angle
    ClrkPark__DirectParkF(&Motor_Model.StatorVoltages, &v_phase_dq, &Motor_Model.ElectricalState.SinCosFlux);



  	// BPM electrical model
    ElectricalPmModel(v_phase_dq);


	if (converge_delay_flag == 0)
	{
		converge_delay_cnt++;
		if (converge_delay_cnt >= CONVERGE_DELAY_THR)
		{
			converge_delay_flag = 1;
		}
		else
		{
			// do not consider Electrical model output till convergence
		    Motor_Model.ElectricalState.TorqueM = 0;
		}
	}

    //Mechanical model
    MechanicalModel();


    Motor_Model.ElectricalState.OmegaFlux  = Motor_Model.MechanicalState.OmegaRot * Motor_Model.ElectricalParams.PolePairs;
    temp = Motor_Model.ElectricalState.ThetaFlux + Motor_Model.MechanicalParams.IntegTheta * Motor_Model.ElectricalState.OmegaFlux;
    // wrap into -pi:+pi interval
    if(temp > PI)
    {
        temp -= (2.0f * PI);
    }
    else if(temp < (-PI))
    {
        temp += (2.0f * PI);
    }
    Motor_Model.ElectricalState.ThetaFlux = temp;



    // calculation of rotor flux position sinus and cosinus
    MC_SINCOS_F(Motor_Model.ElectricalState.ThetaFlux,&Motor_Model.ElectricalState.SinCosFlux);




    //-------------------------- current ABC calculation - begin -------------------------------------


    // inverse Park Transform - transforms stator current to Alphabeta coordinate system using rotor-flux angle
    ClrkPark__InverseParkF(&Motor_Model.ElectricalState.Idq, &i_phase_alphabeta, &Motor_Model.ElectricalState.SinCosFlux);

    // inverse Park Transform - transforms stator current to abc coordinate system using rotor-flux angle
    ClrkPark__InverseClarkeF( &i_phase_alphabeta, &Motor_Model.IsABC);
    //-------------------------- current ABC calculation - end -------------------------------------



    Motor_Model.ADC_sat.IsABC.A = -(sint32)(Motor_Model.IsABC.A/BASE_CURRENT/2.0f*(float32)(MAX_ADC_VALUE+1))+HIL_ADC_CURRENT_OFFSET;
    Motor_Model.ADC_sat.IsABC.B = -(sint32)(Motor_Model.IsABC.B/BASE_CURRENT/2.0f*(float32)(MAX_ADC_VALUE+1))+HIL_ADC_CURRENT_OFFSET;
    Motor_Model.ADC_sat.IsABC.C = -(sint32)(Motor_Model.IsABC.C/BASE_CURRENT/2.0f*(float32)(MAX_ADC_VALUE+1))+HIL_ADC_CURRENT_OFFSET;


    // saturate ADCs

    if (Motor_Model.ADC_sat.IsABC.A > MAX_ADC_VALUE)
    {
        Motor_Model.ADC_sat.IsABC.A = MAX_ADC_VALUE;
    }
    else if (Motor_Model.ADC_sat.IsABC.A  < MIN_ADC_VALUE)
    {
        Motor_Model.ADC_sat.IsABC.A = MIN_ADC_VALUE;
    }

    if (Motor_Model.ADC_sat.IsABC.B > MAX_ADC_VALUE)
    {
        Motor_Model.ADC_sat.IsABC.B = MAX_ADC_VALUE;
    }
    else if (Motor_Model.ADC_sat.IsABC.B  < MIN_ADC_VALUE)
    {
        Motor_Model.ADC_sat.IsABC.B = MIN_ADC_VALUE;
    }

    if (Motor_Model.ADC_sat.IsABC.C > MAX_ADC_VALUE)
    {
        Motor_Model.ADC_sat.IsABC.C = MAX_ADC_VALUE;
    }
    else if (Motor_Model.ADC_sat.IsABC.C  < MIN_ADC_VALUE)
    {
        Motor_Model.ADC_sat.IsABC.C = MIN_ADC_VALUE;
    }


    Motor_Model.ADC_sat.Vdc = (sint32)(Motor_Model.Vdc/BASE_VOLTAGE_BUS*(float32)MAX_ADC_VALUE);
    if (Motor_Model.ADC_sat.Vdc > MAX_ADC_VALUE)
    {
        Motor_Model.ADC_sat.Vdc = MAX_ADC_VALUE;
    }
    else if (Motor_Model.ADC_sat.Vdc < MIN_ADC_VALUE)
    {
        Motor_Model.ADC_sat.Vdc = MIN_ADC_VALUE;
    }

#endif
}

void PlantModels__SetDuty(uint16 pwm_a, uint16 pwm_b, uint16 pwm_c)
{
    //motor voltage phase calculation
    Motor_Model.Duty.A = (float32)pwm_a / 32768.0f;
    Motor_Model.Duty.B = (float32)pwm_b / 32768.0f;
    Motor_Model.Duty.C = (float32)pwm_c / 32768.0f;
}

void PlantModels__SetPwmStatus(uint8 status)
{
    Motor_Model.PwmFlag = status;
}

void PlantModels__25msHandler(void)
{
#if (PLANTMODELS == ENABLED)
    WaterModel();
    InverterTempModel();
#endif
}


void PlantModels__FastIsrAnalysis(void)
{
    uint16 cnt_thr;
    uint16 cnt;
    cnt = CMT0.CMCNT * FAST_ISR_CNT_TICK_TO_US;
    if (cnt > Fast_Isr_Max_us)
    {   // update the max counter
        Fast_Isr_Max_us = cnt;
    }
    cnt_thr = (uint16)((float32) CMT0.CMCOR * Fast_Isr_Ovl_Perc);
    while (CMT0.CMCNT < cnt_thr)
    {
        NOP();
    }
}

void PlantModels__PwmIsrAnalysis(void)
{
    float32 cnt;
    uint16 cnt_thr;
    uint16 pwm_period_ticks;

    cnt =  (uint16)MTU4.TCNT * PWM_ISR_CNT_TICK_TO_US;
    if (MTU4.TSR.BIT.TCFD == 0) // timer count down
    {
        cnt = PWM_ISR_PERIOD_US - cnt;
    }
    Pwm_Isr_Duration_us = cnt;
    if (cnt > Pwm_Isr_Max_us)
    {   // update the max counter
        Pwm_Isr_Max_us = cnt;
    }

    // CPU overload
    pwm_period_ticks = (SRMCPwm__GetMaxPwm() << 1);
    cnt_thr = (uint16)((float32) pwm_period_ticks * Pwm_Isr_Ovl_Perc);
    if (cnt_thr != 0)
    {
        if (cnt_thr < (pwm_period_ticks>>1))
        {
            // threshold is in the rising part
            if (MTU4.TSR.BIT.TCFD == 1)
            {
                // counter in rising part
                while (MTU4.TCNT < cnt_thr)
                {
                    NOP();
                }
            }
            else
            {
                // counter in falling part
                // threshold already passed
            }
        }
        else
        {
            // threshold is in the falling part
            // wait till the counter will be in the falling part
            while(MTU4.TSR.BIT.TCFD)
            {
                NOP();
            }

            while (MTU4.TCNT > (pwm_period_ticks - cnt_thr))
            {
                NOP();
            }
        }
    }
}


//---------------------------------------------------------------------------------------------------------------------
//---------------------------------- PRIVATE FUNCTIONS ----------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------


//---------------------------------------------------------------------------------------------------------------------
 /**
  *  @brief      Hil Model - Inverter equation
  *  @details
  *
  *
  *  @param[in]      dead_time  = inverter dead_time
  *  @param[in]      v_abc_in   = PWM duties calculated by FOC in abc components
  *  @param[in]      i_abc_in   = motor phase currents in abc components
  *  @param[out]     vdc        = dc-bus voltage in Q17.15 notation
  *  @return         v_phase    = motor phase voltage
  */
static ABC_COOR_SYST_F_TYPE InverterModel(ABC_COOR_SYST_F_TYPE duty,  float32 vdc)
{
    ABC_COOR_SYST_F_TYPE v_phase;
    ABC_COOR_SYST_F_TYPE v_conc;
    float32 vn;

    v_conc.A = duty.A;
    v_conc.B = duty.B;
    v_conc.C = duty.C;

    v_conc.A = vdc * v_conc.A;
    v_conc.B = vdc * v_conc.B;
    v_conc.C = vdc * v_conc.C;

    // vn = (va+vb+vc)/3
    vn = v_conc.A+v_conc.B+v_conc.C;
    vn = F_ONE_OVER_THREE * vn;

    v_phase.A = v_conc.A - vn;
    v_phase.B = v_conc.B - vn;
    v_phase.C = v_conc.C - vn;

    //vphase calculation
   // v_phase.A = F_SQRT3 * v_phase.A;   //Vphase <- radq(3)*Vconc
   // v_phase.B = F_SQRT3 * v_phase.B;
   // v_phase.C = F_SQRT3 * v_phase.C;


    return v_phase;
}


static void ElectricalPmModel(DQ_COOR_SYST_F_TYPE v_dq)
{
    float32 id;
    float32 iq;
    float32 torque_m;

    float32 temp32;
    float32 temp64;
    float32 temp64_b;

    float32 IdScaled;
    float32 WIdScaled;
    float32 WIqScaled;
    float32 UdScaled;


    IdScaled  = Motor_Model.ElectricalParams.IdScaled;
    WIdScaled = Motor_Model.ElectricalParams.WIdScaled;
    WIqScaled = Motor_Model.ElectricalParams.WIqScaled;
    UdScaled  = Motor_Model.ElectricalParams.UdScaled;


    //1st equation Id
    //x.Isd = (1-Ts*Rs/Ld)*x_1.Isd + Ts/Ld*OmegaFlux_1*(Lq*x_1.Isq)       + Ts/Ld*u_1.D;
//    temp64 = (sint64)IQMATH__I2Q30MULI17Q15_I2Q30(params->IdScaled, state->IdL);
    temp64 = IdScaled * Motor_Model.ElectricalState.Idq.D;
//    temp32 = IQMATH__I2Q30MULI17Q15_I2Q30(omega_flux, state->IqL);
    temp64_b = Motor_Model.ElectricalState.OmegaFlux * Motor_Model.ElectricalState.Idq.Q;
    //    temp32 = IQMATH__I2Q30MULI17Q15_I2Q30(params->WIdScaled, temp32);
    temp64_b = WIdScaled *  temp64_b;
    //    temp64 = temp64 + (sint64)temp32;
    temp64 = temp64 + temp64_b;
//
//    temp32 = IQMATH__I2Q30MULI17Q15(params->UdScaled, v_dq.D);
//    temp32 = temp32>>(params->UdScaledShift);
    temp64_b = UdScaled * v_dq.D;
//    temp64 = temp64 + (sint64)temp32;
    temp64 = temp64 + temp64_b;


    id = (float32)temp64;

    //2nd equation Iq
    //x.Isq = (1-Ts*Rs/Lq)*x_1.Isq - Ts/Lq*OmegaFlux_1*(Ld*x_1.Isd+ Phim) + Ts/Lq*u_1.Q;
//    temp64 = (sint64)IQMATH__I2Q30MULI17Q15_I2Q30(params->IqScaled, state->IqL);
    temp64 = Motor_Model.ElectricalParams.IqScaled * Motor_Model.ElectricalState.Idq.Q;
//    temp32 = IQMATH__I2Q30MULI17Q15_I2Q30(omega_flux, state->IdL);
    temp64_b = Motor_Model.ElectricalState.OmegaFlux * Motor_Model.ElectricalState.Idq.D;
//    temp32 = IQMATH__I2Q30MULI17Q15_I2Q30(params->WIqScaled, temp32);
    temp64_b = WIqScaled * temp64_b;
//    temp64 = temp64 - (sint64)temp32;
    temp64 = temp64 - temp64_b;
//
//    temp32 = IQMATH__I2Q30MULI17Q15(params->WPhimScaled, omega_flux);
    temp64_b = Motor_Model.ElectricalParams.WPhimScaled * Motor_Model.ElectricalState.OmegaFlux;
//    temp64 = temp64 - (((sint64)temp32)>>(params->WPhimScaledShift));
    temp64 = temp64 - temp64_b;

//    temp32 = IQMATH__I2Q30MULI17Q15(params->UqScaled, v_dq.Q);
    temp64_b = Motor_Model.ElectricalParams.UqScaled * v_dq.Q;
//    temp32 = temp32>>(params->UqScaledShift);
//    temp64 = temp64 + (sint64)temp32;
    temp64 = temp64 + temp64_b;
//
//
    iq = (float32)temp64;

    //Update motor state
    Motor_Model.ElectricalState.Idq.D = id;
    Motor_Model.ElectricalState.Idq.Q = iq;


    // torque calculation
    // Torque = 3/2*p*Phim*x.Isq+ 3/2*p*(LdNom-Lq)*x.Isd*x.Isq;
//    temp32 = IQMATH__I17Q15MULI17Q15(state->Id,state->Iq);
    temp32 = Motor_Model.ElectricalState.Idq.D * Motor_Model.ElectricalState.Idq.Q;
//    temp32 = IQMATH__I17Q15MULI17Q15(params->TorqueRelScaled,temp32);
//    torque_m = temp32<<(params->TorqueRelScaledShift);
    torque_m = temp32 *  Motor_Model.ElectricalParams.TorqueRelScaled;
    //
//    temp32 = IQMATH__I17Q15MULI17Q15(params->TorquePhimScaled,state->Iq);
//    temp32 = temp32<<(params->TorquePhimScaledShift);
    temp32 = Motor_Model.ElectricalState.Idq.Q * Motor_Model.ElectricalParams.TorquePhimScaled;
//    torque_m = torque_m + temp32;
    torque_m = torque_m + temp32;
    Motor_Model.ElectricalState.TorqueM = torque_m;

}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Hil Mechanical Model
 *  @details
 *              It implements the mechanical dynamic equations of a motor
 *              \f[
 *              \begin{aligned}
 *                \omega_m(k) &= \omega_m(k-1) + \frac{T_s}{J}(T_e - T_l) \\
 *                \theta_m(k) &= \theta_m(k-1) + T_s \omega_m(k)
 *              \end{aligned}
 *              \f]
 *              where /f$ T_l /f$ is the overall load torque given by the mechanical torque of the load but also the static and viscous
 *               friction:
 *              \f[
 *               T_l = T_m + T_f + F \cdot \omega_m
 *              \f]
 *
 *
 *  @param[in]      state = mechanical quantities state (torque, speed..)
 *  @param[in]      params = mechanical parameters (Inertia..)
 *  @return
 */
static void MechanicalModel()
{
    float32 torque_delta;
    float32 omega_rot_temp;
    float32 temp64;
    float32 temp32;

    omega_rot_temp = MATHCALC__ABS(Motor_Model.MechanicalState.OmegaRot);

    /* remove torque at startup and stop */
    if (omega_rot_temp < HIL_MIN_SPEED_TORQUE)
    {
        Motor_Model.MechanicalState.TorqueR = 0;
    }
    else
    {
#ifdef PUMP_MECHANICS
        Motor_Model.MechanicalState.TorqueR = Motor_Model.MechanicalParams.AdScaled * Motor_Model.MechanicalState.OmegaRot * Motor_Model.MechanicalState.OmegaRot;
#else
        Motor_Model.MechanicalState.TorqueR = Motor_Model.MechanicalParams.AdScaled * Motor_Model.MechanicalState.OmegaRot;
#endif
    }

    if (Motor_Model.PwmFlag == 0)
    {
        Motor_Model.MechanicalState.TorqueR = 0.0f;
        Motor_Model.MechanicalState.OmegaRot = 0.0f;
        Motor_Model.MechanicalState.ThetaRot = 0.0f;
    }

    /* ---------------------------------- */

    torque_delta = Motor_Model.ElectricalState.TorqueM - Motor_Model.MechanicalState.TorqueR;
    //hil->MechanicalState.OmegaRot = Pi__IntegBESat(torque_delta, &(hil->MechanicalState.OmegaRotL), &(hil->MechanicalParams.IntegOmega));   // Omega = Omega_k + Ts*(Torque_m - Torque_R)
    temp64 = (Motor_Model.MechanicalState.OmegaRot) + torque_delta * Motor_Model.MechanicalParams.IntegOmega;
    Motor_Model.MechanicalState.OmegaRot = temp64;
    //hil->MechanicalState.ThetaRot = Pi__IntegBE(hil->MechanicalState.OmegaRot, &(hil->MechanicalState.ThetaRotL), &(hil->MechanicalParams.IntegTheta)); // Theta = Theta_k + Ts*Omega
    temp32 = Motor_Model.MechanicalState.OmegaRot * Motor_Model.MechanicalParams.IntegTheta;
    temp32 = Motor_Model.MechanicalState.ThetaRot + temp32;   //2.30 notation

    // wrap into -pi:+pi interval
    if(temp32 > PI)
    {
        temp32 -= (2.0f * PI);
    }
    else if(temp32 < (-PI))
    {
        temp32 += (2.0f * PI);
    }
    Motor_Model.MechanicalState.ThetaRot = temp32;

}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Hil Model Reset states
 *  @details
 *
 *  @param[in,out]    Motor model
 *  @return
 */
static void MotorModelResetStates()
{
    Motor_Model.ElectricalState.Idq.D = 0.0f;
    Motor_Model.ElectricalState.Idq.Q = 0.0f;
    Motor_Model.ElectricalState.Phird = 0.0f;
    Motor_Model.ElectricalState.ThetaFlux = 0.0f;
    Motor_Model.ElectricalState.OmegaFlux = 0.0f;
    Motor_Model.ElectricalState.TorqueM   = 0.0f;

    Motor_Model.MechanicalState.TorqueR  = 0.0f;
    Motor_Model.MechanicalState.ThetaRot = 0.0f;
    Motor_Model.MechanicalState.OmegaRot = 0.0f;
}



static void InitializePm(uint8 motor_id)
{


    // input reset
    Motor_Model.Duty.A = 0.0f;
    Motor_Model.Duty.B = 0.0f;
    Motor_Model.Duty.C = 0.0f;

    Motor_Model.PwmFlag = 0; //PWM is switched off
    // state reset
    MotorModelResetStates();


    // calculation of rotor flux position sinus and cosinus
    MC_SINCOS_F(Motor_Model.ElectricalState.ThetaFlux,&Motor_Model.ElectricalState.SinCosFlux);

    // output reset
    Motor_Model.IsABC.A = 0.0f;
    Motor_Model.IsABC.B = 0.0f;
    Motor_Model.IsABC.C = 0.0f;

    Motor_Model.Vdc = MC_VDC;

    // parameters initialization
    Motor_Model.ElectricalParams.IdScaled         = DOUBLE_MOTOR_PARAMETERS[motor_id][0];
    Motor_Model.ElectricalParams.IqScaled         = DOUBLE_MOTOR_PARAMETERS[motor_id][1];
    Motor_Model.ElectricalParams.WIdScaled        = DOUBLE_MOTOR_PARAMETERS[motor_id][2];
    Motor_Model.ElectricalParams.WIqScaled        = DOUBLE_MOTOR_PARAMETERS[motor_id][3];
    Motor_Model.ElectricalParams.WPhimScaled      = DOUBLE_MOTOR_PARAMETERS[motor_id][4];
    Motor_Model.ElectricalParams.UdScaled         = DOUBLE_MOTOR_PARAMETERS[motor_id][5];
    Motor_Model.ElectricalParams.UqScaled         = DOUBLE_MOTOR_PARAMETERS[motor_id][6];
    Motor_Model.ElectricalParams.TorquePhimScaled = DOUBLE_MOTOR_PARAMETERS[motor_id][7];
    Motor_Model.ElectricalParams.TorqueRelScaled  = DOUBLE_MOTOR_PARAMETERS[motor_id][8];
    Motor_Model.MechanicalParams.IntegTheta       = DOUBLE_MOTOR_PARAMETERS[motor_id][9];
    Motor_Model.MechanicalParams.IntegOmega       = DOUBLE_MOTOR_PARAMETERS[motor_id][10];
    Motor_Model.MechanicalParams.AdScaled         = DOUBLE_MOTOR_PARAMETERS[motor_id][11];
    Motor_Model.ElectricalParams.PolePairs        = DOUBLE_MOTOR_PARAMETERS[motor_id][12];



    // HIL HW Mockup
    Motor_Model.Hw_Mockup.PWMFailure = FALSE;
}

static void MotorTypeManager()
{
    uint8 newtype = Motor_Type;
    if (Mci__GetDigital(0,MCI_DI_PARAMETERS_LOADED) == TRUE)
    {
        if ((((uint32 *)(Mcl_Params_Displ1))[3]) == 1)
        {
            newtype = DRAIN_PUMP_MOTOR; // drain pump
        }
        else
        {
            newtype = WASH_PUMP_MOTOR; // wash pump
        }
    }
    if (newtype != Motor_Type)
    {
        Motor_Type = newtype;
        InitializePm(Motor_Type);
    }
}


static void WaterModel(void)
{
#ifdef FILL_WATER_MODEL
    Diverter_Position_Type div_pos;
    sint32 liters_in_tub;

    // fill management
    if (Variable__GetValue(VARIABLE_LITERS_IN_TUB, 0, &liters_in_tub) == FALSE)
    {
        liters_in_tub = 0;
    }


    if (Fill_Status == ENABLED)
    {
        if (Motor_Type == DRAIN_PUMP_MOTOR)
        {
            if (Motor_Model.MechanicalState.OmegaRot > DRAIN_FLOW_RATE_THRESHOLD_SPEED)
            {
                Fill_Status = DISABLED;
            }
        }
    }
    else
    {
        if (liters_in_tub < LITERS_IN_TUB_ACTIVATION_THR)
        {
            Fill_Status = ENABLED;
        }

    }

    if (Fill_Status == ENABLED)
    {
        Water_In_Dish = (float32) liters_in_tub / 100.0f;
    }

    // update diverter position
    div_pos = DishAuxVar__GetDiverterPosition();
    Diverter_Pos = div_pos.Position;
#endif

    if (Motor_Type == DRAIN_PUMP_MOTOR)
    {
        if (Water_In_Dish > 0)
        {
            if (Motor_Model.MechanicalState.OmegaRot > DRAIN_FLOW_RATE_THRESHOLD_SPEED)
            {
                Water_In_Dish-=DRAIN_FLOW_RATE*Motor_Model.MechanicalState.OmegaRot;
            }
            Motor_Model.MechanicalParams.AdScaled  = DRAIN_AD;
        }
        else
        {
            Water_In_Dish = 0.0f;
            // effect on torque coefficient
            Motor_Model.MechanicalParams.AdScaled  = DRAIN_AD_ZERO_WATER;
        }
    }
    else
    { // Motor type is wash pump motor
        if (Water_In_Dish > 0)
        {
            Motor_Model.MechanicalParams.AdScaled  = MOTOR_AD * Diverter_Coeff[Diverter_Pos];
        }
        else
        {
            Motor_Model.MechanicalParams.AdScaled  = MOTOR_AD_ZERO_WATER;
        }
    }


}

static void InverterTempModel(void)
{
    float32 i_square;
    float32 qjoule;
    float32 qdiss;
    float32 qnet;

    i_square = SRMotorSafetyMgr__GetSquaredCurrents();
    qjoule = i_square * Inverter_Model_RLosses;
    qdiss = Inverter_Model_G * (Inverter_Model_Temp_Degree -  INVERTER_MODEL_TAMB);

    qnet = qjoule - qdiss;
    Inverter_Model_Temp_Degree += qnet * Inverter_Model_InvC * INVERTER_MODEL_TEMP_DT;


    // convert to ADC raw;
    Inverter_Model_Temp_ADC = INVERTER_MODEL_TEMP_DEGREE_TO_ADC(Inverter_Model_Temp_Degree);
}
