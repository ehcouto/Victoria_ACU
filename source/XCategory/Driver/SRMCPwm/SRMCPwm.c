/**
 *  @defgroup   CLASS_B
 *  @file       SRMCPwm.c
 *  @brief      Motor Control PWM driver
 *
 *  @details    Motor control PWM initializer, control functions, and ISR
 *
 *---------------------------------------------------------------------------------------------------------------------
 *------------------- Copyright 2012.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL ---------------------
 *---------------------------------------------------------------------------------------------------------------------
*/

//-------------------------------------- Include Files ----------------------------------------------------------------
#include "SRMCPwm.h"
#include "SRMicro.h"
#include "SRData.h"
#include "SRException.h"
#include "Comparator.h"

//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------

#ifndef SR_PWM_ENABLE_IRQ
    #define SR_PWM_ENABLE_IRQ                       0
#endif

#ifndef BUFFER_TRANSMIT_MTU4_TADCR_BF
	#define BUFFER_TRANSMIT_MTU4_TADCR_BF		    3	/* Transfers buffer at crest and trough */
#endif

// Configuration constants
#define MILLION         1000000.0f
#define BILLION         1000000000.0f

typedef enum
{
    PWM_MOTOR_DRIVER_IDLE,
    PWM_MOTOR_DRIVER_STARTED,
    PWM_MOTOR_DRIVER_DEVICES_OFF,
    PWM_MOTOR_DRIVER_ACTIVE,
    PWM_MOTOR_DRIVER_LOWERS_ON,
    PWM_MOTOR_DRIVER_UPPERS_ON
} PWM_DRIVE_STATE_TYPE;

static uint16 Dead_Time_Pwm_Counts_By_2;
static uint16 Duty_4_Lowers_On;
static uint16 MaxPwm;
static uint16 PwmFrequency;
static uint16 DeadTimeNanosec;
static uint16 NominalMaxPwm;


//-------------------------------------- Safety Relevant Variables ------------------------------------------------

// All variables declared in this module are considered critical (SR) and have one negated copy shadow (NSR).
// All variables are also declared as static, since its visibility must be blocked at compiling time.

static SRMCPWM_DIAG_STATE_TYPE SR_MCPwm_Diag_State;     //!< Contains the current state where the state machine is located and running specific tasks.
static uint32 SR_MCPwm_Zero_Timeout;                    //!< Contains time to wait when the overcurrent comparator is configured with the low threshold (SR_PWM_FAULT_0_CMP_LEV_TEST). Once the time is over, the peripheral fault state is read, and the active polarity is expected.
static uint32 SR_MCPwm_One_Timeout;                     //!< Contains time to wait when the overcurrent comparator is configured with the high, normal threshold (SR_PWM_FAULT_0_CMP_LEV). Once the time is over, the peripheral fault state is read, and the default polarity is expected.
static SRMCPWM_DIAG_ERROR_TYPE SR_MCPwm_Errors;         //!< At each state of the handler, the state machine searches for a failure in the hardware, once the fault is found, then a bit is set in this variable. The error are listed in bitwise method. The bit description is listed in the SRMCPWM_DIAG_ERROR_TYPE definition.
static uint32 SR_MCPwm_Pulse_Active_Level;              //!< Contains the longest pulse measurement, when the shut down pin is read as active. This variable is used in the 250us polling.
static uint32 SR_MCPwm_Pulse_Default_Level;             //!< Contains the time that the shut down pin is considered inactive while running the SRMCPwm diagnostic state machine handler. This variable is used in the PWM period polling.


static SRMCPWM_DIAG_STATE_TYPE NSR_MCPwm_Diag_State;
static uint32 NSR_MCPwm_Zero_Timeout;
static uint32 NSR_MCPwm_One_Timeout;
static SRMCPWM_DIAG_ERROR_TYPE NSR_MCPwm_Errors;
static uint32 NSR_MCPwm_Pulse_Active_Level;
static uint32 NSR_MCPwm_Pulse_Default_Level;

//-------------------------------------- Definitions ------------------------------------------------
#ifndef PLANT_PWM_OFF
    #define PLANT_PWM_OFF()
#endif
#ifndef PLANT_PWM_ON
    #define PLANT_PWM_ON()
#endif

#ifndef PLANT_LOAD_PWM
	#define PLANT_LOAD_PWM(a,b,c)
#endif


#define PWM_OUTPUT_OFF()			{MTU.TOERA.BYTE = 0xC0;PLANT_PWM_OFF();}	// all outputs disabled (at inactive level)
#define PWM_OUTPUT_ON()				{MTU.TOERA.BYTE = 0xFF;PLANT_PWM_ON();}	    // all outputs enable (at active level)
#define PWM_TIMER_START()			{MTU.TSTRA.BYTE |= 0xC0;}	                // simultaneously start MTU3 and MTU4
#define PWM_TIMER_STOP()			{MTU.TSTRA.BYTE &= ~0xC0;}	                // stop timers MTU3 and MTU4

//---------------------------------------- Macros -----------------------------------------------------

// CHECK Macro defs
//lint -emacro( 928, SR_MCPWM_CHECK_DIAG_STATE )
#define SR_MCPWM_CHECK_DIAG_STATE()                         SRData__CheckByte((uint8 *)&SR_MCPwm_Diag_State, (uint8 *)&NSR_MCPwm_Diag_State)
//lint -emacro( 929, SR_MCPWM_CHECK_ZERO_TIMEOUT )
#define SR_MCPWM_CHECK_ZERO_TIMEOUT()                       SRData__CheckLong((uint32 *)&SR_MCPwm_Zero_Timeout, (uint32 *)&NSR_MCPwm_Zero_Timeout)
//lint -emacro( 929, SR_MCPWM_CHECK_ONE_TIMEOUT )
#define SR_MCPWM_CHECK_ONE_TIMEOUT()                        SRData__CheckLong((uint32 *)&SR_MCPwm_One_Timeout, (uint32 *)&NSR_MCPwm_One_Timeout)
//lint -emacro( 928, SR_MCPWM_CHECK_ERRORS )
#define SR_MCPWM_CHECK_ERRORS()                             SRData__CheckByte((uint8 *)&SR_MCPwm_Errors, (uint8 *)&NSR_MCPwm_Errors)
//lint -emacro( 929, SR_MCPWM_CHECK_TMP_PULSE_DURATION )
#define SR_MCPWM_CHECK_TMP_PULSE_DURATION()                 SRData__CheckLong((uint32 *)&SR_MCPwm_Tmp_Pulse_Duration, (uint32 *)&NSR_MCPwm_Tmp_Pulse_Duration)
//lint -emacro( 929, SR_MCPWM_CHECK_ACTIVE_PULSE_DURATION )
#define SR_MCPWM_CHECK_ACTIVE_PULSE_DURATION()              SRData__CheckLong((uint32 *)&SR_MCPwm_Pulse_Active_Level, (uint32 *)&NSR_MCPwm_Pulse_Active_Level)
//lint -emacro( 929, SR_MCPWM_CHECK_DEFAULT_PULSE_DURATION )
#define SR_MCPWM_CHECK_DEFAULT_PULSE_DURATION()             SRData__CheckLong((uint32 *)&SR_MCPwm_Pulse_Default_Level, (uint32 *)&NSR_MCPwm_Pulse_Default_Level)

