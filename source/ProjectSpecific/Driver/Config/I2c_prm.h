/**
 *    @file     I2c_prm.h
 *    @brief    The macro value in this file are configurable as per the user requirement.
 *    @details  It contains data that can be modified by the user in order to configure the I2c Tx,
 *              Rx buffer size,Enable/Disable the I2c device.
 * <pre>
 *  ---------------------------------------------------
 * |         I2C                 |  Port    |   Pin    |
 * |-------------|---------------|----------|----------|
 * |             |  SDA Pin      |   PORTB  |   2      |
 * |     I2C0    |---------------|----------|----------|
 * |             |  SCL pin      |   PORTB  |   1      |
 * |-----------------------------|----------|----------|
 * |             |  SDA Pin      |   PORTD  |   3      |
 * |     I2C1    |---------------|----------|----------|
 * |             |  SCL Pin      |   PORTD  |   5      |
 * |-------------|---------------|----------|----------|
 * |             |  SDA Pin      |   PORTB  |   5      |
 * |             |               |   PORTD  |   7      |
 * |     I2C5    |---------------|----------|----------|
 * |             |  SCL pin      |   PORTB  |   6      |
 * |             |               |   PORTE  |   0      |
 * |-------------|---------------|----------|----------|
 * |             |  SDA Pin      |   PORT8  |   1      |
 * |             |               |   PORTB  |   0      |
 * |             |               |   PORTB  |   2      |
 * |     I2C6    |---------------|----------|----------|
 * |             |  SCL pin      |   PORT8  |   0      |
 * |             |               |   PORTA  |   5      |
 * |             |               |   PORTB  |   1      |
 *  --------------------------------------------------- </pre>
 *
 *  @section    Applicable_Documents
 *                  List here all the applicable documents if needed. <tr>
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2015-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//-------------------------------------- Include Files ----------------------------------------------------------------
#ifndef I2C_PRM_H_
	#define I2C_PRM_H_

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
/**
 *    @brief  - This macro Enables or Disables I2C peripherals which is implemented over SSU.
 *    @details- The I2c device must be Enabled before using in the application.
 *              Except for I2C0, related UART channel must be disabled since it use same peripheral.
 *
 *    @param  - ENABLED(1) - WWhich Enables the I2C peripheral.
 *              DISABLED(0) – Which Disables the I2C peripheral.
 *
 *    @note   - Following are the Examples\n
 *              "#define I2C0_FEATURE   ENABLED"        This Enables the I2C0 Feature\n
 *              "#define I2C0_FEATURE   DISABLED"       This Disables the I2C0 Feature
 */
//=============================================================================================
#define I2C0_FEATURE        DISABLED
#define I2C1_FEATURE        DISABLED
#define I2C5_FEATURE        DISABLED
#define I2C6_FEATURE        DISABLED
//=====================================================================================================================
/**
 *    @brief  - Defines I2c reception buffer buffer size
 *
 *    @param  - Minimum 1 and Maximum depends on application
 *
 *    @note   - Following are the Examples\n
 *              "#define I2C1_BUFFER_IN_SIZE        10"         Defines reception buffer size as 10 \n
 *              "#define I2C1_BUFFER_IN_SIZE        20"         Defines reception buffer size as 20
 */
//=====================================================================================================================
#define I2C0_BUFFER_IN_SIZE         50
#define I2C1_BUFFER_IN_SIZE         50
#define I2C5_BUFFER_IN_SIZE         50
#define I2C6_BUFFER_IN_SIZE         50

//=====================================================================================================================
/**
 *    @brief  - Defines I2c transmit buffer buffer size
 *
 *    @param  - Minimum 1 and Maximum depends on application
 *
 *    @note   - Following are the Examples\n
 *              "#define I2C1_BUFFER_OUT_SIZE        10"
 *              "#define I2C1_BUFFER_OUT_SIZE        20"
 */
//=====================================================================================================================
#define I2C0_BUFFER_OUT_SIZE        50
#define I2C1_BUFFER_OUT_SIZE        50
#define I2C5_BUFFER_OUT_SIZE        50
#define I2C6_BUFFER_OUT_SIZE        50

