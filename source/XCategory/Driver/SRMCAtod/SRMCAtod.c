/**
 *  @defgroup   CLASS_B
 *  @file       SRMCAtod.c
 *  @brief      This module treats analog conversions for motor control.
 *
 *  @details    Analog conversions are triggered by MTU4 timer event in order minimize ringing noise.
 *              Trigger for all 3 currents and DC bus voltage occur at the same time
 *              S12AD1 is used for motor control analog signals.
 *
 *---------------------------------------------------------------------------------------------------------------------
 *------------------- Copyright 2012.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL ---------------------
 *---------------------------------------------------------------------------------------------------------------------
 */

//-------------------------------------- Include Files ----------------------------------------------------------------
#include "SRMCAtod.h"
#include "SRMicro.h"
#include "SRData.h"
#include "SRException.h"

//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------

//-------------------------------------- Safety Relevant Variables ----------------------------------------------------
static SRMCATOD_DIAG_STATE_TYPE SR_State;
static SRMCATOD_DIAG_ERROR_TYPE SR_Fault_Holder;
static sint16 SR_Threshold;

static SRMCATOD_DIAG_STATE_TYPE NSR_State;
static SRMCATOD_DIAG_ERROR_TYPE NSR_Fault_Holder;
static sint16 NSR_Threshold;

#if(1)
// CHECK Macro defs
//lint -emacro( 928, SR_MCATOD_CHECK_STATE )
#define SR_MCATOD_CHECK_STATE()                         SRData__CheckByte((uint8 *)&SR_State, (uint8 *)&NSR_State)
//lint -emacro( 928, SR_MCATOD_CHECK_FAULT_HOLDER )
#define SR_MCATOD_CHECK_FAULT_HOLDER()                  SRData__CheckByte((uint8 *)&SR_Fault_Holder, (uint8 *)&NSR_Fault_Holder)
//lint -emacro( 929, SR_MCATOD_CHECK_THRESHOLD )
#define SR_MCATOD_CHECK_THRESHOLD()                     SRData__CheckShort((uint16 *)&SR_Threshold, (uint16 *)&NSR_Threshold)


// UPDATE Macro defs
//lint -emacro( 928, SR_MCATOD_UPDATE_STATE )
#define SR_MCATOD_UPDATE_STATE(value)                   SRData__UpdateByte((uint8 *)&SR_State, (uint8 *)&NSR_State, (uint8)(value))
//lint -emacro( 928, SR_MCATOD_UPDATE_FAULT_HOLDER )
#define SR_MCATOD_UPDATE_FAULT_HOLDER(value)            SRData__UpdateByte((uint8 *)&SR_Fault_Holder, (uint8 *)&NSR_Fault_Holder, (uint8)(value))
//lint -emacro( 929, SR_MCATOD_UPDATE_THRESHOLD )
#define SR_MCATOD_UPDATE_THRESHOLD(value)               SRData__UpdateShort((uint16 *)&SR_Threshold, (uint16 *)&NSR_Threshold, (uint16)(value))


#else
// CHECK Macro defs
#define SR_MCATOD_CHECK_STATE()                         SRDATA_OK
#define SR_MCATOD_CHECK_FAULT_HOLDER()                  SRDATA_OK
#define SR_MCATOD_CHECK_THRESHOLD()                     SRDATA_OK

// UPDATE Macro defs
#define SR_MCATOD_UPDATE_STATE(value)                   SR_State = (value)
#define SR_MCATOD_UPDATE_FAULT_HOLDER(value)            SR_Fault_Holder = (value)
#define SR_MCATOD_UPDATE_THRESHOLD(value)               SR_Threshold = (value)

#endif

//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
#ifdef SRMCATOD_UNIT_1
static void SRInitializeS12AD1(void);
#endif
#ifdef SRMCATOD_UNIT_0
static void SRInitializeS12AD(void);
#endif
static void SREnableSelfDiagMode(SRMCATOD_CONVERTER_TYPE engine, SRMCATOD_DIAG_CONFIG_TYPE mode);
static SRMCATOD_DIAG_ERROR_TYPE IsConverterSafe(SRMCATOD_CONVERTER_TYPE engine, signed short int thresold);

//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================
//---------------------------------------------------------------------------------------------------------------------

/**
 * It Initializes the module MCAtod peripheral and its variables. All 12 bits channels are converted when MTU4 TADCORB
 * register matches with TCNT.
 */
void SRMCAtod__Initialize(void)
{
	DISABLE_INTERRUPTS();                           // Disables interruptions while configuring
    //***************************************************************************************************************
    // Disable Lock
    //***************************************************************************************************************
    SYSTEM.PRCR.WORD = 0xA502;

#ifdef SRMCATOD_UNIT_0
    SRInitializeS12AD();
#endif


#ifdef SRMCATOD_UNIT_1
    SRInitializeS12AD1();                           // Configures AD simultaneous scan mode w/ MTU trigger for 4 channels
#endif

    //***************************************************************************************************************
    // Lock the registers
    //***************************************************************************************************************
    SYSTEM.PRCR.WORD = 0xA500;


    // Initialize the Safety Relevant variables
    SR_MCATOD_UPDATE_STATE(SR_MCATOD_WAITING_TO_CHECK);
    SR_MCATOD_UPDATE_THRESHOLD(0);
    SR_MCATOD_UPDATE_FAULT_HOLDER(SR_MCATOD_ERROR_TEST_NOT_PERFORMED);

    ENABLE_INTERRUPTS();                            // Enables back interruptions
}


/**
 * End of S12AD1 conversion,
 */
