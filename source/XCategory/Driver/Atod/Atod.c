/**
 *  @file
 *  @defgroup   CLASS_B
 *  @brief      The Atod GDM for RX24T is a module that implements the
 *              Atod standard API (Application Programming interface for the Atod module) for the RX24T family
 *              of micro controllers. This module provides the interface to the application to read the Digital value
 *              from the Analog signal using ADC Engine.
 *  @details    In addition to regular Atod GDM module, Atod contains all necessary mechanisms to Ensure fully safe
 *              reading of digital values from the analog signal and
 *              meets requirements from Normative IEC 60730-1 (annex H.11).
 *
 *              The RX24T implements up to 22 A/D channels. It has 22 12 Bit ADC channels on 3 different ADC engines
 *
 * <pre>
 *  ----------12 BIT ADC CHANNEL----------
 * | ATOD Channel   |   Port   |   Pin    |   Enable Macro  |  RX24T channel
 * |----------------|----------|----------|-----------------|-----------------
 * |    ATOD_CH0    |   PORT4  |    0     | ATOD_ENABLE_AD  |  AN000
 * |----------------|----------|----------|-----------------|-----------------
 * |    ATOD_CH1    |   PORT4  |    1     | ATOD_ENABLE_AD  |  AN001
 * |----------------|----------|----------|-----------------|-----------------
 * |    ATOD_CH2    |   PORT4  |    2     | ATOD_ENABLE_AD  |  AN002
 * | ---------------|----------|----------|-----------------|-----------------
 * |    ATOD_CH3    |   PORT4  |    3     | ATOD_ENABLE_AD  |  AN003
 * |----------------|----------|----------|-----------------|-----------------
 * |    ATOD_CH4    |   PORT4  |    4     | ATOD_ENABLE_AD1 |  AN100
 * |----------------|----------|----------|-----------------|-----------------
 * |    ATOD_CH5    |   PORT4  |    5     | ATOD_ENABLE_AD1 |  AN101
 * |----------------|----------|----------|-----------------|-----------------
 * |    ATOD_CH6    |   PORT4  |    6     | ATOD_ENABLE_AD1 |  AN102
 * |----------------|----------|----------|-----------------|-----------------
 * |    ATOD_CH7    |   PORT4  |    7     | ATOD_ENABLE_AD1 |  AN103
 * |----------------|----------|----------|-----------------|-----------------
 * |    ATOD_CH8    |   PORT6  |    0     |                 |  AN200
 * |----------------|----------|----------|-----------------|-----------------
 * |    ATOD_CH9    |   PORT6  |    1     |                 |  AN201
 * |----------------|----------|----------|-----------------|-----------------
 * |    ATOD_CH10   |   PORT6  |    2     |                 |  AN202
 * |----------------|----------|----------|-----------------|-----------------
 * |    ATOD_CH11   |   PORT6  |    3     |                 |  AN203
 * |----------------|----------|----------|-----------------|-----------------
 * |    ATOD_CH12   |   PORT6  |    4     |                 |  AN204
 * | -------------------------------------|-----------------|-----------------
 * |    ATOD_CH13   |   PORT6  |    5     |                 |  AN205
 * |----------------|----------|----------|-----------------|-----------------
 * |    ATOD_CH14   |   PORT5  |    0     |                 |  AN206
 * |----------------|----------|----------|-----------------|-----------------
 * |    ATOD_CH15   |   PORT5  |    1     |                 |  AN207
 * |----------------|----------|----------|-----------------|-----------------
 * |    ATOD_CH16   |   PORT5  |    2     |                 |  AN208
 * | -------------------------------------|-----------------|-----------------
 * |    ATOD_CH17   |   PORT5  |    3     |                 |  AN209
 * | -------------------------------------|-----------------|-----------------
 * |    ATOD_CH18   |   PORT5  |    4     |                 |  AN210
 * |----------------|----------|----------|-----------------|-----------------
 * |    ATOD_CH19   |   PORT5  |    5     |                 |  AN211
 * |--------------------------------------|-----------------|-----------------
 * |    ATOD_CH20   |   PORT2  |    0     | ATOD_ENABLE_AD  |  AN016
 * |----------------|----------|--------- |-----------------|-----------------
 * |    ATOD_CH21   |   PORT2  |    1     | ATOD_ENABLE_AD1 |  AN116
 * |----------------|----------|--------- |-----------------|-----------------
 * </pre>
 *
 *  @section    Applicable_Documents
 *                  List here all the applicable documents if needed. <tr>
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2015-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "SRSystemConfig.h"
#include "uc.h"
#include "Micro.h"
#include "Atod.h"
#include "Atod_prv.h"
#include "Atod_defs.h"

#if (CLASSB_FEATURE == ENABLED)
    #ifndef ATOD_SR_FEATURE_TEST
        #define ATOD_SR_FEATURE_TEST                               ENABLED
    #endif
#else
    #ifndef ATOD_SR_FEATURE_TEST
        #define ATOD_SR_FEATURE_TEST                               DISABLED
    #endif
#endif

#if( ATOD_SR_FEATURE_TEST == ENABLED)
    //Class B related modules
    #include "SRException.h"
    #include "SRData.h"

    #if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
        #include "SRTaskSequence.h"
    #endif
#endif

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#define MAX_CHANNEL             22
#define CHANNEL_0_TO_7          8
#define ADC_RIGHT_ALIGNMENT     0

#define AD_CONVERTER_BITS       12

#ifndef		ATOD_ENABLE_AD
    #define ATOD_ENABLE_AD          DISABLED
#endif

#ifndef		ATOD_ENABLE_AD1
    #define	ATOD_ENABLE_AD1         DISABLED
#endif

// Macro for converting millivolts into ADC count
#define ATOD_MAX_INTERNAL_REF_MIN_COUNT             (uint16)((((uint32)ATOD_MAX_TEST_MIN_REF_IN_MILLIVOLTS)<<AD_CONVERTER_BITS)/ATOD_VREF_IN_MILLIVOLTS)
#define ATOD_MAX_INTERNAL_REF_MAX_COUNT             (uint16)((((uint32)ATOD_MAX_TEST_MAX_REF_IN_MILLIVOLTS)<<AD_CONVERTER_BITS)/ATOD_VREF_IN_MILLIVOLTS)

#define ATOD_MIN_INTERNAL_REF_MIN_COUNT             (uint16)((((uint32)ATOD_MIN_TEST_MIN_REF_IN_MILLIVOLTS)<<AD_CONVERTER_BITS)/ATOD_VREF_IN_MILLIVOLTS)
#define ATOD_MIN_INTERNAL_REF_MAX_COUNT             (uint16)((((uint32)ATOD_MIN_TEST_MAX_REF_IN_MILLIVOLTS)<<AD_CONVERTER_BITS)/ATOD_VREF_IN_MILLIVOLTS)

#define ATOD_SAMPLING_RATE_SET_Unit(channel)              ((uint8 *) &(S12AD.ADSSTR0) + channel);
#define ATOD_SAMPLING_RATE_SET_Unit1(channel)             ((uint8 *) &(S12AD1.ADSSTR0) + channel);
#define ATOD_SAMPLING_RATE_SET_Unit2(channel)             ((uint8 *) &(S12AD2.ADSSTR0) + channel);


//=====================================================================================================================
//Compiler directive
//=====================================================================================================================
#ifndef MAX_INTERNAL_REF_DEBOUNCE
    #define MAX_INTERNAL_REF_DEBOUNCE           5
#else
    #if(MAX_INTERNAL_REF_DEBOUNCE > 255)
        #error: "MAX_INTERNAL_REF_DEBOUNCE count should not exceed more than 255 in the Atod_prm.h file."
    #endif
#endif

#ifndef MAX_ADCMUX_CHECK_DEBOUNCE
    #define MAX_ADCMUX_CHECK_DEBOUNCE           5
#endif

#if ( ATOD_SAMPLING_RATE < 12 ||(ATOD_SAMPLING_RATE > 255))
    #error: "The parameter ATOD_SAMPLING_RATE must be > 12 or < 255 in the Atod_prm.h file."
#endif

// Pre/Discharge delay for Atod Channel check
#ifndef ATOD_CHARGE_DELAY
	#define ATOD_CHARGE_DELAY   5
#endif

#if (ATOD_CHARGE_DELAY <= 0)
    #error: "ATOD_CHARGE_DELAY must be higher than 0."
#endif

#if (ATOD_CHARGE_DELAY > 15)
    #error: "ATOD_CHARGE_DELAY must be lower than 15."
#endif

// Atod Channel check max ADC delta threshold
#ifndef ATOD_CHANNEL_CHECK_MAX_DELTA_ADC
    #define ATOD_CHANNEL_CHECK_MAX_DELTA_ADC   250
#endif


// Structure containing the ADC read value, mode and resolution for each channel
typedef struct
{
    uint16 value;
    uint8 continuous_mode;
    ATOD_CHANNEL_RESOLUTION_DEF resolution;
} ATOD_SYSTEM_DEF;

#if( ATOD_SR_FEATURE_TEST == ENABLED)
    static uint8 Atod_Max_Debounce_Count[3];
    static uint8 Atod_Min_Debounce_Count[3];
    static uint8 Atod_Channel_Debounce_Count[MAX_CHANNEL];
    static uint8 Atod_Mux_Test_counter;
    static uint8 N_Atod_Max_Debounce_Count[3];
    static uint8 N_Atod_Min_Debounce_Count[3];
    static uint8 N_Atod_Channel_Debounce_Count[MAX_CHANNEL];
    static uint8 N_Atod_Mux_Test_counter;
#endif

//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
static BOOL_TYPE IsChannelValid(ATOD_CHANNEL_DEF channel);
static void SetCharge(ATOD_CHANNEL_DEF channel, uint8 charge_param);

//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method initializes the Atod Engine
 *    @details  This method initializes the Atod module variables
 *              This method is called in the Initialization_Tasks (SRMain_prv.h), should be called after Gpio__Initialize().
 *              This must be called before calling any other Atod API’s.
 */