// UPDATE Macro defs
//lint -emacro( 928, SR_MCPWM_UPDATE_DIAG_STATE )
#define SR_MCPWM_UPDATE_DIAG_STATE(value)                   SRData__UpdateByte((uint8 *)&SR_MCPwm_Diag_State, (uint8 *)&NSR_MCPwm_Diag_State, (uint8)(value))
//lint -emacro( 929, SR_MCPWM_UPDATE_ZERO_TIMEOUT )
#define SR_MCPWM_UPDATE_ZERO_TIMEOUT(value)                 SRData__UpdateLong((uint32 *)&SR_MCPwm_Zero_Timeout, (uint32 *)&NSR_MCPwm_Zero_Timeout, (uint32)(value))
//lint -emacro( 929, SR_MCPWM_UPDATE_ONE_TIMEOUT )
#define SR_MCPWM_UPDATE_ONE_TIMEOUT(value)                  SRData__UpdateLong((uint32 *)&SR_MCPwm_One_Timeout, (uint32 *)&NSR_MCPwm_One_Timeout, (uint32)(value))
//lint -emacro( 928, SR_MCPWM_UPDATE_ERRORS )
#define SR_MCPWM_UPDATE_ERRORS(value)                       SRData__UpdateByte((uint8 *)&SR_MCPwm_Errors, (uint8 *)&NSR_MCPwm_Errors, (uint8)(value))
//lint -emacro( 929, SR_MCPWM_UPDATE_ACTIVE_PULSE_DURATION )
#define SR_MCPWM_UPDATE_ACTIVE_PULSE_DURATION(value)        SRData__UpdateLong((uint32 *)&SR_MCPwm_Pulse_Active_Level, (uint32 *)&NSR_MCPwm_Pulse_Active_Level, (uint32)(value))
//lint -emacro( 929, SR_MCPWM_UPDATE_DEFAULT_PULSE_DURATION )
#define SR_MCPWM_UPDATE_DEFAULT_PULSE_DURATION(value)       SRData__UpdateLong((uint32 *)&SR_MCPwm_Pulse_Default_Level, (uint32 *)&NSR_MCPwm_Pulse_Default_Level, (uint32)(value))


#ifndef SRMCPWM_DIAG_ACTIVE
	#define SRMCPWM_DIAG_ACTIVE				0	            /* 1: enabled 0: disabled. This defines if diagnostic on shutdown pin is required */
#endif

//-------------------------------------- PRIVATE Function Prototypes ------------------------------------------------
static BOOL_TYPE GetFaultState(void);
static BOOL_TYPE GetFaultFlagState(void);
static void ClearFaultFlag(void);
//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================


/*
 * @brief       Initialize the inverter outputs before booting the class B - enable all lowers switches
 * @details     According to the memory size, the microcontroller may take long time to power up, in the case of
 *              a reset and according to the physics of the motor, some side effects shall happen to the
 *              system. E.g., very high DC bus voltage and breaks the electronic. Therefore, it requires
 *              to disconnect motor from the dc bus capacitors by enabled lowers switches.
 */
void SRMCPwm__Initialize_Before_Boot(void)
{
    // Set all pwm pins as outputs
    GPIO7->PDR.BIT.B1 = 1;
    GPIO7->PDR.BIT.B2 = 1;
    GPIO7->PDR.BIT.B3 = 1;
    GPIO7->PDR.BIT.B4 = 1;
    GPIO7->PDR.BIT.B5 = 1;
    GPIO7->PDR.BIT.B6 = 1;

    // Upper side state when peripheral is disconnected from the pin
    #ifdef PIN_OF_HIGHERS_PWM_IDLE_STATE
    GPIO7->PODR.BIT.B1 = PIN_OF_HIGHERS_PWM_IDLE_STATE;
    GPIO7->PODR.BIT.B2 = PIN_OF_HIGHERS_PWM_IDLE_STATE;
    GPIO7->PODR.BIT.B3 = PIN_OF_HIGHERS_PWM_IDLE_STATE;
    #else
    GPIO7->PODR.BIT.B1 = 0;
    GPIO7->PODR.BIT.B2 = 0;
    GPIO7->PODR.BIT.B3 = 0;
    #endif


    // Lower side state when peripheral is disconnected from the pin
    #ifdef PIN_OF_LOWERS_PWM_IDLE_STATE
    GPIO7->PODR.BIT.B4 = PIN_OF_LOWERS_PWM_IDLE_STATE;
    GPIO7->PODR.BIT.B5 = PIN_OF_LOWERS_PWM_IDLE_STATE;
    GPIO7->PODR.BIT.B6 = PIN_OF_LOWERS_PWM_IDLE_STATE;
    #else
    GPIO7->PODR.BIT.B4 = 0;
    GPIO7->PODR.BIT.B5 = 0;
    GPIO7->PODR.BIT.B6 = 0;
    #endif

    // use pin as general I/O Port
    GPIO7->PMR.BIT.B1  = 0;
    GPIO7->PMR.BIT.B2  = 0;
    GPIO7->PMR.BIT.B3  = 0;
    GPIO7->PMR.BIT.B4  = 0;
    GPIO7->PMR.BIT.B5  = 0;
    GPIO7->PMR.BIT.B6  = 0;
}


/**
 *  @brief      It Initializes the module MCPwm and its variables.
 *              MTU3 and MTU4 are selected for PWM outputs
 *  @pwm_frequency defines the PWM frequency in Hz.
 *  @dead_time_ns defines the dead time inserted between complementary channels. This is defined in nanoseconds.
 */
