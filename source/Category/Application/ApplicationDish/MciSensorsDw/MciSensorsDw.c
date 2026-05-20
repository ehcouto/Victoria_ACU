/**
 *  @file       MciSensorsDw.c
 *
 *  @brief      Mci Sensors Algorithms
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2019-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "MciSensorsDw.h"
#include "SystemConfig.h"
#if (VWI_FEATURE == ENABLED)
#include "Vwi.h"
#endif
//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
#ifndef MIN_SINT32
    #define MIN_SINT32  -2147483648L
#endif
//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------

//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Read an integer analog value
 *
 *  @param[in]  read_data Index to the parameter. See the @ref MciSensorsDw.h file
 *
 *  @return     the parameter value.
 *              The default return is zero.
 *              Not implemented functions returns -1
 */
sint32 MciSensorsDw__GetAnalog(SRMOTORSWITCH_LOAD_TYPE motor, MCISENSORSDW_AI_TYPE read_data)
{
    sint32 ret_val = MIN_SINT32;

    if (CommandManager__GetCurrentLoad() == motor)
    {
        if ((MCI_AI_TYPE) read_data < MCI_AI_NR_OF_AI)
        {
            ret_val = Mci__GetAnalog(MOTOR0, (MCI_AI_TYPE) read_data);
        }

        switch(read_data)
        {
    #if ((VWI_FEATURE == ENABLED) && (VWI_SERVER_FEATURE == ENABLED))
            case MCISENSORSDW_AI_VWI_CHANNEL_0:
            case MCISENSORSDW_AI_VWI_CHANNEL_1:
                {
                    ret_val = Vwi__ServerRemoteData(read_data);
                }
                break;
    #endif
            default:
                //
                break;
        }
    }

    return(ret_val);
}



//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================