void Atod__EngineInitialize(void)
{
    SYSTEM.PRCR.WORD = 0xA502;
    #if(ATOD_ENABLE_AD == ENABLED)
        MSTP_S12AD = 0;                                        	   // Module clock is enabled
    #endif
    #if(ATOD_ENABLE_AD1 == ENABLED)
        MSTP_S12AD1 = 0;                                       		   // Module clock is enabled
    #endif
    MSTP_S12AD2 = 0;
    SYSTEM.PRCR.WORD = 0xA500;
    #if( ATOD_SR_FEATURE_TEST == ENABLED)
        SRData__UpdateByte(&Atod_Mux_Test_counter, &N_Atod_Mux_Test_counter, 0);
        SRData__Fill(&Atod_Max_Debounce_Count, &N_Atod_Max_Debounce_Count, 0, sizeof(Atod_Max_Debounce_Count));
        SRData__Fill(&Atod_Min_Debounce_Count, &N_Atod_Min_Debounce_Count, 0, sizeof(Atod_Min_Debounce_Count));
        SRData__Fill(&Atod_Channel_Debounce_Count, &N_Atod_Channel_Debounce_Count, 0, sizeof(Atod_Channel_Debounce_Count));
    #endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method disables the ADC Engine
 *    @details  This could help in saving the power during "low power mode".
 */
void Atod__EngineDisable(void)
{
    SYSTEM.PRCR.WORD = 0xA502;
    #if(ATOD_ENABLE_AD == ENABLED)
        MSTP_S12AD = 1;                                        	   // Module clock is Disabled
    #endif
    #if(ATOD_ENABLE_AD1 == ENABLED)
        MSTP_S12AD1 = 1;                                       		   // Module clock is Disabled
    #endif
    MSTP_S12AD2 = 1;                                       		   // Module clock is Disabled
    SYSTEM.PRCR.WORD = 0xA500;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method perform Atod conversion of a single channel
 *    @details  This method configures the specific A/D channel to “INPUT_ANALOG” mode,
 *              assigns the resolution to the requested A/D channel and by default initializes each channel in “ONE SHOT” mode
 *    @param    channel : Defines the specific A/D channel
 *    @param    resolution : Define the A/D resolution
 *    @return Value of Atod channel requested using desired resolution.\n
 *         0xFFFF if Atod conversion cannot be performed
 */
uint16 Atod__Convert(ATOD_CHANNEL_DEF channel ,ATOD_CHANNEL_RESOLUTION_DEF resolution )
{
    uint16 response = ATOD_INVALID_CONVERSION;

    if (IsChannelValid(channel) == TRUE)
    {
        uint16 * access_specific_channel;
        uint8 * set_asel;
        uint8 * sampling;
        MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();

        MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();

        MPC.PWPR.BIT.B0WI = 0;
        MPC.PWPR.BIT.PFSWE = 1;

        switch(channel)
        {
        #if(ATOD_ENABLE_AD == ENABLED)
            case ATOD_CH0:
            case ATOD_CH1:
            case ATOD_CH2:
            case ATOD_CH3:
                set_asel = (void *) &(MPC.P40PFS);                         //P4n Pin Function Select Register (P4nPFS) (n = 0 to 7)
                set_asel[channel] |= 0x80;                                  // used as analog pin

                access_specific_channel = (void *) &(S12AD.ADANSA0);      // Adc channel first address (AN000 to AN003)
                *access_specific_channel = (1 << channel);                  //Select particular Channel

                sampling = ATOD_SAMPLING_RATE_SET_Unit(channel);            // ADC sampling rate selection for adc21
                *sampling = ATOD_SAMPLING_RATE;

                S12AD.ADCER.BIT.ADRFMT = ADC_RIGHT_ALIGNMENT;               // ADC Value store in LSB end
                access_specific_channel = (void *) &(S12AD.ADDR0);

                S12AD.ADCSR.WORD = 0x8000;                                  // Single scan ,Start ADC conversion
                while (S12AD.ADCSR.BIT.ADST == TRUE);
                response = access_specific_channel[channel];
                break;
        #endif

        #if(ATOD_ENABLE_AD1 == ENABLED)
            case ATOD_CH4:
            case ATOD_CH5:
            case ATOD_CH6:
            case ATOD_CH7:
                channel =(ATOD_CHANNEL_DEF) (channel - ATOD_CH4);
                set_asel = (void *) &(MPC.P40PFS);                         //P4n Pin Function Select Register (P4nPFS) (n = 0 to 7)
                set_asel[channel+ATOD_CH4] |= 0x80;                                 // used as analog pin

                access_specific_channel = (void *) &(S12AD1.ADANSA0);     // Adc channel first address (AN100 to AN103)
                *access_specific_channel = (1 << channel);                  //Select particular Channel

                sampling = ATOD_SAMPLING_RATE_SET_Unit1(channel);           // ADC sampling rate selection for adc21
                *sampling = ATOD_SAMPLING_RATE;

                S12AD1.ADCER.BIT.ADRFMT = ADC_RIGHT_ALIGNMENT;               // ADC Value store in LSB end
                access_specific_channel = (void *) &(S12AD1.ADDR0);

                S12AD1.ADCSR.WORD = 0x8000;                                 // Single scan ,Start ADC conversion

                while (S12AD1.ADCSR.BIT.ADST == TRUE);
                response = access_specific_channel[channel];
                break;
        #endif

            case ATOD_CH8:
            case ATOD_CH9:
            case ATOD_CH10:
            case ATOD_CH11:
            case ATOD_CH12:
            case ATOD_CH13:
                channel =(ATOD_CHANNEL_DEF) (channel - ATOD_CH8);
                set_asel = (void *) &(MPC.P60PFS);
                set_asel[channel] |= 0x80;

                access_specific_channel = (void *) &(S12AD2.ADANSA0);     // Adc channel first address (AN200 to AN211)
                *access_specific_channel = (1 << channel);                  //Select particular Channel

                sampling = ATOD_SAMPLING_RATE_SET_Unit2(channel);           // ADC sampling rate selection for adc21
                *sampling = ATOD_SAMPLING_RATE;

                S12AD2.ADCER.BIT.ADRFMT = ADC_RIGHT_ALIGNMENT;              // ADC Value store in LSB end
                access_specific_channel = (void *) &(S12AD2.ADDR0);

                S12AD2.ADCSR.WORD = 0x8000;                                 // Single scan ,Start ADC conversion

                while (S12AD2.ADCSR.BIT.ADST == TRUE);
                response = access_specific_channel[channel];
                break;

            case ATOD_CH14:
            case ATOD_CH15:
            case ATOD_CH16:
            case ATOD_CH17:
            case ATOD_CH18:
            case ATOD_CH19:
                channel =(ATOD_CHANNEL_DEF) (channel - ATOD_CH8);
                set_asel = (void *) &(MPC.P50PFS);
                set_asel[channel-6] |= 0x80;

                access_specific_channel = (void *) &(S12AD2.ADANSA0);     // Adc channel first address (AN200 to AN211)
                *access_specific_channel = (1 << channel);               	// Select particular Channel

                sampling = ATOD_SAMPLING_RATE_SET_Unit2(channel);          	// ADC sampling rate selection for adc21
                *sampling = ATOD_SAMPLING_RATE;

                S12AD2.ADCER.BIT.ADRFMT = ADC_RIGHT_ALIGNMENT;              // ADC Value store in LSB end
                access_specific_channel = (void *) &(S12AD2.ADDR0);
                S12AD2.ADCSR.WORD = 0x8000;                                 // Single scan ,Start ADC conversion

                while (S12AD2.ADCSR.BIT.ADST == TRUE);
                response = access_specific_channel[channel];
                break;

        #if(ATOD_ENABLE_AD == ENABLED)
            case ATOD_CH20:
                channel =(ATOD_CHANNEL_DEF) (channel - ATOD_CH20);
                set_asel = (void *) &(MPC.P20PFS);                         //Port 2 Channel 0,1
                set_asel[channel] |= 0x80;

                access_specific_channel = (void *) &(S12AD.ADANSA1);      // Adc channel first address (AN016 and AN116)
                *access_specific_channel = 1;                               //Select particular Channel

                sampling = (uint8 *) &(S12AD.ADSSTRL);                      // ADC sampling rate selection for adc20
                *sampling = ATOD_SAMPLING_RATE;

                S12AD.ADCER.BIT.ADRFMT = ADC_RIGHT_ALIGNMENT;               // ADC Value store in LSB end
                access_specific_channel = (void *) &(S12AD.ADDR16);

                S12AD.ADCSR.WORD = 0x8000;                                  // Single scan ,Start ADC conversion

                while (S12AD.ADCSR.BIT.ADST == TRUE);
                response = access_specific_channel[channel];
                break;
        #endif

        #if(ATOD_ENABLE_AD1 == ENABLED)
            case ATOD_CH21:
                channel =(ATOD_CHANNEL_DEF) (channel - ATOD_CH21);
                set_asel = (void *) &(MPC.P21PFS);                         //Port 2 Channel 0,1
                set_asel[channel]|= 0x80;

                access_specific_channel = (void *) &(S12AD1.ADANSA1);     // Adc channel first address (AN016 and AN116)
                *access_specific_channel = 1;                               //Select particular Channel

                sampling = (uint8 *) &(S12AD1.ADSSTRL);                     // ADC sampling rate selection for adc20
                *sampling = ATOD_SAMPLING_RATE;

                S12AD1.ADCER.BIT.ADRFMT = ADC_RIGHT_ALIGNMENT;              // ADC Value store in LSB end
                access_specific_channel = (void *) &(S12AD1.ADDR16);
                S12AD1.ADCSR.WORD = 0x8000;                                 // interruption,Single scan ,Start ADC conversion

                while (S12AD1.ADCSR.BIT.ADST == TRUE);
                response = access_specific_channel[channel];

                break;
        #endif
            default :
                break;
        }

        MPC.PWPR.BIT.PFSWE = 0;                                               // Lock the PFS bits
        MPC.PWPR.BIT.B0WI = 1;

        MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();
    }

    if(response != ATOD_INVALID_CONVERSION)
	{
        switch (resolution)
        {
            case ATOD_RESOLUTION_04BITS:
                response = response >> 8;
                break;
            case ATOD_RESOLUTION_08BITS:
                response = response >> 4;
                break;
            case ATOD_RESOLUTION_10BITS:
                response = response >> 2;
                break;
            case ATOD_RESOLUTION_14BITS:
                response = response << 2;
                break;
            case ATOD_RESOLUTION_16BITS:
                response = response << 4;
                break;
            default:
                break;
        }
	}
    return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles internal voltage reference in order to check A/D accuracy and proper multiplexing.
 *    @details  On every call it verifies the ADCx Engine by reading the Internal power block.
 *              This method should be called periodically or as per application requirement to ensure the ADCx Engine is working.
 *    @retval PASS : ADC value read from the "Internal Power Block" is in range
 *    @retval FAIL : ADC value read from the "Internal Power Block" is out of range
 */
#pragma optimize=none
PASS_FAIL_TYPE Atod__EngineClassBCheck(void )
 {
    PASS_FAIL_TYPE retval = PASS;
    #if (ATOD_SR_FEATURE_TEST == ENABLED)
        //-----------------------------------------------------------------------------------------------------------------
        // CLASS B Test : Reading the Test Reference voltage periodically
        //
        //In order to be sure that a valid analog data has been measured, the Atod__Handler() function measures
        //the "Internal Power Block" as reference. This mechanism checks if ADC has proper accuracy
        //and embedded channel multiplexer works properly
        //-----------------------------------------------------------------------------------------------------------------
        MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();
        //measure internal reference voltage to detect inaccuracy of ADC conversion
        uint16 internal_ref;
        uint16 diag_ref;

        #if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
            SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_ATOD_ENGINECLASSB_CHECK_ENTER);
        #endif

        #if(ATOD_ENABLE_AD == ENABLED)
            if (S12AD.ADCER.BIT.ADRFMT != 0)			//Check the ADC read value format it should be right shift
            {
                S12AD.ADCER.BIT.ADRFMT = 0x0;
            }
        #endif
        #if(ATOD_ENABLE_AD1 == ENABLED)
            if (S12AD1.ADCER.BIT.ADRFMT != 0)			//Check the ADC read value format it should be right shift
            {
                S12AD1.ADCER.BIT.ADRFMT = 0x0;
            }
        #endif
        if (S12AD2.ADCER.BIT.ADRFMT != 0)			//Check the ADC read value format it should be right shift
        {
            S12AD2.ADCER.BIT.ADRFMT = 0x0;
        }

        // Data integrity check
        retval &= (PASS_FAIL_TYPE) (SRDATA_OK == SR_CHECK_ARRAY(Atod_Max_Debounce_Count));
        retval &= (PASS_FAIL_TYPE) (SRDATA_OK == SR_CHECK_ARRAY(Atod_Min_Debounce_Count));
        retval &= (PASS_FAIL_TYPE) (SRDATA_OK == SR_CHECK_BYTE(Atod_Mux_Test_counter));
        retval &= (PASS_FAIL_TYPE) (SRDATA_OK == SR_CHECK_ARRAY(Atod_Channel_Debounce_Count));

        SR_SET_BYTE(Atod_Mux_Test_counter, Atod_Mux_Test_counter+1);
        if (Atod_Mux_Test_counter >= MAX_ADCMUX_CHECK_DEBOUNCE)
        {

            SR_SET_BYTE(Atod_Mux_Test_counter, 0);

            #if(ATOD_ENABLE_AD == ENABLED)
                // Read Self-Diagnosis channel to VCC on S12AD
                MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
                S12AD.ADCER.BIT.ACE = 1;            	// Enable automatic clear of ADC read register
                S12AD.ADANSA0.WORD = 0;             	// ALL Channels disabled
                S12AD.ADANSA1.WORD = 0;
                S12AD.ADCER.BIT.DIAGVAL = 3;			// Set Self-Diagnosis channel to VCC
                S12AD.ADCER.BIT.DIAGLD = 1;				// Set Fixed mode for Self-Diagnosis
                S12AD.ADCER.BIT.DIAGM = 1;				// Enable Self-Diagnosis read
                S12AD.ADCSR.BIT.ADST  = 1;          	// Start Atod conversion process
                while (S12AD.ADCSR.BIT.ADST == TRUE);
                diag_ref = S12AD.ADRD;					// Copy Self-Diagnosis value into diag_ref
                S12AD.ADCER.BIT.ACE = 0;            	// Disable automatic clear of ADC read register
                S12AD.ADCER.BIT.DIAGM = 0;				// Disable Self-Diagnosis
                S12AD.ADCER.BIT.DIAGLD = 0;			// Clear fixed mode register for Self-Diagnosis
                S12AD.ADCER.BIT.DIAGVAL = 0;			// Clear Self-Diagnosis channel
                MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();

                //Check for the range
                if ((diag_ref < (0xCFFF - (ATOD_MIN_INTERNAL_REF_MAX_COUNT - ATOD_MIN_INTERNAL_REF_MIN_COUNT))) ||
                        (diag_ref > 0xCFFF))
                {
                    SR_SET_BYTE(Atod_Max_Debounce_Count[0], Atod_Max_Debounce_Count[0]+1);
                    if (Atod_Max_Debounce_Count[0] >= MAX_INTERNAL_REF_DEBOUNCE)
                    {
                        //Call-back if the ADC value read from the "Internal Power Block" is out of range
                        SR_SET_BYTE(Atod_Max_Debounce_Count[0], 0);
                        retval = FAIL;
                        //generate an exception if the ADC value read from the "Internal Power Block" is out of range
                        SRException__Queue(SREXCEPTION_ATOD_STUCK, diag_ref, 0xFF00);
                    }
                }
                else
                {
                    SR_SET_BYTE(Atod_Max_Debounce_Count[0], 0);
                }

                // Read Self-Diagnosis channel to GND on S12AD
                MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
                S12AD.ADCER.BIT.ACE = 1;            	// Enable automatic clear of ADC read register
                S12AD.ADANSA0.WORD = 0;             	// ALL Channels disabled
                S12AD.ADANSA1.WORD = 0;
                S12AD.ADCER.BIT.DIAGVAL = 1;			// Set Self-Diagnosis channel to GND
                S12AD.ADCER.BIT.DIAGLD = 1;				// Set Fixed mode for Self-Diagnosis
                S12AD.ADCER.BIT.DIAGM = 1;				// Enable Self-Diagnosis read
                S12AD.ADCSR.BIT.ADST  = 1;          	// Start Atod conversion process
                while (S12AD.ADCSR.BIT.ADST == TRUE);
                diag_ref = S12AD.ADRD;
                S12AD.ADCER.BIT.ACE = 0;            	// Disable automatic clear of ADC read register
                S12AD.ADCER.BIT.DIAGM = 0;				// Disable Self-Diagnosis
                S12AD.ADCER.BIT.DIAGLD = 0;			// Clear fixed mode register for Self-Diagnosis
                S12AD.ADCER.BIT.DIAGVAL = 0;			// Clear Self-Diagnosis channel
                MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();

                //Check for the range
                if ((diag_ref < (0x4000 + ATOD_MIN_INTERNAL_REF_MIN_COUNT)) ||
                    (diag_ref > (0x4000 + ATOD_MIN_INTERNAL_REF_MAX_COUNT)))
                {
                    SR_SET_BYTE(Atod_Min_Debounce_Count[0], Atod_Min_Debounce_Count[0]+1);
                    if (Atod_Min_Debounce_Count[0] >= MAX_INTERNAL_REF_DEBOUNCE)
                    {
                        //Call-back if the ADC value read from the "Internal Power Block" is out of range
                        SR_SET_BYTE(Atod_Min_Debounce_Count[0], 0);
                        retval = FAIL;
                        //generate an exception if the ADC value read from the "Internal Power Block" is out of range
                        SRException__Queue(SREXCEPTION_ATOD_STUCK, diag_ref, 0xFE00);
                    }
                }
                else
                {
                    SR_SET_BYTE(Atod_Min_Debounce_Count[0], 0);
                }
            #endif

            #if(ATOD_ENABLE_AD1 == ENABLED)
                // Read Self-Diagnosis channel to VCC on S12AD1
                MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
                S12AD1.ADCER.BIT.ACE = 1;            	// Enable automatic clear of ADC read register
                S12AD1.ADANSA0.WORD = 0;             	// ALL Channels disabled
                S12AD1.ADANSA1.WORD = 0;
                S12AD1.ADCER.BIT.DIAGVAL = 3;			// Set Self-Diagnosis channel to VCC
                S12AD1.ADCER.BIT.DIAGLD = 1;			// Set Fixed mode for Self-Diagnosis
                S12AD1.ADCER.BIT.DIAGM = 1;				// Enable Self-Diagnosis read
                S12AD1.ADCSR.BIT.ADST  = 1;          	// Start Atod conversion process
                while (S12AD1.ADCSR.BIT.ADST == TRUE);
                diag_ref = S12AD1.ADRD;					// Copy Self-Diagnosis value into diag_ref
                S12AD1.ADCER.BIT.ACE = 0;            	// Disable automatic clear of ADC read register
                S12AD1.ADCER.BIT.DIAGM = 0;				// Disable Self-Diagnosis
                S12AD1.ADCER.BIT.DIAGLD = 0;			// Clear fixed mode register for Self-Diagnosis
                S12AD1.ADCER.BIT.DIAGVAL = 0;			// Clear Self-Diagnosis channel
                MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();

                //Check for the range
                if ((diag_ref < (0xCFFF - (ATOD_MIN_INTERNAL_REF_MAX_COUNT - ATOD_MIN_INTERNAL_REF_MIN_COUNT))) ||
                    (diag_ref > 0xCFFF))
                {
                    SR_SET_BYTE(Atod_Max_Debounce_Count[1], Atod_Max_Debounce_Count[1]+1);
                    if (Atod_Max_Debounce_Count[1] >= MAX_INTERNAL_REF_DEBOUNCE)
                    {
                        //Call-back if the ADC value read from the "Internal Power Block" is out of range
                        SR_SET_BYTE(Atod_Max_Debounce_Count[1], 0);
                        retval = FAIL;
                        //generate an exception if the ADC value read from the "Internal Power Block" is out of range
                        SRException__Queue(SREXCEPTION_ATOD_STUCK, diag_ref, 0xFF01);
                    }
                }
                else
                {
                    SR_SET_BYTE(Atod_Max_Debounce_Count[1], 0);
                }

                // Read Self-Diagnosis channel to GND on S12AD1
                MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
                S12AD1.ADCER.BIT.ACE = 1;            	// Enable automatic clear of ADC read register
                S12AD1.ADANSA0.WORD = 0;             	// ALL Channels disabled
                S12AD1.ADANSA1.WORD = 0;
                S12AD1.ADCER.BIT.DIAGVAL = 1;			// Set Self-Diagnosis channel to GND
                S12AD1.ADCER.BIT.DIAGLD = 1;			// Set Fixed mode for Self-Diagnosis
                S12AD1.ADCER.BIT.DIAGM = 1;				// Enable Self-Diagnosis read
                S12AD1.ADCSR.BIT.ADST  = 1;          	// Start Atod conversion process
                while (S12AD1.ADCSR.BIT.ADST == TRUE);
                diag_ref = S12AD1.ADRD;
                S12AD1.ADCER.BIT.ACE = 0;            	// Disable automatic clear of ADC read register
                S12AD1.ADCER.BIT.DIAGM = 0;				// Disable Self-Diagnosis
                S12AD1.ADCER.BIT.DIAGLD = 0;			// Clear fixed mode register for Self-Diagnosis
                S12AD1.ADCER.BIT.DIAGVAL = 0;			// Clear Self-Diagnosis channel
                MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();

                //Check for the range
                if ((diag_ref < (0x4000 + ATOD_MIN_INTERNAL_REF_MIN_COUNT)) ||
                        (diag_ref > (0x4000 + ATOD_MIN_INTERNAL_REF_MAX_COUNT)))
                {
                    SR_SET_BYTE(Atod_Min_Debounce_Count[1], Atod_Min_Debounce_Count[1]+1);
                    if (Atod_Min_Debounce_Count[1] >= MAX_INTERNAL_REF_DEBOUNCE)
                    {
                        //Call-back if the ADC value read from the "Internal Power Block" is out of range
                        SR_SET_BYTE(Atod_Min_Debounce_Count[1], 0);
                        retval = FAIL;
                        //generate an exception if the ADC value read from the "Internal Power Block" is out of range
                        SRException__Queue(SREXCEPTION_ATOD_STUCK, diag_ref, 0xFE01);
                    }
                }
                else
                {
                    SR_SET_BYTE(Atod_Min_Debounce_Count[1], 0);
                }
            #endif

            // Read Internal reference + Self-Diagnosis channel to VCC on S12AD2
            MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
            S12AD2.ADCER.BIT.ACE = 1;            	// Enable automatic clear of ADC read register
            S12AD2.ADANSA0.WORD = 0;             	// ALL Channels disabled
            S12AD2.ADCER.BIT.DIAGVAL = 3;			// Set Self-Diagnosis channel to VCC
            S12AD2.ADCER.BIT.DIAGLD = 1;			// Set Fixed mode for Self-Diagnosis
            S12AD2.ADCER.BIT.DIAGM = 1;				// Enable Self-Diagnosis read
            S12AD2.ADEXICR.BIT.OCSA = 1;         	// Internal reference voltage select
            S12AD2.ADCSR.BIT.ADST  = 1;          	// Start Atod conversion process
            while (S12AD2.ADCSR.BIT.ADST == TRUE);
            internal_ref = S12AD2.ADOCDR;         	// Copy internal reference voltage value into internal_ref
            diag_ref = S12AD2.ADRD;					// Copy Self-Diagnosis value into diag_ref
            S12AD2.ADCER.BIT.ACE = 0;            	// Disable automatic clear of ADC read register
            S12AD2.ADEXICR.BIT.OCSA = 0;          	// Internal voltage select disable
            S12AD2.ADCER.BIT.DIAGM = 0;				// Disable Self-Diagnosis
            S12AD2.ADCER.BIT.DIAGLD = 0;			// Clear fixed mode register for Self-Diagnosis
            S12AD2.ADCER.BIT.DIAGVAL = 0;			// Clear Self-Diagnosis channel
            MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();

            //Check for the range
            if ((internal_ref < ATOD_MAX_INTERNAL_REF_MIN_COUNT) ||
                    (internal_ref > ATOD_MAX_INTERNAL_REF_MAX_COUNT) ||
                    (diag_ref < (0xCFFF - (ATOD_MIN_INTERNAL_REF_MAX_COUNT - ATOD_MIN_INTERNAL_REF_MIN_COUNT))) ||
                    (diag_ref > 0xCFFF))
            {
                SR_SET_BYTE(Atod_Max_Debounce_Count[2], Atod_Max_Debounce_Count[2]+1);
                if (Atod_Max_Debounce_Count[2] >= MAX_INTERNAL_REF_DEBOUNCE)
                {
                    //Call-back if the ADC value read from the "Internal Power Block" is out of range
                    SR_SET_BYTE(Atod_Max_Debounce_Count[2], 0);
                    retval = FAIL;
                    //generate an exception if the ADC value read from the "Internal Power Block" is out of range
                    SRException__Queue(SREXCEPTION_ATOD_STUCK, internal_ref, 0xFF02);
                }
            }
            else
            {
                SR_SET_BYTE(Atod_Max_Debounce_Count[2], 0);
            }

            // Read Internal reference + Self-Diagnosis channel to GND on S12AD2
            MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
            S12AD2.ADCER.BIT.ACE = 1;            	// Enable automatic clear of ADC read register
            S12AD2.ADANSA0.WORD = 0;             	// ALL Channels disabled
            S12AD2.ADCER.BIT.DIAGVAL = 1;			// Set Self-Diagnosis channel to GND
            S12AD2.ADCER.BIT.DIAGLD = 1;			// Set Fixed mode for Self-Diagnosis
            S12AD2.ADCER.BIT.DIAGM = 1;				// Enable Self-Diagnosis read
            S12AD2.ADEXICR.BIT.OCSA = 1;         	// Internal reference voltage select
            S12AD2.ADCSR.BIT.ADST  = 1;          	// Start Atod conversion process
            while (S12AD2.ADCSR.BIT.ADST == TRUE);
            internal_ref = S12AD2.ADOCDR;
            diag_ref = S12AD2.ADRD;
            S12AD2.ADCER.BIT.ACE = 0;            	// Disable automatic clear of ADC read register
            S12AD2.ADEXICR.BIT.OCSA = 0;          	// Internal voltage select disable
            S12AD2.ADCER.BIT.DIAGM = 0;				// Disable Self-Diagnosis
            S12AD2.ADCER.BIT.DIAGLD = 0;			// Clear fixed mode register for Self-Diagnosis
            S12AD2.ADCER.BIT.DIAGVAL = 0;			// Clear Self-Diagnosis channel
            MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();

            //Check for the range
            if ((internal_ref < ATOD_MAX_INTERNAL_REF_MIN_COUNT) ||
                (internal_ref > ATOD_MAX_INTERNAL_REF_MAX_COUNT) ||
                (diag_ref < (0x4000 + ATOD_MIN_INTERNAL_REF_MIN_COUNT)) ||
                (diag_ref > (0x4000 + ATOD_MIN_INTERNAL_REF_MAX_COUNT)))
            {
                SR_SET_BYTE(Atod_Min_Debounce_Count[2], Atod_Min_Debounce_Count[2]+1);
                if (Atod_Min_Debounce_Count[2] >= MAX_INTERNAL_REF_DEBOUNCE)
                {
                    //Call-back if the ADC value read from the "Internal Power Block" is out of range
                    SR_SET_BYTE(Atod_Min_Debounce_Count[2], 0);
                    retval = FAIL;
                    //generate an exception if the ADC value read from the "Internal Power Block" is out of range
                    SRException__Queue(SREXCEPTION_ATOD_STUCK, internal_ref, 0xFE02);
                }
            }
            else
            {
                SR_SET_BYTE(Atod_Min_Debounce_Count[2], 0);
            }
        }

        #if(ATOD_ENABLE_AD == ENABLED)
            retval &= (PASS_FAIL_TYPE) (MSTP_S12AD == 0);
        #endif
        #if(ATOD_ENABLE_AD1 == ENABLED)
            retval &= (PASS_FAIL_TYPE) (MSTP_S12AD1 == 0);
        #endif
            retval &= (PASS_FAIL_TYPE) (MSTP_S12AD2 == 0);

        #if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
            SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_ATOD_ENGINECLASSB_CHECK_EXIT);
        #endif

    #endif

    return retval;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief This method perform Channel checks required for Class B
 * @param channel Channel to convert
 * @param port Port used to perform Channel check; This module don't require it
 * @param pin Pin used to perform Channel check; This module don't require it
 * @return PASS if test is good, FAIL if there is any failure
 */
#pragma optimize=none
PASS_FAIL_TYPE Atod__ChannelClassBCheck(ATOD_CHANNEL_DEF channel, GPIO_PORT_TYPE port, uint8 pin)
{
    PASS_FAIL_TYPE retval = PASS;
    #if (ATOD_SR_FEATURE_TEST == ENABLED)
        MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();

            if ((IsChannelValid(channel) == TRUE) &&
                (SRDATA_OK == SR_CHECK_BYTE(Atod_Channel_Debounce_Count[channel])))
            {
                uint16 atod_discharge_value;
                uint16 atod_precharge_value;
                uint16 atod_delta;

                MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
                // Read channel with precharge
                SetCharge(channel, 0x10 | (ATOD_CHARGE_DELAY & 0x0F));
                atod_precharge_value = Atod__Convert(channel,ATOD_RESOLUTION_12BITS);
                // Read channel with discharge
                SetCharge(channel, ATOD_CHARGE_DELAY & 0x0F);
                atod_discharge_value = Atod__Convert(channel,ATOD_RESOLUTION_12BITS);
                // Reset precharge/discharge feature
                SetCharge(channel, 0);
                MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();


                // Find absolute delta
                if (atod_precharge_value > atod_discharge_value)
                {
                    atod_delta = atod_precharge_value - atod_discharge_value;
                }
                else
                {
                    atod_delta = atod_discharge_value - atod_precharge_value;
                }

                // Check if delta is less than threshold
                if(atod_delta > ATOD_CHANNEL_CHECK_MAX_DELTA_ADC)
                {
                    SR_SET_BYTE(Atod_Channel_Debounce_Count[channel], Atod_Channel_Debounce_Count[channel]+1);
                    if (Atod_Channel_Debounce_Count[channel] >= MAX_INTERNAL_REF_DEBOUNCE)
                    {
                        SR_SET_BYTE(Atod_Channel_Debounce_Count[channel], 0);
                        retval = FAIL;
                        // Generate an exception if the ADC value read from the "Internal Power Block" is out of range
                        SRException__Queue(SREXCEPTION_ATOD_STUCK, atod_delta, channel);

                    }
                }
                else
                {
                    SR_SET_BYTE(Atod_Channel_Debounce_Count[channel], 0);
                }
            }
            else
            {
                // Wrong channel reference
                retval = FAIL;
            }

    #endif

    return retval;
}

BOOL_TYPE IsChannelValid(ATOD_CHANNEL_DEF channel)
{
    BOOL_TYPE is_valid = FALSE;

    #if(ATOD_ENABLE_AD == ENABLED)
        if((channel <= ATOD_CH3) ||
            (channel == ATOD_CH20))
        {
            is_valid = TRUE;
        }
        else
    #endif
    #if(ATOD_ENABLE_AD1 == ENABLED)
        if( ((channel >= ATOD_CH4) && (channel <= ATOD_CH7)) ||
            (channel == ATOD_CH21))
        {
            is_valid = TRUE;
        }
        else
    #endif
    if((channel >= ATOD_CH8) && (channel <= ATOD_CH19))
    {
        is_valid = TRUE;
    }

    return(is_valid);
}

void SetCharge(ATOD_CHANNEL_DEF channel, uint8 charge_param)
{
    #if(ATOD_ENABLE_AD == ENABLED)
        if((channel <= ATOD_CH3) ||
                (channel == ATOD_CH20))
        {
            S12AD.ADDISCR.BYTE = charge_param;
        }
        else
    #endif
    #if(ATOD_ENABLE_AD1 == ENABLED)
        if((channel <= ATOD_CH7) ||
                (channel == ATOD_CH21))
        {
            S12AD1.ADDISCR.BYTE = charge_param;
        }
        else
    #endif
    {
        S12AD2.ADDISCR.BYTE = charge_param;
    }
}

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================
//---------------------------------------------------------------------------------------------------------------------

