/**
 *  @file
 *
 *  @brief		Private parameters for the SRMain module.
 *
 *  @details
 *
 *  @defgroup    CLASS_B
 *
 *  @copyright  Copyright 2015-2018: 2015/08/17 13:11:27EDT $. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------

#ifndef SRMAIN_PRV_H
#define SRMAIN_PRV_H

//-------------------------------------- Include Files ----------------------------------------------------------------
//! Basic
#include "C_Extensions.h"
#include "API003Disc.h"
#include "API005LowLevel.h"
#include "API007Data.h"
#include "API009System.h"
#include "API010PollVar.h"
#include "API011AppCtrl.h"
#include "API018Diagnostic.h"
#include "API019ProductInfo.h"
#include "API221MotionCtrl.h"
#include "ApplianceMgr.h"
#include "Atod.h"
#include "BrownOut.h"
#include "Debug.h"
#include "DefaultPin.h"
#include "Fault.h"
#include "Hbl.h"
#include "HeaterShadowing.h"
#include "LowPower.h"
#include "NVData.h"
#include "Regulations.h"
#include "SFUpdater.h"
#include "SRHbl.h"
#include "SRPowerMgr.h"
#include "StabilityControl.h"
#include "Statistics.h"
#include "StatisticsDish.h"
#include "Status.h"
#include "TestMgr.h"
#include "DishAuxVar.h"
#include "Vwi.h"
#include "StatusLed.h"
#include "TriacVoltageMonitor.h"

#include "SRMotorSwitch.h"
#include "SRCurrentUnbalance.h"
#include "SRMotorSafetyMgr.h"
#include "SRWashPumpDoorOpenCheck.h"
#include "Mci.h"
#include "MciParametersLoader.h"
#include "CommandManager.h"
#include "APIMotorControl.h"
#include "DeblockingManager.h"

#if ( CONNECTIVITY_FEATURE == ENABLED )
#include "NetworkObjectsDataModel.h"
#include "NetworkObjectsDataModelHandler.h"
#include "Relational.h"
#endif

#if (API007DATA_BULK_DATA_FEATURE == ENABLED)
#include "API007App.h"
#endif

#if (SR_UNUSED_PINS_CONFIG_FEATURE == ENABLED)
	#include "SRUnusedPinsConfig.h"
#endif //(SR_UNUSED_PINS_CONFIG_FEATURE == ENABLED)

#define TX_ENABLE_EVENT_TRACE_SIZE      0


//=====================================================================================================================
//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
//=====================================================================================================================

//  --- Compiler Directives

//  --- Macro Definitions
#define SRMAIN__BEFORE_1MS()
#define SRMAIN__AFTER_1MS()


//  --- Variables


FUNCTION_TYPE SRMainGeneralInitialization_Tasks[] =
{
	DishAuxVar__InitializeFlowMeterPulsesPresent,
	LowPower__Initialize,
    Atod__EngineInitialize,
    Status__Initialize,
    BrownOut__Initialize,
	#if(STATUS_LED_FEATURE == ENABLED)
    	StatusLed__Initialize,
	#endif
	#if (SR_UNUSED_PINS_CONFIG_FEATURE == ENABLED)
		SRUnusedPinsConfig__Initialize,
	#endif

    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

FUNCTION_TYPE SRMainNormalMode1ms_Tasks[] =
{
	SRMotorSafetyMgr__Handler1ms,
	Mci__1msHandler,
	Hbl__Handler1ms,
	API010PollVar__FastHandler,
	TriacVoltageMonitor__FastHandler1ms,

    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

#define	MAIN__WATCHDOG_CHECK()  ((SRTaskMonitor__IsError() == FALSE) && \
                                 (SRTaskSequence__IsError() == FALSE) )

//=================================================================================
//=================================================================================
//=================================================================================
// Main Thread
//=================================================================================

// Enable Main thread task monitor feature - default is DISABLED
// When this feature is enabled, SRTASKMONITOR_MAIN_TASK must be an element in SRTASKMONITOR_TASKLIST_ENUM

#define MAIN_THREAD_MONITOR			ENABLED

/** @brief      List of tasks executed before entering the main loop.
 *  @details    Add pointers to routines that should be called during initialization.  These
 *              routines are intended to initialize or begin the initialization process for all the
 *              modules in the application.
 */
