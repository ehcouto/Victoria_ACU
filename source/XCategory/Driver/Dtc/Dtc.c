/**
 *    @file
 *    @brief    Dtc GDM module for Rx62T implements the DTC Standard API (Application Programming Interface).
 *    @details  This module provides the Data Transfer Controller services to the application, such as
 *              initialization of DTC module.
 *  
 *
 *  @copyright  *****  Copyright 2013.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL  *****
 */

//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "Dtc.h" 
#include "uc.h"
//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method initializes a DTC module by reading the Spi Configuration parameters
 *              defined in the Dtc_prm.h file
 *    @details  Before using DTC module this method should be called to initialize DTC module.
 *              To make use of this API the make sure configuration macros must be defined in the Dtc_prm.h file
 *
 *    @param
 */
void Dtc__Initialize(void)
{
	SYSTEM.PRCR.WORD = 0xA502;
    MSTP_DTC = 0;
    SYSTEM.PRCR.WORD = 0xA500;
    DTC.DTCST.BIT.DTCST = 0;
    DTC.DTCCR.BIT.RRS = 0;                              // non skip
    DTC.DTCADMOD.BIT.SHORT = 0;                         // full address
    DTC.DTCVBR = (void *) DTC_VECTOR_LOCATION;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    It enables a DTC device.
 *    @details  This method is used to enable DTC module.
 *    @param    channel : specific DTC TX / RX interrupt control unit enabled
 */
void Dtc__Enable(DTC_PERIPHERAL_TYPE channel)
{

    DTC.DTCCR.BYTE = 0;
    DTC.DTCST.BIT.DTCST = 1;
    ICU.DTCER[channel].BIT.DTCE = 0x01;
    ICU.IR[channel].BIT.IR = 0;


}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    It Disables a DTC device.
 *    @details  This method is used to Disables DTC module.
 *    @param    channel : channel : specific DTC TX / RX interrupt control unit Disabled
 */
void Dtc__Disable(DTC_PERIPHERAL_TYPE channel)
{

   ICU.DTCER[channel].BIT.DTCE = 0x0;
}


//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================