void SRMCPwm__Initialize(uint16 pwm_frequency, uint16 dead_time_ns)
{
    uint16 semiperiod;
    uint16 deadtime;
    uint16 semiperiod_plus_deadtime;
    float32 pwm_period;                                                         // Local variable for calculation
    uint16 poe_cmp_sel_value = 0;
    uint32 mtu_clk_freq;

#ifdef    UC_RX24TX_H
    mtu_clk_freq = Micro__GetClock()->PCLKA_Frequency;
#else
    // RX66T implementation
    mtu_clk_freq = Micro__GetClock()->PCLKC_Frequency;
#endif

    pwm_period = (uint16)(mtu_clk_freq / pwm_frequency);  // PWM period in clock events
    semiperiod = (uint16)(pwm_period/2);                                        // half period for configuration

    deadtime = (uint16)(dead_time_ns * (mtu_clk_freq/BILLION));

    semiperiod_plus_deadtime = semiperiod + deadtime;
                                                                                // half PWM period + dead time
    PwmFrequency = pwm_frequency;
    DeadTimeNanosec = dead_time_ns;

    MaxPwm = semiperiod;
    NominalMaxPwm = semiperiod;
    Dead_Time_Pwm_Counts_By_2 = (deadtime>>1);
    Duty_4_Lowers_On = semiperiod_plus_deadtime;

//------------------------- Prepares Configuration for MTU 3 and 4 -----------------------
	MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();	//
	MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();		// Disables interruptions while configuring
    //***************************************************************************************************************
    // Disable Lock
    //***************************************************************************************************************
    SYSTEM.PRCR.WORD = 0xA502;

    MSTP_MTU = 0;                                  	// Removes from stop MTU (MTU0 to MTU7, focusing on MTU3 and MTU4)
    PWM_TIMER_STOP();                               // Stops simultaneously MTU3 and MTU4 counters, for configuration
    MTU.TRWERA.BIT.RWE = 1;                         // Enables writing MTU3 and MTU4 registers

//---------------------------  PWM trigger Configuration ------------------------------
    MTU3.TCR.BYTE = 0x00;                           // Initializes register
    MTU3.TCR.BIT.CCLR = 0;                          // TCNT cleared by counter clearing in another channel performing synchronous operation
    MTU3.TCR.BIT.TPSC = 0;                          // No peripheral clock frequency divider
    MTU3.TCR.BIT.CKEG = 0;                          // Count at rising edge (with maximum clock, these bits are ignored)

    MTU4.TCR.BYTE = 0x00;                           // Initializes register
    MTU4.TCR.BIT.CCLR = 0;                          // TCNT cleared by counter clearing in another channel performing synchronous operation
    MTU4.TCR.BIT.TPSC = 0;                          // No peripheral clock frequency divider
    MTU4.TCR.BIT.CKEG = 0;                          // Count at rising edge (with maximum clock, these bits are ignored)

//------------------  Timers and Buffers Initialization --------------------------
                                                    // This portion is just timer initialization, no mirror load
    MTU3.TCNT = deadtime;                           // Dead time loaded in TCNT3
    MTU4.TCNT = 0;                                  // TCNT4 initialized as null

    MTU3.TGRB = Duty_4_Lowers_On;                   // low arms always on
    MTU3.TGRD = Duty_4_Lowers_On;                   // Buffer for TGRB
    MTU4.TGRA = Duty_4_Lowers_On;                   // low arms always on
    MTU4.TGRC = Duty_4_Lowers_On;                   // buffer for TGRA4
    MTU4.TGRB = Duty_4_Lowers_On;                   // low arms always on
    MTU4.TGRD = Duty_4_Lowers_On;                   // buffer for TGRB4

    MTU.TDERA.BIT.TDER = 1;                         // Enables dead time generation
    MTU.TDDRA = deadtime;                           // Dead time in TDDRA
    MTU.TCDRA = semiperiod;                         // Half PWM period in TCDRA
    MTU.TCBRA = semiperiod;                         // Buffer for TCDRA
    MTU3.TGRA = semiperiod_plus_deadtime;           // Semi period + dead time in TGRA (semi period for MTU3)
    MTU3.TGRC = semiperiod_plus_deadtime;           // buffer for TGRA (period)

    MTU.TOCR1A.BIT.TOCL = 0;                        // Enable writing register
    MTU.TOCR1A.BIT.PSYE = 0;                        // Disables output of PWM frequency sync'd with pwm cycle
    MTU.TOCR1A.BIT.OLSN = SR_PWM_LOW_CHANNELS_ACTIVE_LEVEL;
    MTU.TOCR1A.BIT.OLSP = SR_PWM_HIGH_CHANNELS_ACTIVE_LEVEL;

    MTU.TOCR1A.BIT.TOCL = 1;                        // Disable writing register to TOCs

    MTU3.TMDR1.BYTE = 0x00;                        	// Initializes register

    if(SR_TRANSMIT_AT_CREST)
    {
        MTU3.TMDR1.BIT.MD = 0x0D;                  	// complementary PWM mode, transmit at crest
    }
    else
    {
        MTU3.TMDR1.BIT.MD = 0x0E;                  	// complementary PWM mode, transmit at trough
    }

    MTU3.TMDR1.BIT.BFA = 1;                       	// TGRC3 is buffer for TGRA3
    MTU3.TMDR1.BIT.BFB = 1;                        	// TGRD3 is buffer for TGRB3


    //------------------------------ Enables Output ------------------------------
	MPC.PWPR.BIT.B0WI = 0;                          // Enable PWPR write mode
    MPC.PWPR.BIT.PFSWE = TRUE;                      // Enable setting for peripheral clock

    MPC.P71PFS.BIT.PSEL = 1;                        // P71 configured as MTIOC3B
    MPC.P72PFS.BIT.PSEL = 1;                        // P72 configured as MTIOC4A
    MPC.P73PFS.BIT.PSEL = 1;                        // P73 configured as MTIOC4B
    MPC.P74PFS.BIT.PSEL = 1;                        // P74 configured as MTIOC3D
    MPC.P75PFS.BIT.PSEL = 1;                        // P75 configured as MTIOC4C
    MPC.P76PFS.BIT.PSEL = 1;                        // P75 configured as MTIOC4D

    MPC.PWPR.BIT.PFSWE = 0;
    MPC.PWPR.BIT.B0WI = TRUE;

    // use pin as general Peripheral Output
	GPIO7->PMR.BIT.B1  = 1;
	GPIO7->PMR.BIT.B2  = 1;
	GPIO7->PMR.BIT.B3  = 1;
	GPIO7->PMR.BIT.B4  = 1;
	GPIO7->PMR.BIT.B5  = 1;
	GPIO7->PMR.BIT.B6  = 1;


	//--------------------- Configure the shut down peripheral -----------------------
    Comparator__Config((COMPARATOR_CHANNEL_DEF)SR_COMPARATOR_CHANNEL_0, (COMPARATOR_INVERTED_INPUT_DEF)SR_COMPARATOR_INVERTED_INPUT_0, (COMPARATOR_NONINVERTED_INPUT_DEF)SR_COMPARATOR_NONINVERTED_INPUT_0, (COMPARATOR_MODE_DEF)SR_COMPARATOR_MODE, (uint16)SR_PWM_FAULT_0_CMP_LEV);    // Configures the comparator 0
    Comparator__Config((COMPARATOR_CHANNEL_DEF)SR_COMPARATOR_CHANNEL_1, (COMPARATOR_INVERTED_INPUT_DEF)SR_COMPARATOR_INVERTED_INPUT_1, (COMPARATOR_NONINVERTED_INPUT_DEF)SR_COMPARATOR_NONINVERTED_INPUT_1, (COMPARATOR_MODE_DEF)SR_COMPARATOR_MODE, (uint16)SR_PWM_FAULT_0_CMP_LEV);    // Configures the comparator 1
    Comparator__Config((COMPARATOR_CHANNEL_DEF)SR_COMPARATOR_CHANNEL_2, (COMPARATOR_INVERTED_INPUT_DEF)SR_COMPARATOR_INVERTED_INPUT_2, (COMPARATOR_NONINVERTED_INPUT_DEF)SR_COMPARATOR_NONINVERTED_INPUT_2, (COMPARATOR_MODE_DEF)SR_COMPARATOR_MODE, (uint16)SR_PWM_FAULT_0_CMP_LEV);    // Configures the comparator 2

    POE.POECR4.BIT.CMADDMT34ZE = 1;                 //MTU3 and MTU4 Output Disabling Condition CFLAG Add

    POE.POECR2.BIT.MTU3BDZE = 1;                    //MTIOC3B/MTIOC3D (P71/P74) Pin High-Impedance Enable
    POE.POECR2.BIT.MTU4ACZE = 1;                    //MTIOC4A/MTIOC4C (P72/P75) Pin High-Impedance Enable
    POE.POECR2.BIT.MTU4BDZE = 1;                    //MTIOC4B/MTIOC4D (P73/P76) Pin High-Impedance Enable

    #if ((SR_COMPARATOR_CHANNEL_0 == 0)||(SR_COMPARATOR_CHANNEL_1 == 0)||(SR_COMPARATOR_CHANNEL_2 == 0))
    poe_cmp_sel_value |= 0x1;                       //Comparator Channel 0 Output Disabling Request Enable
    #endif

    #if ((SR_COMPARATOR_CHANNEL_0 == 1)||(SR_COMPARATOR_CHANNEL_1 == 1)||(SR_COMPARATOR_CHANNEL_2 == 1))
    poe_cmp_sel_value |= 0x2;                       //Comparator Channel 1 Output Disabling Request Enable
    #endif

    #if ((SR_COMPARATOR_CHANNEL_0 == 2)||(SR_COMPARATOR_CHANNEL_1 == 2)||(SR_COMPARATOR_CHANNEL_2 == 2))
    poe_cmp_sel_value |= 0x4;                       //Comparator Channel 2 Output Disabling Request Enable
    #endif

    #if ((SR_COMPARATOR_CHANNEL_0 == 3)||(SR_COMPARATOR_CHANNEL_1 == 3)||(SR_COMPARATOR_CHANNEL_2 == 3))
    poe_cmp_sel_value |= 0x8;                       //Comparator Channel 3 Output Disabling Request Enable
    #endif

	#if ((SR_COMPARATOR_CHANNEL_0 == 4)||(SR_COMPARATOR_CHANNEL_1 == 4)||(SR_COMPARATOR_CHANNEL_2 == 4))
	poe_cmp_sel_value |= 0x10;                       //Comparator Channel 3 Output Disabling Request Enable
	#endif

	#if ((SR_COMPARATOR_CHANNEL_0 == 5)||(SR_COMPARATOR_CHANNEL_1 == 5)||(SR_COMPARATOR_CHANNEL_2 == 5))
	poe_cmp_sel_value |= 0x20;                       //Comparator Channel 3 Output Disabling Request Enable
	#endif


    POE.POECMPSEL.WORD = poe_cmp_sel_value;         //POE.POECMPSEL Can be modified only once after a reset


    //------------------------------  ADC trigger Configuration ------------------------------
    MTU4.TADCORB  = SR_MCPWM_ADC_START_DELAY;       // Configures ADC trigger when MTU4.CNT matches MTU4.TADCORA

    MTU4.TADCOBRB  = SR_MCPWM_ADC_START_DELAY;      // Configures ADC trigger buffer when MTU4.CNT matches MTU4.TADCORA

    MTU4.TADCR.WORD = 0x0000;                       // Initializes value for register
    MTU4.TADCR.BIT.UT4BE = 1;                       // Upper-Count TRG4BN Enable
    MTU4.TADCR.BIT.BF = BUFFER_TRANSMIT_MTU4_TADCR_BF;                          // Transfers buffer at crest and trough

#if (SR_MCPWM_DEBUG_ADSM_PIN == ENABLED)
    // debug - output on ADSM0/1
    GPIOB->PMR.BIT.B2 = TRUE;
    GPIOB->PMR.BIT.B1 = TRUE;

    MTU.TADSTRGR0.BYTE = 0x0A;
    MTU.TADSTRGR1.BYTE = 0x0A;

    MPC.PWPR.BIT.B0WI = 0;
    MPC.PWPR.BIT.PFSWE = TRUE;

    MPC.PB2PFS.BYTE = 0x09;
    MPC.PB1PFS.BYTE = 0x09;

    MPC.PWPR.BIT.PFSWE = 0;
    MPC.PWPR.BIT.B0WI = TRUE;
#endif

    //***************************************************************************************************************
    // Lock the registers
    //***************************************************************************************************************
    SYSTEM.PRCR.WORD = 0xA500;

    #if(SR_PWM_INIT_STATE == ENABLED)
    PWM_OUTPUT_ON();                                // Enables PWM output
    #endif

    MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();		// Enables back interruptions


    //------------------------ Initialize the Class B variables ---------------------------
    SR_MCPWM_UPDATE_ZERO_TIMEOUT(0);

    SR_MCPWM_UPDATE_ONE_TIMEOUT(0);

    SR_MCPWM_UPDATE_ACTIVE_PULSE_DURATION(0);
    SR_MCPWM_UPDATE_DEFAULT_PULSE_DURATION(0);

    SR_MCPWM_UPDATE_ERRORS(SR_MCPWM_ERROR_PERIPHERAL_NOT_SAFE);

    #if (SRMCPWM_DIAG_ACTIVE == 1)
    SR_MCPWM_UPDATE_DIAG_STATE(SR_MCPWM_WAITING_TO_CHECK);
    #endif
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief       Get the max PWM counts configured in the peripheral.
 *
 * @remark      This method uses a shadowed variable, which was set during the initialization of this module.
 *
 * @return      Max PWM in timer counts.
 */
unsigned short int SRMCPwm__GetMaxPwm(void)
{
    return(MaxPwm);
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief       ISR for the PWM.
 *
 * @detail      This is configured to happen at the end of each PWM period.
 */
INTERRUPT_DIRECTIVE void SRMCPwm__PwmISR(void)
{

}


//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief       Turn ON ALL LOW GATES.
 *
 * @remark      This is related to the driver input and NOT to the PWM output.
 */
void SRMCPwm__TurnOnLowSideGates(void)
{
	SRMCPWM__LOADALLPWMVALUES(0, 0, 0);
	PWM_OUTPUT_ON();
}


/**
 * This method is created and reconfigure on fly the Gpio output, because
 * the LOCK bits can be used and the OCx/OCxN will not be able to be
 * reconfigured on fly.
 */
void SRMCPwm__TurnOffAllGates(void)
{
    PWM_OUTPUT_OFF();

    if (GetFaultFlagState() != 0)
    {
        ClearFaultFlag();
    }
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief       Load the user PWM duty to the respective registers.
 *
 * @details     The duties are applied considering the rate is to the upper channel of the complimentary
 *              pwm. Also, if 20% is requested, then the upper channel is activated for 20% - Deadtime.
 * @param[in] pwm_a
 * @param[in] pwm_b
 * @param[in] pwm_c
 */
void SRMCPwm__LoadAllPwmValues(uint16 pwm_a, uint16 pwm_b, uint16 pwm_c)
{
    sint32 temp_pwm_s32;
    PLANT_LOAD_PWM(pwm_a,pwm_b,pwm_c);
    sint32 pwm_vector[3];

    ////////////////////////////////////////////////////////////////////////////
    //// Perform the pwm calculation for phase A
    // If the duty cycle is 0%
    if(pwm_a == 0)
    {
        temp_pwm_s32 = Duty_4_Lowers_On;
    }
    // If the duty cycle is 100% or higher
    else if(pwm_a >= 32767)
    {
        temp_pwm_s32 = 0;
    }
    else
    {
        temp_pwm_s32 = ((32767 - pwm_a) * MaxPwm) >>15;
        temp_pwm_s32 +=  Dead_Time_Pwm_Counts_By_2;
    }

    // Update the phase A [U]
    pwm_vector[SR_PWM_A_PHASE] = temp_pwm_s32;


    ////////////////////////////////////////////////////////////////////////////
    //// Perform the pwm calculation for phase B
    // If the duty cycle is 0%
    if(pwm_b == 0)
    {
        temp_pwm_s32 = Duty_4_Lowers_On;
    }
    // If the duty cycle is 100% or higher
    else if(pwm_b >= 32767)
    {
        temp_pwm_s32 = 0;
    }
    else
    {
        temp_pwm_s32 = ((32767 - pwm_b) * MaxPwm) >>15;
        temp_pwm_s32 +=  Dead_Time_Pwm_Counts_By_2;
    }

    // Update the phase B [V]
    pwm_vector[SR_PWM_B_PHASE] = temp_pwm_s32;

    ////////////////////////////////////////////////////////////////////////////
    //// Perform the pwm calculation for phase C
    // If the duty cycle is 0%
    if(pwm_c == 0)
    {
        temp_pwm_s32 = Duty_4_Lowers_On;
    }
    // If the duty cycle is 100% or higher
    else if(pwm_c >= 32767)
    {
        temp_pwm_s32 = 0;
    }
    else
    {
        temp_pwm_s32 = ((32767 - pwm_c) * MaxPwm) >>15;
        temp_pwm_s32 +=  Dead_Time_Pwm_Counts_By_2;
    }

    // Update the phase C [W]
    pwm_vector[SR_PWM_C_PHASE] = temp_pwm_s32;



    // write buffer register in the correct order (MTU4.TGRD must be the last one!)
    // buffer for MTIOC3B and MTIOC3D
    MTU3.TGRD = pwm_vector[0];
    // buffer for MTIOC4A and MTIOC4C
    MTU4.TGRC = pwm_vector[1];
    // buffer for MTIOC4B and MTIOC4D
    MTU4.TGRD = pwm_vector[2];

}





//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief       Start the PWM timer counter.
 *
 */
void SRMCPwm__StartCounter(void)
{
	PWM_TIMER_START();
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief       Stop the timer counter.
 *
 * @remark      This method also turns off the PWM ISR because the timer will be stopped.
 */
void SRMCPwm__StopCounter(void)
{
	PWM_TIMER_STOP();
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief       Get the specified PWM frequency.
 *
 * @return      Frequency in Hertz, decimal and no fractional number.
 */
unsigned short int SRMCPwm__GetPwmFrequencyHz(void)
{
	return (PwmFrequency);
}


//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief       Get the configured dead time in the PWM peripheral.
 *
 * @return      Dead time in nanoseconds, decimal and no fractional number.
 */
unsigned short int SRMCPwm__GetDeadtimeNanosec(void)
{
	return (DeadTimeNanosec);
}



//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief       Get the Fault Status of the peripheral.
 *
 * @details     This function returns over current or over temperature error from driver module.
 *
 * @return
 */
uint8 SRMCPwm__GetHwFaultStatus(void)
{
    uint8 temp = FALSE;                     // Starts with no fault reported
    uint32 temp1;
#if (SRMCPWM_DIAG_ACTIVE == 1)
    temp1 = SR_MCPWM_CHECK_DIAG_STATE();            // Checks state data

    if(temp1 == SRDATA_OK)                          // If data is not corrupted
    {
        temp1 = SR_MCPwm_Diag_State;

        if( (temp1 == SR_MCPWM_FEEDBACK_UPDATED) ||
            (temp1 == SR_MCPWM_WAITING_TO_CHECK) )  // Checks if it already finished a check or not started
        {

            if(GetFaultFlagState() != 0)
            {
                temp = TRUE;                        // Failure detected

            }
        }
    }
#endif
    return(temp);                                   // Returns status
}



//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief
 *
 */
void SRMCPwm__Handler250us(void)
{

}


//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief       Triggers the handler to start, if the handler is available.
 *
 * @param[in]   timeout_to_zero Counts the time that the micro will force the signal to zero logic
 * @param[in]   timeout_to_one Counts the time that the micro will force the signal to one logic
 */
void SRMCPwm__EnableDiagnostic(uint32 timeout_to_zero, uint32 timeout_to_one)
{
#if (SRMCPWM_DIAG_ACTIVE == 1)
    unsigned long temp;

    temp = SR_MCPWM_CHECK_ZERO_TIMEOUT();
    temp += SR_MCPWM_CHECK_ONE_TIMEOUT();
    temp += SR_MCPWM_CHECK_DIAG_STATE();
    temp += SR_MCPWM_CHECK_ERRORS();

    if(temp == SRDATA_OK)
    {
        temp = SR_MCPwm_Diag_State;

        if(temp == SR_MCPWM_WAITING_TO_CHECK)
        {
            SR_MCPWM_UPDATE_ZERO_TIMEOUT(timeout_to_zero);
            SR_MCPWM_UPDATE_ONE_TIMEOUT(timeout_to_one);
            SR_MCPWM_UPDATE_DIAG_STATE(SR_MCPWM_CHECK_SIGNAL_POL);
        }
    }
#endif
}



//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief       Peripheral Diagnostic handler
 *
 * @details     Manipulates the shut down input in order to perform
 *              the plausibility checks.
 */
void SRMCPwm__DiagnosticHandler(void)
{
#if (SRMCPWM_DIAG_ACTIVE == 1)
    unsigned long temp;
    unsigned long temp1;
    unsigned long temp2;

    temp = SR_MCPWM_CHECK_DIAG_STATE();             // Checks state integrity state
    if(temp == SRDATA_OK)                           // Continues check if OK, in case of corruption a reset will be forced
    {
        temp = SR_MCPwm_Diag_State;                 // Saves state into temp

        if(temp == SR_MCPWM_WAITING_TO_CHECK)       // Keeps here waiting for an update, but is always checking state
        {
            temp  = SR_MCPWM_CHECK_ACTIVE_PULSE_DURATION();
            temp += SR_MCPWM_CHECK_DEFAULT_PULSE_DURATION();

            if(temp == SRDATA_OK)                           // Continues check if OK, in case of corruption a reset will be forced
            {
                SR_MCPWM_UPDATE_ACTIVE_PULSE_DURATION(0);
                SR_MCPWM_UPDATE_DEFAULT_PULSE_DURATION(0);
            }
        }

        // Check if the shut down is INACTIVE.
        else if(temp == SR_MCPWM_CHECK_SIGNAL_POL)  // If was commanded to check fault status, starts by reading signals
        {
            temp = SR_MCPWM_CHECK_ERRORS();
            temp += SR_MCPWM_CHECK_ACTIVE_PULSE_DURATION();
            temp += SR_MCPWM_CHECK_DEFAULT_PULSE_DURATION();

            if(temp == SRDATA_OK)                   // Checks data integrity
            {
                Comparator__SetThr((COMPARATOR_CHANNEL_DEF)SR_COMPARATOR_CHANNEL_0, (uint16)SR_PWM_FAULT_0_CMP_LEV);

                temp1 = SR_MCPwm_Pulse_Active_Level;
                temp2 = SR_MCPwm_Pulse_Default_Level;

                temp = GetFaultState();
                if(temp == SR_MCPWM_SHUTDOWN_ACTIVE_POLARITY)
                {
                    temp1 = SR_MCPwm_Pulse_Active_Level;
                    temp1++;
                    SR_MCPWM_UPDATE_ACTIVE_PULSE_DURATION(temp1);
                }
                else
                {
                    temp2 = SR_MCPwm_Pulse_Default_Level;
                    temp2++;
                    SR_MCPWM_UPDATE_DEFAULT_PULSE_DURATION(temp2);
                }
#ifdef FORCE_SHUTDOWN_FAILURE_ALREADY_ACTIVE
                temp1 = SR_MCPWM_DIAG_SAMPLES_4_DECISION;
#endif

                if((temp1 + temp2) >= SR_MCPWM_DIAG_TOTAL_SAMPLES_NR)
                {                                   // after 2.5ms sampling
                    if (temp1 >= SR_MCPWM_DIAG_SAMPLES_4_DECISION)
                    {                               // 60% samples showing fault status is ON
                        // The shut down circuit is already activated!
                        temp = SR_MCPwm_Errors;     // Read errors
                        BIT_SET(temp, SR_MCPWM_ERROR_SHUTDOWN_ALREADY_ON);
                        SR_MCPWM_UPDATE_ERRORS((SRMCPWM_DIAG_ERROR_TYPE)temp);
                        SR_MCPWM_UPDATE_DIAG_STATE(SR_MCPWM_FEEDBACK_UPDATED);
                    }
                    else                            // fault status is not active
                    {
                        // The shut down circuit is already deactivated!
                        temp = SR_MCPwm_Errors;     // We are reading and clearing an error which was not set (really needed???)
                        BIT_CLR(temp, SR_MCPWM_ERROR_SHUTDOWN_ALREADY_ON);
                        SR_MCPWM_UPDATE_ERRORS((SRMCPWM_DIAG_ERROR_TYPE)temp);
                        // There are specific feedacks for errors, but we don't report them to application, is it also needed
                        Comparator__SetThr((COMPARATOR_CHANNEL_DEF)SR_COMPARATOR_CHANNEL_0, (uint16)SR_PWM_FAULT_0_CMP_LEV_TEST);
                        temp1 = 0;
                        temp2 = 0;
                        SR_MCPWM_UPDATE_ACTIVE_PULSE_DURATION(temp1);
                        SR_MCPWM_UPDATE_DEFAULT_PULSE_DURATION(temp2);
                        // Commands output to force disabling SD pin
                        SR_MCPWM_UPDATE_DIAG_STATE(SR_MCPWM_CHECK_STUCK_AT_1);
                    }                               // Gets to the state to detect if it's stuck at 1

                }                               // Gets final state
            }
        }
        else if(temp == SR_MCPWM_CHECK_STUCK_AT_1)
        {
            temp  = SR_MCPWM_CHECK_ZERO_TIMEOUT();
            temp += SR_MCPWM_CHECK_ERRORS();        // Checks timers, error flags and flow flags
            temp += SR_MCPWM_CHECK_ACTIVE_PULSE_DURATION();
            temp += SR_MCPWM_CHECK_DEFAULT_PULSE_DURATION();

            if(temp == SRDATA_OK)                   // In case data wasn't corrupted
            {
                temp = SR_MCPwm_Zero_Timeout;
                if(temp)
                {
                    temp--;                         // Decrements and updates timer
                    SR_MCPWM_UPDATE_ZERO_TIMEOUT(temp);
                }
                else                                // After a while (2.5ms forcing null)
                {

                    temp1 = SR_MCPwm_Pulse_Active_Level;
                    temp2 = SR_MCPwm_Pulse_Default_Level;

                    temp =  GetFaultState();
                    if(temp == SR_MCPWM_SHUTDOWN_ACTIVE_POLARITY)
                    {
                        temp1 = SR_MCPwm_Pulse_Active_Level;
                        temp1++;
                        SR_MCPWM_UPDATE_ACTIVE_PULSE_DURATION(temp1);
                    }
                    else
                    {
                        temp2 = SR_MCPwm_Pulse_Default_Level;
                        temp2++;
                        SR_MCPWM_UPDATE_DEFAULT_PULSE_DURATION(temp2);
                    }
#ifdef FORCE_SHUTDOWN_FAILURE_STUCK_AT_1
                    temp1 = 0;
#endif
                    if((temp1 + temp2) >= SR_MCPWM_DIAG_TOTAL_SAMPLES_NR)
                    {                                   // after 2.5ms sampling
                        if (temp1 >= SR_MCPWM_DIAG_SAMPLES_4_DECISION)
                        {                               // 60% showing fault status is ON
                            // The register is NOT stuck at 1!
                            temp = SR_MCPwm_Errors;
                            BIT_CLR(temp, SR_MCPWM_ERROR_REGISTER_STUCK_AT_1);
                            SR_MCPWM_UPDATE_ERRORS((SRMCPWM_DIAG_ERROR_TYPE)temp);
                            Comparator__SetThr((COMPARATOR_CHANNEL_DEF)SR_COMPARATOR_CHANNEL_0, (uint16) SR_PWM_FAULT_0_CMP_LEV);
                            temp1 = 0;
                            temp2 = 0;
                            SR_MCPWM_UPDATE_ACTIVE_PULSE_DURATION(temp1);
                            SR_MCPWM_UPDATE_DEFAULT_PULSE_DURATION(temp2);
                            SR_MCPWM_UPDATE_DIAG_STATE(SR_MCPWM_CHECK_STUCK_AT_0);
                        }                               // Changes state to check if it's stuck at zero (I don't know if it is redundant, since first check was checking if not zero)
                        else
                        {
                            // The register IS stuck at 1!
                            temp = SR_MCPwm_Errors;
                            BIT_SET(temp, SR_MCPWM_ERROR_REGISTER_STUCK_AT_1);
                            SR_MCPWM_UPDATE_ERRORS((SRMCPWM_DIAG_ERROR_TYPE)temp);
                                                        // Updates error
                            SR_MCPWM_UPDATE_DIAG_STATE(SR_MCPWM_FEEDBACK_UPDATED);
                        }                               // Ends check since error was detected
                    }
                }
            }
        }
        else if(temp == SR_MCPWM_CHECK_STUCK_AT_0)  // Checks if not stuck at zero
        {
            temp  = SR_MCPWM_CHECK_ONE_TIMEOUT();
            temp += SR_MCPWM_CHECK_ERRORS();
            temp += SR_MCPWM_CHECK_ACTIVE_PULSE_DURATION();
            temp += SR_MCPWM_CHECK_DEFAULT_PULSE_DURATION();

            if(temp == SRDATA_OK)                   // Since data is not corrupted (I don't know if all these tests are really needed, in case of corruption it will force reset
            {
                temp = SR_MCPwm_One_Timeout;
                if(temp)
                {
                    temp--;
                    SR_MCPWM_UPDATE_ONE_TIMEOUT(temp);
                }                                   // Waits 20ms to release condition
                else
                {
                    temp1 = SR_MCPwm_Pulse_Active_Level;
                    temp2 = SR_MCPwm_Pulse_Default_Level;

                    temp = GetFaultState();
                    if(temp == SR_MCPWM_SHUTDOWN_ACTIVE_POLARITY)
                    {
                        temp1 = SR_MCPwm_Pulse_Active_Level;
                        temp1++;
                        SR_MCPWM_UPDATE_ACTIVE_PULSE_DURATION(temp1);
                    }
                    else
                    {
                        temp2 = SR_MCPwm_Pulse_Default_Level;
                        temp2++;
                        SR_MCPWM_UPDATE_DEFAULT_PULSE_DURATION(temp2);
                    }

#ifdef FORCE_SHUTDOWN_FAILURE_STUCK_AT_0
                    temp2 = 0;
#endif
                    if((temp1 + temp2) >= SR_MCPWM_DIAG_TOTAL_SAMPLES_NR)
                    {                                   // after 2.5ms sampling
                        if (temp2 >= SR_MCPWM_DIAG_SAMPLES_4_DECISION)
                        {                               // 60% fault status is OFF
                            // The register is NOT stuck at 0!
                            temp = SR_MCPwm_Errors; // It's not checking to read here
                            BIT_CLR(temp, SR_MCPWM_ERROR_REGISTER_STUCK_AT_0);
                            BIT_SET(temp, SR_MCPWM_ERROR_PERIPHERAL_SAFE);
                            SR_MCPWM_UPDATE_ERRORS((SRMCPWM_DIAG_ERROR_TYPE)temp);

                            SR_MCPWM_UPDATE_DIAG_STATE(SR_MCPWM_FEEDBACK_UPDATED);
                            // Updates state machine
                            if (GetFaultFlagState() != 0)
                            {
                                ClearFaultFlag();
                            }
                        }
                        else                        // In case of failure
                        {
                            // The register IS stuck at 1!
                            temp = SR_MCPwm_Errors;
                            BIT_SET(temp, SR_MCPWM_ERROR_REGISTER_STUCK_AT_0);
                            SR_MCPWM_UPDATE_ERRORS((SRMCPWM_DIAG_ERROR_TYPE)temp);
                            // Reports the error
                            SR_MCPWM_UPDATE_DIAG_STATE(SR_MCPWM_FEEDBACK_UPDATED);
                        }
                    }
                }
            }
        }
        else if(temp == SR_MCPWM_FEEDBACK_UPDATED)
        {
            // Stay here until the feedback is read by the caller.
        }
        else
        {
            // Should never reach this region.
            // Just in case, should force to a safe condition here
        }
    }
#endif
}



//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief       Get the feedback of the plausibility check
 *
 * @details     Gets the plausibility check result, when the state machine is fully executed.
 *              As soon as the state machine reaches its final state, it will update the feedback
 *              which will be read by this method, once the state machine has reached its final state,
 *              and once this method is called, then it will trigger the state machine to go back to
 *              its very state and reset the integrity feedback of the circuit.
 *              This action prevents two reading in sequence of a safe hardware, i.e., once it gets
 *              the feedback, the state machine must be ran again to update the status.
 *
 * @return      The plausibility check result.
 */
SRMCPWM_DIAG_ERROR_TYPE SRMCPwm__GetDiagnosticFeedback(void)
{
#if (SRMCPWM_DIAG_ACTIVE == 1)
    MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();
    uint32 temp;
    uint32 temp1;
    SRMCPWM_DIAG_ERROR_TYPE current_status;

    SR_MCPWM_CHECK_DIAG_STATE();
    SR_MCPWM_CHECK_ERRORS();

    temp = SR_MCPwm_Diag_State;

    if(temp == SR_MCPWM_FEEDBACK_UPDATED)
    {
       MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
       current_status = SR_MCPWM_ERROR_PERIPHERAL_NOT_SAFE;

       temp  = SR_MCPwm_Errors;
       temp1  = BIT_TEST(temp, SR_MCPWM_ERROR_SHUTDOWN_ALREADY_ON);
       temp1 += BIT_TEST(temp, SR_MCPWM_ERROR_REGISTER_STUCK_AT_1);
       temp1 += BIT_TEST(temp, SR_MCPWM_ERROR_REGISTER_STUCK_AT_0);

       if(!temp1)
       {
           current_status = SR_MCPWM_ERROR_PERIPHERAL_SAFE;
       }

       SR_MCPWM_UPDATE_DIAG_STATE(SR_MCPWM_WAITING_TO_CHECK);
       MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();
    }
    else if(temp == SR_MCPWM_WAITING_TO_CHECK)
    {
        current_status = SR_MCPWM_ERROR_WAITING_START_TRIGGER;
    }
    else
    {
        current_status = SR_MCPWM_ERROR_CHECKING;
    }

    return(current_status);                                 // Returns status
#else
    return(SR_MCPWM_ERROR_PERIPHERAL_SAFE);                                 // Returns status
#endif
}



//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief       Variable PWM Frequency: update the PWM period
 *
 * @details     It updates the pwm switching period according to the percentage of the nominal value.
 *
 * @param[in]   pwm_period_perc The percentage of the nominal period we want to apply in the next pwm cycle.
 *              pwm_period perc is expressed in 17.15 fixed point notation (base value is 100% --> 1)
 */
void SRMCPwm__UpdatePeriod(uint32 pwm_period_perc)
{
    uint16 semiperiod;
    uint16 deadtime;
    uint16 semiperiod_plus_deadtime;


    // calculate new pwm_period
    semiperiod = (uint16)(((uint32)NominalMaxPwm * pwm_period_perc) >> 15);
    deadtime = Dead_Time_Pwm_Counts_By_2<<1;
    semiperiod_plus_deadtime = semiperiod + deadtime;

    MaxPwm = semiperiod;
    Duty_4_Lowers_On = semiperiod_plus_deadtime;

    MTU.TCBRA = semiperiod;                         // Buffer for TCDRA
    MTU3.TGRC = semiperiod_plus_deadtime;           // buffer for TGRA (period)
}


//=====================================================================================================================
//-------------------------------------- Private Functions -------------------------------------------------------------
//=====================================================================================================================


/**
 * @brief       Get the fault state
 *
 * @return      TRUE, if there is a fault, FALSE otherwise
 *
 */
static BOOL_TYPE GetFaultState(void)
{
    BOOL_TYPE response;
    uint16 temp;

    temp = Comparator__GetStatus((COMPARATOR_CHANNEL_DEF)SR_COMPARATOR_CHANNEL_0);
    temp += Comparator__GetStatus((COMPARATOR_CHANNEL_DEF)SR_COMPARATOR_CHANNEL_1);
    temp += Comparator__GetStatus((COMPARATOR_CHANNEL_DEF)SR_COMPARATOR_CHANNEL_2);

    if(temp != 0)
    {
        response = TRUE;
    }
    else
    {
        response = FALSE;
    }

    return (response);
}

/**
 * @brief       Get the fault flag state
 *
 * @return      TRUE, if there is a fault, FALSE otherwise
 *
 */
static BOOL_TYPE GetFaultFlagState(void)
{
    BOOL_TYPE response;
    uint16 temp;

    temp = (POE.POECMPFR.WORD)&(0xF);

    if(temp != 0)
    {
        response = TRUE;
    }
    else
    {
        response = FALSE;
    }

    return (response);
}

/**
 * @brief       Clear the fault flag.
 *
 *
 */
static void ClearFaultFlag(void)
{
    uint16 temp;

    temp = (POE.POECMPFR.WORD)&(0xF);

    if((temp != 0)&&(GetFaultState() == FALSE))
    {
        POE.POECMPFR.WORD = 0;
    }
}
