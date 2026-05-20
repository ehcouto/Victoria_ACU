/**
 *  @file       DeblockingManager_prv.h
 *
 *  @brief      Private parameters for the DeblockingManager module
 *
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2016-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------

#ifndef DEBLOCKINGMANAGER_PRV_H_
#define DEBLOCKINGMANAGER_PRV_H_

#define DEBLOCKING_SETTINGFILE_SUPPORT  ENABLED

#if (DEBLOCKING_SETTINGFILE_SUPPORT==DISABLED)
#define DC_CURRENT_AMPL     (sint32)(0.300f * 32.0f)    //Manual Injection format
#define STEP_DURATION       (uint16) (0.5f/0.020f)      // timing is managed in the 20ms handler (Nucleus architecture)
#define TOTAL_STEP          18                          // 3 turns with 60 degree steps (360/60 = 6)


#define DEBLOCKING_DISPL_LEN  6
const uint8 Deblocking_Wash_Displ[DEBLOCKING_DISPL_LEN] = {
        /* Dc_Current_Ampl 0.35A*32 */ 0x0B, 0x00,  \
        /* Step_Duration  500ms*100 */ 0x32, 0x00,  \
        /* Elec_Rev    3 * 3        */ 0x09, 0x00,  \
};

const uint8 Deblocking_Drain_Displ[DEBLOCKING_DISPL_LEN] = {
        /* Dc_Current_Ampl 0.35A*32 */ 0x0B, 0x00,  \
        /* Step_Duration  500ms     */ 0xF4, 0x01,  \
        /* Elec_Rev    3 * 1        */ 0x03, 0x00,  \
};


#endif


// embedded parameters for the deblocking algorithm
#define STOP_RAMP    1000
#define DC_CURRENT_RAMP  32
#define START_ANGLE_DEG     30                            // electrical angle: it must be equal to the observer alignment angle
#define STEP_ANGLE_DEG 60                                 // electrical angle: it must be selected in order to avoid triggering the phase lost error (if perpendicular to one of the 3phase axis). Alignment is on performed using q axis (+90deg)
#define START_ANGLE  (sint16)(START_ANGLE_DEG * 32)       //x32 format --> ready for MciInjection command
#define STEP_ANGLE   (sint16)(STEP_ANGLE_DEG  * 32)       //x32 format --> ready for MciInjection command
#define DEBLOCKING_BACKGROUND_FREQ          50      // Hz : Nucleus --> 20ms -- 50Hz; Vortex --> 25ms -- 40Hz
#define DEBLOCKING_STEP_PER_REV             (360/STEP_ANGLE_DEG)
#endif /* DEBLOCKINGMANAGER_PRV_H_ */