//=====================================================================================================================
/**
 *    @brief  - Selects Master or Slave mode.
 *
 *    @param  - TRUE   -  Selects Master mode
 *              FALSE -   Selects Slave mode
 *
 *    @note   - Following are the Examples\n
 *              "#define I2C_MASTER_MODE     TRUE"
 *              "#define I2C_MASTER_MODE     FALSE"
 */
//=====================================================================================================================
///#define I2C0_MASTER_MODE            TRUE

//=====================================================================================================================
/**
 *    @brief  -
 *
 *    @param  -
 *
 *    @note   - Following are the Examples\n
 *              "#define SLAVE_MODE_ADDRESS  0"
 *
 */
//=====================================================================================================================
//  #define SLAVE_MODE_ADDRESS          0        //To be used in slave mode

//=====================================================================================================================
/**
 *    @brief    Define the interrupt priority for the SSU interrupt(i.e. I2c interrupt ).
 *
 *    @details  Interrupt priority must be assigned to interrupt as 0 priority means disable
 *              interrupt and 7 means highest priority for interrupt. This interrupt priority
 *              is for interrupt only.
 *
 *    @param    3
 *
 *    @note   - Following are the Examples\n
 *              "#define I2C_INTERRUPT_PRIORITY        3"       Defines I2c  interrupt Priority as 3
 *              "#define I2C_INTERRUPT_PRIORITY        4"       Defines I2c interrupt Priority as 4
 *
 */
//=====================================================================================================================
#define I2C0_INTERRUPT_PRIORITY     3
#define I2C1_INTERRUPT_PRIORITY     3
#define I2C5_INTERRUPT_PRIORITY     3
#define I2C6_INTERRUPT_PRIORITY     3

//=====================================================================================================================
/**
 *    @brief    Define the hard coded speed for I2c device.
 *
 *    @details  It defines the hard coded speed for I2c device. To hard code the I2c Speed uncomment
 *              #define I2C_HARDCODED_SPEED     100  and assign the speed to that as 50, 100 or 400.
 *              To use normal speed selection for I2c device I2C_HARDCODED_SPEED macro should not be defined.
 *
 *    @param    50,100 or 400
 *
 *    @note   - Following are the Examples\n
 *              "#define I2C_HARDCODED_SPEED     100"       Defines I2c  speed ass 100khz
 *              "#define I2C_HARDCODED_SPEED     50"        Defines I2c  speed ass 50khz
 *
 *
 */
// To hard code the I2c Speed uncomment the next line and assign the speed to that as 50, 100 or 400
//#define I2C_HARDCODED_SPEED     100

//=====================================================================================================================
/**
 *    @brief  - This macro Enables or Disables I2c0 Transmission by Reference or by buffer.
 *    @details- When this feature is Disabled the I2c Driver Copies the data byte (and String) sent by the Application
 *              and stores it in the Tx Buffer and initiates the I2c Communication.
 *              But when this feature is Enabled the I2c Driver uses the Address of the application buffer as reference
 *              and initiates the I2c Communication.\n
 *
 *              Advantage - This feature saves memory(by not defining the Tx Buffer)
 *                          As well as speed of execution is also fast.
 *              Disadvantage – The Application buffer value (reference buffer) should not be altered
 *                            until the current transmission is successful.
 *
 *              Note: If the “I2C_TX_BY_REFERENCE” feature is enable then no need to define the
 *                    TX buffer Size (I2C_TX_BUFFER_SIZE).
 *
 *    @param  - ENABLED(1) - Which Enables the I2C0 Transmission by Reference.
 *              DISABLED(0) – Which Disables the I2C0 Transmission by Reference.
 *
 *    @note   - Following are the Examples\n
 *              "#define I2C_TX_BY_REFERENCE  ENABLED"
 *              "#define I2C_TX_BY_REFERENCE DISABLED"
 */
//=====================================================================================================================
#define I2C0_TX_BUFFER_BY_REF               DISABLED
#define I2C1_TX_BUFFER_BY_REF               DISABLED
#define I2C5_TX_BUFFER_BY_REF               DISABLED
#define I2C6_TX_BUFFER_BY_REF               DISABLED

/* =====================================================================================================================
 *  I2C1 Pin configuration
 * =====================================================================================================================
 */

