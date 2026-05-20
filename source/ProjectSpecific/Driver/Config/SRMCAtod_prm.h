/**
 *  @defgroup   CLASS_B
 *  @file       SRMCAtod_prm.h
 *  @brief      Adjustable parameters for motor control conversions
 *
 *---------------------------------------------------------------------------------------------------------------------
 *------------------- Copyright 2012.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL ---------------------
 *---------------------------------------------------------------------------------------------------------------------
 */
#ifndef SRMCATOD_PRM_H_
	#define SRMCATOD_PRM_H_
#include "SRMotorSafetyMgr.h"
#ifndef COMPILE_4_SIMULINK
#include "PlantModels.h"
#endif

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================

#define SR_MCATOD_IRQ_LEVEL_S12AD           15 // Sets interrupt priority levels (0..15 , 0:disabled, 15:highest)

// These values are used to fine tune conversion trigger event in order to avoid ringing cross talk
#define SR_MCATOD_SAMPLING_TIME              0x14//0x99//0x14     // This constant sets sampling time (in peripheral cycles, minimum value is 0x14)
#define SR_MCATOD_DEDICATED_SH_SAMPLING_TIME 0x04                 // Sampling time setting to 0.1 us -> 4/40 Mhz
#if (PLANTMODELS == ENABLED)
    #define SRMCATOD_I1_DATA_REG()              Motor_Model.ADC_sat.IsABC.A
    #define SRMCATOD_I2_DATA_REG()              Motor_Model.ADC_sat.IsABC.B
    #define SRMCATOD_I3_DATA_REG()              Motor_Model.ADC_sat.IsABC.C
    #define SRMCATOD_HVDC_BUS_DATA_REG()        Motor_Model.ADC_sat.Vdc
#else

#define SRMCATOD_I_UNIT				1
#define SRMCATOD_DCBUS_UNIT			1

#if (SRMCATOD_I_UNIT == 0)
	#define SRMCATOD_UNIT_0
	#define SRMCATOD_I1_DATA_REG()              SRMCATOD_AN_000_REG()   //<! Phase U - on schematic is PHASE_OUT_A
	#define SRMCATOD_I2_DATA_REG()              SRMCATOD_AN_001_REG()   //<! Phase V - on schematic is PHASE_OUT_B
	#define SRMCATOD_I3_DATA_REG()              SRMCATOD_AN_002_REG()   //<! Phase W - on schematic is PHASE_OUT_C
	#define SRMCATOD_I_DIAGN_ENGINE             SR_AD_ENGINE_0
#else
	#define SRMCATOD_UNIT_1
    #define SRMCATOD_I1_DATA_REG()              SRMCATOD_AN_102_REG()   //<! Phase U - on schematic is PHASE_OUT_A
    #define SRMCATOD_I2_DATA_REG()              SRMCATOD_AN_100_REG()   //<! Phase V - on schematic is PHASE_OUT_B
    #define SRMCATOD_I3_DATA_REG()              SRMCATOD_AN_101_REG()   //<! Phase W - on schematic is PHASE_OUT_C
	#define SRMCATOD_I_DIAGN_ENGINE             SR_AD_ENGINE_1
#endif


#if (SRMCATOD_I_UNIT == SRMCATOD_DCBUS_UNIT)
	#define SRMCATOD_DCBUS_CHANNEL			3
	#if (SRMCATOD_I_UNIT == 0)
		#define SRMCATOD_HVDC_BUS_DATA_REG()        SRMCATOD_AN_003_REG()   //!< DC Bus - on schematic is BUS_VOLT
	#else
		#define SRMCATOD_HVDC_BUS_DATA_REG()        SRMCATOD_AN_103_REG()   //!< DC Bus - on schematic is BUS_VOLT
	#endif
#else
	#define SRMCATOD_USE_TWO_MODULES

	#if (SRMCATOD_DCBUS_UNIT == 0)
		#define SRMCATOD_UNIT_0
		#define SRMCATOD_DCBUS_CHANNEL			0						//offset respect to P40 -- AN000
		#define SRMCATOD_HVDC_BUS_DATA_REG() 	SRMCATOD_AN_000_REG()	//<! DC Bus voltage  -- RV1-ADC on starter kit evaluation board
		#define SRMCATOD_DCBUS_DIAGN_ENGINE     SR_AD_ENGINE_0
	#else
		#define SRMCATOD_UNIT_1
		#define SRMCATOD_DCBUS_CHANNEL			0						//offset respect to P40 -- AN000
		#define SRMCATOD_HVDC_BUS_DATA_REG() 	SRMCATOD_AN_100_REG()	//<! DC Bus voltage  -- RV1-ADC on starter kit evaluation board
		#define SRMCATOD_DCBUS_DIAGN_ENGINE     SR_AD_ENGINE_1
	#endif
#endif



    //--- additional defines for third current reconstruction strategy
    // reading
    #define SRMCATOD_I2_DATA_REG_REC1()         SRMCATOD_I2_DATA_REG()
    #define SRMCATOD_I3_DATA_REG_REC1()         SRMCATOD_I3_DATA_REG()
    #define SRMCATOD_I1_DATA_REG_REC2()         SRMCATOD_I1_DATA_REG()
    #define SRMCATOD_I3_DATA_REG_REC2()         SRMCATOD_I3_DATA_REG()
    #define SRMCATOD_I1_DATA_REG_REC3()         SRMCATOD_I1_DATA_REG()
    #define SRMCATOD_I2_DATA_REG_REC3()         SRMCATOD_I2_DATA_REG()

    //configuring
    #define SRMCATOD_I2_ADC_CONF_REC1()
    #define SRMCATOD_I3_ADC_CONF_REC1()
    #define SRMCATOD_I1_ADC_CONF_REC2()
    #define SRMCATOD_I3_ADC_CONF_REC2()
    #define SRMCATOD_I1_ADC_CONF_REC3()
    #define SRMCATOD_I2_ADC_CONF_REC3()
    //default
    #define SRMCATOD_I1_ADC_CONF_DEF()
    #define SRMCATOD_I2_ADC_CONF_DEF()
    #define SRMCATOD_I3_ADC_CONF_DEF()
    #define SRMCATOD_DCBUS_ADC_CONF_DEF()
#endif



#define SRMCATOD_EOC_ISR_HANDLER()          SRMotorSafetyMgr__MCPwmHandler();



/* Enable/Disable programmable gain
 * ================================
 * Options:
 * 1: enable
 * 0: disable
 * */
#define PGxxxEN_PRM          1

/* Selection of programmable gain
 * ================================
 * Options:
 * 1: programmable gain amplifier used
 * 0: programmable gain amplifier bypassed
 * */
#define PGxxxSEL_PRM         1


/* Gain selection options
 * ======================
 *The relationship between each setting and the gain is as
 *follows:
 *b3 b0
 *0 0 0 0: × 2.000
 *0 0 0 1: × 2.500
 *0 1 0 0: × 3.077
 *0 1 1 0: × 3.636
 *0 1 1 1: × 4.000
 *1 0 0 0: × 4.444
 *Settings other than above are prohibited.
 * */
#define PGxxxGAIN_PRM        1

//=====================================================================================================================
//-------------------------------------- PUBLIC (Function Prototypes) -------------------------------------------------
//=====================================================================================================================
#endif // SRMCATOD_PRM_H_