INTERRUPT_DIRECTIVE void SRMCAtod__ISR(void)
{
#ifdef SRMCATOD_USE_TWO_MODULES
	#if (SRMCATOD_I_UNIT == 0)
	while(S12AD1.ADCSR.BIT.ADST == TRUE); // waiting for ADC1 end-of-scan before entering the interrupt service routine
	#else
	while(S12AD.ADCSR.BIT.ADST == TRUE);  // waiting for ADC0 end-of-scan before entering the interrupt service routine
	#endif
#endif
	SRMCATOD_EOC_ISR_HANDLER();						// Handler call
}


/**
 * This function is a handler used to check 12 bits AD registers and converters status.
 * May be used to test stuck at register failure and conversion errors. Checks all converters with all possible fixed values.
 * this handler has no time dependency, may be used on handlers at 16KHz, 250us, 1ms 5ms or 25ms.
 * Use functions to start tests and get feedbacks
 */
void SRMCAtod__DiagnosticHandler(void)
{
    uint8 temp;

    SR_MCATOD_CHECK_STATE();
    SR_MCATOD_CHECK_FAULT_HOLDER();
    SR_MCATOD_CHECK_THRESHOLD();

    switch (SR_State)                                       // State machine triggered externally
    {
        case SR_MCATOD_WAITING_TO_CHECK:                    // Waits until a verification is requested

            break;

        case SR_MCATOD_START_EVAL:                          // Configures peripheral converters to test in respect to internal voltage reference

            SREnableSelfDiagMode(SRMCATOD_I_DIAGN_ENGINE, SR_MCATOD_SELF_TEST_VREFH0_SCALE_0);
#ifdef SRMCATOD_USE_TWO_MODULES
            SREnableSelfDiagMode(SRMCATOD_DCBUS_DIAGN_ENGINE ,SR_MCATOD_SELF_TEST_VREFH0_SCALE_0);
#endif
            SR_MCATOD_UPDATE_FAULT_HOLDER(SR_MCATOD_ERROR_TEST_NOT_PERFORMED);
                                                            // Initializes feedback to update test is not finished
            SR_MCATOD_UPDATE_STATE(SR_MCATOD_CHECK_STUCK_AT_1);
                                                            // Gets to next state to get feedbacks from this test
            break;

        case SR_MCATOD_CHECK_STUCK_AT_1:                    // Checks if all bits are null above certain threshold

            SREnableSelfDiagMode(SRMCATOD_I_DIAGN_ENGINE, SR_MCATOD_SELF_TEST_DISABLED);
                                                            // Disables self diagnostic
#ifdef SRMCATOD_USE_TWO_MODULES
            SREnableSelfDiagMode(SRMCATOD_DCBUS_DIAGN_ENGINE, SR_MCATOD_SELF_TEST_DISABLED);
#endif
            temp = (uint8) IsConverterSafe(SRMCATOD_I_DIAGN_ENGINE, SR_Threshold);
            SR_MCATOD_UPDATE_FAULT_HOLDER(temp);            // Gets converter status


            if(SR_Fault_Holder == SR_MCATOD_ERROR_PERIPHERAL_SAFE)
            {                                               // If this feedback is also safe, checks in respect to next internal voltage level
#ifdef SRMCATOD_USE_TWO_MODULES
                temp = (uint8) IsConverterSafe(SRMCATOD_DCBUS_DIAGN_ENGINE, SR_Threshold);
                SR_MCATOD_UPDATE_FAULT_HOLDER(temp);            // Gets converter status
                if(SR_Fault_Holder == SR_MCATOD_ERROR_PERIPHERAL_SAFE)
                {                                               // If this feedback is also safe, checks in respect to next internal voltage level
                	SREnableSelfDiagMode(SRMCATOD_DCBUS_DIAGN_ENGINE, SR_MCATOD_SELF_TEST_VREFH0_SCALE_1);
#endif
            	SREnableSelfDiagMode(SRMCATOD_I_DIAGN_ENGINE, SR_MCATOD_SELF_TEST_VREFH0_SCALE_1);
            												// Configures peripheral converters to test in respect to internal voltage reference
                SR_MCATOD_UPDATE_STATE(SR_MCATOD_CHECK_STUCK_AT_0);
                                                            // Gets to next test state since this was successfully tested

#ifdef SRMCATOD_USE_TWO_MODULES
                }
                else
                {
                	SR_MCATOD_UPDATE_STATE(SR_MCATOD_FEEDBACK_UPDATED);
                }
#endif

            }
            else                                            // Any type of error moves directly to feedback update to publish status
            {
                SR_MCATOD_UPDATE_STATE(SR_MCATOD_FEEDBACK_UPDATED);
            }

            break;

        case SR_MCATOD_CHECK_STUCK_AT_0:                    // Checks if all bits are set under certain threshold

            SREnableSelfDiagMode(SRMCATOD_I_DIAGN_ENGINE, SR_MCATOD_SELF_TEST_DISABLED);
                                                            // Disables self diagnostic
#ifdef SRMCATOD_USE_TWO_MODULES
            SREnableSelfDiagMode(SRMCATOD_DCBUS_DIAGN_ENGINE, SR_MCATOD_SELF_TEST_DISABLED);
#endif

            temp = (uint8) IsConverterSafe(SRMCATOD_I_DIAGN_ENGINE, SR_Threshold);
            SR_MCATOD_UPDATE_FAULT_HOLDER(temp);            // Gets converter status

            if(SR_Fault_Holder == SR_MCATOD_ERROR_PERIPHERAL_SAFE)
            {                                               // If this feedback is also safe, checks in respect to next internal voltage level
#ifdef SRMCATOD_USE_TWO_MODULES
                temp = (uint8) IsConverterSafe(SRMCATOD_DCBUS_DIAGN_ENGINE, SR_Threshold);
                SR_MCATOD_UPDATE_FAULT_HOLDER(temp);            // Gets converter status
                if(SR_Fault_Holder == SR_MCATOD_ERROR_PERIPHERAL_SAFE)
                {                                               // If this feedback is also safe, checks in respect to next internal voltage level
                	SREnableSelfDiagMode(SRMCATOD_DCBUS_DIAGN_ENGINE, SR_MCATOD_SELF_TEST_VREFH0_SCALE_0_5);
#endif

                SREnableSelfDiagMode(SRMCATOD_I_DIAGN_ENGINE, SR_MCATOD_SELF_TEST_VREFH0_SCALE_0_5);
                                                            // Configures peripheral converters to test in respect to internal voltage reference
                SR_MCATOD_UPDATE_STATE(SR_MCATOD_CHECK_CONVERTER_ERROR);

#ifdef SRMCATOD_USE_TWO_MODULES
                }
                else
                {
                	SR_MCATOD_UPDATE_STATE(SR_MCATOD_FEEDBACK_UPDATED);
                }
#endif
            }                                               // Gets to next test state since this was successfully tested

            else                                            // Any type of error moves directly to feedback update to publish status
            {
                SR_MCATOD_UPDATE_STATE(SR_MCATOD_FEEDBACK_UPDATED);
            }

            break;

        case SR_MCATOD_CHECK_CONVERTER_ERROR:               // Checks if converter values are good under certain threshold

            SREnableSelfDiagMode(SRMCATOD_I_DIAGN_ENGINE, SR_MCATOD_SELF_TEST_DISABLED);
                                                            // Disables self diagnostic
#ifdef SRMCATOD_USE_TWO_MODULES
            SREnableSelfDiagMode(SRMCATOD_DCBUS_DIAGN_ENGINE, SR_MCATOD_SELF_TEST_DISABLED);
#endif

            temp = (uint8) IsConverterSafe(SRMCATOD_I_DIAGN_ENGINE, SR_Threshold);
            SR_MCATOD_UPDATE_FAULT_HOLDER(temp);            // Gets converter status

#ifdef SRMCATOD_USE_TWO_MODULES
			if (SR_Fault_Holder == SR_MCATOD_ERROR_PERIPHERAL_SAFE)	// If previous converter feedback is SAFE, checks next converter
			{
                temp = (uint8)  IsConverterSafe(SRMCATOD_DCBUS_DIAGN_ENGINE, SR_Threshold);
                SR_MCATOD_UPDATE_FAULT_HOLDER(temp);    // Gets converter status
			}
#endif

            SR_MCATOD_UPDATE_STATE(SR_MCATOD_FEEDBACK_UPDATED);
                                                            // Gets converter feedback and update for publishing

            break;

        case SR_MCATOD_FEEDBACK_UPDATED:                    // Stays here until upper level application gets feedback

            break;

        default:                                    // default state returns to wait command to check
            SREnableSelfDiagMode(SRMCATOD_I_DIAGN_ENGINE, SR_MCATOD_SELF_TEST_DISABLED);
                                                    // Disables self diagnostic
#ifdef SRMCATOD_USE_TWO_MODULES
            SREnableSelfDiagMode(SRMCATOD_DCBUS_DIAGN_ENGINE, SR_MCATOD_SELF_TEST_DISABLED);
#endif

            SR_MCATOD_UPDATE_STATE(SR_MCATOD_WAITING_TO_CHECK);
            break;
    }

}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Enable AtoD Diagnostic features.
 *
 *  @details    This function is a handler used to start checking 12 bits AD registers and converters status.
 *              Only restarts if feedback was updated or it's waiting for a check request.
 *
 *  @param      commanded_threshold Threshold used for the correct level detection
 *
 */
