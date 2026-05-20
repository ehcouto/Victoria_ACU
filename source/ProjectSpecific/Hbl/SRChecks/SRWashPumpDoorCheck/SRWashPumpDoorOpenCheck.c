/**
 *  @file       SRWashPumpDoorOpenCheck.c
 *
 *  @brief      It implements the check of the Door Open during Wash Pump ON.
 *
 *  @details	If the module detects Door Open during the activation of the Wash Pump,
 *  			activates the required safety actions(SRWashPumpOffAction to deactivate the WashPpump)
 *
 *  @section    Applicable_Documents
 *					SRWashPumpDoorOpenCheck architecture requirements <tr>
 *
 *
 *  $Header:	SRWashPumpDoorOpenCheck.h
 *
 *   @startuml{SRWashPumpDoorOpenCheck_cl.png}
		title SRWashPumpDoorOpenCheck Firmware Module
		hide circle


		skinparam classAttributeIconSize 0

		package "ProjectSpecific"{

			package "HblDishWasher"{
				class SRWashPumpDoorOpenCheck {
					-SRWashPumpDoorOpenCheck_Status:		SRWASHPUMPDOOROPENCHECK_STATUS_TYPE
					-SRWashPumpDoorOpenCheck_Data:			SRWASHPUMPDOOROPENCHECK_DATA_TYPE
					-N_SRWashPumpDoorOpenCheck_Status:		SRWASHPUMPDOOROPENCHECK_STATUS_TYPE
					-N_SRWashPumpDoorOpenCheck_Data:		SRWASHPUMPDOOROPENCHECK_DATA_TYPE
					...
					SRWashPumpDoorOpenCheckDoorClosed(void)
					}

				class SRProductMgr
			}


			package "SRConfig"{
				class "SRProductMgr_prm"{
					.. ClassB module ID ..
					SRWASHPUMPDOOROPEN_CHECK_ID:		SRCHECK_HOOK_ID_TYPE
					.. setting file displacements ID ..
					SF_DISPL_ACU_CLASSB_WASH_PUMP_DOOR_OPEN_CHECK_PARAMETERS
					.. enable module ..
					SRWASHPUMPDOOROPENCHECK_FEATURE
				}
				class "SRProductMgr_prv"{
					SRCHECK_HANDLERS[]
				}
			}
		}

		package "X-Category"{
			package "SRCommon"{
				class SRData
				class SRException
				class SRTaskSequence
				class SettingFile
			}
			package "Hbl"{
				class "SRCHECK_HOOK_TYPE"  <<interface>>{
					+Initialize()	:	SRCHECK__INITIALIZE
					+Handler()	:	SRCHECK__HANDLER
					+IssueCmd()	:	SRCHECK__ISSUECMD
					+GetStatus()	:	SRCHECK__GETSTATUS
					+GetTimer()	:	SRCHECK__GETTIMER
				}

					class SRProductMgr{

					}
			}
		}

		SRProductMgr *-u- "SRProductMgr_prv"
		SRWashPumpDoorOpenCheck .u.|> SRCHECK_HOOK_TYPE
		SRWashPumpDoorOpenCheck -- SRProductMgr :  calls >
		SRWashPumpDoorOpenCheck -- Hbl :  calls >
		SRWashPumpDoorOpenCheck -- SRData :  calls >
		SRWashPumpDoorOpenCheck -- SettingFile :  calls >
		SRWashPumpDoorOpenCheck -- SRException :  calls >
		SRWashPumpDoorOpenCheck -- SRTaskSequence :  calls >

	@enduml

 *	@section    Dynamic_Behavior Dynamic Behavior
 *	Depending on the WashPumpDoorOpenCheck behavior and on the state machine state,
 *	SRWashPumpDoorOpenCheck generates the event to enter or exit safe state.
 *	When the module is initialized the initial state of a state machine is the Initialize state.
 *	After a cold reset, if the SRWashPumpDoorOpenCheck setting parameters are not present
 *	the module set the default value for each parameter.
 *	After, state machine enters Idle state.
 *	If the Wash pump is on and the door is open, WashPumpDoorOpenCheck state machine enters the Warning
 *	state if Protection_Entry_Debounce_Ms > 0 else WashPumpDoorOpenCheck state machine enters the Protection state.
 *	In Warning state, when the Protection_Entry_Debounce is expired,
 *	the WashPumpDoorOpenCheck state machine enters the Protection state.
 *  If the Wash pump is off or the door is close, WashPumpDoorOpenCheck state machine enters the Reset
 *	state if Protection_Exit_Debounce_Ms > 0 else WashPumpDoorOpenCheck state machine enters the Idle state.
 *	In Reset state, when the Protection_Exit_Debounce is expired,
 *	the WashPumpDoorOpenCheck state machine enters the Idle state.
 *
 *	After warm reset the previous state is resumed.
 *
 *	@par State machine
 *
 *
 *	<table>
 *	<caption id="multi_row">SRWashPumpDoorOpenCheck state machine states</caption>
 *	<tr><th>State	<th>Description
 *	<tr><td>Initialize		<td>Initialization depends on the type of reset
 *	<tr><td>Idle			<td>Here we Check if the Door is open and the Wash Pump is On
 *	<tr><td>Protection		<td>Here we Check if the Door is open and the Wash Pump is On
 *	<tr><td>Warning			<td>Here we Check The Protection_Entry_Debounce timer
 *	<tr><td>Reset   		<td>Here we Check The Protection_Exit_Debounce timer
 *	</table>
 *
 *	<table>
 *	<caption id="multi_row">SRWashPumpDoorOpenCheck state machine events</caption>
 *	<tr><th>Event								<th>Description
 *	<tr><td>EventInitComplete					<td>The setting file dare are reading and the state machine becomes Idle
 *	<tr><td>EventProtectionEntryDebounceExpired	<td>The Protection_Entry_Debounce timer is expired and the state machine becomes Pretection
 *	<tr><td>EventProtectionExitDebounceExpired	<td>The Protection_Exit_Debounce timer is expired and the state machine becomes Idle
 *	<tr><td>EventWashPumpDoorOpenFalse			<td>The Door is closed or the Wash Pump is Off and Protection_Exit_Debounce_Ms Param is 0. The state machine becomes Idle.
 *	<tr><td>EventWashPumpDoorOpenFalseReset		<td>The Door is closed or the Wash Pump is Off and Protection_Exit_Debounce_Ms Param is > 0. The state machine becomes Reset.
 *	<tr><td>EventWashPumpDoorOpenTrue			<td>The Door is Open and the Wash Pump is On and Protection_Entry_Debounce_Ms Param is 0. The state machine becomes Protection.
 *	<tr><td>EventWashPumpDoorOpenTrueWarning	<td>The Door is Open and the Wash Pump is On and Protection_Entry_Debounce_Ms Param is > 0. The state machine becomes Warning.
 *
 *	</table>

	@startuml{SRWashPumpDoorCheck.png}
		title SRWashPumpDoorOpenCheck state machine
		'use state = SRWashPumpDoorOpenCheck_Data.State

		[*] 		--> Initialize

		Initialize :   entry /   SRWashPumpDoorOpenCheckStartUp()
		Initialize --> Idle :    evInitComplete

		Idle :		entry /		 SRWashPumpDoorOpenCheckSetIdle()
		Idle :		do /	     SRWashPumpDoorOpenCheckProcessIdle()
		Idle --> 	Protection : evWashPumpDoorOpenTrue
		Idle --> 	Warning :    evWashPumpDoorOpenTrueWarning

		Warning : entry /        SRWashPumpDoorOpenCheckSetWarning()
		Warning : do /           SRWashPumpDoorOpenCheckProcessWarning()
		Warning --> Protection : evProtectionEntryDebounceExpired
		Warning --> Idle :  	 evWashPumpDoorOpenFalse

		Protection : entry /  SRWashPumpDoorOpenCheckSetProtection()
		Protection : do	/	  SRWashPumpDoorOpenCheckProcessProtection()
		Protection --> Reset: evWashPumpDoorOpenFalseReset
		Protection --> Idle:  evWashPumpDoorOpenFalse

		Reset : entry /		   SRWashPumpDoorOpenCheckSetReset()
		Reset : do	/		   SRWashPumpDoorOpenCheckProcessReset()
		Reset --> Idle : 	   evProtectionExitDebounceExpired
		Reset --> Protection : evWashPumpDoorOpenTrue
	@enduml
 *  @copyright  Copyright 2015-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 *	@defgroup 	CLASS_B
 */

