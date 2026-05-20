/**
 *  @file       MciParametersLoader_prv.h
 *
 *  @brief      Load Mci parameters
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2016-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef MCIPARAMETERSLOADER_PRV_H
    #define MCIPARAMETERSLOADER_PRV_H


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "Mcl.h"
#include "SRMotorSafetyMgr_prv.h"
#include "InverterTemp.h"
#include "PowerModuleManager.h"
#include "MclFvt.h"

#define MCI_DISABLE_CLASSB_PARAMETERS_LOADER

#define INTERNAL_CLASS_A_PARAMS_INCLUDE_FILE "Mci_GESE_prm.h"
#define INTERNAL_CLASS_B_PARAMS_INCLUDE_FILE "ClassB_params_prm.h"

///////////////////////////// MCI - CLASS A Section  ////////////////////////////////////////
// DEFINITION OF DISPLACEMENT AVAILABLE ON THE MCI CLASS A POINTER //
#include "SettingFile.h"

#define DISPL_BLAC_WASH_CONTROL              SF_DISPL_MOTOR_PARAMS_BLAC_WASH
#define DISPL_BLAC_DRAIN_CONTROL             SF_DISPL_MOTOR_PARAMS_BLAC_DRAIN
#define DISPL_INVERTER_TEMP                  SF_DISPL_INVERTER_PARAMS
#define DISPL_POWERMODULE_MGR                SF_DISPL_POWERMODULE_MGR_PARAMS
#define DISPL_MOTOR_PARAMS_BLAC_FW_WASH      SF_DISPL_MOTOR_PARAMS_BLAC_FW_WASH
#define DISPL_MOTOR_PARAMS_BLAC_FW_DRAIN     SF_DISPL_MOTOR_PARAMS_BLAC_FW_DRAIN
#define DISPL_MCI_WASH_PRM                   SF_DISPL_MCI_WASH_PRM
#define DISPL_MCI_DRAIN_PRM                  SF_DISPL_MCI_DRAIN_PRM
#define DISPL_MCI_FVT_BLAC_WASH_PRM        	 SF_DISPL_MCI_FVT_BLAC_WASH_PRM
#define DISPL_MCI_FVT_BLAC_DRAIN_PRM       	 SF_DISPL_MCI_FVT_BLAC_DRAIN_PRM

// For each used displacement declare its size here
#define  DISPL_BLAC_CONTROL_SIZE            sizeof(MCL_PARAMS_DISPL1_TYPE)
#define  DISPL_POWERMODULE_MGR_SIZE         sizeof(POWERMODULEMANAGER_PARAMS_DISPL_TYPE)
#ifndef COMPILE_4_SIMULINK
#define  DISPL_INVERTER_TEMP_SIZE           sizeof(INVERTER_TEMP_PARAMS_DISPL_TYPE) //36
#else
#define  DISPL_INVERTER_TEMP_SIZE           36
#endif
#define DISPL_MOTOR_PARAMS_BLAC_FW_SIZE     sizeof(MCL_PARAMS_DISPL2_TYPE)
#define DISPL_MCI_PRM_SIZE                  sizeof(MCI_PARAMS_TYPE)
#define DISPL_MCL_FVT_BLAC_WASH_PRM_SIZE   	sizeof(MCL_FVT_PARAMS_TYPE)
#define DISPL_MCL_FVT_BLAC_DRAIN_PRM_SIZE  	sizeof(MCL_FVT_PARAMS_TYPE)

// Define here the the memory location of the displacements.
// For each memory location define comma separated displacements in the right order.
// REMARK: Only define the used memory locations. Leave the unused locations undefined
#if (!defined MCI_INTERNAL_PARAMS)
#define SF_RAM_DISPLS         {DISPL_BLAC_WASH_CONTROL, DISPL_BLAC_DRAIN_CONTROL, DISPL_INVERTER_TEMP, DISPL_POWERMODULE_MGR, DISPL_MOTOR_PARAMS_BLAC_FW_WASH, DISPL_MOTOR_PARAMS_BLAC_FW_DRAIN, DISPL_MCI_FVT_BLAC_WASH_PRM, DISPL_MCI_FVT_BLAC_DRAIN_PRM}
#define INTERNAL_DISPLS       {DISPL_MCI_WASH_PRM, DISPL_MCI_DRAIN_PRM}
#else
#define INTERNAL_DISPLS       {DISPL_BLAC_WASH_CONTROL, DISPL_BLAC_DRAIN_CONTROL, DISPL_INVERTER_TEMP, DISPL_POWERMODULE_MGR, DISPL_MOTOR_PARAMS_BLAC_FW_WASH, DISPL_MOTOR_PARAMS_BLAC_FW_DRAIN}
#endif // INTERNAL_PARAMS_MCI_BD

// For internal displacements only, define the sizes, in the same order internal
// displacements definition. Values must be comma separated.
#if (!defined MCI_INTERNAL_PARAMS)
//#define INTERNAL_DISPL_SIZES  {DISPL_BLAC_CONTROL_SIZE, DISPL_INVERTER_TEMP_SIZE, DISPL_POWERMODULE_MGR_SIZE}
#define INTERNAL_TOT_SIZES    DISPL_MCI_PRM_SIZE + DISPL_MCI_PRM_SIZE
#define INTERNAL_DISPL_SIZES  {DISPL_MCI_PRM_SIZE, DISPL_MCI_PRM_SIZE}
#else
#define INTERNAL_DISPL_SIZES  {DISPL_BLAC_CONTROL_SIZE, DISPL_BLAC_CONTROL_SIZE, DISPL_INVERTER_TEMP_SIZE, DISPL_POWERMODULE_MGR_SIZE, DISPL_MOTOR_PARAMS_BLAC_FW_SIZE, DISPL_MOTOR_PARAMS_BLAC_FW_SIZE}
#endif

// sum all displacement sizes selected for RAM buffering
#define  MCI_CLASS_A_PARAMETERS_SIZE_RAM     DISPL_BLAC_CONTROL_SIZE + DISPL_BLAC_CONTROL_SIZE + DISPL_INVERTER_TEMP_SIZE + DISPL_POWERMODULE_MGR_SIZE + DISPL_MOTOR_PARAMS_BLAC_FW_SIZE + DISPL_MOTOR_PARAMS_BLAC_FW_SIZE + DISPL_MCL_FVT_BLAC_WASH_PRM_SIZE + DISPL_MCL_FVT_BLAC_DRAIN_PRM_SIZE
//#define  MCI_CLASS_A_PARAMETERS_SIZE_RAM     DISPL_BLAC_CONTROL_SIZE + DISPL_BLAC_CONTROL_SIZE + DISPL_POWERMODULE_MGR_SIZE + DISPL_MOTOR_PARAMS_BLAC_FW_SIZE + DISPL_MOTOR_PARAMS_BLAC_FW_SIZE

///////////////////////////// MCI - CLASS B Section  ////////////////////////////////////////
// DISPLACEMENT AVAILABLE ON THE MCI CLASS B POINTER (SR) //
#define DISPL_SR_WASH_MOTOR           1
#define DISPL_SR_DRAIN_MOTOR          2

// For each used displacement declare its size here
#define DISPL_SR_MOTOR_SIZE             SAFETY_MOTOR_PARAMETERS_NUM

// Define here the the memory location of the displacements.
// For each memory location define comma separated displacements in the right order.
// REMARK: Only define the used memory locations. Leave the unused locations undefined
#ifndef INTERNAL_PARAMS_MCI_BD
#define SF_CLASSB_RAM_DISPLS          {DISPL_SR_WASH_MOTOR, DISPL_SR_DRAIN_MOTOR}
#else
#define INTERNAL_CLASSB_DISPLS        {DISPL_SR_WASH_MOTOR, DISPL_SR_WASH_MOTOR}
#endif
//#define SF_CLASSB_FLASH_DISPLS        {}

// For internal displacements only, define the sizes, in the same order internal
// displacements definition. Values must be comma separated.
#define INTERNAL_CLASSB_DISPL_SIZES    {DISPL_SR_MOTOR_SIZE, DISPL_SR_MOTOR_SIZE}

// sum all displacement sizes selected for RAM buffering
#define  MCI_CLASS_B_PARAMETERS_SIZE_RAM     DISPL_SR_MOTOR_SIZE + DISPL_SR_MOTOR_SIZE

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================


#endif /* MCIPARAMETERSLOADER_PRV_H */

