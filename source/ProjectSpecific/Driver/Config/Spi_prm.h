/**
 *    @file
 *    @brief    The macro value in this file are configurable as per the user requirement.
 *    @details  It contains data that can be modified by the user in order to configure the Spi Tx,
 *              Rx buffer size,Enable/Disable the Spi device.
 *
 *
 *  @section    Applicable_Documents
 *                  List here all the applicable documents if needed. <tr>
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2015-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//-------------------------------------- Include Files ----------------------------------------------------------------
#ifndef SPI_PRM_H_
	#define SPI_PRM_H_
#include "C_Extensions.h"
//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
/**
 *    @brief  - This macro Enables or Disables SPI0 peripheral which is implemented over SSU.
 *    @details- The Spi device must be Enabled before using in the application.
 *
 *    @param  - ENABLED(1) - WWhich Enables the SPI0 peripheral.
 *              DISABLED(0) – Which Disables the SPI0 peripheral.
 *
 *    @note   - Following are the Examples\n
 *              "#define SPI0_OVER_SSU_FEATURE   ENABLED"
 *              "#define SPI0_OVER_SSU_FEATURE   DISABLED"
 */
//=============================================================================================
#define SPI0_FEATURE        DISABLED
#define SPI1_FEATURE        DISABLED
#define SPI5_FEATURE        DISABLED
#define SPI6_FEATURE        DISABLED

//=====================================================================================================================
/**
 *    @brief  - This macro Enables or Disables SPI0 polling mode feature
 *    @details-
 *
 *    @param  - ENABLED(1) - Enables the SPI0 polling mode feature.
 *              DISABLED(0) – Disables the SPI0 polling mode feature.
 *
 *    @note   - Following are the Examples\n
 *              "#define SPI0_POLLING_MODE   ENABLED"
 *              "#define SPI0_POLLING_MODE   DISABLED"
 */
//=============================================================================================
#define SPI0_POLLING_MODE	DISABLED

//=============================================================================================
 /**
 *    @brief  -  Defines the Port pin for MOSI,MISO,SCLK configuration.
 *    @details-  Port pin must be assigned for MOSI,MISO,SCLK Configuration
 *
 * <pre>
 *      -------------------------------------------------
 *     |                |           PORT PIN             |
 *     |    SPI0_REMAP  |--------------------------------|
 *     |                |   MOSI    |   MISO   |  SCLK   |
 *     |----------------------------|----------|---------|
 *     |       0        |   P2-3    |   P2-2   |  P2-4   |
 *     |----------------------------|----------|---------|
 *     |       1        |   PB-0    |   PA-5   |  PB-3   |
 *     |----------------------------|----------|---------|
 *     |       2        |   PD-0    |   PD-1   |  PD-2   |
 *      -------------------------------------------------  </pre>
 *    Note: Valid values for SPI0_REMAP are 0,1 only
 *
 *    @note   - Following are the Examples\n
 *              "#define SPI0_REMAP     1"
 */
//=============================================================================================
#define SPI0_REMAP          0

//=============================================================================================
/**
 *    @brief  - This macro defines the SPI interrupt sub-priority.
 *    @details- Each interrupt group consists of 4 interrupt sub-priorities.
 *              If multiple pending interrupts have the same group priority, the sub-priority field determines the
 *              order in which they are processed. If multiple pending interrupts have the same group priority
 *              and sub-priority, the interrupt with the highest IRQ number is processed first.
 *              The lower the sub-priority the lower the priorities of the corresponding interrupt within the group.
 *
 *    @param  - 1/2/3/4/5/6/7/8/9/10/11/12/13/14/15 (do not set 0)
 *
 *    @note   - Following are the Examples\n
 *
 *              "#define SPI0_INTERRUPT_PRIORITY    1"            The Spi sub-priority is Lower
 *              "#define SPI0_INTERRUPT_PRIORITY    15"           The Spi sub-priority is Higher
 *
 *              Note- "#define SPI0_INTERRUPT_PRIORITY    0"      The Spi sub-priority Interrupt prohibited
 *
 */

//=============================================================================================
#define SPI0_INTERRUPT_PRIORITY     3

