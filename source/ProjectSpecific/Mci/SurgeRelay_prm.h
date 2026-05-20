/**
 *  @file       SurgeRelay_prm.h
 *  @brief      Basic description of file contents
 *
 *---------------------------------------------------------------------------------------------------------------------
 *------------------- Copyright 2009.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL ---------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
#ifndef SURGERELAY_PRM_H_
	#define SURGERELAY_PRM_H_

#include "Mci.h"

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
#define VBUS_RELAY_OPEN_VOLTAGE     215
#define VBUS_RELAY_MIN_WAIT_VOLTAGE 220
#define VBUS_RELAY_CLOSE_VOLTAGE    240

#define VBUS_TOLERANCE_DV_DT        12              // this is dv/dt where dv is in V and dt is in seconds.
#define VBUS_HANDLER_CALLRATE_MS    200             // call rate of Vbus handler, multiple of 25mS.

#if (HERMEY_BOARD == 1)
    #define SURGE_RELAY_PORT            PORTB
    #define SURGE_RELAY_PIN             5
#elif (ILLYRIA_BOARD == 1)                          // Illyria definition
    #define SURGE_RELAY_PORT            PORT1
    #define SURGE_RELAY_PIN             0
#elif(HAVANA_BOARD == 1)                            // Havana definition
    #define SURGE_RELAY_PORT            PORT3
    #define SURGE_RELAY_PIN             3
#elif(ETNA_BOARD == 1)                              // Etna definition
    #define SURGE_RELAY_PORT            PORT3
    #define SURGE_RELAY_PIN             3
#elif(WEBER2_BOARD == 1)                            // Weber 2 definition
    #define SURGE_RELAY_PORT            PORT1
    #define SURGE_RELAY_PIN             0
#elif(WINDY_STRIP_BOARD == 1)                       // Windy Strip definition
    #define SURGE_RELAY_PORT            PORTE
    #define SURGE_RELAY_PIN             24
#elif(WINDY_INTL_BOARD == 1)                        // Windy international definition
    #define SURGE_RELAY_PORT            PORTB
    #define SURGE_RELAY_PIN             3
#endif

#define SURGERELAY_READ_DCBUS_VOLTAGE() (Mci__GetAnalog(MOTOR0, MCI_AI_BUS_VOLTAGE_S16)>>16)

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================

#endif // SURGERELAY_PRM_H_


