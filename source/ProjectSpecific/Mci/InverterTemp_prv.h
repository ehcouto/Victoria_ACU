/**
 *  @file       
 *
 *  @brief      Basic description of file contents
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>	
 *
 *  $Header: Mci_prm/InverterTemp_prv.h 1.4 2016/01/25 07:24:10CET Marcelo Silva (SILVAMC) Exp  $
 *
 *  @copyright  Copyright 2014-$Date: 2016/01/25 07:24:10CET $. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef INVERTERTEMP_PRV_H_
    #define INVERTERTEMP_PRV_H_

#include "Mci_prm.h"
#ifndef COMPILE_4_SIMULINK
#include "PlantModels.h"
#endif


//! Choose whether to use Motor Control ADC driver or the generic one
#define INVERTER_TEMP_USE_SRMCATOD              0

#if (INVERTER_TEMP_USE_SRMCATOD == 1)
    #include "SRMCAtod.h"
#else
    #include "Atod.h"
#endif

typedef struct
{
    MATHCALC_LUT_EXT_TYPE ext_lut;                //<! LUT
    sint16 default_temp_adc;                      //<! Default ADC counts
} INVERTER_TEMP_LUT;

//! Define the adc channel to be used
#define INVERTER_TEMP_ADC_CHANNEL               ATOD_CH13

//! Define the inverter temperature ADC resolution
#define INVERTER_TEMP_ADC_RESOLUTION            ATOD_RESOLUTION_12BITS

//! Define the cut off and frequency of the low pass filter. Refer to the MathCalc module.
//! NOTE: the sampling frequency has to match the udpate rate of the filter!
#define INVERTER_TEMP_LPF_SHIFT                 3 //FILTER_SHIFT_FS_40HZ_FC_0.868HZ

//! Look Up Table to convert degC to ADC. Linear interpolation will be used for intermediate points.
MATHCALC_LUT_TYPE Inverter_Temp_LUT_Fairchild[] =
{
         // Input ADC     Output - temperature
        { 1463,           130 },
        { 2518,           75  },
        { 3573,           20  },
};

//! Inverse X step for the LUT
sint32 Inv_Temp_LUT_X_Inv_Step_Fairchild = (sint32)(1.0f/(1055)*32768);

//! Size of the LUT
sint32 SizeOf_Inv_Temp_LUT_Fairchild = sizeof(Inverter_Temp_LUT_Fairchild)/sizeof(MATHCALC_LUT_TYPE);

//! Initial value for the ADC temperature
#define DEFAULT_ADC_TEMP_FAIRCHILD                 0//SRMCATOD_ADDITIONAL_READING_INITIAL_VALUE

//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------

//! Associate the extended LUT info with the relevant index
INVERTER_TEMP_LUT Inverter_Temp_LUT_Ext_Array[] =
{
    {.ext_lut.ptr_LUT=Inverter_Temp_LUT_Fairchild, .ext_lut.step_inv=&Inv_Temp_LUT_X_Inv_Step_Fairchild, .ext_lut.sizeof_lut=&SizeOf_Inv_Temp_LUT_Fairchild, .default_temp_adc=DEFAULT_ADC_TEMP_FAIRCHILD},
};

//! Choose the initial (default) LUT
#define INVERTER_TEMP_DEFAULT_LUT               INVERTERTEMP_LUT_FAIRCHILD


//! Customized functions
#if (INVERTER_TEMP_USE_SRMCATOD == 1)
    #define    ATOD_INITIALIZE()
    #define    ATOD_START_CONVERSION()
    #define    ATOD_GET_TEMPERATURE()   SRMCAtod__GetLastManualSample()
    #define    INVERTER_TEMP_START__MANUAL_CONVERSION()  SRMCAtod__ConvertManualSample()
#else
    #define    ATOD_INITIALIZE()        //Atod__Initialize(INVERTER_TEMP_ADC_CHANNEL, INVERTER_TEMP_ADC_RESOLUTION)
    #define    ATOD_START_CONVERSION()  //Atod__Convert(INVERTER_TEMP_ADC_CHANNEL, INVERTER_TEMP_ADC_RESOLUTION)
#if (PLANTMODELS == DISABLED)
    #define    ATOD_GET_TEMPERATURE()   Atod__Convert(INVERTER_TEMP_ADC_CHANNEL, INVERTER_TEMP_ADC_RESOLUTION)//Inverter_Model_Temp_ADC
#else
    #define    ATOD_GET_TEMPERATURE()   Inverter_Model_Temp_ADC
#endif
    #define    INVERTER_TEMP_START__MANUAL_CONVERSION()
#endif

#endif // INVERTERTEMP_PRV_H_
