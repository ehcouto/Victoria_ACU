/**
 *  @file       SRProductMgr_prv.h
 *
 *  @brief      Private parameters for the SRProductMgr module.
 *
 *  @defgroup   CLASS_B
 *
 *  @copyright  Copyright 2018. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef SRPRODUCTMGR_PRV_H_
#define SRPRODUCTMGR_PRV_H_

#include "SystemConfig_prm.h"
#include "SRProductMgr_Defs.h"

#include "SRWashPumpDoorOpenCheck.h"
#include "SRWashPumpOffAction.h"
//=====================================================================================================================
//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
//=====================================================================================================================

static const SRCHECK_HOOK_TYPE  SRCHECK_HANDLERS[] =  { {SRWASHPUMPDOOROPEN_CHECK_REGISTER} };

static const SRACTION_HOOK_TYPE SRACTION_HANDLERS[] = { {WASHPUMPOFF_ACTION_REGISTER} };


#endif // SRPRODUCTMGR_PRV_H_
