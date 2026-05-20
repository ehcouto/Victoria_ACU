/**
 *  @file       
 *
 *  @brief      Basic description of file contents
 *
 *  @details    Detailed description of the file contents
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


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "DemoMode.h" 
#include "Regulations.h"
#include "Hbl.h"
//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
static const uint8 hbl_off  = 0;
//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------


//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      It Initializes the module DemoMode and its variables
 *
 */
void DemoMode__Initialize(void)
{

}


/**
 *
 */
void DemoMode__Handler(void)
{
  /*  uint8 position;
    uint8 value;
    value = 0;
    position = Regulations__GetPositionByFunctionID(FUNC_ID_DEMO,0);
    if (position != REGULATION_INVALID)
    {
        if (Regulations__IsRegulationChanged(position))
        {
            Regulations__AcceptRequestByPosition(position);
        }

        value = Regulations__GetMainValueByPosition(position);
        if (value > 0 )
        {
            // Demo mode
            Hbl__SetLoadRequestByLoadID(HBL_LOAD_CHARGEPUMP_0, HBL_PRIORITY_APPLICATION_HI, (uint8 *) &hbl_off);
            Hbl__SetLoadRequestByLoadID(HBL_LOAD_FIXED_MOTOR, HBL_PRIORITY_APPLICATION_HI, (uint8 *) &hbl_off);
            Hbl__SetLoadRequestByLoadID(HBL_LOAD_STATIC_HEATER, HBL_PRIORITY_APPLICATION_HI, (uint8 *) &hbl_off);
            Hbl__SetLoadRequestByLoadID(HBL_LOAD_DYNAMIC_HEATER, HBL_PRIORITY_APPLICATION_HI, (uint8 *) &hbl_off);
        }

    }
*/
}
//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================