//---------------------------------------------------------------------------------------------
/**
 *    @brief  - This macro defines Spi0 bit rate.
 *    @details-
 * <pre>
 *      Below table explains about the different speed mode with respect to Baud rate
 *      Below table explains about the different speed mode with respect to Baud rate
 *       ----------------------------------------------------------------------------
 *      |  Mode   | BRDV | Baud rate |PCLK=32MHZ | PCLK=36MHZ|PCLK=40MHZ | PCLK=50MHZ|
 *      |---------|------|-----------|-----------|-----------|-----------|-----------|
 *      |    0    |  0   |   F / 2   |  16Mbps   |   18Mbps  |  20Mbps   |  25Mbps   |
 *      |---------|------|-----------|-----------|-----------|-----------|-----------|
 *      |    1    |  0   |   F / 4   |  8Mbps    |   9Mbps   |  10Mbps   |  12.5Mbps |
 *      |---------|------|-----------|-----------|-----------|-----------|-----------|
 *      |    2    |  0   |   F / 6   |  5.33Mbps |   6Mbps   |  6.67Mbps |  8.3Mbps  |
 *      |---------|------|-----------|-----------|-----------|-----------|-----------|
 *      |    3    |  0   |   F / 8   |  4Mbps    |   4.5Mbps |  5Mbps    |  6.2Mbps  |
 *      |---------|------|-----------|-----------|-----------|-----------|-----------|
 *      |    4    |  0   |   F / 10  |  3.2Mbps  |   3.6Mbps |  4Mbps    |  5Mbps    |
 *      |---------|------|-----------|-----------|-----------|-----------|-----------|
 *      |    5    |  0   |   F / 12  |  2.67Mbps |   3Mbps   |  3.3Mbps  |  4.1Mbps  |
 *      |---------|------|-----------|-----------|-----------|-----------|-----------|
 *      |    5    |  1   |   F / 24  |  1.33Mbps |   1.5Mbps |  1.67Mbps |  2Mbps    |
 *      |---------|------|-----------|-----------|-----------|-----------|-----------|
 *      |    5    |  2   |   F / 48  |   667Kbps |   750kbps |  833kbps  |  1Mbps    |
 *      |---------|------|-----------|-----------|-----------|-----------|-----------|
 *      |    5    |  3   |   F / 96  |   333Kbps |   375kbps |  417kbps  |  521kbps  |
 *      |---------|------|-----------|-----------|-----------|-----------|-----------|
 *      |    255  |  3   |   F / 4096|  7.81Kbps |   8.8kbps |  9.78kbps |  12.2kbps |
 *       ---------------------------------------------------------------------------- </pre>
 *
 *    @param  - SPI0_CLOCK_DIVIDER          0/1/2/3/4/5/255
 *              BITRATE_DIVISION_SETTING    0/1/2/3
 *
 *    @note   - Following are the Examples\n
 *              "#define SPI0_CLOCK_DIVIDER              0"         The Spi Baud rate Frquency is FMaster/2
 *              "#define BITRATE_DIVISION_SETTING        0"         if PCLK = 50Mhz then speed is 25Mbps
 */
//=============================================================================================
#define SPI0_CLOCK_DIVIDER              4
#define BITRATE_DIVISION_SETTING        0

//=============================================================================================
// configuration for the 5 on the speeds which can be choosen on the flight
//=============================================================================================
#define SPI0_CLOCK_DIVIDER_SPEED1       4
#define BITRATE_DIVISION_SETTING1       0

#define SPI0_CLOCK_DIVIDER_SPEED2       4
#define BITRATE_DIVISION_SETTING2       0

#define SPI0_CLOCK_DIVIDER_SPEED3       4
#define BITRATE_DIVISION_SETTING3       0

#define SPI0_CLOCK_DIVIDER_SPEED4       4
#define BITRATE_DIVISION_SETTING4       0

#define SPI0_CLOCK_DIVIDER_SPEED5       4
#define BITRATE_DIVISION_SETTING5       0

//=============================================================================================
/**
 *    @brief  - This macro defines the SPI0 clock phase select.
 *    @details- If CPHA (clock phase) bit is set, data variation on odd edge,data sampling on even edge
 *              If CPHA (clock phase) bit is reset, data sampling on odd edge,data variation on even edge
 *
 *    @param  - 0 - Change data at odd edge
 *              1 - Change data at the even edge.
 *
 *    @note   - Following are the Examples\n
 *              "#define SPI0_PHASE      0"
 *              "#define SPI0_PHASE      1"
 *
 */
//=============================================================================================
#define SPI0_PHASE_CLOCK            0

//============================================================================================
#define  SPI5_PHASE_CLOCK			0   			//Clock is delayed

//=============================================================================================
/**
 *    @brief   - Defines the clock polarity when clock stops (i.e. Spi device is idle).
 *
 *    @param  - 0 - Low (L)  when clock stops
 *              1 – High(H) when clock stops
 *
 *    @note   - Following are the Examples\n
 *              "#define SPI0_POLARITY_CLOCK     0"
 *              "#define SPI0_POLARITY_CLOCK     1"
 */
//=============================================================================================
#define SPI0_POLARITY_CLOCK         0

//============================================================================================
#define SPI5_POLARITY_CLOCK			0   		//Clock polarity

//=============================================================================================
/**
 *    @brief   - Defines the SPI0 data transfer order MSB first or LSB first
 *
 *    @param  - 1 - LSB first
 *              0 – MSB first
 *
 *    @note   - Following are the Examples\n
 *              "#define SPI0_DATA_ORDER         0"
 *              "#define SPI0_DATA_ORDER         1"
 */
//=============================================================================================
#define SPI0_DATA_ORDER             0

//=============================================================================================
/**
 *    @brief  - This macro defines the SPIx mode.

 *    @param  - 0 – Both Transmitter and Receiver are ON
 *              1 - Only Transmitter are ON.
 *
 *    @note   - Following are the Examples\n
 *              "#define SPI0_TX_RX_MODE   0"
 *              "#define SPI0_TX_RX_MODE   1"
 */
