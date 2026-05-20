/**
 *  @file       
 *
 *  @brief      The DtoA GDM for RX24T is a module that implements the
 *              DtoA Standard API (Application programming interface for the DtoA Channels) for the RX24T family of microcontrollers
 *
 *
 *  @details    The two 8-bit buffered DAC channels can be used to convert digital signals into Analog
 *              voltage signal outputs.
 *
 *              DtoA channels are available in the below port-pins of RX24T Rev.B .
 *               <pre>
 *               --------------------------------------
 *              | DTOA Channel   |  Port    |   Pin    |
 *              |----------------|----------|----------|
 *              |    DTOA_CH0    |   PORT2  |    4     |
 *              |----------------|----------|----------|
 *              |    DTOA_CH1    |   PORT2  |    3     |
 *               -------------------------------------- </pre>
 *              Rev. A don't have output pins, DTOA_CH0 is reserved for Comparator.
 *
 *       The analog output voltage on each DAC channel pin is determined by the following equation:
 *
 *       DAC_OUTx = AVCC0 * (Digital Value / 256)
 *
 *       e.g. To set DAC_OUT1 to 0.7V, use
 *       Dtoa__SetValue(DTOA_CH1, 36);
 *       Assuming that VREF+ = 5.0V, DAC_OUT1 = (5 * 36) / 256 = 0.7V
 *
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>
 *
 *  @copyright  Copyright 2011-. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------

//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "uc.h"
#include "Dtoa.h" 
#include "Gpio.h"
#include "Micro.h"

//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
#define DTOA_CHANNEL_0_PORT                     PORT2
#define DTOA_CHANNEL_0_PORTBIT                  4

#define DTOA_CHANNEL_1_PORT                     PORT2
#define DTOA_CHANNEL_1_PORTBIT                  3

#define DTOA_MAX_CONVERSION_VALUE               0xFF

#define DTOA_CHANNEL_RESOLUTION_HARDCODED       8

#define ENABLE_PRC1_BIT                         (uint16)0xA502
#define DISABLE_PRC1_BIT                        (uint16)0xA500
//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief      It Initializes the module Dtoa and its variables
 *
 */
void Dtoa__Initialize(void)
{
    #if ((DTOA_CH0_FEATURE == ENABLED) || (DTOA_CH1_FEATURE == ENABLED))
        //Enable the clock for the DTOA module
        SYSTEM.PRCR.WORD = ENABLE_PRC1_BIT;
        MSTP_DA = 0;
        SYSTEM.PRCR.WORD = DISABLE_PRC1_BIT;
    #endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief   - This method converts the Digital to analog value on the specified channel
 * @details - Continuous Conversion -
 *                  DTOA_CONTINUOUS_CONVERSION_FEATURE shall be enabled
 *
 *            Single Conversion -
 *                  If the application is going to use only the single conversion then DTOA_CONTINUOUS_CONVERSION_FEATURE shall be disabled
 *                  for optimization
 *
 * @param channel - DTOA_CHANNEL_DEF
 * @param resolution - DTOA_CHANNEL_RESOLUTION_DEF
 * @param sampling_hz - sampling rate
 * @param source_address
 * @param size
 * @return
 *  @retval PASS - If the conversion requested is processed
 *  @retval FAIL - If the conversion requested is failed to process
 */
PASS_FAIL_TYPE Dtoa__Convert(DTOA_CHANNEL_DEF channel, DTOA_CHANNEL_RESOLUTION_DEF resolution, uint16 sampling_hz, uint32 source_address, uint32 size)
{
    #if ((DTOA_CH0_FEATURE == ENABLED) || (DTOA_CH1_FEATURE == ENABLED))

        PASS_FAIL_TYPE response;

        response = FAIL;

        if ((source_address != 0) &&
            (resolution == DTOA_RESOLUTION_08BITS))
        {
            #if (DTOA_CH0_FEATURE == ENABLED)
                if (channel == DTOA_CH0)
                {
                    MPC.PWPR.BIT.B0WI = 0;
                    MPC.PWPR.BIT.PFSWE = 1;
                    MPC.P24PFS.BYTE = 0x80;
                    MPC.PWPR.BIT.PFSWE = 0;
                    MPC.PWPR.BIT.B0WI = 1;

                    if (size == 1)
                    {
                        DA.DADR0 = (uint16)(*(uint32 *)source_address);
                        DA.DACR.BIT.DAOE0 = 1;

                        response = PASS;
                    }
                }
            #endif
            #if (DTOA_CH1_FEATURE == ENABLED)
                if (channel == DTOA_CH1)
                {
                    MPC.PWPR.BIT.B0WI = 0;
                    MPC.PWPR.BIT.PFSWE = 1;
                    MPC.P23PFS.BYTE = 0x80;
                    MPC.PWPR.BIT.PFSWE = 0;
                    MPC.PWPR.BIT.B0WI = 1;

                    if (size == 1)
                    {
                        DA.DADR1 = (uint16)(*(uint32 *)source_address);
                        DA.DACR.BIT.DAOE1 = 1;

                        response = PASS;
                    }
                }
            #endif
        }

        return (response);
    #else
        return (FAIL);
    #endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief      This method disables the Dtoa Channel
 * @param      channel - Dtoa Channel
 */
void Dtoa__Disable(DTOA_CHANNEL_DEF channel)
{
    #if ((DTOA_CH0_FEATURE == ENABLED) || (DTOA_CH1_FEATURE == ENABLED))

        #if (DTOA_CH0_FEATURE == ENABLED)
            if (channel == DTOA_CH0)
            {
                MPC.PWPR.BIT.B0WI = 0;
                MPC.PWPR.BIT.PFSWE = 1;
                MPC.P24PFS.BYTE = 0;
                MPC.PWPR.BIT.PFSWE = 0;
                MPC.PWPR.BIT.B0WI = 1;

                DA.DACR.BIT.DAOE0 = 0;
            }
        #endif
        #if (DTOA_CH1_FEATURE == ENABLED)
            if (channel == DTOA_CH1)
            {
                MPC.PWPR.BIT.B0WI = 0;
                MPC.PWPR.BIT.PFSWE = 1;
                MPC.P23PFS.BYTE = 0;
                MPC.PWPR.BIT.PFSWE = 0;
                MPC.PWPR.BIT.B0WI = 1;

                DA.DACR.BIT.DAOE1 = 0;
            }
        #endif
    #endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief -
 * @details -
 * @param channel
 * @return
 */
BOOL_TYPE Dtoa__IsFree(DTOA_CHANNEL_DEF channel)
{
    return TRUE;
}

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================