/* Valid options for SCL0\n
 *      PORT    PIN   MPC       VALUE
 *      PORTB   B1    PB1PFS    0xF \n
 */
#define I2C0_PORT_CLOCK       	PORTB
#define I2C0_PIN_CLOCK       	B1
#define I2C0_CLOCK_PIN	    	1
#define I2C0_MPC_CLOCK        	PB1PFS
#define I2C0_VALUE_MPC_CLOCK  	0x0F

/* Valid options for SDA0\n
 *      PORT    PIN   MPC       VALUE
 *      PORTB   B2    PB2PFS    0xF \n
 */
#define I2C0_PORT_DATA       	PORTB
#define I2C0_PIN_DATA       	B2
#define I2C0_DATA_PIN	    	2
#define I2C0_MPC_DATA        	PB2PFS
#define I2C0_VALUE_MPC_DATA  	0x0F

/* =====================================================================================================================
 *  I2C1 Pin configuration
 * =====================================================================================================================
 */

/* Valid options for SCL1\n
 *      PORT    PIN   MPC       VALUE
 *      PORTD   B5    PD5PFS    0xA\n
 */
#define I2C1_PORT_CLOCK         PORTD
#define I2C1_PIN_CLOCK          B5
#define I2C1_CLOCK_PIN          5
#define I2C1_MPC_CLOCK          PD5PFS
#define I2C1_VALUE_MPC_CLOCK    0x0A

/* Valid options for SDA1\n
 *      PORT    PIN   MPC       VALUE
 *      PORTD   B3    PD3PFS    0xA\n
 */
#define I2C1_PORT_DATA          PORTD
#define I2C1_PIN_DATA           B3
#define I2C1_DATA_PIN           3
#define I2C1_MPC_DATA           PD3PFS
#define I2C1_VALUE_MPC_DATA     0x0A

/* =====================================================================================================================
 * I2C5 Pin configuration
 * =====================================================================================================================
 */

/* Valid options for SCL5\n
 *      PORT    PIN   MPC       VALUE
 *      PORTB   B6    PB6PFS    0xA\n
 *      PORTE   B0    PE0PFS    0xA\n
 */
#define I2C5_PORT_CLOCK         PORTB
#define I2C5_PIN_CLOCK          B5
#define I2C5_CLOCK_PIN          5
#define I2C5_MPC_CLOCK          PB5PFS
#define I2C5_VALUE_MPC_CLOCK    0x0A

/* Valid options for SDA5\n
 *      PORT    PIN   MPC       VALUE
 *      PORTB   B5    PB5PFS    0xA\n
 *      PORTD   B7    PD7PFS    0xA\n
 */
#define I2C5_PORT_DATA          PORTB
#define I2C5_PIN_DATA           B5
#define I2C5_DATA_PIN           5
#define I2C5_MPC_DATA           PB5PFS
#define I2C5_VALUE_MPC_DATA     0x0A

/* =====================================================================================================================
 * I2C6 Pin configuration
 * =====================================================================================================================
 */

/* Valid options for SCL6\n
 *      PORT    PIN   MPC       VALUE
 *      PORTB   B1    PB1PFS    0xA\n
 *      PORTA   B5    PA5PFS    0xA\n
 *      PORT8   80    P80PFS    0xA\n
 */
#define I2C6_PORT_CLOCK         PORTB
#define I2C6_PIN_CLOCK          B1
#define I2C6_CLOCK_PIN          1
#define I2C6_MPC_CLOCK          PB1PFS
#define I2C6_VALUE_MPC_CLOCK    0x0A

/* Valid options for SDA5\n
 *      PORT    PIN   MPC       VALUE
 *      PORTB   B2    PB2PFS    0xA\n
 *      PORTB   B0    PB0PFS    0xA\n
 *      PORT8   B1    P81PFS    0xA\n
 */
#define I2C6_PORT_DATA          PORTB
#define I2C6_PIN_DATA           B2
#define I2C6_DATA_PIN           2
#define I2C6_MPC_DATA           PB2PFS
#define I2C6_VALUE_MPC_DATA     0x0A

#endif // I2C_PRM_H_


