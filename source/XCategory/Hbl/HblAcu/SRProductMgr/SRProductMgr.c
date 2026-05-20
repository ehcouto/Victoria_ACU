/**
 *  @file		SRProductMgr.c
 *
 *  @brief      Class B Product Safety common module
 *
 *  @defgroup   CLASS_B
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
#include "string.h"
#include "SRSystemConfig.h"
#include "SRProductMgr.h"
#include "SRProductMgr_prv.h"
#include "SRException.h"
#include "SRData.h"
#include "HblDefs.h"
//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
#include "SRTaskSequence.h"
#endif

#define SRCHECK_NUM_HANDLERS		(sizeof(SRCHECK_HANDLERS) / sizeof(SRCHECK_HOOK_TYPE))
#define SRACTION_NUM_HANDLERS		(sizeof(SRACTION_HANDLERS) / sizeof(SRACTION_HOOK_TYPE))

typedef PACKED struct
{
    uint8 Start_Request;
    uint8 Stop_Request;
    uint8 Current;
} SRACTION_PRIORITY_TYPE;

static SRACTION_PRIORITY_TYPE SRProductMgr_Data[SRACTION_NUM_HANDLERS];
static SRACTION_PRIORITY_TYPE N_SRProductMgr_Data[SRACTION_NUM_HANDLERS];

//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------


//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      It Initializes the module SRProductMgr and its variables
 *
 */
void SRProductMgr__Initialize(void)
{
    uint8 index;

#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
    	SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_INIT, SRTASKSEQUENCE_APPL_INIT_SRPRODUCTMGR);
#endif

    SRData__Fill(SRProductMgr_Data, N_SRProductMgr_Data, (uint8)SRHBL_PRIORITY_MINIMUM, sizeof(SRProductMgr_Data));

    // Initialize SRProductMgr Check modules
    for (index=0; index < SRCHECK_NUM_HANDLERS; index++)
    {
    	if (SRCHECK_HANDLERS[index].Initialize != NULL)
    	{
    		SRCHECK_HANDLERS[index].Initialize();
    	}
    	else
    	{
		#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
			SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_INIT, SRTASKSEQUENCE_APPL_INIT_SRPRODUCTMGR + index + 1);
		#endif
    	}
    }

#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
    if (SRTASKSEQUENCE_APPL_INIT_SRCHECKS_DONE > (SRTASKSEQUENCE_APPL_INIT_SRPRODUCTMGR + SRCHECK_NUM_HANDLERS))
    {
    	SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_INIT, SRTASKSEQUENCE_APPL_INIT_SRCHECKS_DONE);
    }
#endif

    // Initialize SRProductMgr Action modules
    for (index=0; index < SRACTION_NUM_HANDLERS; index++)
    {
    	if (SRACTION_HANDLERS[index].Initialize != NULL)
    	{
    		SRACTION_HANDLERS[index].Initialize();
    	}
    	else
    	{
		#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
			SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_INIT, SRTASKSEQUENCE_APPL_INIT_SRCHECKS_DONE + index + 1);
		#endif
    	}
    }

#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
    if (SRTASKSEQUENCE_APPL_INIT_SRACTIONS_DONE > (SRTASKSEQUENCE_APPL_INIT_SRCHECKS_DONE + SRACTION_NUM_HANDLERS))
    {
    	SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_INIT, SRTASKSEQUENCE_APPL_INIT_SRACTIONS_DONE);
    }
#endif

}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      SRProductMgr handler - it executes all SRcheck and SRAction modules
 *
 */
void SRProductMgr__Handler(void)
{
	SRPRODUCTMGR_ACTION_TYPE action_status;
	BOOL_TYPE is_suspended;
    uint8 index;

    is_suspended = FALSE;

#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
    	SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_SRPRODUCTMGR_START);
#endif

    // Check and limit SRAction Start/Stop requests to Class A range
    for (index=0; index < SRACTION_NUM_HANDLERS; index++)
    {
        SRACTION_PRIORITY_TYPE *srcheck_prio_ptr = &SRProductMgr_Data[index];
        SRACTION_PRIORITY_TYPE *n_srcheck_prio_ptr = &N_SRProductMgr_Data[index];
        if (SRDATA_OK == SRData__CheckArray(srcheck_prio_ptr, n_srcheck_prio_ptr, sizeof(SRProductMgr_Data[0])))
        {
            if (srcheck_prio_ptr->Start_Request >= SRHBL_PRIORITY_CLASSB_LO)
            {
                SRData__UpdateByte(&srcheck_prio_ptr->Start_Request, &n_srcheck_prio_ptr->Start_Request, SRHBL_PRIORITY_CLASSB_LO-1);
            }

            if(srcheck_prio_ptr->Stop_Request >= SRHBL_PRIORITY_CLASSB_LO)
            {
                SRData__UpdateByte(&srcheck_prio_ptr->Stop_Request, &n_srcheck_prio_ptr->Stop_Request, SRHBL_PRIORITY_CLASSB_LO-1);
            }
        }
        else
        {
            SRException__Queue(SREXCEPTION_SRACTION_DATA_NOT_CONSISTENT, 0xFFFF, index);
        }
    }

	// Execute all check handlers
    for (index=0; index < SRCHECK_NUM_HANDLERS; index++)
    {
    	if (SRCHECK_HANDLERS[index].Handler != NULL)
    	{
    		SRCHECK_HANDLERS[index].Handler();
    	}
    	else
    	{
			#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
				SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_SRPRODUCTMGR_START + (2*index) + 1);
				SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_SRPRODUCTMGR_START + (2*index) + 2);
			#endif
    	}
    }