//-------------------------------------- Include Files ----------------------------------------------------------------
#include "SRWashPumpDoorOpenCheck.h"
#include "Hbl.h"
#include "Micro.h"
#include "SettingFile.h"
#include "SRData.h"
#include "SRException.h"
#include "SRHbl.h"
#include "SRMotorSafetyMgr.h"
#include "SRMotorSwitch.h"
#include "SRProductMgr.h"
#include "SystemConfig.h"
#include "string.h"

#ifndef SYSTEM_ENABLE_TASKSEQUENCE
#define SYSTEM_ENABLE_TASKSEQUENCE DISABLED
#endif

#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
#include "SRTaskSequence.h"
#endif



//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------
//module data IDs
typedef enum _SRWASHPUMPDOOROPENCHECK_DATA_ID_TYPE
{
	SRWASHPUMPDOOROPENCHECK_DATA_ID		=	0,
	SRWASHPUMPDOOROPENCHECK_STATUS_ID	=	1,
	SRWASHPUMPDOOROPENCHECK_NVDATA_ID	=	2
}SRWASHPUMPDOOROPENCHECK_DATA_ID_TYPE;

/**
 * @brief      SRWashPumpDoorOpenCheck module  ClassB settingfile parameters data structure
 */
typedef struct SRWASHPUMPDOOROPENCHECK_CLASSB_PARAM_STRUCT
{
	uint16 Door_Closed_LLI_Value_Min;
	uint16 Door_Closed_LLI_Value_Max;
	uint8  Protection_Entry_Debounce_Ms;
	uint8  Protection_Exit_Debounce_Ms;
}SRWASHPUMPDOOROPENCHECK_CLASSB_PARAM_TYPE;

/*!
 * @brief      SRWashPumpDoorOpenCheck module ClassB data structure
 */
typedef struct
{
	SRWASHPUMPDOOROPENCHECK_CLASSB_PARAM_TYPE*	Param_Pnt;				//Pointer to ClassB parameters
	uint8										State;					//Wash Pump Door Open Check fsm state
}SRWASHPUMPDOOROPENCHECK_DATA_TYPE;

