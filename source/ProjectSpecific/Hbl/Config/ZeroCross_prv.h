/**
 *    @file       ZeroCross_prv.h
 *    @brief      It includes the configurable parameters which can be configured as per requirements
 *
 *    @details    This file includes the configuration parameters which can be configured as per requirements such as
 *                "ZC_PULSE_DELAY" - this parameter configures ZeroCross detection after a delay, "ZC_ADVANCE" - this
 *                parameter configures ZeroCross detection based on perilous pulse, "ZC_COUNTER_BLACKOUT" - this parameter
 *                represents event when signal is not detected after specified time has elapsed
 *
 *---------------------------------------------------------------------------------------------------------------------
 *------------------- Copyright 2011.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL ---------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
#ifndef ZEROCROSS_PRV_H
    #define ZEROCROSS_PRV_H

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief  - Advance delay in micro-seconds
 *
 * @details - This configuration is very important.This configuration defines Timing gaps between Actual zero cross signal detected on main sin wave
 *            & actual Load firing edge with respect to that zero cross signal.
 *            This Load firing time is most of the time not match(Leading) with Actual Zero cross signal detected on main sin wave
 *
 * @note -    In below waveform there is a timing gap of T1,T3 between Actual Zero cross signal on mains Sin wave & Load firing edge.
 *            Loads are not firing exactly on that points where mains sin wave zero cross detect.This timing(T1,T3) get different with different hardware(Not fix).
 *            User should calculate this timing gap and assign the value on ZC_ADVANCE_PULSE_DELAY macro .
 *            this macro will take care to fire the loads on exact Zero cross signal on mains Sin wave.
 *            suppose T1 time gap is 4ms then define macro as below
 *
 *            #define ZC_ADVANCE_PULSE_DELAY          4000
 *
 *            if there is no any time gap between Actual Zero cross signal on mains Sin wave & Load firing edge . then Assign the macro as below
 *
 *            #define ZC_ADVANCE_PULSE_DELAY          0
 *
 *
 *
 *                            |   |               |   |    |               |     |
 *                            |   |<--triac on--->|   |    |<---triac on-->|     |
 *                            |   |               |   T2   |               |     |
 *                            |T1 |               |<------>|--triac off    |     |
 *                 triac off--|<->|               |   | T3 |               |<--->|--triac off
 *                            |   |               |   |    |       -       |     |
 *                            |   |               |   |    |   -       -   |     |
 *                            |   |               |   |    |-             -|     |
 *                            |   |               |   |  - |               |  -  |
 *                          - |   |               |   |-   |               |    -|
 *                     -------------------------------------------------------------------------- Sin Wave
 *                            | - |                  -|
 *                            |   -                -  |
 *                            |   | -           -     |
 *                            |   |    -      -       |
 *                            |   |        -          |
 *                            |                       |
 *                            |
 *                              |    ________________         _______________
 *                              |   |                |       |               |
 *                              |   |                |       |               |
 *                            |___|                |		|				|
 *            									 -------                 -----------------ZeroCross Signal
 */
#define ZC_ADVANCE_PULSE_DELAY          0


//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief This macro will be called back whenever the Zero Cross module see's the angle events
 *
 * @details This shall be used as an signaling purpose only as this macro is been called from the Timer Output interrupt
 *          If time consuming algorithms are called then it will break the complete system
 *
 *
 * @param The angle parameter is of ZEROCROSS_EVENT_TYPE type
 *
 */
//#define ZC_ANGLE_EVENT(angle)

#define	ZC_HANDLER_TIMING_US				0
#define ZC_TIME_BLACKOUT_TO_BROWNOUT_MS		50

#endif /*ZEROCROSS_PRV_H*/


