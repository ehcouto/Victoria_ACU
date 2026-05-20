/**
 *  @file
 *
 *  @brief      Template Private parameters for ApplianceMgr module.
 *
 *  @copyright  Copyright 2015-2018 Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef APPLIANCEMGR_PRV_H_
#define APPLIANCEMGR_PRV_H_

#include "AirlockMonitor.h"
#include "AutostartFactoryCycleMonitor.h"
#include "CommunicationMonitor.h"
#include "DoorMonitor.h"
#include "DoorOpeningSystemMonitor.h"
#include "FanMotorFaultMonitor.h"
#include "FaultStatusMonitor.h"
#include "FillValveStuckOn.h"
#include "FlowMeterFaultMonitor.h"
#include "HeaterCalcificationDetectionMonitor.h"
#include "HeatMonitor.h"
#include "HotHighPotMonitor.h"
#include "LITTMonitor.h"
#include "McuGetDataMonitor.h"
#include "MoisturePreventionMonitor.h"
#include "OverfillMonitor.h"
#include "OWIMonitor.h"
#include "OWIVoltageRegulatedOutput.h"
#include "PilotRelayFaultMonitor.h"
#include "PluggingMonitor.h"
#include "PumpFlushRequestMonitor.h"
#include "PORTimeMonitor.h"
#include "RinseAidMonitor.h"
#include "SaltSensingMonitor.h"
#include "SupervisorExtMonitor.h"
#include "ThermistorFaultMonitor.h"
#include "ZeroCrossMonitor.h"
#include "TriacCurrentMonitor.h"
#include "TriacVoltageMonitor.h"
#include "WashHeaterFaultMonitor.h"
#include "DiverterFaultMonitor.h"
#include "WashMotorFaultMonitor.h"
#include "VSDrainMotorFaultMonitor.h"
#include "LITTFaultMonitor.h"
#include "VwiMonitor.h"
#include "VwiZoneCompensationMonitor.h"
#include "StabilityControlLoopMonitor.h"
#include "TriacShortedDrainFaultMonitor.h"

//=====================================================================================================================
//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
//=====================================================================================================================
//---------------------------------------------------------------------------------------------------------------------
//! Macro to initialize all monitors.
#define INIT_MONITORS()                     				\
    do                                      				\
    {            											\
    	PORTimeMonitor__Initialize();	 					\
        DoorMonitor__Initialize(); 							\
        LITTMonitor__Initialize(); 							\
        SupervisorExtMonitor__Initialize();	 				\
        HotHighPotMonitor__Initialize(); 					\
        RinseAidMonitor__Initialize(); 						\
        OverfillMonitor__Initialize(); 						\
        OWIMonitor__Initialize(); 							\
        ZeroCrossMonitor__Initialize(); 					\
        ThermistorFaultMonitor__Initialize(); 				\
        MoisturePreventionMonitor__Initialize(); 			\
        FillValveStuckOn__Initialize(); 					\
        FanMotorFaultMonitor__Initialize(); 				\
        FlowMeterFaultMonitor__Initialize(); 				\
        TriacVoltageMonitor__Initialize();                  \
        TriacCurrentMonitor__Initialize();                  \
        WashHeaterFaultMonitor__Initialize(); 				\
        PilotRelayFaultMonitor__Initialize(); 				\
        FaultStatusMonitor__Initialize(); 					\
        DiverterFaultMonitor__Initialize(); 				\
        PumpFlushRequestMonitor__Initialize(); 				\
        AutostartFactoryCycle__Initialize(); 				\
        AirlockMonitor__Initialize(); 						\
        PluggingMonitor__Initialize();						\
        HeaterCalcificationDetectionMonitor__Initialize(); 	\
        WashMotorFaultMonitor__Initialize();				\
        LITTFaultMonitor__Initialize();						\
        CommunicationMonitor__Initialize();					\
        VwiMonitor__Initialize();							\
        DoorOpeningSystemMonitor__Initialize();				\
        SaltSensingMonitor__Initialize(); 					\
        VSDrainMotorFaultMonitor__Initialize(); 			\
        McuGetDataMonitor__Initialize(); 					\
		HeatMonitor__Initialize(); 							\
		TriacShortedDrainFaultMonitor__Initialize();		\
		StabilityControlLoopMonitor__Initialize();			\
		VwiZoneCompensationMonitor__Initialize();  			\
		OWIVoltageRegulatedOutput__Initialize();			\
    } while (0)

//---------------------------------------------------------------------------------------------------------------------
//! Macro to run all monitors before the supervisor and interpreter run, regardless if the system is stable or not.
#define CALL_PRE_MONITORS()                 \
    do                                      \
    {                                       \
    	PORTimeMonitor__Execution(); 		\
        DoorMonitor__Execution(); 			\
        LITTMonitor__Execution(); 			\
        CommunicationMonitor__Execute(); 	\
        SaltSensingMonitor__Execution(); 	\
    } while (0)


//---------------------------------------------------------------------------------------------------------------------
//! Macro to run all monitors before the supervisor and interpreter run, only when the system is stable.
#define CALL_PRE_MONITORS_STABLE()                 \
    do                                      \
    {                                       \
    } while (0)

//---------------------------------------------------------------------------------------------------------------------
//! Macro to run all monitors after the supervisor and interpreter run, regardless if the system is stable or not.
#define CALL_POST_MONITORS() 								\
    do 														\
    { 														\
    	SupervisorExtMonitor__Execution(); 					\
        HotHighPotMonitor__Execution(); 					\
        RinseAidMonitor__Execution(); 						\
        OverfillMonitor__Execution(); 						\
        OWIMonitor__Execution(); 							\
        ZeroCrossMonitor__Execution(); 						\
        ThermistorFaultMonitor__Execution(); 				\
        MoisturePreventionMonitor__Execution(); 			\
        FillValveStuckOn__Execution(); 						\
        FanMotorFaultMonitor__Execution(); 					\
        FlowMeterFaultMonitor__Execution(); 				\
        TriacVoltageMonitor__Execution();                   \
        TriacCurrentMonitor__Execution();                   \
        WashHeaterFaultMonitor__Execution(); 				\
        PilotRelayFaultMonitor__Execution(); 				\
        DiverterFaultMonitor__Execution(); 					\
        PumpFlushRequestMonitor__Execution();				\
        AutostartFactoryCycle__Execution(); 				\
        AirlockMonitor__Execution();						\
        PluggingMonitor__Execution();						\
        HeaterCalcificationDetectionMonitor__Execution(); 	\
        WashMotorFaultMonitor__Execution();					\
        LITTFaultMonitor__Execution();						\
        VwiMonitor__Execute();								\
        DoorOpeningSystemMonitor__Execution();				\
        VSDrainMotorFaultMonitor__Execution();				\
        McuGetDataMonitor__Execution(); 					\
        HeatMonitor__Execution(); 							\
        TriacShortedDrainFaultMonitor__Execution();			\
        StabilityControlLoopMonitor__Execution();			\
        VwiZoneCompensationMonitor__Execution();			\
        FaultStatusMonitor__Execution(); /*! NOTE: call FaultStatusMonitor__Execution() after all the specific fault monitors.*/ \
    } while (0)