/**
 * @brief      SRWashPumpDoorOpenCheck module status structure
 */
typedef struct
{
	SRPRODUCTMGR_CHECK_STATUS_TYPE				Check_Status;
	SRPRODUCTMGR_CHECK_CMD_TYPE					Cmd;
	uint16										Timer;
	BOOL_TYPE									Door_Closed;
	BOOL_TYPE									Handler_1st_Call_Done;
	uint8										Check_Handler_5ms;
}SRWASHPUMPDOOROPENCHECK_STATUS_TYPE;


static SRWASHPUMPDOOROPENCHECK_STATUS_TYPE 			SRWashPumpDoorOpenCheck_Status;
static SRWASHPUMPDOOROPENCHECK_DATA_TYPE 			SRWashPumpDoorOpenCheck_Data;


static SRWASHPUMPDOOROPENCHECK_STATUS_TYPE			N_SRWashPumpDoorOpenCheck_Status;
static SRWASHPUMPDOOROPENCHECK_DATA_TYPE			N_SRWashPumpDoorOpenCheck_Data;

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
#define SRWASHPUMPDOOROPENCHECK_DOOR_CLOSE_LLI_VALUE_MAX  	500
#define SRWASHPUMPDOOROPENCHECK_DOOR_CLOSE_LLI_VALUE_MIN	1

#define SRWASHPUMPDOOROPENCHECK_CHECK_HANDLER_5MS_MIN  	15
#define SRWASHPUMPDOOROPENCHECK_CHECK_HANDLER_5MS_MAX  	25

static const SRWASHPUMPDOOROPENCHECK_CLASSB_PARAM_TYPE SRWashPumpDoorOpen_DefaulData[] =
{
		SRWASHPUMPDOOROPENCHECK_DOOR_CLOSE_LLI_VALUE_MIN,
		SRWASHPUMPDOOROPENCHECK_DOOR_CLOSE_LLI_VALUE_MAX,
		0, // * 100ms
		0  // * 100ms
};

static BOOL_TYPE SRWashPumpDoorOpenCheckDoorClosed(void);
//=====================================================================================================================
//=== StateEngineCrank (v2.8) Auto-Generated Definitions for SR Wash Pump Door Open Check State Machine
//=====================================================================================================================
// !! StateEngineCrank cannot update this code if you change the header !!


//! Unique names used to identify states of the SR Wash Pump Door Open Check state machine.
typedef enum SR_WASH_PUMP_DOOR_OPEN_CHECK_STATE_ENUM
{
    STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_NONE       = 0,

    STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_INITIALIZE = 1, //!< (initial_state)
    STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_IDLE       = 2,
    STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_PROTECTION = 3,
    STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_WARNING    = 4,
    STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_RESET      = 5,

    STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_END        = 6
} SR_WASH_PUMP_DOOR_OPEN_CHECK_STATE_TYPE;

// -- Private Function Prototypes used by the state machine for customization functions --
static void SRWashPumpDoorOpenCheckProcessIdle(void);
static void SRWashPumpDoorOpenCheckProcessProtection(void);
static void SRWashPumpDoorOpenCheckProcessReset(void);
static void SRWashPumpDoorOpenCheckProcessWarning(void);
static void SRWashPumpDoorOpenCheckSetIdle(void);
static void SRWashPumpDoorOpenCheckSetProtection(void);
static void SRWashPumpDoorOpenCheckSetReset(void);
static void SRWashPumpDoorOpenCheckSetWarning(void);
static void SRWashPumpDoorOpenCheckStartUp(void);

// -- Private Function Prototypes used by the state machine for standard state machine functions --
static void EventInitComplete(void);
static void EventProtectionEntryDebounceExpired(void);
static void EventProtectionExitDebounceExpired(void);
static void EventWashPumpDoorOpenFalse(void);
static void EventWashPumpDoorOpenFalseReset(void);
static void EventWashPumpDoorOpenTrue(void);
static void EventWashPumpDoorOpenTrueWarning(void);
static void SRWashPumpDoorOpenCheckExecute(void);
static void SRWashPumpDoorOpenCheckInitialize(void);
static void SRWashPumpDoorOpenCheckTerminate(void);

// !! StateEngineCrank cannot update this code if you change the footer !!
// End of StateEngineCrank Auto-Generated Code.

//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

/**
 * @brief	It Initializes the module SRWashPumpDoorOpenCheck and its variables
 */
void SRWashPumpDoorOpenCheck__Initialize(void)
{
	SRWashPumpDoorOpenCheckStartUp();
	EventInitComplete();
}
//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief	It handles the module SRWashPumpDoorOpenCheck
 */
void SRWashPumpDoorOpenCheck__Handler(void)
{
	uint8 check_handler_5ms_local;

	if( SRData__CheckArrayNonBlocking(&SRWashPumpDoorOpenCheck_Status, &N_SRWashPumpDoorOpenCheck_Status, sizeof(SRWASHPUMPDOOROPENCHECK_STATUS_TYPE)) != SRDATA_OK)
	{
		SRException__Queue(SREXCEPTION_SRCHECK_DATA_NOT_CONSISTENT, SRWASHPUMPDOOROPEN_CHECK_ID, SRWASHPUMPDOOROPENCHECK_STATUS_ID);
	}

#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
   	SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_SRWASHPUMPDOOROPENCHECK_ENTER);
