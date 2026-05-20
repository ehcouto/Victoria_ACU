/**
 *  @file       SRWashPumpOffAction.c
 *
 *  @brief      It turns off the wash pump.
 *
 *  @details    This SRAction turns off the wash pump.
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>	
 *
 *	@defgroup 	CLASS_B
 *
 *  $Header: 	SRWashPumpOffAction.h

 	 @startuml{SRWashPumpOffAction.jpg}
		title SRWashPumpOffAction

		[*] --> SRWashPumpOffAction

		SRWashPumpOffAction: entry / SRWashPumpOffAction__Initialize()
		SRWashPumpOffAction: do / SRWashPumpOffAction_Handler()
		state SRWashPumpOffAction{
			[*] -->  SRPRODUCTMGR_ACTION_IDLE


			SRPRODUCTMGR_ACTION_IDLE-->SRPRODUCTMGR_ACTION_IDLE
			SRPRODUCTMGR_ACTION_IDLE: exit /	SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SRWASHPUMPOFFACTION_EXIT);
			SRPRODUCTMGR_ACTION_IDLE-->SRPRODUCTMGR_ACTION_INITIALIZE: SRProductMgr__StartSRAction(SRWASHPUMPOFF_ACTION_ID)

			SRPRODUCTMGR_ACTION_INITIALIZE --> SRPRODUCTMGR_ACTION_RUNNING

			SRPRODUCTMGR_ACTION_INITIALIZE: entry /	SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SRWASHPUMPOFFACTION_ENTER); \
			\n		Status = SRPRODUCTMGR_ACTION_RUNNING
			SRPRODUCTMGR_ACTION_INITIALIZE: exit /	SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SRWASHPUMPOFFACTION_EXIT);

			SRPRODUCTMGR_ACTION_RUNNING-->SRPRODUCTMGR_ACTION_RUNNING
			SRPRODUCTMGR_ACTION_RUNNING-->SRPRODUCTMGR_ACTION_IDLE: SRProductMgr__StopSRAction(SRWASHPUMPOFF_ACTION_ID)
			SRPRODUCTMGR_ACTION_RUNNING: entry /	SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SRWASHPUMPOFFACTION_ENTER);
			SRPRODUCTMGR_ACTION_RUNNING: do /	SRMotorSafetyMgr__ForceStop();
			SRPRODUCTMGR_ACTION_RUNNING: exit /	SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SRWASHPUMPOFFACTION_EXIT);
			}
		}
	@enduml
 *  @copyright  Copyright 2015-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "SRWashPumpOffAction.h"


#include "SystemConfig.h"
#include "SRData.h"
#include "Micro.h"
#include "SRException.h"
#include "SRMotorSafetyMgr.h"
//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
#ifndef SYSTEM_ENABLE_TASKSEQUENCE
#define SYSTEM_ENABLE_TASKSEQUENCE DISABLED
#endif

#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
#include "SRTaskSequence.h"
#endif


static SRPRODUCTMGR_ACTION_TYPE		SRWashPumpOffAction_Status;

//#pragma location = "_check_vars_segment"
static uint8 N_SRWashPumpOffAction_Status;


//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------


//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      It Initializes the module SRWashPumpOffAction and its variables
 *
	@startuml{SRWashPumpOffAction__Initialize.jpg}
		title SRWashPumpOffAction__Initialize
		(*) -->SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_INIT_SRWASHPUMPOFFACTION)
		-> if cold reset then
			--> [yes] SRWashPumpOffAction_Status = SRPRODUCTMGR_ACTION_IDLE
			-> (*)
			else
			-> [no]  data integrity check \n (SRWashPumpOffAction_Status)
		--> (*)
	@enduml
 */