void SRMCAtod__EnableDiagnostic(signed short int commanded_threshold)
{
    SR_MCATOD_CHECK_STATE();
    SR_MCATOD_CHECK_THRESHOLD();

	if ((SR_State == SR_MCATOD_WAITING_TO_CHECK)||(SR_State == SR_MCATOD_FEEDBACK_UPDATED))
	{
		SR_MCATOD_UPDATE_THRESHOLD(commanded_threshold);           // Defines new threshold for this verification
	    SR_MCATOD_UPDATE_STATE(SR_MCATOD_START_EVAL);              // Gets to next state to get feedbacks from this test
	}
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      Get diagnostic status.
 *
 *  @details    This function gets converters status.
 *
 *  @return     Returns if all converters tests result: TEST_NOT_PERFORMED, TEST_NOT_INITIALIZED, REGISTER_BIT_STUCK_AT_0,
 *              REGISTER_BIT_STUCK_AT_1, CONVERTER_ERROR or PERIPHERAL_SAFE
 */
SRMCATOD_DIAG_ERROR_TYPE SRMCAtod__GetDiagnosticFeedback(void)
{
    SRMCATOD_DIAG_ERROR_TYPE current_status;
    uint32 temp;

    SR_MCATOD_CHECK_STATE();
    SR_MCATOD_CHECK_FAULT_HOLDER();

    if (SR_State == SR_MCATOD_FEEDBACK_UPDATED)                                 // Checks if test is concluded
    {
        temp  = SR_Fault_Holder;

        if((temp == SR_MCATOD_ERROR_REGISTER_BIT_STUCK_AT_0) ||
           (temp == SR_MCATOD_ERROR_REGISTER_BIT_STUCK_AT_1) ||
           (temp == SR_MCATOD_ERROR_CONVERTER_ERROR) )
        {
            current_status = SR_MCATOD_ERROR_PERIPHERAL_NOT_SAFE;
        }
        else
        {
            current_status = SR_Fault_Holder;
        }

        SR_MCATOD_UPDATE_FAULT_HOLDER(SR_MCATOD_ERROR_TEST_NOT_INITIALIZED);    // Returns test feedback and reinitializes for next test waiting to be initialized

    }
    else if (SR_State == SR_MCATOD_WAITING_TO_CHECK)                            // In case test was never performed
    {
        current_status = SR_MCATOD_ERROR_TEST_NOT_INITIALIZED;                  // Returns it's waiting to be initialized
    }
    else                                                                        // In case test is still on going
    {
        current_status = SR_MCATOD_ERROR_TEST_NOT_PERFORMED;                    // Returns test not performed yet
    }
    return (current_status);                                                    // Returns status
}


//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================

#ifdef SRMCATOD_UNIT_1
/**
 * This function configures AD engine 1 to sample and convert ADC channels when MTU4 TADCORB register matches with TCNT.
 * End of conversion interruption may be enabled according to prm configuration.
 * */
static void SRInitializeS12AD1(void)
{
	uint8 * set_asel;

//------------------------------  S12AD1 Configuration ------------------------------
	// RX66T A/D converter initialization (according to flowchart 38.9)
    //[1] Release the A/D converter from the module-stop state
    MSTP_S12AD1 = 0;                                                // Removes 12bit ADC from stop mode in order to access registers


    //[2] Set the scanning mode. A/D Control Register (ADCSR) Setting
    S12AD1.ADCSR.WORD = 0x00;                                       // Initializes register since AD start bit is not used
    S12AD1.ADCSR.BIT.ADCS = 1;                                      // Group scan mode selected


	//[3] Select the trigger to start conversion
    S12AD1.ADSTRGR.BIT.TRSA = 0x0A;                                 // MTU4 Match between TADCORB and TCNT (0x0A) triggers start
                                                                    // This is triggered by MCPwm in down counting mode (see MTU4.TADCR)

#if (SRMCATOD_I_UNIT == 1)
	//[4] Set the ASEL bits corresponding to pins to be used as	analog input pins to 1
	MPC.P44PFS.BIT.ASEL = 1;	//AN100
	MPC.P45PFS.BIT.ASEL = 1;	//AN101
	MPC.P46PFS.BIT.ASEL = 1;	//AN102
#endif


#if (SRMCATOD_DCBUS_UNIT == 1)
	set_asel = (uint8 *) &(MPC.P44PFS);                         //P4n Pin Function Select Register (P4nPFS) - P44 -- P47
	set_asel[SRMCATOD_DCBUS_CHANNEL] |= 0x80;
#endif



	//[5] Set the disconnection detector
	// At reset it is disabled --> not modified

	//[6] Set the number of cycles for the sampling interval
    S12AD1.ADSSTR3 = SR_MCATOD_SAMPLING_TIME;                       // This ensures minimum sampling time
    S12AD1.ADSHCR.BIT.SSTSH = SR_MCATOD_DEDICATED_SH_SAMPLING_TIME; // Sampling time for the dedicated S/H

	//[7] Select the channels to be used.
#if (SRMCATOD_I_UNIT == 1)
    S12AD1.ADANSA0.BIT.ANSA000 = 1;                                 //In group scan mode, this register selects group A channels.
    S12AD1.ADANSA0.BIT.ANSA001 = 1;                                 //In group scan mode, this register selects group A channels.
    S12AD1.ADANSA0.BIT.ANSA002 = 1;                                 //In group scan mode, this register selects group A channels.
	#ifndef SRMCATOD_USE_TWO_MODULES
    S12AD1.ADANSA0.BIT.ANSA003 = 1;                                 //In group scan mode, this register selects group A channels.  // not available on 64pin
	#endif
#else
#if (SRMCATOD_DCBUS_UNIT == 1)
	#if (SRMCATOD_DCBUS_CHANNEL == 0)
    S12AD1.ADANSA0.BIT.ANSA000 = 1;
	#elif (SRMCATOD_DCBUS_CHANNEL == 1)
    S12AD1.ADANSA0.BIT.ANSA001 = 1;
	#elif (SRMCATOD_DCBUS_CHANNEL == 2)
    S12AD1.ADANSA0.BIT.ANSA002 = 1;
	#elif (SRMCATOD_DCBUS_CHANNEL == 3)
    S12AD1.ADANSA0.BIT.ANSA003 = 1;
	#endif
#endif

#endif
    //[8] Set addition or average mode for the A/D-converted values if required.
    // Initial value after reset is disabled

    //[9] Set the order of channels for conversion --> we want to use channel-dedicated sample-and-hold circuits

#ifndef UC_RX24TX_H
    //[10] refer to section 38.3.2, Setting the Input Paths of AN100 to AN102
    // [10.1] Set PGAVLS to 1 (since pseudo-differential input is not used)
    SYSTEM.VOLSR.BIT.PGAVLS = 1;
#endif

#if (SRMCATOD_I_UNIT == 1)
    // [10.2] Select enabling or disabling of the channel-dedicated sample-and-hold circuits
    S12AD1.ADSHCR.BIT.SHANS = 7;                                    // Uses dedicated sample and hold circuit for AN100,AN101,AN102
#endif

#ifndef UC_RX24TX_H
    // [10.3] Select the method of input to the PGAs (--> single-ended)
    S12AD1.ADPGADCR0.BIT.P100DEN = 0;
    S12AD1.ADPGADCR0.BIT.P101DEN = 0;
    S12AD1.ADPGADCR0.BIT.P102DEN = 0;
#endif

    // [10.4] Set the gains of the PGAs. (ADPGAGS0 only since we use single-ended configuration)
#if (SRMCATOD_I_UNIT == 1)
    S12AD1.ADPGAGS0.BIT.P100GAIN = PGxxxGAIN_PRM;
    S12AD1.ADPGAGS0.BIT.P101GAIN = PGxxxGAIN_PRM;
    S12AD1.ADPGAGS0.BIT.P102GAIN = PGxxxGAIN_PRM;
#endif

    // [10.5] Set the PxCR[3:0] bits according to the functions to be used and the targets of measurement
#ifdef UC_RX24TX_H
    // PGA and S/H are on UNIT1 only
    S12AD1.ADPGACR.BIT.P100ENAMP = PGxxxEN_PRM;              // Enable programmable gain
    S12AD1.ADPGACR.BIT.P101ENAMP = PGxxxEN_PRM;              // Enable programmable gain
    S12AD1.ADPGACR.BIT.P102ENAMP = PGxxxEN_PRM;              // Enable programmable gain

    S12AD1.ADPGACR.BIT.P100SEL1 = PGxxxSEL_PRM;              // Programmable gain used
    S12AD1.ADPGACR.BIT.P101SEL1 = PGxxxSEL_PRM;              // Programmable gain used
    S12AD1.ADPGACR.BIT.P102SEL1 = PGxxxSEL_PRM;              // Programmable gain used
#else

#if (SRMCATOD_I_UNIT == 1)
    S12AD1.ADPGACR.BIT.P100CR = PG_EN_PATH_PRM;
    S12AD1.ADPGACR.BIT.P101CR = PG_EN_PATH_PRM;
    S12AD1.ADPGACR.BIT.P102CR = PG_EN_PATH_PRM;
#else
	#if (SRMCATOD_DCBUS_UNIT == 1)
		#if (SRMCATOD_DCBUS_CHANNEL == 0)
    	S12AD1.ADPGACR.BIT.P100CR = PG_DIS_PATH_PRM;
		#elif (SRMCATOD_DCBUS_CHANNEL == 1)
        S12AD1.ADPGACR.BIT.P101CR = PG_DIS_PATH_PRM;
		#elif (SRMCATOD_DCBUS_CHANNEL == 2)
        S12AD1.ADPGACR.BIT.P102CR = PG_DIS_PATH_PRM;
		#endif
	#endif
#endif

#endif
    // [10.6] Wait for stabilization of the PGA


    // [11] Set the self-diagnosis function
    //A/D Control Extended Register (ADCER) Setting
    S12AD1.ADCER.WORD = 0x0000;                                     // Initializes register
    S12AD1.ADCER.BIT.ACE = 0;                                       // Disables automatic register clearing after reading
    S12AD1.ADCER.BIT.DIAGM = 0;                                     // A/D self diagnostics is not performed
    S12AD1.ADCER.BIT.ADRFMT = 0;                                    // Right alignment register format

    // [12] Set the event output  (not used)


    // [13] Set the scan end interrupt.
    //A/D Control Register (ADCSR) Setting
    S12AD1.ADCSR.BIT.EXTRG = 0;                                     // A/D conversion is started by synchronous trigger.

#if (SRMCATOD_I_UNIT == 1)
    S12AD1.ADCSR.BIT.ADIE = 1;                                      // Enables S12AD1 interrupt on conversion complete
#endif
    // [14] Set the window comparison function (not used).

    // [15] Enable the start of conversion by the trigger
    S12AD1.ADCSR.BIT.TRGE = 1;                                      // Enables A/D conversion to be started by synchronous or asynchronous trigger.

#if (SRMCATOD_I_UNIT == 1)
    IPR(S12AD1,S12ADI1) = SR_MCATOD_IRQ_LEVEL_S12AD;                // Sets interrupt priority levels (0..15 , 0:disabled, 15:highest)
    IEN(S12AD1,S12ADI1) = 1;                                        // Enables interrupt S12AD1
#endif
}
#endif

#ifdef SRMCATOD_UNIT_0
/**
 * This function configures AD engine 0 to sample and convert ADC channels when MTU4 TADCORB register matches with TCNT.
 * End of conversion interruption may be enabled according to prm configuration.
 * */
static void SRInitializeS12AD(void)
{
	uint8 * set_asel;

//------------------------------  S12AD1 Configuration ------------------------------
	// RX66T A/D converter initialization (according to flowchart 38.9)
    //[1] Release the A/D converter from the module-stop state
    MSTP_S12AD = 0;                                                // Removes 12bit ADC from stop mode in order to access registers


    //[2] Set the scanning mode. A/D Control Register (ADCSR) Setting
    S12AD.ADCSR.WORD = 0x00;                                       // Initializes register since AD start bit is not used
    S12AD.ADCSR.BIT.ADCS = 1;                                      // Group scan mode selected


	//[3] Select the trigger to start conversion
    S12AD.ADSTRGR.BIT.TRSA = 0x0A;                                 // MTU4 Match between TADCORB and TCNT (0x0A) triggers start
                                                                    // This is triggered by MCPwm in down counting mode (see MTU4.TADCR)

#if (SRMCATOD_I_UNIT == 0)
	//[4] Set the ASEL bits corresponding to pins to be used as	analog input pins to 1
	MPC.P40PFS.BIT.ASEL = 1;	//AN000
	MPC.P41PFS.BIT.ASEL = 1;	//AN001
	MPC.P42PFS.BIT.ASEL = 1;	//AN002
#endif


#if (SRMCATOD_DCBUS_UNIT == 0)
	set_asel = (uint8 *) &(MPC.P40PFS);                         //P4n Pin Function Select Register (P4nPFS) - P40 -- P43
	set_asel[SRMCATOD_DCBUS_CHANNEL] |= 0x80;
#endif



	//[5] Set the disconnection detector
	// At reset it is disabled --> not modified

	//[6] Set the number of cycles for the sampling interval
    S12AD.ADSSTR3 = SR_MCATOD_SAMPLING_TIME;                        // This ensures minimum sampling time
    S12AD.ADSHCR.BIT.SSTSH = SR_MCATOD_DEDICATED_SH_SAMPLING_TIME;  // Sampling time for the dedicated S/H

	//[7] Select the channels to be used.
#if (SRMCATOD_I_UNIT == 0)
    S12AD.ADANSA0.BIT.ANSA000 = 1;                                 //In group scan mode, this register selects group A channels.
    S12AD.ADANSA0.BIT.ANSA001 = 1;                                 //In group scan mode, this register selects group A channels.
    S12AD.ADANSA0.BIT.ANSA002 = 1;                                 //In group scan mode, this register selects group A channels.
	#ifndef SRMCATOD_USE_TWO_MODULES
    S12AD.ADANSA0.BIT.ANSA003 = 1;                                 //In group scan mode, this register selects group A channels.  // not available on 64pin
	#endif
#else
#if (SRMCATOD_DCBUS_UNIT == 0)
	#if (SRMCATOD_DCBUS_CHANNEL == 0)
    S12AD.ADANSA0.BIT.ANSA000 = 1;
	#elif (SRMCATOD_DCBUS_CHANNEL == 1)
    S12AD.ADANSA0.BIT.ANSA001 = 1;
	#elif (SRMCATOD_DCBUS_CHANNEL == 2)
    S12AD.ADANSA0.BIT.ANSA002 = 1;
	#elif (SRMCATOD_DCBUS_CHANNEL == 3)
    S12AD.ADANSA0.BIT.ANSA003 = 1;
	#endif
#endif

#endif
    //[8] Set addition or average mode for the A/D-converted values if required.
    // Initial value after reset is disabled

    //[9] Set the order of channels for conversion --> we want to use channel-dedicated sample-and-hold circuits

#ifndef UC_RX24TX_H
    //[10] refer to section 38.3.2, Setting the Input Paths of AN100 to AN102
    // [10.1] Set PGAVLS to 1 (since pseudo-differential input is not used)
    SYSTEM.VOLSR.BIT.PGAVLS = 1;
#endif

#if (SRMCATOD_I_UNIT == 0)
    // [10.2] Select enabling or disabling of the channel-dedicated sample-and-hold circuits
    S12AD.ADSHCR.BIT.SHANS = 7;                                    // Uses dedicated sample and hold circuit for AN100,AN101,AN102
#endif

#ifndef UC_RX24TX_H
    // [10.3] Select the method of input to the PGAs (--> single-ended)
    S12AD.ADPGADCR0.BIT.P000DEN = 0;
    S12AD.ADPGADCR0.BIT.P001DEN = 0;
    S12AD.ADPGADCR0.BIT.P002DEN = 0;
#endif

    // [10.4] Set the gains of the PGAs. (ADPGAGS0 only since we use single-ended configuration)
#if (SRMCATOD_I_UNIT == 0)
    S12AD.ADPGAGS0.BIT.P000GAIN = PGxxxGAIN_PRM;
    S12AD.ADPGAGS0.BIT.P001GAIN = PGxxxGAIN_PRM;
    S12AD.ADPGAGS0.BIT.P002GAIN = PGxxxGAIN_PRM;
#endif

    // [10.5] Set the PxCR[3:0] bits according to the functions to be used and the targets of measurement
#ifdef UC_RX24TX_H
    // PGA and S/H are on UNIT1 only
    S12AD.ADPGACR.BIT.P000ENAMP = PGxxxEN_PRM;              // Enable programmable gain
    S12AD.ADPGACR.BIT.P001ENAMP = PGxxxEN_PRM;              // Enable programmable gain
    S12AD.ADPGACR.BIT.P002ENAMP = PGxxxEN_PRM;              // Enable programmable gain

    S12AD.ADPGACR.BIT.P000SEL1 = PGxxxSEL_PRM;              // Programmable gain used
    S12AD.ADPGACR.BIT.P001SEL1 = PGxxxSEL_PRM;              // Programmable gain used
    S12AD.ADPGACR.BIT.P002SEL1 = PGxxxSEL_PRM;              // Programmable gain used
#else

#if (SRMCATOD_I_UNIT == 0)
    S12AD.ADPGACR.BIT.P000CR = PG_EN_PATH_PRM;
    S12AD.ADPGACR.BIT.P001CR = PG_EN_PATH_PRM;
    S12AD.ADPGACR.BIT.P002CR = PG_EN_PATH_PRM;
#else
	#if (SRMCATOD_DCBUS_UNIT == 0)
		#if (SRMCATOD_DCBUS_CHANNEL == 0)
    	S12AD.ADPGACR.BIT.P000CR = PG_DIS_PATH_PRM;
		#elif (SRMCATOD_DCBUS_CHANNEL == 1)
        S12AD.ADPGACR.BIT.P001CR = PG_DIS_PATH_PRM;
		#elif (SRMCATOD_DCBUS_CHANNEL == 2)
        S12AD.ADPGACR.BIT.P002CR = PG_DIS_PATH_PRM;
		#endif
	#endif
#endif

#endif
    // [10.6] Wait for stabilization of the PGA


    // [11] Set the self-diagnosis function
    //A/D Control Extended Register (ADCER) Setting
    S12AD.ADCER.WORD = 0x0000;                                     // Initializes register
    S12AD.ADCER.BIT.ACE = 0;                                       // Disables automatic register clearing after reading
    S12AD.ADCER.BIT.DIAGM = 0;                                     // A/D self diagnostics is not performed
    S12AD.ADCER.BIT.ADRFMT = 0;                                    // Right alignment register format

    // [12] Set the event output  (not used)


    // [13] Set the scan end interrupt.
    //A/D Control Register (ADCSR) Setting
    S12AD.ADCSR.BIT.EXTRG = 0;                                     // A/D conversion is started by synchronous trigger.

#if (SRMCATOD_I_UNIT == 0)
    S12AD.ADCSR.BIT.ADIE = 1;                                      // Enables S12AD1 interrupt on conversion complete
#endif
    // [14] Set the window comparison function (not used).

    // [15] Enable the start of conversion by the trigger
    S12AD.ADCSR.BIT.TRGE = 1;                                      // Enables A/D conversion to be started by synchronous or asynchronous trigger.

#if (SRMCATOD_I_UNIT == 0)
    IPR(S12AD,S12ADI) = SR_MCATOD_IRQ_LEVEL_S12AD;                // Sets interrupt priority levels (0..15 , 0:disabled, 15:highest)
    IEN(S12AD,S12ADI) = 1;                                        // Enables interrupt S12AD1
#endif
}
#endif

/**
 * This function is used to enable/disable self check hardware for converter and register integrity.
 * Drives to VREFH0, (VREFH0 x 1/2) and (VREFH0 x 0)
 *
 *  @param[in]  engine Defines which converter will be configured: AD_ENGINE_0 or AD_ENGINE_1
 * @param mode defines configuration mode:
 * SELF_TEST_DISABLED,SELF_TEST_VREFH0_SCALE_0,SELF_TEST_VREFH0_SCALE_0_5,SELF_TEST_VREFH0_SCALE_1, AUTOMATED_SELF_TEST
 */
static void SREnableSelfDiagMode(SRMCATOD_CONVERTER_TYPE engine, SRMCATOD_DIAG_CONFIG_TYPE mode)
{
	if (engine == SR_AD_ENGINE_0)
	{
		switch (mode)                               // Mode for self check
		{
			case SR_MCATOD_SELF_TEST_DISABLED:
				while (S12AD.ADCSR.BIT.ADST);      // ADCER should not be changed while conversion has already started
				S12AD.ADCER.BIT.DIAGM = 0;         // A/D self diagnostics is not performed
				break;

			case SR_MCATOD_SELF_TEST_VREFH0_SCALE_0:
				while (S12AD.ADCSR.BIT.ADST);      // ADCER should not be changed while conversion has already started
				S12AD.ADCER.WORD = 0x0d00;         // Self diagnostic fixed voltage VREFH0 x 0
													// DIAGVAL = 1 Diagnostic voltage VREFH0 x 0
													// DIAGLD = 1 Diagnostic voltage fixed to DIAGVAL selection
													// DIAGM = 1 A/D self diagnostics is performed
				break;

			case SR_MCATOD_SELF_TEST_VREFH0_SCALE_0_5:
				while (S12AD.ADCSR.BIT.ADST);      // ADCER should not be changed while conversion has already started
				S12AD.ADCER.WORD = 0x0e00;         // Self diagnostic fixed voltage VREFH0 x 1/2
													// DIAGVAL = 2 Diagnostic voltage VREFH0 x 1/2
													// DIAGLD = 1 Diagnostic voltage fixed to DIAGVAL selection
													// DIAGM = 1 A/D self diagnostics is performed
				break;

			case SR_MCATOD_SELF_TEST_VREFH0_SCALE_1:
				while (S12AD.ADCSR.BIT.ADST);		// ADCER should not be changed while conversion has already started
				S12AD.ADCER.WORD = 0x0f00;  		// Self diagnostic fixed voltage VREFH0
													// DIAGVAL = 3 Diagnostic voltage VREFH0
													// DIAGLD = 1 Diagnostic voltage fixed to DIAGVAL selection
													// DIAGLD = 1 A/D self diagnostics is performed
				break;

			case SR_MCATOD_AUTOMATED_SELF_TEST:
				while (S12AD.ADCSR.BIT.ADST);		// ADCER should not be changed while conversion has already started
				S12AD.ADCER.WORD = 0x0b00;  		// Self diagnostic automatically rotates voltage
													// DIAGVAL = 3 Diagnostic voltage VREFH0
													// DIAGLD = 0 Diagnostic voltage automatically rotated
													// DIAGM = 1 A/D self diagnostics is performed
				break;

			default:                                // In case it's not properly defined
				while (S12AD.ADCSR.BIT.ADST);		// ADCER should not be changed while conversion has already started
				S12AD.ADCER.BIT.DIAGM = 0;  		// A/D self diagnostics is not performed
				break;
		}
	}
	else if (engine == SR_AD_ENGINE_1)
	{
		switch (mode)                               // Mode for self check
		{
			case SR_MCATOD_SELF_TEST_DISABLED:
				while (S12AD1.ADCSR.BIT.ADST);      // ADCER should not be changed while conversion has already started
				S12AD1.ADCER.BIT.DIAGM = 0;         // A/D self diagnostics is not performed
				break;

			case SR_MCATOD_SELF_TEST_VREFH0_SCALE_0:
				while (S12AD1.ADCSR.BIT.ADST);      // ADCER should not be changed while conversion has already started
				S12AD1.ADCER.WORD = 0x0d00;         // Self diagnostic fixed voltage VREFH0 x 0
													// DIAGVAL = 1 Diagnostic voltage VREFH0 x 0
													// DIAGLD = 1 Diagnostic voltage fixed to DIAGVAL selection
													// DIAGM = 1 A/D self diagnostics is performed
				break;

			case SR_MCATOD_SELF_TEST_VREFH0_SCALE_0_5:
				while (S12AD1.ADCSR.BIT.ADST);      // ADCER should not be changed while conversion has already started
				S12AD1.ADCER.WORD = 0x0e00;         // Self diagnostic fixed voltage VREFH0 x 1/2
													// DIAGVAL = 2 Diagnostic voltage VREFH0 x 1/2
													// DIAGLD = 1 Diagnostic voltage fixed to DIAGVAL selection
													// DIAGM = 1 A/D self diagnostics is performed
				break;

			case SR_MCATOD_SELF_TEST_VREFH0_SCALE_1:
				while (S12AD1.ADCSR.BIT.ADST);		// ADCER should not be changed while conversion has already started
				S12AD1.ADCER.WORD = 0x0f00;  		// Self diagnostic fixed voltage VREFH0
													// DIAGVAL = 3 Diagnostic voltage VREFH0
													// DIAGLD = 1 Diagnostic voltage fixed to DIAGVAL selection
													// DIAGLD = 1 A/D self diagnostics is performed
				break;

			case SR_MCATOD_AUTOMATED_SELF_TEST:
				while (S12AD1.ADCSR.BIT.ADST);		// ADCER should not be changed while conversion has already started
				S12AD1.ADCER.WORD = 0x0b00;  		// Self diagnostic automatically rotates voltage
													// DIAGVAL = 3 Diagnostic voltage VREFH0
													// DIAGLD = 0 Diagnostic voltage automatically rotated
													// DIAGM = 1 A/D self diagnostics is performed
				break;

			default:                                // In case it's not properly defined
				while (S12AD1.ADCSR.BIT.ADST);		// ADCER should not be changed while conversion has already started
				S12AD1.ADCER.BIT.DIAGM = 0;  		// A/D self diagnostics is not performed
				break;
		}
	}
}



/**
 * This function is used to check register and converter status.
 * May be used to test stuck at register failure and conversion errors.
 * @param  engine defines which engine will be tested
 * @param threshold allows adjustable error for 1/2 VREFH0 conversion
 * @return returns if peripheral test result TEST_NOT_PERFORMED, REGISTER_BIT_STUCK_AT_0,
 * REGISTER_BIT_STUCK_AT_1, CONVERTER_ERROR or PERIPHERAL_SAFE
 */
static SRMCATOD_DIAG_ERROR_TYPE IsConverterSafe(SRMCATOD_CONVERTER_TYPE engine, signed short int local_threshold)
{
    SRMCATOD_DIAG_ERROR_TYPE status;                // returns test result
    signed short int temp;                        	// Gets converted result for check
    SRMCATOD_DIAG_CONFIG_TYPE mode;                 // Gets test mode used for data (VREFH0 x 0, 1/2 or 1)

    signed short int adrd;
    signed short int adrfmt;

    if (engine == SR_AD_ENGINE_0)
    {
	#ifdef UC_RX24TX_H
		adrd = (sint16)(S12AD.ADRD);
	#else
		adrd = (sint16)(S12AD.ADRD.WORD);
	#endif
		adrfmt = S12AD.ADCER.BIT.ADRFMT;
    }
    else if (engine == SR_AD_ENGINE_1)
    {
	#ifdef UC_RX24TX_H
		adrd = (sint16)(S12AD1.ADRD);
	#else
		adrd = (sint16)(S12AD1.ADRD.WORD);
	#endif
		adrfmt = S12AD1.ADCER.BIT.ADRFMT;
    }

    mode = SR_MCATOD_SELF_TEST_DISABLED;	        // Initializes local variables
    temp = 0;


    if (adrfmt == 0)               					// Checks if right alignment was used
    {
        temp = (sint16)(adrd&0x3FFF);
        mode = (SRMCATOD_DIAG_CONFIG_TYPE)(((adrd)&(0xC000))>>14);
                                                    // Gets data and test mode
    }
    else                                            // Checks if left alignment was used
    {
        temp = (sint16)(((adrd)&(0xFFFC))>>2);
        mode = (SRMCATOD_DIAG_CONFIG_TYPE)(adrd&(0x3));
    }											    // Gets data and test mode

    switch (mode)                                   // Now it's all set for checking data according to test mode
    {
        case SR_MCATOD_SELF_TEST_DISABLED:          // If it wasn't tested
            status = SR_MCATOD_ERROR_TEST_NOT_PERFORMED;
                                                    // It's not possible to return peripheral is safe
            break;

        case SR_MCATOD_SELF_TEST_VREFH0_SCALE_0:    // If connected to minimum reference
            status = SR_MCATOD_ERROR_REGISTER_BIT_STUCK_AT_1;
                                                    // Possible fault is bit stuck at 1

            if (temp <= ((signed short int)(SR_MCATOD_MINIMUM_12BITS_AD_VALUE) + local_threshold))
            {                                       // Expected data on register is found
                status = SR_MCATOD_ERROR_PERIPHERAL_SAFE;
                                                    // Peripheral doesn't show this failure mode
            }
            break;

        case SR_MCATOD_SELF_TEST_VREFH0_SCALE_0_5:  // If connected to half maximum value
            status = SR_MCATOD_ERROR_CONVERTER_ERROR;
                                                    // Possible fault is erroneous conversion

            if ((temp >= ((signed short int)(SR_MCATOD_HALF_RANGE_12BITS_AD_VALUE) - local_threshold)) &&
                (temp <= ((signed short int)(SR_MCATOD_HALF_RANGE_12BITS_AD_VALUE) + local_threshold)))
            {                                       // Expected data on register is found
                status = SR_MCATOD_ERROR_PERIPHERAL_SAFE;
                                                    // Peripheral doesn't show this failure mode
            }
            break;

        case SR_MCATOD_SELF_TEST_VREFH0_SCALE_1:
                                                    // If connected to maximum value
            status = SR_MCATOD_ERROR_REGISTER_BIT_STUCK_AT_0;
                                                    // Possible fault is bit stuck at 0

            if (temp >= ((signed short int)(SR_MCATOD_MAXIMUM_12BITS_AD_VALUE) - local_threshold))
            {                                       // Expected data on register is found
                status = SR_MCATOD_ERROR_PERIPHERAL_SAFE;
                                                    // Peripheral doesn't show this failure mode
            }
            break;

        default:
            status = SR_MCATOD_ERROR_TEST_NOT_PERFORMED;
                                                    // It's not possible to return peripheral is safe
            break;
    }

    if (engine == SR_AD_ENGINE_0)
    {
    	while (S12AD.ADCSR.BIT.ADST);					// ADCER should not be changed while conversion has already started
    	S12AD.ADCER.BIT.DIAGM = 0;  					// A/D self diagnostics is not performed
    }
    else if (engine == SR_AD_ENGINE_1)
    {
    	while (S12AD1.ADCSR.BIT.ADST);					// ADCER should not be changed while conversion has already started
    	S12AD1.ADCER.BIT.DIAGM = 0;  					// A/D self diagnostics is not performed
    }

    return (status);                                // Returns status

}