#endif

    check_handler_5ms_local = SRWashPumpDoorOpenCheck_Status.Check_Handler_5ms;

    if (((check_handler_5ms_local >= SRWASHPUMPDOOROPENCHECK_CHECK_HANDLER_5MS_MIN) &&
        (check_handler_5ms_local <= SRWASHPUMPDOOROPENCHECK_CHECK_HANDLER_5MS_MAX)) ||
        (SRWashPumpDoorOpenCheck_Status.Handler_1st_Call_Done == FALSE))
    {
        SRData__UpdateByte((uint8*)&(SRWashPumpDoorOpenCheck_Status.Handler_1st_Call_Done), (uint8*)&(N_SRWashPumpDoorOpenCheck_Status.Handler_1st_Call_Done), (uint8)TRUE);//lint !e928 cast from pointer to pointer [MISRA 2004 Rule 11.4]
        SRData__UpdateByte((uint8*)&(SRWashPumpDoorOpenCheck_Status.Check_Handler_5ms), (uint8*)&(N_SRWashPumpDoorOpenCheck_Status.Check_Handler_5ms), 0);//lint !e926 cast from pointer to pointer [MISRA 2004 Rule 11.4]

#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
    	SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_THREAD, SRTASKSEQUENCE_APPL_SRWASHPUMPDOOROPENCHECK_EXIT);
#endif

    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief	It handles the module SRWashPumpDoorOpenCheck
 */
