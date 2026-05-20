/**
 *  @file
 *  @brief       Motor Control Loop Input Processing.
 *  @details     This module implements the DC-Bus voltage filtering, the motor current clarke transformation.
 *  @author      alessio.beato/luigi.fagnano  (only temporary, since it is not integrated in MKS)
 *  $Header: FOC/Mcl.c 1.12 2015/11/25 18:36:02CET Luigi Fagnano (FAGNAL) Exp  $
 * @copyright Copyright 2012 - $Date: 2015/11/25 18:36:02CET $. Whirlpool Corporation. All rights reserved � CONFIDENTIAL
*/
/*
 *
 *---------------------------------------------------------------------------------------------------------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
//-------------------------------------- Include Files ----------------------------------------------------------------
#include "MclInputProc.h"
#include "Filters.h"
#include "ClrkPark.h"
#include "McMathCalc_macros.h"

//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------


//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
// IIR FILTER GAINS
#define VDC_MIN_FILTER_GAIN             (0.99f)
#define VDC_MIN_FILTER_GAIN1            (VDC_MIN_FILTER_GAIN)
#define VDC_MIN_FILTER_GAIN2            (1.0f-VDC_MIN_FILTER_GAIN)

#define VSFW_INIT                       256.0f       // [V]

// Vdc Values
static uint16 Vdc_Min_Cnt;                           //!< counter for dc voltage min max calculation
static float32 Vdc_Min_Tmp;                          //!< temporary min bus voltage
static float32 Vdc_Min_Filter;                       //!< filter min bus voltage
static float32 Vdc_Min;

//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
void VdcFilter(MCL_INPUT_PROC_IO_F_TYPE* io, MCL_INPUT_PROC_PARAMS_TYPE* params);
//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Reset all Mcl Init Processing quantities.
 *  @details    This routine reset all Mcl Init Processing quantities, it has to be called at every time the pwm is switched off (motor stop or free down ramp).
 *
 *
 *  @param[in]     
 *  @param[out]
 *  @return        
 */
void MclInputProc__ResetState(MCL_INPUT_PROC_IO_F_TYPE* io, MCL_INPUT_PROC_PARAMS_TYPE* params)
{
    //Private variables reset
    Vdc_Min_Cnt = 0;
    Vdc_Min_Tmp = 1.0f;
    Vdc_Min_Filter = VSFW_INIT;
    Vdc_Min = 0.0f;

    //Output Reset
    io->Is_Alpha_Beta->Alpha = 0.0f;
    io->Is_Alpha_Beta->Beta = 0.0f;

    *(io->Vs_Fw) = VSFW_INIT;
    *(io->Vdc_Sat) = params->Vdc_Abs_Min;
    *(io->Omega_Rot_Ref_Abs) = 0.0f;
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Motor Control Loop initialization.
 *  @details    In this routine are called all initialization functions.
 *
 *
 *  @param[in]     
 *  @param[out]     
 *  @param[in]      
 *  @return        
 */
void MclInputProc__Initialize(MCL_INPUT_PROC_IO_F_TYPE* io, MCL_INPUT_PROC_PARAMS_TYPE* params)
{
	// reset MCL quantities
    MclInputProc__ResetState(io, params);
}



//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief     Input processing
 *  @details   Input processing:   motor speed reference absolute value
 *                                 motor phase currents swapping in order to work with a positive speed reference.
 *                                 dc voltage filtering
 *                                 alpha-beta motor phase currents calculation.
 *
 *  @param[in]     
 *  @param[out]     
 *  @param[in]      
 *  @return        
 */
void MclInputProc__RunningHandler(MCL_INPUT_PROC_IO_F_TYPE* io, MCL_INPUT_PROC_PARAMS_TYPE* params)
{
    static ABC_COOR_SYST_F_TYPE  is_abs_copy;

    *(io->Omega_Rot_Ref_Abs) = MATHCALC__ABS(*(io->Omega_Rot_Ref));

    // Speed Sign Current SWAP -begin
    is_abs_copy.B = io->Is_ABC->B;
    if (io->ctrl_specific->Flags.bit.speed_sign != 0)
    {
        is_abs_copy.A = io->Is_ABC->C;
        is_abs_copy.C = io->Is_ABC->A;
    }
    else
    {
        is_abs_copy.A = io->Is_ABC->A;
        is_abs_copy.C = io->Is_ABC->C;
    }
    // Speed Sign Current SWAP -end

    // Vdc Voltage filter: min, max, mean values calculation
    VdcFilter(io, params);

    // Forward Clarke Transform - transforms ABC currents to Alpha/Beta coordinate system
    ClrkPark__DirectClarkeF(&is_abs_copy, io->Is_Alpha_Beta);
}



static float32  DC_Bus_RMS_Sum;
static volatile float32 DC_Bus_RMS;
//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief     DC link voltage filter.
 *  @details   Calculation of bus voltage min values on its period.
 *             Calculation of VsFw value filtering the Vdc min values by a first order IIR filter.
 *             VsFw voltage is used in voltage (field weakening strategy) and overtorque controllers.
 *             Identification of DC-voltage drops in order to freeze the voltage regulator output.
 *
 *  @param[in]
 *  @param[out]
 *  @return
 */
void VdcFilter(MCL_INPUT_PROC_IO_F_TYPE* io, MCL_INPUT_PROC_PARAMS_TYPE* params)
{
    float32 vdc;
    static uint16 window_avg = 1000;  // rms window is 100ms
    //lower limit saturation
    if (*(io->Vdc) <= params->Vdc_Abs_Min)
    {
        *(io->Vdc_Sat) = params->Vdc_Abs_Min;
    }
    else
    {
        *(io->Vdc_Sat) = *(io->Vdc);
    }

    // Calculation of min Vdc values
    Vdc_Min_Cnt++;
    if (Vdc_Min_Cnt >= params->Vdc_Period)
    {
        // period elapsed
        // update the min value over period
        Vdc_Min = Vdc_Min_Tmp;

        // reset variables involved in the calculation
        Vdc_Min_Cnt = 0;
        Vdc_Min_Tmp = BASE_VOLTAGE;

        // update the filtering Vdc_Min --> VsFw voltage to be used in the field weakening
        Vdc_Min_Filter = FILTERS__LOWPASSFILTER_F(Vdc_Min_Filter, VDC_MIN_FILTER_GAIN2, Vdc_Min);

        /* VsFw calculation */
        *(io->Vs_Fw) = params->OVM_Index * Vdc_Min_Filter * F_SQRT3_INV;
    }
    else
    {   // evaluating the min value
        if (*(io->Vdc_Sat) < Vdc_Min_Tmp)
        {
            Vdc_Min_Tmp = *(io->Vdc_Sat);
        }
    }

    vdc = *(io->Vdc);
    DC_Bus_RMS_Sum += (vdc * vdc);

    // every 1000 samples we update the RMS (10000Hz / 10Hz = 1000)
    window_avg--;
    if(!window_avg)
    {
        window_avg = 1000;
        DC_Bus_RMS = MC_SQRT_F(0.001f * DC_Bus_RMS_Sum);  // RMS calculation
        DC_Bus_RMS_Sum = 0.0f;
    }


}