#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
    if (SRTASKSEQUENCE_APPL_SRCHECKS_DONE > (SRTASKSEQUENCE_APPL_SRPRODUCTMGR_START + (2*SRCHECK_NUM_HANDLERS)))
    {
    	SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_SRCHECKS_DONE);
    }
#endif

    // Execute all actions handlers
    for (index=0; index < SRACTION_NUM_HANDLERS; index++)
    {
        SRACTION_HOOK_TYPE *hook_ptr = (SRACTION_HOOK_TYPE *) &SRACTION_HANDLERS[index]; //lint !e929 Suppress Info: cast from pointer to pointer [MISRA 2004 Rule 11.4]
        SRACTION_PRIORITY_TYPE *srcheck_prio_ptr = &SRProductMgr_Data[index];
        SRACTION_PRIORITY_TYPE *n_srcheck_prio_ptr = &N_SRProductMgr_Data[index];

        action_status = SRPRODUCTMGR_ACTION_IDLE;

        if (SRDATA_OK == SRData__CheckArray(&srcheck_prio_ptr->Start_Request, &n_srcheck_prio_ptr->Start_Request, sizeof(SRProductMgr_Data[0])))
        {
            // Start request will be issued if higher than current and higher or equal than stop request
            BOOL_TYPE do_start = (BOOL_TYPE) ((srcheck_prio_ptr->Start_Request > srcheck_prio_ptr->Stop_Request) &&
                                 (srcheck_prio_ptr->Start_Request > srcheck_prio_ptr->Current));
            // Stop request will be issued if higher or equal than both current (if not 0) and start request
            BOOL_TYPE do_stop = (BOOL_TYPE) ((srcheck_prio_ptr->Stop_Request >= srcheck_prio_ptr->Start_Request) &&
                                (srcheck_prio_ptr->Stop_Request >= srcheck_prio_ptr->Current));

            // Issue Stop action if stop request issued OR suspended flag set
            if (is_suspended || do_stop)
            {
                if (hook_ptr->Stop != NULL)
                {
                    hook_ptr->Stop();
                    SRData__UpdateByte(&srcheck_prio_ptr->Current, &n_srcheck_prio_ptr->Current, srcheck_prio_ptr->Stop_Request);
                }
            }
            // Issue Start action if start request issued
            else if ( (do_start) &&
                (hook_ptr->Start != NULL))
            {
                hook_ptr->Start();
                SRData__UpdateByte(&srcheck_prio_ptr->Current, &n_srcheck_prio_ptr->Current, srcheck_prio_ptr->Start_Request);
            }
        }
        else
        {
            SRException__Queue(SREXCEPTION_SRACTION_DATA_NOT_CONSISTENT, 0xFFFF, index);
        }

        if (hook_ptr->Handler != NULL)
    	{
			action_status = hook_ptr->Handler(srcheck_prio_ptr->Current);

			// First action with SRPRODUCTMGR_ACTION_RUNNING_EXCL status will stop execution of next ones
			if ( (action_status == SRPRODUCTMGR_ACTION_RUNNING_EXCL) ||
					(action_status == SRPRODUCTMGR_ACTION_STOPPING_EXCL) )
			{
				is_suspended = TRUE;
			}
    	}
        else
        {
			#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
        		SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_SRCHECKS_DONE + (2*index) + 1);
				SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_SRCHECKS_DONE + (2*index) + 2);
			#endif
        }

		// Reset action priority if action status is idle
		if (action_status == SRPRODUCTMGR_ACTION_IDLE)
		{
			SRData__UpdateByte(&srcheck_prio_ptr->Current, &n_srcheck_prio_ptr->Current, SRHBL_PRIORITY_MINIMUM);
		}

		// Reset Start and Stop requests
        SRData__UpdateByte(&srcheck_prio_ptr->Start_Request, &n_srcheck_prio_ptr->Start_Request, SRHBL_PRIORITY_MINIMUM);
        SRData__UpdateByte(&srcheck_prio_ptr->Stop_Request, &n_srcheck_prio_ptr->Stop_Request, SRHBL_PRIORITY_MINIMUM);

    }

#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
    if (SRTASKSEQUENCE_APPL_SRACTIONS_DONE > (SRTASKSEQUENCE_APPL_SRCHECKS_DONE + (2*SRACTION_NUM_HANDLERS)))
    {
    	SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_SRACTIONS_DONE);
    }