void SRWashPumpDoorOpenCheck__Handler5ms(void)
{
	uint8 updated;

	if( SRData__CheckArrayNonBlocking(&SRWashPumpDoorOpenCheck_Data, &N_SRWashPumpDoorOpenCheck_Data, sizeof(SRWASHPUMPDOOROPENCHECK_DATA_TYPE)) != SRDATA_OK)
	{
		SRException__Queue(SREXCEPTION_SRCHECK_DATA_NOT_CONSISTENT, SRWASHPUMPDOOROPEN_CHECK_ID, SRWASHPUMPDOOROPENCHECK_DATA_ID);
	}
	if( SRData__CheckArrayNonBlocking(&SRWashPumpDoorOpenCheck_Status, &N_SRWashPumpDoorOpenCheck_Status, sizeof(SRWASHPUMPDOOROPENCHECK_STATUS_TYPE)) != SRDATA_OK)
	{
		SRException__Queue(SREXCEPTION_SRCHECK_DATA_NOT_CONSISTENT, SRWASHPUMPDOOROPEN_CHECK_ID, SRWASHPUMPDOOROPENCHECK_STATUS_ID);
	}

	updated = SRWashPumpDoorOpenCheck_Status.Check_Handler_5ms + 1;

	SRData__UpdateByte((uint8*)&(SRWashPumpDoorOpenCheck_Status.Check_Handler_5ms), (uint8*)&(N_SRWashPumpDoorOpenCheck_Status.Check_Handler_5ms), (uint8)updated);//lint !e926 cast from pointer to pointer [MISRA 2004 Rule 11.4]

    SRWashPumpDoorOpenCheckExecute();
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief	It allows to issue a command to SRWashPumpDoorOpenCheck
 * @param cmd	command
 */
void SRWashPumpDoorOpenCheck__IssueCmd(SRPRODUCTMGR_CHECK_CMD_TYPE cmd)
{
	SRWASHPUMPDOOROPENCHECK_STATUS_TYPE status_temp;
	SRData__CheckArrayNonBlocking(&SRWashPumpDoorOpenCheck_Status, &N_SRWashPumpDoorOpenCheck_Status, sizeof(SRWASHPUMPDOOROPENCHECK_STATUS_TYPE));
	status_temp = SRWashPumpDoorOpenCheck_Status;
	status_temp.Cmd = cmd;
	SRData__UpdateArray(&SRWashPumpDoorOpenCheck_Status, &N_SRWashPumpDoorOpenCheck_Status, &status_temp, sizeof(SRWASHPUMPDOOROPENCHECK_STATUS_TYPE));
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief It returns the status of SRWashPumpDoorOpenCheck
 * @param status
 */
void SRWashPumpDoorOpenCheck__GetStatus(SRPRODUCTMGR_CHECK_STATUS_TYPE *status)
{
	if(status)
	{
		memcpy(status, &SRWashPumpDoorOpenCheck_Status.Check_Status, sizeof(SRWashPumpDoorOpenCheck_Status.Check_Status));
	}
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief	It returns the timer value
 * @return
 */
uint16 SRWashPumpDoorOpenCheck__GetTimer(void)
{
	uint16 timer;

	timer = SRWashPumpDoorOpenCheck_Status.Timer;
	return(timer);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief	It returns the door status
 * @return
 */
BOOL_TYPE SRWashPumpDoorOpenCheck__IsDoorClosed(void)
{
	BOOL_TYPE door;

	door = SRWashPumpDoorOpenCheck_Status.Door_Closed;
	return(door);
}

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================
//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief	It control the door status
 */
static BOOL_TYPE SRWashPumpDoorOpenCheckDoorClosed(void)
{
	uint16 data = 0xFFFF;
	uint16 *value_ptr;
	uint8 sequence_id;
	BOOL_TYPE updated = FALSE;
	SRWASHPUMPDOOROPENCHECK_STATUS_TYPE	*status_ptr = &SRWashPumpDoorOpenCheck_Status;
	SRWASHPUMPDOOROPENCHECK_STATUS_TYPE	*nstatus_ptr = &N_SRWashPumpDoorOpenCheck_Status;
	uint8 door_input_gi_index = Hbl__GetLLIIndexByGIIndex(Hbl__GetGIIndexByGIID(HBL_GI_DOOR));

	sequence_id = Hbl__GetLLISequenceIDByIndex(door_input_gi_index);

	if (sequence_id > 0)
	{
		value_ptr = Hbl__GetLLIDataByIndex(door_input_gi_index);
		if (value_ptr != NULL)
		{
			SRWASHPUMPDOOROPENCHECK_DATA_TYPE	*data_ptr = &SRWashPumpDoorOpenCheck_Data;

			data = *value_ptr;

			if ((data >= data_ptr->Param_Pnt->Door_Closed_LLI_Value_Min) &&
				(data < data_ptr->Param_Pnt->Door_Closed_LLI_Value_Max))
			{
				updated = TRUE;
			}
		}
	}

	SRData__UpdateByte((uint8*)&(status_ptr->Door_Closed), (uint8*)&(nstatus_ptr->Door_Closed), (uint8)updated);//lint !e928 cast from pointer to pointer [MISRA 2004 Rule 11.4]

	return updated;
}

//=====================================================================================================================
//  --- Private State Machine Customization Functions -----------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void SRWashPumpDoorOpenCheckStartUp(void)
{
	PASS_FAIL_TYPE pass = PASS;

	if (Micro__GetResetMode() == MICRO_RESET_MODE_COLD)	// If this is a cold reset
	{
		SRWASHPUMPDOOROPENCHECK_DATA_TYPE data_temp;
		SRWASHPUMPDOOROPENCHECK_STATUS_TYPE status_temp;

		SETTINGFILE_LOADER_TYPE loader;

		data_temp.State = STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_INITIALIZE;

		// get parameters from setting file
		pass = SettingFile__BasicLoader(SF_PTR_ACU_CLASSB_PARAMETERS_DATA, SF_DISPL_ACU_CLASSB_WASH_PUMP_DOOR_OPEN_CHECK_PARAMETERS, &loader);
		if (( pass == PASS )	&&
			( loader.Length >= sizeof(SRWASHPUMPDOOROPENCHECK_CLASSB_PARAM_TYPE)))
		{
			data_temp.Param_Pnt = (SRWASHPUMPDOOROPENCHECK_CLASSB_PARAM_TYPE*)(loader.Data);//lint !e927 cast from pointer to pointer [MISRA 2004 Rule 11.4]
		}
		else
		{
			//missing or invalid classB data structure

			data_temp.Param_Pnt = (SRWASHPUMPDOOROPENCHECK_CLASSB_PARAM_TYPE*)SRWashPumpDoorOpen_DefaulData;//lint !e929 cast from pointer to pointer [MISRA 2004 Rule 11.4]

		}

		status_temp.Cmd = SRPROUCTMGR_CHECK_CMD_NO_ACTION;
		status_temp.Check_Status.Status = SRPRODUCTMGR_STATUS_INVALID;

		status_temp.Timer = 0;
		status_temp.Handler_1st_Call_Done = FALSE;
		status_temp.Check_Handler_5ms = 0;

		SRData__UpdateArrayNonBlocking(&SRWashPumpDoorOpenCheck_Data, &N_SRWashPumpDoorOpenCheck_Data, &data_temp, sizeof(SRWASHPUMPDOOROPENCHECK_DATA_TYPE));
		SRData__UpdateArrayNonBlocking(&SRWashPumpDoorOpenCheck_Status, &N_SRWashPumpDoorOpenCheck_Status, &status_temp, sizeof(SRWASHPUMPDOOROPENCHECK_STATUS_TYPE));
	}
	else
	{
		if (SRData__CheckArrayNonBlocking(&SRWashPumpDoorOpenCheck_Data, &N_SRWashPumpDoorOpenCheck_Data, sizeof(SRWASHPUMPDOOROPENCHECK_DATA_TYPE)) != SRDATA_OK)
		{
			SRException__Queue(SREXCEPTION_SRCHECK_DATA_NOT_CONSISTENT, SRWASHPUMPDOOROPEN_CHECK_ID, SRWASHPUMPDOOROPENCHECK_DATA_ID);
		}

		if (SRData__CheckArrayNonBlocking(&SRWashPumpDoorOpenCheck_Status, &N_SRWashPumpDoorOpenCheck_Status, sizeof(SRWASHPUMPDOOROPENCHECK_STATUS_TYPE)) != SRDATA_OK)
		{
			SRException__Queue(SREXCEPTION_SRCHECK_DATA_NOT_CONSISTENT, SRWASHPUMPDOOROPEN_CHECK_ID, SRWASHPUMPDOOROPENCHECK_STATUS_ID);
		}

        SRData__UpdateByte((uint8*)&(SRWashPumpDoorOpenCheck_Status.Handler_1st_Call_Done), (uint8*)&(N_SRWashPumpDoorOpenCheck_Status.Handler_1st_Call_Done), (uint8)FALSE);//lint !e928 cast from pointer to pointer [MISRA 2004 Rule 11.4]
	}

	#if (SYSTEM_ENABLE_TASKSEQUENCE == ENABLED)
		SRTaskSequence__SetSequenceStep(SRTASKSEQUENCE_APPL_SAFETY_INIT, SRTASKSEQUENCE_APPL_INIT_SRWASHPUMPDOOROPENCHECK);
	#endif
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void SRWashPumpDoorOpenCheckProcessIdle(void)
{
	if (SRMotorSwitch__GetDrivenMotor() == SRMOTORSWITCH_LOAD_WASH_PUMP)
	{
		if (SRWashPumpDoorOpenCheckDoorClosed() == FALSE)
		{
			SRWASHPUMPDOOROPENCHECK_DATA_TYPE	*data_ptr = &SRWashPumpDoorOpenCheck_Data;

			if (data_ptr->Param_Pnt->Protection_Entry_Debounce_Ms == 0)
			{
				EventWashPumpDoorOpenTrue();
			}
			else
			{
				EventWashPumpDoorOpenTrueWarning();
			}
		}
	}

}

//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void SRWashPumpDoorOpenCheckProcessProtection(void)
{
	if ((SRWashPumpDoorOpenCheckDoorClosed() == TRUE) ||
		(SRMotorSwitch__GetDrivenMotor() != SRMOTORSWITCH_LOAD_WASH_PUMP))
	{
		SRWASHPUMPDOOROPENCHECK_DATA_TYPE	*data_ptr = &SRWashPumpDoorOpenCheck_Data;

		if (data_ptr->Param_Pnt->Protection_Exit_Debounce_Ms == 0)
		{
			EventWashPumpDoorOpenFalse();
		}
		else
		{
			EventWashPumpDoorOpenFalseReset();
		}
	}
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void SRWashPumpDoorOpenCheckProcessReset(void)
{
	SRWASHPUMPDOOROPENCHECK_STATUS_TYPE	*status_ptr = &SRWashPumpDoorOpenCheck_Status;
	SRWASHPUMPDOOROPENCHECK_STATUS_TYPE	*nstatus_ptr = &N_SRWashPumpDoorOpenCheck_Status;

	uint16	timer = status_ptr->Timer;

	if (timer)
	{
		timer--;
		SRData__UpdateShort(&(status_ptr->Timer), &(nstatus_ptr->Timer), timer);
	}
	else
	{
		EventProtectionExitDebounceExpired();
	}

	if (SRMotorSwitch__GetDrivenMotor() == SRMOTORSWITCH_LOAD_WASH_PUMP)
	{
		if (SRWashPumpDoorOpenCheckDoorClosed() == FALSE)
		{
			EventWashPumpDoorOpenTrue();
		}
	}
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void SRWashPumpDoorOpenCheckProcessWarning(void)
{
	SRWASHPUMPDOOROPENCHECK_STATUS_TYPE	*status_ptr = &SRWashPumpDoorOpenCheck_Status;
	SRWASHPUMPDOOROPENCHECK_STATUS_TYPE	*nstatus_ptr = &N_SRWashPumpDoorOpenCheck_Status;

	uint16	timer = status_ptr->Timer;

	if (timer)
	{
		timer--;
		SRData__UpdateShort(&(status_ptr->Timer), &(nstatus_ptr->Timer), timer);
	}
	else
	{
		EventProtectionEntryDebounceExpired();
	}

	if ((SRWashPumpDoorOpenCheckDoorClosed() == TRUE) ||
		(SRMotorSwitch__GetDrivenMotor() != SRMOTORSWITCH_LOAD_WASH_PUMP))
	{
		EventWashPumpDoorOpenFalse();
	}
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void SRWashPumpDoorOpenCheckSetIdle(void)
{
	SRWASHPUMPDOOROPENCHECK_DATA_TYPE	*data_ptr = &SRWashPumpDoorOpenCheck_Data;
	SRWASHPUMPDOOROPENCHECK_DATA_TYPE	*ndata_ptr = &N_SRWashPumpDoorOpenCheck_Data;

	SRWASHPUMPDOOROPENCHECK_STATUS_TYPE	*status_ptr = &SRWashPumpDoorOpenCheck_Status;
	SRWASHPUMPDOOROPENCHECK_STATUS_TYPE	*nstatus_ptr = &N_SRWashPumpDoorOpenCheck_Status;

	SRPRODUCTMGR_STATUS_TYPE				status = SRPRODUCTMGR_STATUS_IDLE;					//check  module status update
	uint8									state = STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_IDLE;	//fsm state update

	SRData__UpdateByte((uint8*)&(data_ptr->State), (uint8*)&(ndata_ptr->State), state);//lint !e926 cast from pointer to pointer [MISRA 2004 Rule 11.4]

	SRData__UpdateByte((uint8*)&(status_ptr->Check_Status.Status), (uint8*)&(nstatus_ptr->Check_Status.Status), (uint8)status);//lint !e928 cast from pointer to pointer [MISRA 2004 Rule 11.4]

	if (SRProductMgr__GetSRActionStatus(SRWASHPUMPOFF_ACTION_ID) != SRPRODUCTMGR_ACTION_IDLE)
	{
		SRProductMgr__StopSRAction(SRWASHPUMPOFF_ACTION_ID,SRHBL_PRIORITY_CLASSB_LO);
	}
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void SRWashPumpDoorOpenCheckSetProtection(void)
{
	SRWASHPUMPDOOROPENCHECK_DATA_TYPE	*data_ptr = &SRWashPumpDoorOpenCheck_Data;
	SRWASHPUMPDOOROPENCHECK_DATA_TYPE	*ndata_ptr = &N_SRWashPumpDoorOpenCheck_Data;

	SRWASHPUMPDOOROPENCHECK_STATUS_TYPE	*status_ptr = &SRWashPumpDoorOpenCheck_Status;
	SRWASHPUMPDOOROPENCHECK_STATUS_TYPE	*nstatus_ptr = &N_SRWashPumpDoorOpenCheck_Status;

	SRPRODUCTMGR_STATUS_TYPE				status = SRPRODUCTMGR_STATUS_PROTECTION;					//check  module status update
	uint8									state = STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_PROTECTION;	//fsm state update

	SRData__UpdateByte((uint8*)&(data_ptr->State), (uint8*)&(ndata_ptr->State), state);//lint !e926 cast from pointer to pointer [MISRA 2004 Rule 11.4]

	SRData__UpdateByte((uint8*)&(status_ptr->Check_Status.Status), (uint8*)&(nstatus_ptr->Check_Status.Status), (uint8)status);//lint !e928 cast from pointer to pointer [MISRA 2004 Rule 11.4]

	SRMotorSafetyMgr__ForceStop();

	SRProductMgr__StartSRAction(SRWASHPUMPOFF_ACTION_ID,SRHBL_PRIORITY_CLASSB_LO);
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void SRWashPumpDoorOpenCheckSetReset(void)
{
	SRWASHPUMPDOOROPENCHECK_DATA_TYPE	*data_ptr = &SRWashPumpDoorOpenCheck_Data;
	SRWASHPUMPDOOROPENCHECK_DATA_TYPE	*ndata_ptr = &N_SRWashPumpDoorOpenCheck_Data;

	SRWASHPUMPDOOROPENCHECK_STATUS_TYPE	*status_ptr = &SRWashPumpDoorOpenCheck_Status;
	SRWASHPUMPDOOROPENCHECK_STATUS_TYPE	*nstatus_ptr = &N_SRWashPumpDoorOpenCheck_Status;

	SRPRODUCTMGR_STATUS_TYPE				status = SRPRODUCTMGR_STATUS_RESET;					//check  module status update
	uint8									state = STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_RESET;	//fsm state update

	uint16 timer = data_ptr->Param_Pnt->Protection_Exit_Debounce_Ms;

	SRData__UpdateByte((uint8*)&(data_ptr->State), (uint8*)&(ndata_ptr->State), state);//lint !e926 cast from pointer to pointer [MISRA 2004 Rule 11.4]

	SRData__UpdateByte((uint8*)&(status_ptr->Check_Status.Status), (uint8*)&(nstatus_ptr->Check_Status.Status), (uint8)status);//lint !e928 cast from pointer to pointer [MISRA 2004 Rule 11.4]

	SRData__UpdateShort(&(status_ptr->Timer), &(nstatus_ptr->Timer), timer);
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *
 */
static void SRWashPumpDoorOpenCheckSetWarning(void)
{
	SRWASHPUMPDOOROPENCHECK_DATA_TYPE	*data_ptr = &SRWashPumpDoorOpenCheck_Data;
	SRWASHPUMPDOOROPENCHECK_DATA_TYPE	*ndata_ptr = &N_SRWashPumpDoorOpenCheck_Data;

	SRWASHPUMPDOOROPENCHECK_STATUS_TYPE	*status_ptr = &SRWashPumpDoorOpenCheck_Status;
	SRWASHPUMPDOOROPENCHECK_STATUS_TYPE	*nstatus_ptr = &N_SRWashPumpDoorOpenCheck_Status;

	SRPRODUCTMGR_STATUS_TYPE				status = SRPRODUCTMGR_STATUS_WARNING;					//check  module status update
	uint8									state = STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_WARNING;	//fsm state update

	uint16 timer = data_ptr->Param_Pnt->Protection_Entry_Debounce_Ms;

	SRData__UpdateByte((uint8*)&(data_ptr->State), (uint8*)&(ndata_ptr->State), state);//lint !e926 cast from pointer to pointer [MISRA 2004 Rule 11.4]

	SRData__UpdateByte((uint8*)&(status_ptr->Check_Status.Status), (uint8*)&(nstatus_ptr->Check_Status.Status), (uint8)status);//lint !e928 cast from pointer to pointer [MISRA 2004 Rule 11.4]

	SRData__UpdateShort(&(status_ptr->Timer), &(nstatus_ptr->Timer), timer);
}


//=====================================================================================================================
//=== StateEngineCrank (v2.8) Auto-Generated Functions for SR Wash Pump Door Open Check State Machine
//=====================================================================================================================
// !! StateEngineCrank cannot update this code if you change the header !!


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Init Complete Event for the SR Wash Pump Door Open Check state machine.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void EventInitComplete(void)
{
    switch (SRWashPumpDoorOpenCheck_Data.State)
    {
        case STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_INITIALIZE:
            SRWashPumpDoorOpenCheck_Data.State = STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_IDLE;
            SRWashPumpDoorOpenCheckSetIdle();       // Entry Function.
            break;

        default:
            // Event is ignored for all other values of SRWashPumpDoorOpenCheck_Data.State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Protection Entry Debounce Expired Event for the SR Wash Pump Door Open Check state machine.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void EventProtectionEntryDebounceExpired(void)
{
    switch (SRWashPumpDoorOpenCheck_Data.State)
    {
        case STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_WARNING:
            SRWashPumpDoorOpenCheck_Data.State = STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_PROTECTION;
            SRWashPumpDoorOpenCheckSetProtection(); // Entry Function.
            break;

        default:
            // Event is ignored for all other values of SRWashPumpDoorOpenCheck_Data.State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Protection Exit Debounce Expired Event for the SR Wash Pump Door Open Check state machine.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void EventProtectionExitDebounceExpired(void)
{
    switch (SRWashPumpDoorOpenCheck_Data.State)
    {
        case STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_RESET:
            SRWashPumpDoorOpenCheck_Data.State = STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_IDLE;
            SRWashPumpDoorOpenCheckSetIdle();       // Entry Function.
            break;

        default:
            // Event is ignored for all other values of SRWashPumpDoorOpenCheck_Data.State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Wash Pump Door Open False Event for the SR Wash Pump Door Open Check state machine.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void EventWashPumpDoorOpenFalse(void)
{
    switch (SRWashPumpDoorOpenCheck_Data.State)
    {
        case STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_PROTECTION:
        case STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_WARNING:
            SRWashPumpDoorOpenCheck_Data.State = STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_IDLE;
            SRWashPumpDoorOpenCheckSetIdle();       // Entry Function.
            break;

        default:
            // Event is ignored for all other values of SRWashPumpDoorOpenCheck_Data.State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Wash Pump Door Open False Reset Event for the SR Wash Pump Door Open Check state machine.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void EventWashPumpDoorOpenFalseReset(void)
{
    switch (SRWashPumpDoorOpenCheck_Data.State)
    {
        case STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_PROTECTION:
            SRWashPumpDoorOpenCheck_Data.State = STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_RESET;
            SRWashPumpDoorOpenCheckSetReset();      // Entry Function.
            break;

        default:
            // Event is ignored for all other values of SRWashPumpDoorOpenCheck_Data.State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Wash Pump Door Open True Event for the SR Wash Pump Door Open Check state machine.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void EventWashPumpDoorOpenTrue(void)
{
    switch (SRWashPumpDoorOpenCheck_Data.State)
    {
        case STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_IDLE:
        case STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_RESET:
            SRWashPumpDoorOpenCheck_Data.State = STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_PROTECTION;
            SRWashPumpDoorOpenCheckSetProtection(); // Entry Function.
            break;

        default:
            // Event is ignored for all other values of SRWashPumpDoorOpenCheck_Data.State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * Process the Wash Pump Door Open True Warning Event for the SR Wash Pump Door Open Check state machine.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void EventWashPumpDoorOpenTrueWarning(void)
{
    switch (SRWashPumpDoorOpenCheck_Data.State)
    {
        case STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_IDLE:
            SRWashPumpDoorOpenCheck_Data.State = STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_WARNING;
            SRWashPumpDoorOpenCheckSetWarning();    // Entry Function.
            break;

        default:
            // Event is ignored for all other values of SRWashPumpDoorOpenCheck_Data.State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * The main execution function for the SR Wash Pump Door Open Check state machine.
 * This function should be called periodically while the state machine is running.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void SRWashPumpDoorOpenCheckExecute(void)
{
    switch(SRWashPumpDoorOpenCheck_Data.State)
    {
        case STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_IDLE:
            SRWashPumpDoorOpenCheckProcessIdle();   // Do function.
            break;

        case STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_PROTECTION:
            SRWashPumpDoorOpenCheckProcessProtection(); // Do function.
            break;

        case STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_WARNING:
            SRWashPumpDoorOpenCheckProcessWarning(); // Do function.
            break;

        case STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_RESET:
            SRWashPumpDoorOpenCheckProcessReset();  // Do function.
            break;

        default:
            // There is nothing to do for all other values of SRWashPumpDoorOpenCheck_Data.State.
            break;
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * The initialization function for the SR Wash Pump Door Open Check state machine.
 * This function resets the state machine to the initial state and executes the initial state's
 * entry function.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void SRWashPumpDoorOpenCheckInitialize(void)
{
    SRWashPumpDoorOpenCheck_Data.State = STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_INITIALIZE;
    SRWashPumpDoorOpenCheckStartUp();               // Entry Function.
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * The termination function for the SR Wash Pump Door Open Check state machine.
 * This function disables the state machine. Calls to StateMachineExecute() will have no effect.
 * The StateMachineInitialize() function must be called again to restart the state machine.
 * If the current state has an exit function, it will be called.
 *
 *              >>> DO NOT MODIFY THIS FUNCTION <<<
 *
 * This function was auto-generated and must not be edited manually.
 * Change the UML used to generate this function and regenerate the source code.
 */
static void SRWashPumpDoorOpenCheckTerminate(void)
{
    // None of the states have an Exit function.
    SRWashPumpDoorOpenCheck_Data.State = STATE_SR_WASH_PUMP_DOOR_OPEN_CHECK_NONE;
}


// !! StateEngineCrank cannot update this code if you change the footer !!
// End of StateEngineCrank Auto-Generated Code.

