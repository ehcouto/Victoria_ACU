/**
 *  @file       SRWashPumpDoorOpenCheck.h
 *
 *  @brief      Public interface to the SRWashPumpDoorOpenCheck module
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2017-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 *	@defgroup 	CLASS_B
 */

#ifndef SRWASHPUMPDOOROPENCHECK_H_
#define SRWASHPUMPDOOROPENCHECK_H_

#include "C_Extensions.h"
#include "SRProductMgr_Defs.h"
#include "SRProductMgr_prm.h"

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================

#ifndef SRWASHPUMPDOOROPENCHECK_FEATURE
	#define		SRWASHPUMPDOOROPENCHECK_FEATURE 		(DISABLED)
#endif
#if    (SRWASHPUMPDOOROPENCHECK_FEATURE == ENABLED)
#define 	SRWASHPUMPDOOROPEN_CHECK_REGISTER			SRWashPumpDoorOpenCheck__Initialize,		\
														SRWashPumpDoorOpenCheck__Handler, 		\
														SRWashPumpDoorOpenCheck__IssueCmd, 		\
														SRWashPumpDoorOpenCheck__GetStatus,		\
														SRWashPumpDoorOpenCheck__GetTimer
#else
#define 	SRWASHPUMPDOOROPEN_CHECK_REGISTER			DUMMY_SRCHECK_REGISTER
#endif


//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================
#if 	(SRWASHPUMPDOOROPENCHECK_FEATURE == ENABLED)
	void   SRWashPumpDoorOpenCheck__Initialize(void);
	void   SRWashPumpDoorOpenCheck__Handler(void);
	void   SRWashPumpDoorOpenCheck__IssueCmd(SRPRODUCTMGR_CHECK_CMD_TYPE cmd);
	void   SRWashPumpDoorOpenCheck__GetStatus(SRPRODUCTMGR_CHECK_STATUS_TYPE *status);
	uint16 SRWashPumpDoorOpenCheck__GetTimer(void);
	BOOL_TYPE SRWashPumpDoorOpenCheck__IsDoorClosed(void);
	void SRWashPumpDoorOpenCheck__Handler5ms(void);
#endif

#endif /* SRWASHPUMPDOOROPENCHECK_H_ */