#endif

}

//----------------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------------------
//          SRCheck related interface
//----------------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Send a command to all SRCheck modules
 *
 */
void SRProductMgr__IssueSRCheckCmd(SRPRODUCTMGR_CHECK_CMD_TYPE cmd)
{
	uint8 index;

	for (index = 0; index < SRCHECK_NUM_HANDLERS; index++)
	{
		if (SRCHECK_HANDLERS[index].IssueCmd != NULL)
		{
			SRCHECK_HANDLERS[index].IssueCmd(cmd);
		}
	}
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Function to get a specific SRCheck status + fault source
 *  @param		index
 *  @param		status
 *
 */
PASS_FAIL_TYPE SRProductMgr__GetSRCheckStatus(uint8 index, SRPRODUCTMGR_CHECK_STATUS_TYPE *status)
{
	PASS_FAIL_TYPE retval;

	retval = FAIL;

	if (index < SRCHECK_NUM_HANDLERS)
	{
		if (SRCHECK_HANDLERS[index].GetStatus != NULL)
		{
			SRCHECK_HANDLERS[index].GetStatus(status);
			retval =  PASS;
		}
	}
	return(retval);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Function to get a SRCheck status for a single fault source
 *  @param		index
 *  @param		status
 *
 */
SRPRODUCTMGR_STATUS_TYPE SRProductMgr__GetSRCheckStatusByFaultID(uint8 fault_id)
{
	uint8 index;
	SRPRODUCTMGR_STATUS_TYPE fault_status;
	SRPRODUCTMGR_CHECK_STATUS_TYPE status_check;

	fault_status = SRPRODUCTMGR_STATUS_IDLE;

	for (index = 0; index < SRCHECK_NUM_HANDLERS; index++)
	{
		if (SRCHECK_HANDLERS[index].GetStatus != NULL)
		{
			SRCHECK_HANDLERS[index].GetStatus(&status_check);
			if (status_check.Fault_ID == fault_id)
			{
				fault_status = status_check.Status;
				break;
			}
		}
	}

	return fault_status;
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Function to get SRCheck timer set - its value depends on its status
 *  @param		index
 *
 */
uint16 SRProductMgr__GetSRCheckTimer(uint8 index)
{
	uint16 retval;

	retval = 0;

	if (index < SRCHECK_NUM_HANDLERS)
	{
		if (SRCHECK_HANDLERS[index].GetTimer != NULL)
		{
			retval = SRCHECK_HANDLERS[index].GetTimer();
		}
	}
	return(retval);
}

//----------------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------------------
//          SRAction related interface
//----------------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------


SRPRODUCTMGR_ACTION_TYPE SRProductMgr__GetSRActionStatus(uint8 index)
{
	SRPRODUCTMGR_ACTION_TYPE retval;

	retval = SRPRODUCTMGR_ACTION_INVALID;

	if (index < SRACTION_NUM_HANDLERS)
	{
		if (SRACTION_HANDLERS[index].GetStatus != NULL)
		{
			retval = SRACTION_HANDLERS[index].GetStatus();
		}
	}

	return(retval);
}

PASS_FAIL_TYPE SRProductMgr__StartSRAction(uint8 index, uint8 priority)
{
	PASS_FAIL_TYPE retval;

	retval = FAIL;

	if (index < SRACTION_NUM_HANDLERS)
	{
        SRACTION_PRIORITY_TYPE *srcheck_prio_ptr = &SRProductMgr_Data[index];
        SRACTION_PRIORITY_TYPE *n_srcheck_prio_ptr = &N_SRProductMgr_Data[index];

        if ((SRDATA_OK == SRData__CheckByte(&srcheck_prio_ptr->Start_Request, &n_srcheck_prio_ptr->Start_Request)) &&
            (srcheck_prio_ptr->Start_Request <= priority))
        {
    		SRData__UpdateByte(&srcheck_prio_ptr->Start_Request, &n_srcheck_prio_ptr->Start_Request, priority);
    		retval = PASS;
		}
	}

	return(retval);
}

PASS_FAIL_TYPE SRProductMgr__StopSRAction(uint8 index, uint8 priority)
{
	PASS_FAIL_TYPE retval;

	retval = FAIL;

	if (index < SRACTION_NUM_HANDLERS)
	{
        SRACTION_PRIORITY_TYPE *srcheck_prio_ptr = &SRProductMgr_Data[index];
        SRACTION_PRIORITY_TYPE *n_srcheck_prio_ptr = &N_SRProductMgr_Data[index];

        if ((SRDATA_OK == SRData__CheckByte(&srcheck_prio_ptr->Stop_Request, &n_srcheck_prio_ptr->Stop_Request)) &&
            (srcheck_prio_ptr->Stop_Request <= priority))
        {
    		SRData__UpdateByte(&srcheck_prio_ptr->Stop_Request, &n_srcheck_prio_ptr->Stop_Request, priority);
    		retval = PASS;
		}
	}

	return(retval);
}


//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================