//---------------------------------------------------------------------------------------------------------------------
//! Macro to run all monitors after the supervisor and interpreter run, only when the system is stable.
#define CALL_POST_MONITORS_STABLE() 				\
    do 												\
    { 												\
		OWIVoltageRegulatedOutput__Execution();		\
    } while (0)

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Set platform/project specific power up stabilization time.
 *
 *  @details    Define the number of seconds to wait for the system to stabilize before running cycles.
 *              Enter the number of seconds with a resolution of 0.1 seconds.
 *              Allowable values are 0.0 - POWER_UP_STABILIZATION_TIME_MAX.
 *              Set to 0.0 to disable time delay. Typical value should be around 2.0 seconds.
 *              If not defined POWER_UP_STABILIZATION_TIME_DEFAULT value is used.
 *
 *  @retval     Number of seconds (resolution of 0.1 seconds) to wait for inputs to settle before running cycles.
 */
#define POWER_UP_STABILIZATION_TIME (1.0)

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Set platform/project specific power up stabilization guard.
 *
 *  @details    Define the application guard to determine system input stability before running cycles.
 *              Set to TRUE to disable.
 *              Do not set to FALSE.
 *              Setting to FALSE causes system to wait POWER POWER_UP_STABILIZATION_TIME_MAX before running cycles.
 *
 *  @retval     TRUE: System inputs are stable and ready for use by cycles.
 *  @retval     FALSE: System inputs are still settling and being monitored for readiness.
 */
#define POWER_UP_STABILIZATION_GUARD (TRUE)

#endif // APPLIANCEMGR_PRV_H_
