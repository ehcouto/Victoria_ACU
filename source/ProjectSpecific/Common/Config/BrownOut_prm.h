/**
 *  @file       
 *
 *  @brief      Basic description of file contents
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>	
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2015-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef _BROWNOUT_PRM_H_
#define _BROWNOUT_PRM_H_
#include "Hbl.h"
#include "NVData.h"
#include "Win.h"

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief   - Connect the Brown Out detection source
 *    @details - This could be either -
 *               Zero Cross Signal,
 *               Voltage monitor circuit
 *
 *    @param  - For the valid brown out condition the return value from the connecting function shall be non zero value
 *              For the in valid brown out condition the return value from the connecting function shall be zero value
 *
 *    @note  -  "#define BROWNOUT_DETECTION_SOURCE()                 (!Hbl__IsZeroCrossPresent())"      //when Zero Cross Signal is used for the brown out condition detection
 */
#define BROWNOUT_DETECTION_SOURCE()                 (Hbl__GetGIDataConvertedByIndex(Hbl__GetGIIndexByGIID(HBL_GI_RTN_LINE)) <= 1000)

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief   - Define the actions to be performed when the Brown out is detected
 *    @details - The power discharge time can be limited by turning off the loads and turning off the peripherals which consume more power
 *               When Brown out is detected its important to store the non volatile data and also
 *
 *    @param  -
 *
 *    @note  -  "#define BROWNOUT_DETECTED_ACTIONS()                 NVData__BronwOut(TRUE)" //Store the non volatile data if the brown out is detected
 */
#define BROWNOUT_DETECTED_ACTIONS()                 { Hbl__KeepLoadsOff(TRUE); \
													  NVData__BronwOut(TRUE); \
                                                      if (Win__GetBusStatus(WIN_BUS_STATUS_BREAK_OUT) == TRUE) \
                                                      { Win__StopBreak(); } \
                                                    }

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief   - Define the actions to be performed when the power is recovered
 *    @details -
 *
 *    @param  -
 *
 *    @note  -  "#define BROWNOUT_RECOVERED_ACTIONS()                NVData__BronwOut(FALSE);
 *    "
 */
#define BROWNOUT_RECOVERED_ACTIONS()                { NVData__BronwOut(FALSE); \
													  Hbl__KeepLoadsOff(FALSE); \
													}

#endif // _BROWNOUT_PRM_H_