FUNCTION_TYPE SRMainNormalInitialization_Tasks[] =
{
#if (LOW_POWER_FEATURE == ENABLED)
	SRPowerMgr__Initialize,
#endif
    SRMotorSafetyMgr__Initialize,
	SRMotorSwitch__Initialize,
	SRCurrentUnbalance__Initialize,
    Status__Config,
    NVData__Initialize,
    Regulations__Initialize,
    Hbl__Initialize,
	DishAuxVar__InitializePulseRef,			// NOTE: DishAuxVar__InitializePulseRef must be called before Hbl__AsynchHandler() for the Water Counter to work properly after a warm reset
	DefaultPin__Initialize,
	// Debug__Initialize,
	NULL_TASK
};

FUNCTION_TYPE SRMainLowPowerInitialization_Tasks[] =
{
    #if (LOW_POWER_FEATURE == ENABLED)
		SRPowerMgr__Initialize,
    #endif
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

/**
 * Tasks that run in the Main thread if NOT in Low Power
 */
FUNCTION_TYPE SRMain_Non_Low_Power_Tasks[] =
{
	#if(STATUS_LED_FEATURE == ENABLED)
		StatusLed__Execute,
    #endif
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

/**
 * Tasks that run in the Main thread in both Low Power and non Low Power modes
 */
FUNCTION_TYPE SRMainRunning_Tasks[] =
{
    #if (LOW_POWER_FEATURE == ENABLED)
        SRPowerMgr__Handler,
    #endif
	//LowPower__Handler,
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

//=================================================================================
//=================================================================================
//=================================================================================
// AppMgr Thread
//=================================================================================

// Enable AppMgr thread task monitor feature - default is DISABLED
// When this feature is enabled, SRTASKMONITOR_MAIN_TASK must be an element in SRTASKMONITOR_TASKLIST_ENUM
#define MAIN_APPMGR_THREAD_MONITOR			ENABLED
#define SRMAIN_CUSTOMIZE_MAIN_APPMGR_THREAD_STACK_SIZE 160
/** @brief      List of tasks executed before entering the AppMgr thread loop.
 *  @details    Add pointers to routines that should be called during initialization.  These
 *              routines are intended to initialize or begin the initialization process for all the
 *              modules in this thread.
 */
FUNCTION_TYPE SRMain_AppMgr_Initialize[] =
{
    Fault__Initialize,
    HeaterShadowing__StatusInitialize,
	StabilityControl__VariablesInitialize,
    ApplianceMgr__Initialize,
    Statistics__Initialize,
    StatisticsDish__Initialize,
    DishAuxVar__Initialize,
    TestMgr__Initialize,
    #if (API007DATA_BULK_DATA_FEATURE == ENABLED)
		API007App__Initialize,
    #endif
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

/** @brief      List of tasks executed into AppMgr thread loop.
 *  @details    Add pointers to routines that should be called in normal execution of this thread.
 */
FUNCTION_TYPE SRMain_AppMgr_Handler[] =
{
	DishAuxVar__Handler,
	ApplianceMgr__Handler,
	Statistics__Background,
	Fault__Background,
	TestMgr__Handler,
	#if (API007DATA_BULK_DATA_FEATURE == ENABLED)
		API007App__Handler,
	#endif
	DefaultPin__Handler,
	#if (SR_UNUSED_PINS_CONFIG_FEATURE == ENABLED)
		SRUnusedPinsConfig__Monitor,
	#endif
    SRMotorSafetyMgr__SlowHandler,
	SRMotorSwitch__Handler,
	SRCurrentUnbalance__Handler,
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

//=================================================================================
//=================================================================================
//=================================================================================
// Fast AppMgr Thread
//=================================================================================

// Enable AppMgr thread task monitor feature - default is DISABLED
// When this feature is enabled, SRTASKMONITOR_MAIN_TASK must be an element in SRTASKMONITOR_TASKLIST_ENUM
#define MAIN_FASTAPPMGR_THREAD_MONITOR          ENABLED

/** @brief      List of tasks executed before entering the AppMgr thread loop.
 *  @details    Add pointers to routines that should be called during initialization.  These
 *              routines are intended to initialize or begin the initialization process for all the
 *              modules in this thread.
 */
FUNCTION_TYPE SRMain_FastAppMgr_Initialize[] =
{
	CommandManager__Initialize,
	Vwi__Initialize,
	DeblockingManager__Initialize,
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

/** @brief      List of tasks executed into AppMgr thread loop.
 *  @details    Add pointers to routines that should be called in normal execution of this thread.
 */
FUNCTION_TYPE SRMain_FastAppMgr_Handler[] =
{
	Vwi__Handler,
    Mci__25msHandler,
    MciParametersLoader__25msHandler,
    CommandManager__Background25ms,
    DeblockingManager__Background,
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

//=================================================================================
//=================================================================================
//=================================================================================
// Analog Thread
//=================================================================================

// Enable Analog thread task monitor feature - default is DISABLED
// When this feature is enabled, SRTASKMONITOR_ANALOG_TASK must be an element in SRTASKMONITOR_TASKLIST_ENUM

#define MAIN_ANALOG_THREAD_MONITOR			DISABLED

/** @brief      List of tasks executed before entering the Analog thread loop.
 *  @details    Add pointers to routines that should be called during initialization.  These
 *              routines are intended to initialize or begin the initialization process for all the
 *              modules in this thread.
 */
FUNCTION_TYPE SRMain_Analog_Initialize[] =
{
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

/** @brief      List of tasks executed into Analog thread loop.
 *  @details    Add pointers to routines that should be called in normal execution of this thread.
 */
FUNCTION_TYPE SRMain_Analog_Handler[] =
{
    Hbl__AnalogHandler,
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

//=================================================================================
//=================================================================================
//=================================================================================
// Asynch Thread
//=================================================================================

// Enable Analog thread task monitor feature - default is DISABLED
// When this feature is enabled, SRTASKMONITOR_ASYNCH_TASK must be an element in SRTASKMONITOR_TASKLIST_ENUM

#define MAIN_ASYNCH_THREAD_MONITOR			ENABLED

/** @brief      List of tasks executed before entering the Asynchronous thread loop.
 *  @details    Add pointers to routines that should be called during initialization.  These
 *              routines are intended to initialize or begin the initialization process for all the
 *              modules in this thread.
 */
FUNCTION_TYPE SRMain_Asynch_Initialize[] =
{
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

/** @brief      List of tasks executed into Asynchronous thread loop.
 *  @details    Add pointers to routines that should be called in normal execution of this thread.
 */
FUNCTION_TYPE SRMain_Asynch_Handler[] =
{
    //Debug__Handler,
	Hbl__AsynchHandler,
#if (SRWASHPUMPDOOROPENCHECK_FEATURE == ENABLED)
	SRWashPumpDoorOpenCheck__Handler5ms,
#endif
    BrownOut__Monitor,
	NVData__Handler,
	#if (SR_UNUSED_PINS_CONFIG_FEATURE == ENABLED)
		SRUnusedPinsConfig__Handler5ms,
	#endif
    SRMotorSafetyMgr__Handler5ms,
	Mci__5msHandler,
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

//=================================================================================
//=================================================================================
//=================================================================================
// Programming Thread
//=================================================================================

// Enable Analog thread task monitor feature - default is DISABLED
// When this feature is enabled, SRTASKMONITOR_PROGRAMMING_TASK must be an element in SRTASKMONITOR_TASKLIST_ENUM

#define MAIN_PROGRAMMING_THREAD_MONITOR			DISABLED

/** @brief      List of tasks executed before entering the Programming thread loop.
 *  @details    Add pointers to routines that should be called during initialization.  These
 *              routines are intended to initialize or begin the initialization process for all the
 *              modules in this thread.
 */
FUNCTION_TYPE SRMain_Programming_Initialize[] =
{
    SFUpdater__Initialize,
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

/** @brief      List of tasks executed into Programming thread loop.
 *  @details    Add pointers to routines that should be called in normal execution of this thread.
 */
FUNCTION_TYPE SRMain_Programming_Handler[] =
{
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

//=================================================================================
//=================================================================================
//=================================================================================
// 200us Interrupt Task - Outside the EmbOS
//=================================================================================

/** @brief      List of tasks executed at the start of every timer interrupt.
 *  @details    This is called outside the EmbOS thread
 *              All the tasks to be executed here shall not use the EmbOS functions

 */
/** Uncomment if Every_Interrupt_Tasks is not empty */
#define MAIN_FAST_HANDLER_FEATURE   ENABLED

FUNCTION_TYPE SRMainNormalModeFastInterrupt_Tasks[] =
{
		Hbl__FastHandler,
		Mci__250usHandler,
		SRMotorSafetyMgr__Handler250us,
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

//=================================================================================
//=================================================================================
//=================================================================================
// Communication Thread
//=================================================================================

// Enable Analog thread task monitor feature - default is DISABLED
// When this feature is enabled, SRTASKMONITOR_COMMUNICATION_TASK must be an element in SRTASKMONITOR_TASKLIST_ENUM

#define MAIN_COMMUNICATION_THREAD_MONITOR			ENABLED

FUNCTION_TYPE SRMain_Communication_Initialize[] =
{
    API009System__Initialize,
    API003Disc__Initialize,
    API005LowLevel__Initialize,
    API007Data__Initialize,
    API010PollVar__Initialize,
    API011AppCtrl__Initialize,
    API018Diagnostic__Initialize,
    API019ProductInfo__Initialize,

#if ( CONNECTIVITY_FEATURE == ENABLED )
    DMHandler__Initialize,
    NetworkObjectsDataModel__Initialize,
	Relational__Initialize,
#endif

#if ((API221_CLIENT_FEATURE == ENABLED) || (API221_SERVER_FEATURE == ENABLED))
    API221MotionCtrl__Initialize,
#endif
	ApplianceMgr__InitializeStable,
    APIMotorControl__Initialize,
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

FUNCTION_TYPE SRMain_Communication_EveryRun[] =
{
    API011AppCtrl__Handler,
    API005LowLevel__Handler,
	API007BulkDataMgr__Handler,
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

FUNCTION_TYPE SRMain_Communication_Run1[] =
{
    API010PollVar__SlowHandler,
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

FUNCTION_TYPE SRMain_Communication_Run2[] =
{
    API009System__Handler25ms,
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

FUNCTION_TYPE SRMain_Communication_Run3[] =
{
    API019ProductInfo__Handler25ms,
    API018Diagnostic__Handler25ms,
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

FUNCTION_TYPE SRMain_Communication_Run4[] =
{
#if (API221_SERVER_FEATURE == ENABLED)
	APIMotorControl__SlowHandler,
	API221MotionCtrl__Background,
#endif
    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};

FUNCTION_TYPE SRMain_Communication_Run5[] =
{
    #if (LOG_MODULE_ENABLE == ENABLED)
        Log__Background,
    #endif

    //-------------------------------------------------------------------------
    // Mandatory NULL_TASK must be at the end of the list
    NULL_TASK
};


#endif  // SRMAIN_PRV_H