void SRWashPumpOffAction__Initialize(void)
{
	if (Micro__GetResetMode() == MICRO_RESET_MODE_COLD)	// If this is a cold reset
	{
		SRData__UpdateByte((uint8 *) &SRWashPumpOffAction_Status, (uint8 *)&N_SRWashPumpOffAction_Status, SRPRODUCTMGR_ACTION_IDLE);//lint !e928 cast from pointer to pointer [MISRA 2004 Rule 11.4]
	}
	else
	{
		if (SRData__CheckByte((uint8 *)&SRWashPumpOffAction_Status, (uint8 *)&N_SRWashPumpOffAction_Status) != SRDATA_OK)
		{
			SRException__Queue(SREXCEPTION_SRCHECK_DATA_NOT_CONSISTENT, SRWASHPUMPOFF_ACTION_ID, 0);
		}
	}
	
#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
    SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_INIT, SRTASKSEQUENCE_APPL_INIT_SRWASHPUMPOFFACTION);
#endif
	
}

/**
 *  @brief      It handles the module SRWashPumpOffAction
 *	@param		priority = loads priority
 *	@return 	SRPRODUCTMGR_ACTION_TYPE  status of the module if action it's active;
 * 	@retval		SRPRODUCTMGR_ACTION_IDLE  algorithm is not active
 * 	@retval		SRPRODUCTMGR_ACTION_RUNNING algorithm is executing
 * 	@retval		SRPRODUCTMGR_ACTION_COMPLETED algorithm has been completed
 */
SRPRODUCTMGR_ACTION_TYPE SRWashPumpOffAction__Handler(uint8 priority)
{
	
#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
    SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_SRWASHPUMPOFFACTION_ENTER);
#endif

	SRData__CheckByte((uint8 *) &SRWashPumpOffAction_Status, &N_SRWashPumpOffAction_Status); //lint !e928 cast from pointer to pointer [MISRA 2004 Rule 11.4]

	switch(SRWashPumpOffAction_Status)
	{
	case SRPRODUCTMGR_ACTION_IDLE:
		break;

	default:
	{
		SRMotorSafetyMgr__ForceStop();
		SRData__UpdateByte((uint8 *) &SRWashPumpOffAction_Status, &N_SRWashPumpOffAction_Status, SRPRODUCTMGR_ACTION_COMPLETED); //lint !e928 cast from pointer to pointer [MISRA 2004 Rule 11.4]
	}

	}
#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
    SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_SRWASHPUMPOFFACTION_EXIT);
#endif

	return(SRWashPumpOffAction_Status);
}


/**
 *  @brief      It returns the module SRWashPumpOffAction status
 */
SRPRODUCTMGR_ACTION_TYPE SRWashPumpOffAction__GetStatus(void)
{
	return(SRWashPumpOffAction_Status);
}


/**
 *  @brief      It Starts the module SRWashPumpOffAction if in idle
 *	@details	It ensures data integrity check before changing status
 */
PASS_FAIL_TYPE SRWashPumpOffAction__Start(void)
{
	PASS_FAIL_TYPE retval;

	retval = FAIL;

	SRData__CheckByte((uint8 *) &SRWashPumpOffAction_Status, &N_SRWashPumpOffAction_Status); //lint !e928 cast from pointer to pointer [MISRA 2004 Rule 11.4]

	if (SRWashPumpOffAction_Status == SRPRODUCTMGR_ACTION_IDLE)
	{
		SRData__UpdateByte((uint8 *) &SRWashPumpOffAction_Status, &N_SRWashPumpOffAction_Status, SRPRODUCTMGR_ACTION_RUNNING); //lint !e928 cast from pointer to pointer [MISRA 2004 Rule 11.4]
		retval = PASS;
	}

	return(retval);
}

/**
 *  @brief      It stops the module SRWashPumpOffAction
 *	@details	It ensures data integrity check before changing status
 */
PASS_FAIL_TYPE SRWashPumpOffAction__Stop(void)
{
	SRData__CheckByte((uint8 *) &SRWashPumpOffAction_Status, &N_SRWashPumpOffAction_Status); //lint !e928 cast from pointer to pointer [MISRA 2004 Rule 11.4]
	SRData__UpdateByte((uint8 *) &SRWashPumpOffAction_Status, &N_SRWashPumpOffAction_Status, SRPRODUCTMGR_ACTION_IDLE); //lint !e928 cast from pointer to pointer [MISRA 2004 Rule 11.4]
	return(PASS);
}

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================


