/**
 *  @file       SRProductMgr_prm.h
 *
 *  @brief      Configuration of the SRChecks and SRActions
 *
 *  @defgroup   CLASS_B
 *
 *  @copyright  Copyright 2018. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef SRPRODUCTMGR_PRM_H_
#define SRPRODUCTMGR_PRM_H_

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
/*
 *	SF_PTR_ACU_CLASSB_PARAMETERS_DATA displacements
 */
enum
{
	SF_DISPL_ACU_CLASSB_WASH_PUMP_DOOR_OPEN_CHECK_PARAMETERS			= 0,
};

/**
 *	@brief	SR Actions Hook IDs
 *	@note	The order of the items must reflect one of SRACTION_HANDLERS
 */
typedef enum SRACTION_HOOK_ID_ENUM
{
	SRWASHPUMPOFF_ACTION_ID = 0,
	//
	SRACTION_HOOK_ID_NUM
}SRACTION_HOOK_ID_TYPE;

/**
 *	@brief	SR Checks Hook IDs
 *	@note	The order of the items must reflect one of SRCHECK_HANDLERS
 */
typedef enum SRCHECK_HOOK_ID_ENUM
{
	SRWASHPUMPDOOROPEN_CHECK_ID,
	//
	SRCHECK_HOOK_ID_NUM
}SRCHECK_HOOK_ID_TYPE;

/**
 * @brief Definition to enable/disable SRWashPumpDoorOpenCheck.
 * @param    - ENABLED / DISABLED
 * @details
 * - "SRWASHPUMPDOOROPENCHECK_FEATURE       ENABLED"
 * 	SRWashPumpDoorOpenCheck is enabled and the registration macro SRWASHPUMPDOOROPENCHECK_FEATURE
 * 	adopts the functions:
 *  SRWashPumpDoorOpenCheck__Initialize,
 *  SRWashPumpDoorOpenCheck__Handler,
 *  SRWashPumpDoorOpenCheck__IssueCmd,
 *  SRWashPumpDoorOpenCheck__GetStatus,
 *  SRWashPumpDoorOpenCheck__GetTimer
 * - "SRWASHPUMPDOOROPENCHECK_FEATURE       DISABLED"
 * SRWashPumpDoorOpenCheck disabled and the registration macro SRWASHPUMPDOOROPENCHECK_REGISTER
 * adopts DUMMY_SRCHECK_REGISTER:
 *
 * @note
 * The SRWashPumpDoorOpenCheck.h file shall declare SWASHPUMPDOOROPENCHECK_FEATURE as DISABLED if it is missing.
 */
#define SRWASHPUMPDOOROPENCHECK_FEATURE							(ENABLED)

/**
 * @brief Definition to enable/disable SRWashPumpOffAction.
 * @param    - ENABLED / DISABLED
 * @details
 * - "SRWASHPUMPOFFACTION_FEATURE       ENABLED"
 * 	SRWashPumpOffAction is enabled and the registration macro WASHPUMPOFF_ACTION_REGISTER
 * 	adopts the functions:
 *  SRWashPumpOffAction__Initialize,
 *  SRWashPumpOffAction__Handler,
 *  SRWashPumpOffAction__GetStatus,
 *  SRWashPumpOffAction__Start,
 *  SRWashPumpOffAction__Stop
 * - "SRWASHPUMPOFFACTION_FEATURE       DISABLED"
 * SRWashPumpOffAction disabled and the registration macro WASHPUMPOFF_ACTION_REGISTER
 * adopts DUMMY_ACTION_REGISTER:
 *
 * @note
 * The SRWashPumpOffAction.h file shall declare SRWASHPUMPOFFACTION_FEATURE as DISABLED if it is missing.
 */
#define SRWASHPUMPOFFACTION_FEATURE    			(ENABLED)

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================

#endif // SRPRODUCTMGR_PRM_H_