//=====================================================================================================================
#define SPI0_TX_RX_MODE             0
#define SPI5_TX_RX_MODE				0
//=====================================================================================================================
/**
 *    @brief  - Defines SPIx reception buffer size
 *
 *    @param  - Minimum 1 and Maximum depends on application
 *
 *    @note   - Following are the Examples\n
 *              "#define SPI0_INCOMING_BUFFER_SIZE       10"        Defines reception buffer size as 10 \n
 *              "#define SPI0_INCOMING_BUFFER_SIZE       20"        Defines reception buffer size as 20
 */
//=====================================================================================================================
#define SPI0_INCOMING_BUFFER_SIZE       33
#define SPI5_INCOMING_BUFFER_SIZE       33
//=====================================================================================================================
/**
 *    @brief  - Defines SPIx transmit buffer size
 *
 *    @param  - Minimum 1 and Maximum depends on application
 *
 *    @note   - Following are the Examples\n
 *              "#define SPI0_OUTGOING_BUFFER_SIZE       10"
 *              "#define SPI0_OUTGOING_BUFFER_SIZE       20"
 */
//=====================================================================================================================
#define SPI0_OUTGOING_BUFFER_SIZE       33
#define SPI5_OUTGOING_BUFFER_SIZE       33
//=====================================================================================================================
/**
 *    @brief  - Call back that is called every time the Spi starts a write operation
 *
 *    @param  - Defines the port pin which state is high in every Spi write operation
 *
 *    @note   - Following is the Examples\n
 *              "#define SPI0_START_CALLBACK()       {Gpio__PinConfig(PORT7,4,OUTPUT_PUSHPULL); Gpio__PinWrite(PORT7,4,TRUE); }
 */
//=====================================================================================================================
#define SPI0_START_CALLBACK()           {Gpio__PinConfig(PORTC,2,OUTPUT_PUSHPULL); Gpio__PinWrite(PORTC,2,FALSE ); }
#define SPI5_START_CALLBACK()           {Gpio__PinConfig(PORTC,2,OUTPUT_PUSHPULL); Gpio__PinWrite(PORTC,2,FALSE ); }

//=====================================================================================================================
/**
 *    @brief  - Call back that is called every time the Spi ends a transmission operation
 *
 *    @param  - Defines the port pin which state is Low in every Spi transmission operation
 *
 *    @note   - Following is the Examples\n
 *              "#define SPI0_START_CALLBACK()      Gpio__PinWrite(PORT7,4,FALSE);
 */
//=====================================================================================================================
#define SPI0_END_CALLBACK()                Gpio__PinWrite(PORTC,2,TRUE);
#define SPI5_END_CALLBACK()                Gpio__PinWrite(PORTC,2,TRUE);

//==============================================================================================================================================
/**
 * Valid options for SPI5_MOSI\n
 *      PORT    PIN   MPC       VALUE
 *      PORTA   B4    PA4PFS    0xA\n
 *      PORTC   B3    PC3PFS    0xA\n
 */
#define SPI5_MOSI_PORT   		PORTA            //A4_MTIC5U -J3-16
#define SPI5_MOSI_PIN    		B4
#define SPI5_MOSI_MPC        	PA4PFS
#define SPI_MOSI_VALUE_MPC  	0xA
//==============================================================================================================================================
/**
 * Valid options for SPI5_MISO\n
 *      PORT    PIN   MPC       VALUE
 *      PORTA   B2    PA2PFS    0xA\n
 *      PORTA   B3    PA3PFS    0xA\n
 *      PORTC   B2    PC2PFS    0xA\n
 */
#define SPI5_MISO_PORT   		PORTA                  //A2 -J3-18
#define SPI5_MISO_PIN    		B2
#define SPI5_MISO_MPC       	PA2PFS
#define SPI_MISO_VALUE_MPC 		0xA
//==============================================================================================================================================
/**
 * Valid options for SPI5_CLK\n
 *      PORT    PIN   MPC       VALUE
 *      PORTA   B1    PA1PFS    0xA\n
 *      PORTC   B1    PC13PFS   0xA\n
 *      PORTC   B4    PC4PFS    0xA\n
 */
#define SPI5_CLK_PORT   		PORTA                    // A1_MTIOC0B -J3-19
#define SPI5_CLK_PIN    		B1
#define SPI5_CLK_MPC        	PA1PFS
#define SPI_CLK_VALUE_MPC  		0xA
//==============================================================================================================================================
/**
 *    @brief  - This macro defines the speed of SPI5
 *
 *    @param  - Defines the which speed user has defined to work SPI5 only
 *
 *    @note   - Following is the Examples\n
 *              "#SPI5_SPEED				1000000             {1mbps}
 *              "#SPI5_SPEED				500000              {500kbps}
 *              "#SPI5_SPEED				250000              {250kbps}
 *
 */
#define SPI5_SPEED				250000



#endif // SPI_PRM_H_



