/**
 *  @file       SRWashPumpOffAction.h
 *
 *  @brief      Public interface to the SRWashPumpOffAction module
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>	
 *
 *  @defgroup 	CLASS_B
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2015-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef SRWASHPUMPOFFACTION_H_
#define SRWASHPUMPOFFACTION_H_

#include "C_Extensions.h"
#include "SRProductMgr_Defs.h"
#include "SRProductMgr_prm.h"

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
#ifndef SRWASHPUMPOFFACTION_FEATURE
	#define SRWASHPUMPOFFACTION_FEATURE			(DISABLED)
#endif

#if (SRWASHPUMPOFFACTION_FEATURE == ENABLED)
	#define 	WASHPUMPOFF_ACTION_REGISTER		SRWashPumpOffAction__Initialize,		\
												SRWashPumpOffAction__Handler, 			\
												SRWashPumpOffAction__GetStatus, 		\
												SRWashPumpOffAction__Start,			\
												SRWashPumpOffAction__Stop
#else
	#define 	WASHPUMPOFF_ACTION_REGISTER		DUMMY_SRACTION_REGISTER
#endif

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================
#if SRWASHPUMPOFFACTION_FEATURE == ENABLED
	void SRWashPumpOffAction__Initialize(void);
	SRPRODUCTMGR_ACTION_TYPE SRWashPumpOffAction__Handler(uint8 priority);
	SRPRODUCTMGR_ACTION_TYPE SRWashPumpOffAction__GetStatus(void);
	PASS_FAIL_TYPE SRWashPumpOffAction__Start(void);
	PASS_FAIL_TYPE SRWashPumpOffAction__Stop(void);
#endif

#endif // SRWASHPUMPOFFACTION_H_


