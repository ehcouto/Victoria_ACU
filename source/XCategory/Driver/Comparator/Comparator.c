/**
 *  @file
 *
 *  @brief      This module handles the Comparator channel
 *
 *  @details    Detailed description of the file contents
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>
 *
 *
 *  @copyright  Copyright 2016- Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "Comparator.h"
#include "SRMicro.h"
//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
const volatile st_cmpc_t __sfr* CMP_LIST[] = {&CMPC0, &CMPC1, &CMPC2, &CMPC3};

//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------


//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      It Initializes the  Comparator module and its variables
 *
 */
void Comparator__Initialize(void)
{
    CMPC0.CMPCTL.BIT.HCMPON = 0;                //Operation stopped
    CMPC1.CMPCTL.BIT.HCMPON = 0;                //Operation stopped
    CMPC2.CMPCTL.BIT.HCMPON = 0;                //Operation stopped
    CMPC3.CMPCTL.BIT.HCMPON = 0;                //Operation stopped

    CMPC0.CMPCTL.BIT.COE = 0;                   //Comparator output disabled
    CMPC1.CMPCTL.BIT.COE = 0;                   //Comparator output disabled
    CMPC2.CMPCTL.BIT.COE = 0;                   //Comparator output disabled
    CMPC3.CMPCTL.BIT.COE = 0;                   //Comparator output disabled
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This module configures the Comparator channel into desired modes
 * @param channel
 * @param inverted_input - cmp positive input selection
 * @param noninverted_input - cmp negative input selection
 * @param mode - comparator modes
 * @return
 */
PASS_FAIL_TYPE Comparator__Config(COMPARATOR_CHANNEL_DEF channel,COMPARATOR_INVERTED_INPUT_DEF inverted_input,COMPARATOR_NONINVERTED_INPUT_DEF noninverted_input,COMPARATOR_MODE_DEF mode, uint16 cmp_thr)
{
    PASS_FAIL_TYPE response;
    volatile st_cmpc_t * cmp_ptr = NULL;
    response = FAIL;

    cmp_ptr = (volatile st_cmpc_t *) CMP_LIST[channel];

    SYSTEM.PRCR.BIT.PRC1 = 1;                       //write enabled
    MSTP_CMPC0 = 0;                                 //Comparator C Module Stop: Comparator C module clock is enabled
    MSTP_DA = 0;                                    //8-Bit D/A Converter Module stop -> DA module clock is enabled
    cmp_ptr->CMPCTL.BIT.COE = 0;                    //Comparator output disabled


    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    //------------------------------------------------ Inverted input selection ----------------------------------------//
    cmp_ptr->CMPSEL1.BIT.CVRS = 0x0;                //Comparator Reference Voltage Select Register Initialization
    switch(inverted_input)
    {
        case COMPARATOR_INVERTED_INPUT0:

            //D/A Converter 0 configuration
            DA.DADPR.BIT.DPSEL = 0;                 //data is flush with the right end of the register
            DA.DADR1 = cmp_thr;                     //the values in DADR0 are converted and output to comparator
            DA.DACR.BIT.DAOE1 = 1;                  //D/A conversion of channel 1 is enabled.

            cmp_ptr->CMPSEL1.BIT.CVRS = 0x1;        //On-chip D/A converter 1 output voltage selected as reference input voltage
            break;
        case COMPARATOR_INVERTED_INPUT1:

            //D/A Converter 0 configuration
            DA.DADPR.BIT.DPSEL = 0;                 //data is flush with the right end of the register
            DA.DADR0 = cmp_thr;                     //the values in DADR0 are converted and output to comparator
                                                    //output value is (Value of DADRm register x VRef)/256
            DA.DACR.BIT.DAOE0 = 1;                  //D/A conversion of channel 0 is enabled.

            cmp_ptr->CMPSEL1.BIT.CVRS = 0x2;        //On-chip D/A converter 0 output voltage selected as reference input voltage
            break;
        default:
            break;
    }
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    //----------------------------------------------- Non Inverted input selection -------------------------------------//

    cmp_ptr->CMPSEL0.BIT.CMPSEL = 0;               //Input selection initialization

    switch(noninverted_input)
    {
       case COMPARATOR_NONINVERTED_INPUT0:          //CMPCx0 selected   -> AN000/AN100/AN101/AN102 pin for CMPC0/CMPC1/CMPC2/CMPC3 respectively
           cmp_ptr->CMPSEL0.BIT.CMPSEL = 0x1;
           break;
       case COMPARATOR_NONINVERTED_INPUT1:          //CMPCx1 selected   -> Programmable gain amplifier output for AN000/AN100/AN101/AN102 pin for CMPC0/CMPC1/CMPC2/CMPC3 respectively
           cmp_ptr->CMPSEL0.BIT.CMPSEL = 0x2;
           break;
       case COMPARATOR_NONINVERTED_INPUT2:          //CMPCx2 selected   -> AN101/AN102/AN000/AN100 pin or CMPC0/CMPC1/CMPC2/CMPC3 respectively
           cmp_ptr->CMPSEL0.BIT.CMPSEL = 0x4;
           break;
       case COMPARATOR_NONINVERTED_INPUT3:          //CMPCx3 selected   -> Programmable gain amplifier output for AN101/AN102/AN000/AN100 pin for CMPC0/CMPC1/CMPC2/CMPC3 respectively
           cmp_ptr->CMPSEL0.BIT.CMPSEL = 0x8;
           break;
       default:
           break;
    }
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    //-------------------------------------------------- Mode selection ------------------------------------------------//
    switch(mode)
    {
        case COMPARATOR_MODE_DISABLE:
            cmp_ptr->CMPCTL.BIT.HCMPON = 0;        //Operation stopped
            cmp_ptr->CMPCTL.BIT.COE = 0;           //Comparator output disabled
            break;
        case COMPARATOR_MODE_CONTINUOUS:
            cmp_ptr->CMPIOC.BIT.CPOE = 0;          //Output to the comparator external pin is disabled
            cmp_ptr->CMPCTL.BIT.CINV = 0;          //Comparator output not inverted
            cmp_ptr->CMPCTL.BIT.CDFS = COMPARATOR0_FILTER_CNT; //Noise filter configuration
            cmp_ptr->CMPCTL.BIT.CEG = 0;           //No Interrupt generated
            cmp_ptr->CMPCTL.BIT.HCMPON = 1;        //Operation enabled (input to the comparator pins is enabled)
            cmp_ptr->CMPCTL.BIT.COE = 1;           //Comparator output enabled
    break;
    default:
    break;
    }
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    SYSTEM.PRCR.BIT.PRC1 = 0;                       //write disabled

    response = PASS;


return (response);
}

//-----------------------------------------------------------------------------------------------------------
/*
 *
 * @brief This method used for checking the comparator channel output status
 * @param: channel
 * @return: status of comparator
 *
 */
uint8 Comparator__GetStatus(COMPARATOR_CHANNEL_DEF channel)
{
    uint8 status;
    volatile st_cmpc_t * cmp_ptr = NULL;

    status = 0;

    cmp_ptr = (volatile st_cmpc_t *) CMP_LIST[channel];

    if (cmp_ptr->CMPMON.BIT.CMPMON0 == 1)
    {
        status = 1;
    }

    return (status);
}


//-----------------------------------------------------------------------------------------------------------
/*
 *
 * @brief This method used to set the comparator threshold
 * @param: channel, threshold
 * @return: void
 *
 */
void Comparator__SetThr(COMPARATOR_CHANNEL_DEF channel, uint16 cmp_thr)
{
    if(DA.DACR.BIT.DAOE0 == 1)
    {
        DA.DADR0 = cmp_thr;
    }
    else if(DA.DACR.BIT.DAOE1 == 1)
    {
        DA.DADR1 = cmp_thr;
    }
}

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================
