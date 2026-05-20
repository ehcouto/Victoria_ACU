/**
 *    @file
 *    @brief    Spi GDM module for RX24T implements the Spi Standard API (Application Programming Interface).
 *    @details  This module provides the interface to the application such as initialization of Spi,
 *              transmission and reception of Clock synchronize serial data with DTC.
 *
 *  
 *
 *  @copyright  *****  Copyright 2011-2012.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL  *****
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------

//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "uc.h"
#include "Spi.h"
#include "Dtc.h"
#include "Micro.h"
#include "string.h"
#include "Gpio.h"

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
#ifndef SPI0_START_CALLBACK
#define SPI0_START_CALLBACK()
#endif

#ifndef SPI0_END_CALLBACK
#define SPI0_END_CALLBACK()
#endif

#if (SPI0_FEATURE == ENABLED)

#if(SPI0_TX_RX_MODE == 0)

#if (SPI0_POLLING_MODE == DISABLED)
#pragma location=(DTC_VECTOR_LOCATION + (DTCE_RSPI0_SPRI0 * 4))
__no_init uint32 Dtc_Spi_Recption;
DTC_DESCRIPTOR_TYPE Dtc_Rx;
#endif

static uint16 Spi0_Rx_Buffer[SPI0_INCOMING_BUFFER_SIZE];
static uint8 Spi0_Rx_Write;
static uint8 Spi0_Rx_Read;
#endif

#if (SPI0_POLLING_MODE == DISABLED)
#pragma location=(DTC_VECTOR_LOCATION + (DTCE_RSPI0_SPTI0 * 4))
__no_init uint32 Dtc_Spi_Transmission;
DTC_DESCRIPTOR_TYPE Dtc_Tx;
#endif

static uint16 Spi0_Tx_Buffer[SPI0_OUTGOING_BUFFER_SIZE];
#if (SPI0_POLLING_MODE == ENABLED)
static uint8 Spi0_Tx_Write;
static uint8 Spi0_Tx_Read;
#endif
static uint8 Spi0_EOT;
#endif

#ifndef SPI5_START_CALLBACK
#define SPI5_START_CALLBACK()
#endif

#ifndef SPI5_END_CALLBACK
#define SPI5_END_CALLBACK()
#endif

#if (SPI5_FEATURE == ENABLED)

#if (SPI5_TX_RX_MODE == 0)

#if (SPI5_POLLING_MODE == DISABLED)
#pragma location=(DTC_VECTOR_LOCATION + (DTCE_SCI5_RXI5 * 4))
__no_init uint32 Spi5_Dtc_Recption;
DTC_DESCRIPTOR_TYPE Spi5_Dtc_Rx;
#endif

//Define the RX Buffer
static uint8 Spi5_Rx_Buffer[SPI5_INCOMING_BUFFER_SIZE];
static uint8 Spi5_Rx_Write;
static uint8 Spi5_Rx_Read;
#endif

#if (SPI5_POLLING_MODE == DISABLED)
#pragma location=(DTC_VECTOR_LOCATION + (DTCE_SCI5_TXI5 * 4))
__no_init uint32 Spi5_Dtc_Transmission;
DTC_DESCRIPTOR_TYPE Spi5_Dtc_Tx;
#endif

//Define the Tx buffer
#if (SPI5_TX_BY_REFERENCE == ENABLED)
static uint8 * Spi5_Tx_Buffer;
#else
static uint8 Spi5_Tx_Buffer[SPI5_OUTGOING_BUFFER_SIZE];
#endif

static uint8 Spi5_Tx_Write;
static uint8 Spi5_Tx_Read;
static uint8 Spi5_Busy;
#endif

#ifndef SPI0_CLOCK_DIVIDER_SPEED1
#define SPI0_CLOCK_DIVIDER_SPEED1   SPI0_CLOCK_DIVIDER
#endif

#ifndef SPI0_CLOCK_DIVIDER_SPEED2
#define SPI0_CLOCK_DIVIDER_SPEED2   SPI0_CLOCK_DIVIDER
#endif

#ifndef SPI0_CLOCK_DIVIDER_SPEED3
#define SPI0_CLOCK_DIVIDER_SPEED3   SPI0_CLOCK_DIVIDER
#endif

#ifndef SPI0_CLOCK_DIVIDER_SPEED4
#define SPI0_CLOCK_DIVIDER_SPEED4   SPI0_CLOCK_DIVIDER
#endif

#ifndef SPI0_CLOCK_DIVIDER_SPEED5
#define SPI0_CLOCK_DIVIDER_SPEED5   SPI0_CLOCK_DIVIDER
#endif

#ifndef BITRATE_DIVISION_SETTING1
#define BITRATE_DIVISION_SETTING1   BITRATE_DIVISION_SETTING
#endif

#ifndef BITRATE_DIVISION_SETTING2
#define BITRATE_DIVISION_SETTING2   BITRATE_DIVISION_SETTING
#endif

#ifndef BITRATE_DIVISION_SETTING3
#define BITRATE_DIVISION_SETTING3   BITRATE_DIVISION_SETTING
#endif

#ifndef BITRATE_DIVISION_SETTING4
#define BITRATE_DIVISION_SETTING4   BITRATE_DIVISION_SETTING
#endif

#ifndef BITRATE_DIVISION_SETTING5
#define BITRATE_DIVISION_SETTING5   BITRATE_DIVISION_SETTING
#endif

//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
//=====================================================================================================================
#if (SPI5_FEATURE == ENABLED)
static void SpiSetBaudrate(void);
#endif
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method initializes a specific SPI module by reading the Spi Configuration parameters
 *              defined in the Spi_prm.h file
 *    @image    html Spi_Initilization_Rx130x.jpg
 *    @details  Before using Spi module this method should be called to initialize specific Spi module.
 *              To make use of this API the make sure configuration macros must be defined in the Spi_prm.h file
 *    @note		for RX62T SPI works with DTC so call Dtc__Initialize() before calling the initialization of SPI
 *    @param    spi : specific SPI module
 */
void Spi__Initialize(SPI_ENUM_DEF spi)
{
#if (SPI0_FEATURE == ENABLED)
	SYSTEM.PRCR.WORD = 0xA502;
	MSTP_RSPI0 = 0;                             			// SPI MODULE ON
	SYSTEM.PRCR.WORD = 0xA500;
	Spi__Disable(SPI0);
#if (SPI0_POLLING_MODE == DISABLED)
	Dtc_Tx.MRA = 0x18;       								// MD-01( Normal Transfer mode), SZ-00(byte transfer) & SM-10(SAR value is increment after data transfer)
	Dtc_Tx.MRB = 0x00;										// DAR address value is fixed, Interrupt generated after transfer completed
	Dtc_Tx.SAR = (uint32)(&Spi0_Tx_Buffer[1]);       // Transfer source address
	Dtc_Tx.DAR = 0x00088384;								// Fix address location for transfer destination start address
	Dtc_Tx.CRA = 0;											// Transfer count register
	Dtc_Tx.CRB = 0;											// block transfer count register (not used )
#endif
	Spi0_EOT = TRUE;
#if (SPI0_POLLING_MODE == DISABLED)
	Dtc_Spi_Transmission = (uint32)&Dtc_Tx;
#if(SPI0_TX_RX_MODE == 0)
	Dtc_Rx.MRA = 0x10;									// MD-01( Normal Transfer mode), SZ-00(byte transfer) & SM-00(SAR value is fixed in receive)
	Dtc_Rx.MRB = 0x08;									// DAR address value is increment
	Dtc_Rx.SAR = 0x00088384;						    // Fix address location
	Dtc_Rx.DAR = (uint32)Spi0_Rx_Buffer;   		// Receive source address
	Dtc_Rx.CRA = 0;										// Receive count register
	Dtc_Rx.CRB = 0;										// block transfer count register (not used )

	Dtc_Spi_Recption = (uint32)&Dtc_Rx;
#endif
#endif

	// #if(SPI0_TX_RX_MODE == 0)

#if (SPI0_REMAP == 2)

    ((volatile GPIO_TYPE *)GPIO_REG[PORTD])->PDR.BIT.B2 = 1;                // clock
    ((volatile GPIO_TYPE *)GPIO_REG[PORTD])->PODR.BIT.B2 = 1;
    ((volatile GPIO_TYPE *)GPIO_REG[PORTD])->PMR.BIT.B2= 1;
    ((volatile GPIO_TYPE *)GPIO_REG[PORTD])->PCR.BIT.B2 = 1;

    ((volatile GPIO_TYPE *)GPIO_REG[PORTD])->PDR.BIT.B1 = 1;                //  MOSI
    ((volatile GPIO_TYPE *)GPIO_REG[PORTD])->PODR.BIT.B1 = 1;
    ((volatile GPIO_TYPE *)GPIO_REG[PORTD])->PMR.BIT.B1 = 1;
    ((volatile GPIO_TYPE *)GPIO_REG[PORTD])->PCR.BIT.B1 = 1;

#if(SPI0_TX_RX_MODE == 0)
    ((volatile GPIO_TYPE *)GPIO_REG[PORTD])->PODR.BIT.B0 = 0;               // SPI MISOA pin HIGH (INITIAL VALUE)
    ((volatile GPIO_TYPE *)GPIO_REG[PORTD])->PDR.BIT.B0 = 0;                // SPI MISOA  PIN CONFIGURE AS INPUT
    ((volatile GPIO_TYPE *)GPIO_REG[PORTD])->PMR.BIT.B0 = 1;                // SPI MISOA PIN AS PERIPHERAL FUNCTION
    ((volatile GPIO_TYPE *)GPIO_REG[PORTD])->PCR.BIT.B0 = 1;                // ALL INTERNAL PULL UP DISABLED
#endif
    MPC.PWPR.BIT.B0WI = 0;
    MPC.PWPR.BIT.PFSWE = 1;

    MPC.PD2PFS.BIT.PSEL = 0x0D;         // RSPCKA   -   PD2- CLOCK PIN = 1101
    MPC.PD1PFS.BIT.PSEL = 0x0D;         // MOSIA    -   PD1-    = 1101
#if(SPI0_TX_RX_MODE == 0)
    MPC.PD0PFS.BIT.PSEL = 0x0D;         // MISOA    -   PD0     =   1101
#endif
    MPC.PWPR.BIT.PFSWE = 0;
    MPC.PWPR.BIT.B0WI = 1;

#elif (SPI0_REMAP == 1)

    ((volatile GPIO_TYPE *)GPIO_REG[PORTB])->PDR.BIT.B3 = 1;                // clock
    ((volatile GPIO_TYPE *)GPIO_REG[PORTB])->PODR.BIT.B3 = 1;
    ((volatile GPIO_TYPE *)GPIO_REG[PORTB])->PMR.BIT.B3 = 1;
    ((volatile GPIO_TYPE *)GPIO_REG[PORTB])->PCR.BIT.B3 = 1;

    ((volatile GPIO_TYPE *)GPIO_REG[PORTA])->PDR.BIT.B5 = 1;                //  MOSI
    ((volatile GPIO_TYPE *)GPIO_REG[PORTA])->PODR.BIT.B5 = 1;
    ((volatile GPIO_TYPE *)GPIO_REG[PORTA])->PMR.BIT.B5 = 1;
    ((volatile GPIO_TYPE *)GPIO_REG[PORTA])->PCR.BIT.B5 = 1;

#if(SPI0_TX_RX_MODE == 0)
    ((volatile GPIO_TYPE *)GPIO_REG[PORTB])->PODR.BIT.B0 = 0;               // SPI MISOA pin HIGH (INITIAL VALUE)
    ((volatile GPIO_TYPE *)GPIO_REG[PORTB])->PDR.BIT.B0 = 0;                // SPI MISOA  PIN CONFIGURE AS INPUT
    ((volatile GPIO_TYPE *)GPIO_REG[PORTB])->PMR.BIT.B0 = 1;                // SPI MISOA PIN AS PERIPHERAL FUNCTION
    ((volatile GPIO_TYPE *)GPIO_REG[PORTB])->PCR.BIT.B0 = 1;                // ALL INTERNAL PULL UP DISABLED
#endif
    MPC.PWPR.BIT.B0WI = 0;
    MPC.PWPR.BIT.PFSWE = 1;

    MPC.PB3PFS.BIT.PSEL = 0x0D;         // RSPCKA   -   PB3- CLOCK PIN = 1101
    MPC.PA5PFS.BIT.PSEL = 0x0D;         // MOSIA    -   PA5-    = 1101
#if(SPI0_TX_RX_MODE == 0)
    MPC.PB0PFS.BIT.PSEL = 0x0D;         // MISOA    -   PB0     =   1101
#endif
    MPC.PWPR.BIT.PFSWE = 0;

    MPC.PWPR.BIT.B0WI = 1;
#elif (SPI0_REMAP == 0)

	((volatile GPIO_TYPE *)GPIO_REG[PORT2])->PDR.BIT.B4 = 1;				// clock
	((volatile GPIO_TYPE *)GPIO_REG[PORT2])->PODR.BIT.B4 = 1;
	((volatile GPIO_TYPE *)GPIO_REG[PORT2])->PMR.BIT.B4 = 1;
	((volatile GPIO_TYPE *)GPIO_REG[PORT2])->PCR.BIT.B4 = 1;

	((volatile GPIO_TYPE *)GPIO_REG[PORT2])->PDR.BIT.B3 = 1;				//	MOSI
	((volatile GPIO_TYPE *)GPIO_REG[PORT2])->PODR.BIT.B3 = 1;
	((volatile GPIO_TYPE *)GPIO_REG[PORT2])->PMR.BIT.B3 = 1;
	((volatile GPIO_TYPE *)GPIO_REG[PORT2])->PCR.BIT.B3 = 1;

#if(SPI0_TX_RX_MODE == 0)
	((volatile GPIO_TYPE *)GPIO_REG[PORT2])->PODR.BIT.B2 = 0;				// SPI MISOA pin HIGH (INITIAL VALUE)
	((volatile GPIO_TYPE *)GPIO_REG[PORT2])->PDR.BIT.B2 = 0;				// SPI MISOA  PIN CONFIGURE AS INPUT
	((volatile GPIO_TYPE *)GPIO_REG[PORT2])->PMR.BIT.B2 = 1;				// SPI MISOA PIN AS PERIPHERAL FUNCTION
	((volatile GPIO_TYPE *)GPIO_REG[PORT2])->PCR.BIT.B2 = 1;				// ALL INTERNAL PULL UP DISABLED
#endif
	MPC.PWPR.BIT.B0WI = 0;
	MPC.PWPR.BIT.PFSWE = 1;

	MPC.P24PFS.BIT.PSEL = 0x0D;			// RSPCKA 	- 	P24- CLOCK PIN = 1101
	MPC.P23PFS.BIT.PSEL = 0x0D;			// MOSIA	-	P23-  	= 1101
#if(SPI0_TX_RX_MODE == 0)
	MPC.PC22FS.BIT.PSEL = 0x0D;			// MISOA	-	P22		=	1101
#endif
	MPC.PWPR.BIT.PFSWE = 0;

	MPC.PWPR.BIT.B0WI = 1;
#else
#error: Invalid option, it must be 0,1 or 2
#endif
	// #endif


	//  IOPORT.PFHSPI.BIT.RSPIS  = SPI0_REMAP;      			//SELECT MOSI-B,MISO-B,CLOCK-B
	//  IOPORT.PFGSPI.BYTE = 0xE;

	RSPI0.SPPCR.BIT.MOIFE    = 1;               			//MOSI IDEAL
	RSPI0.SPPCR.BIT.MOIFV    = 0;               			//MOSI IDEAL
	RSPI0.SPBR = SPI0_CLOCK_DIVIDER;           				//BIT RATE pclk=50Mhz =6.25Mbps
	RSPI0.SPCMD0.BIT.BRDV    = BITRATE_DIVISION_SETTING;

	RSPI0.SPCMD0.BIT.CPHA = SPI0_PHASE_CLOCK;   			//DATA VARIATION ON ODD EDGE & SAMPLING ON EVEN EDGE
	RSPI0.SPCMD0.BIT.CPOL = SPI0_POLARITY_CLOCK;			//CLOCK POLARITY WHEN IDIAL
	RSPI0.SPCMD0.BIT.SPB  = 4;                  			//8-BIT DATA
	RSPI0.SPCMD0.BIT.LSBF = SPI0_DATA_ORDER;    			//MSB FIRST
	RSPI0.SPCR.BIT.MSTR   = 1;                  			//MASTER select
	RSPI0.SPCR.BIT.TXMD   = 0;                  			//full duplex
	RSPI0.SPCR.BIT.SPMS   = 1;                  			//3-wire spi
	RSPI0.SPCR2.BIT.SPIIE = 0;

#if (SPI0_POLLING_MODE == DISABLED)
#if(SPI0_TX_RX_MODE == 0)
	ICU.IER[IER_RSPI0_SPEI0].BIT.IEN4 = 1;                  //INTERRUPT REQUEST FOR ERROR
	ICU.IER[IER_RSPI0_SPRI0].BIT.IEN5 = 1;      			//INTERRUPT REQUEST RX
#endif
	ICU.IER[IER_RSPI0_SPTI0].BIT.IEN6 = 1;      			//INTERRUPT REQUEST TX
	ICU.IER[IER_RSPI0_SPII0].BIT.IEN_RSPI0_SPII0 = 1;

#if(SPI0_TX_RX_MODE == 0)
	ICU.IPR[IPR_RSPI0_SPEI0].BYTE = SPI0_INTERRUPT_PRIORITY;    // ERROR INTERRUPT PRIORITY
	ICU.IPR[IPR_RSPI0_SPRI0].BYTE = SPI0_INTERRUPT_PRIORITY;    // RX PRIORITY
#endif
	ICU.IPR[IPR_RSPI0_SPTI0].BYTE = SPI0_INTERRUPT_PRIORITY;    // TX PRIORITY
	ICU.IPR[IPR_RSPI0_SPII0].BYTE = SPI0_INTERRUPT_PRIORITY;	// Ideal PRIORITY
#endif

#if(SPI0_TX_RX_MODE == 0)
	RSPI0.SPCR.BIT.SPEIE = 0;                                   //Disabled error interrupt
	RSPI0.SPCR.BIT.SPRIE = 0;                   			 	//Disabled receive interrupt
#endif
	RSPI0.SPCR.BIT.SPTIE = 0;                   				//Disabled transmit interrupt
	RSPI0.SPCR.BIT.SPE = 1;                     				//Disabled spi function
	Spi__Clear(SPI0);
#endif

#if (SPI5_FEATURE == ENABLED)
    ((volatile GPIO_TYPE *)GPIO_REG[PORTA])->PODR.BIT.B4 =1;
    ((volatile GPIO_TYPE *)GPIO_REG[PORTA])->PDR.BIT.B4 = 1;
    ((volatile GPIO_TYPE *)GPIO_REG[PORTA])->PODR.BIT.B1 =1;
    ((volatile GPIO_TYPE *)GPIO_REG[PORTA])->PDR.BIT.B1 = 1;
    ((volatile GPIO_TYPE *)GPIO_REG[PORTA])->PDR.BIT.B2 = 0;
    ((volatile GPIO_TYPE *)GPIO_REG[PORTA])->PMR.BIT.B4 = 1;
    ((volatile GPIO_TYPE *)GPIO_REG[PORTA])->PMR.BIT.B2=  1;
    ((volatile GPIO_TYPE *)GPIO_REG[PORTA])->PMR.BIT.B1 = 1;
	MPC.PWPR.BIT.B0WI = 0;
	MPC.PWPR.BIT.PFSWE = 1;
	MPC.SPI5_MOSI_MPC.BYTE = SPI_MOSI_VALUE_MPC;
	MPC.SPI5_MISO_MPC.BYTE = SPI_MISO_VALUE_MPC;
	MPC.SPI5_CLK_MPC.BYTE = SPI_CLK_VALUE_MPC;
	MPC.PWPR.BIT.PFSWE = 0;
	MPC.PWPR.BIT.B0WI = 1;
	SYSTEM.PRCR.WORD = 0xA502;
	MSTP_SCI5 = 0;
	SYSTEM.PRCR.WORD = 0xA500;
#if (SPI5_POLLING_MODE == DISABLED)
	Spi5_Dtc_Tx.MRA = 0x08;       							   // MD-00( Normal Transfer mode), SZ-00(byte transfer) & SM-10(SAR value is increment after data transfer)
	Spi5_Dtc_Tx.MRB = 0x00;									   // DAR address value is fixed, Interrupt generated after transfer completed
	Spi5_Dtc_Tx.SAR = (uint32)(Spi5_Tx_Buffer);              // Transfer source address
	Spi5_Dtc_Tx.DAR = 0x0008A0A3;							   // Fix address location for transfer destination start address
	Spi5_Dtc_Tx.CRA = 0;										   // Transfer count register
	Spi5_Dtc_Tx.CRB = 0;										   // block transfer count register (not used )
#endif
	Spi5_Busy = FALSE;
#if (SPI5_POLLING_MODE == DISABLED)
	Spi5_Dtc_Transmission = (uint32)&Spi5_Dtc_Tx;

	#if(SPI5_TX_RX_MODE == 0)
	Spi5_Dtc_Rx.MRA = 0x00;									   // MD-00( Normal Transfer mode), SZ-00(byte transfer) & SM-00(SAR value is fixed in receive)
	Spi5_Dtc_Rx.MRB = 0x08;									   // DAR address value is increment
	Spi5_Dtc_Rx.SAR = 0x0008A0A5;						       // Fix address location
	Spi5_Dtc_Rx.DAR = (uint32)&Spi5_Rx_Buffer;   		       // Receive source address
	Spi5_Dtc_Rx.CRA = 0;										   // Receive count register
	Spi5_Dtc_Rx.CRB = 0;										   // block transfer count register (not used )
	Spi5_Dtc_Recption = (uint32)&Spi5_Dtc_Rx;
#endif
#endif

	SCI5.SCR.BIT.TIE = FALSE;								// TXI interrupt is disabled
	SCI5.SCR.BIT.RIE = FALSE;								// RXI and ERI interrupt are disabled
	SCI5.SCR.BIT.TE = FALSE;								// Serial transmission disabled
	SCI5.SCR.BIT.RE = FALSE;								// Serial reception disabled
	SCI5.SCR.BIT.TEIE = FALSE;								// TEI interrupt request is disabled
	SCI5.SMR.BYTE = 0x80;									// * clock synchronous mode
	SCI5.SCMR.BIT.SMIF = FALSE;								// serial communications interface mode
	SCI5.SIMR1.BIT.IICM = FALSE;							// serial communications interface mode
	SCI5.SPMR.BYTE = 0;										// serial communications interface mode
	SCI5.SCMR.BIT.SINV = FALSE;								// no bit inversion
	SCI5.SCMR.BIT.SDIR = TRUE;								// transfer with MSB-first
	SCI5.SPMR.BIT.CKPOL = SPI5_PHASE_CLOCK;   				//Clock is delayed
	SCI5.SPMR.BIT.CKPOL = SPI5_POLARITY_CLOCK;   			//Clock polarity
	SpiSetBaudrate();
	SCI5.SCR.BIT.CKE = 0x00;								// on-chip baud rate generator
	IEN(SCI5, ERI5) = 1;
	IPR(SCI5, ERI5) = 3;									//lowest priority
#if(SPI5_TX_RX_MODE == 0)
	IEN(SCI5, RXI5) = 1;
	IPR(SCI5, RXI5) = 3;									//lowest priority
    SCI5.SCR.BYTE |= 0x50;                                  // Serial TX and RX Interrupts enabled
#endif
	IEN(SCI5, TEI5) = 1;
	IPR(SCI5, TEI5) = 3;									//lowest priority
	IEN(SCI5, TXI5) = 1;
    IPR(SCI5, TXI5) = 3;									//lowest priority
	SCI5.SCR.BYTE |= 0xA4;									// Serial TX and RX Interrupts enabled
	Spi__Clear(SPI5);

#endif

}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method pushes data into transmission FIFO and initiates the Spi transmission.
 *    @details  Before writing data to transmission FIFO Spi device state should be checked.
 *    @image    html Spi_Write_Rx130x.jpg
 *    @param    spi : Defines the specific Spi device.
 *    @param    *buf: It specify the buffer which contains the data to be sent.
 *    @param    size: It specify the no of bytes of data should be send
 *    @return   unsigned char
 *      @retval TRUE(1): if data writing into transmission FIFO is successful.
 *      @retval FALSE(0):if data writing into transmission FIFO is unsuccessful.
 */
BOOL_TYPE Spi__Write(SPI_ENUM_DEF spi, uint8 * buf, uint16 size)
{
	BOOL_TYPE response;

	response = FALSE;
#if (SPI0_FEATURE == ENABLED)

	uint16 indx;

#if (SPI0_POLLING_MODE == DISABLED)
	if( (Dtc_Tx.CRA == 0) &&
			(Spi0_EOT == TRUE) )
#else
		if(Spi0_EOT == TRUE)
#endif
		{
			if (size < SPI0_OUTGOING_BUFFER_SIZE)
			{
#if (SPI0_POLLING_MODE == DISABLED)
				Dtc__Disable(DTCE_RSPI0_SPTI0);
#if(SPI0_TX_RX_MODE == 0)
				Dtc__Disable(DTCE_RSPI0_SPRI0);
#endif
#endif


				SPI0_START_CALLBACK();

				RSPI0.SPCR.BIT.SPEIE = 0;           //Disabled SPI error interrupt
				RSPI0.SPCR.BIT.SPRIE = 0;           //Disabled receive interrupt
				RSPI0.SPCR.BIT.SPTIE = 0;           //Disabled transmit interrupt

				for (indx=0;indx<size;indx++)
				{
					Spi0_Tx_Buffer[indx] = (uint16)buf[indx];
				}

#if (SPI0_FEATURE == ENABLED)
#if(SPI0_TX_RX_MODE == 0)
				Spi0_Rx_Write = 0;
				Spi0_Rx_Read = 0;
#if (SPI0_POLLING_MODE == ENABLED)
				Spi0_Tx_Write = 0;
				Spi0_Tx_Read = 0;
#endif
#endif
#endif

#if (SPI0_POLLING_MODE == ENABLED)
				Spi0_Tx_Write = size;
#endif
				Spi0_EOT = FALSE;

#if (SPI0_POLLING_MODE == DISABLED)
#if(SPI0_TX_RX_MODE == 0)
				Dtc_Rx.DAR = (uint32)Spi0_Rx_Buffer;
				Dtc_Rx.CRA= size;
				Dtc__Enable(DTCE_RSPI0_SPRI0);
#endif

				if (size > 1)
				{
					Dtc_Tx.SAR = (uint32)(&Spi0_Tx_Buffer[1]);
					Dtc_Tx.CRA = size-1;
					Dtc__Enable(DTCE_RSPI0_SPTI0);
				}
#endif
				Spi__Enable(SPI0);
				//RSPI0.SPDR.LONG = ((unsigned long)Spi0_Tx_Buffer[0])<<16;
#if (SPI0_POLLING_MODE == DISABLED)
				RSPI0.SPDR.WORD.H = (uint16)Spi0_Tx_Buffer[0];
#else
				RSPI0.SPDR.WORD.H = (uint16)Spi0_Tx_Buffer[Spi0_Tx_Read];
				Spi0_Tx_Read++;
#endif

#if(SPI0_TX_RX_MODE == 0)
				Spi0_Rx_Write = size;
#endif

				response = TRUE;
			}
		}
#endif

#if (SPI5_FEATURE == ENABLED)
#if (SPI5_POLLING_MODE == DISABLED)
	if( (Spi5_Dtc_Tx.CRA == 0) &&
			(Spi5_Busy == FALSE) )
#else
		if(Spi5_Busy == FALSE)
#endif
		{
			if (size <= SPI5_OUTGOING_BUFFER_SIZE)
			{

#if (SPI5_POLLING_MODE == DISABLED)
				Dtc__Disable(DTCE_SCI5_TXI5);
#if(SPI5_TX_RX_MODE == 0)
				Dtc__Disable(DTCE_SCI5_RXI5);
#endif
#endif
				SPI5_START_CALLBACK();
				Spi__Disable(SPI5);
				Spi__Clear(SPI5);
#if (SPI5_TX_BY_REFERENCE == ENABLED)
				Spi5_Tx_Buffer = buf;
#else
				memcpy(Spi5_Tx_Buffer,buf,size);
#if (SPI5_POLLING_MODE == DISABLED)
				if (size > 1)
				{
					Spi5_Dtc_Tx.SAR = (uint32)(Spi5_Tx_Buffer);
					Spi5_Dtc_Tx.CRA = size;
					Dtc__Enable(DTCE_SCI5_TXI5);
				}
#if(SPI5_TX_RX_MODE == 0)
				Spi5_Dtc_Rx.DAR = (uint32)Spi5_Rx_Buffer;
				Spi5_Dtc_Rx.CRA= size;
				Dtc__Enable(DTCE_SCI5_RXI5);
#endif
#endif
#endif
				Spi5_Tx_Write = size;
				Spi5_Tx_Read = 0;
				Spi5_Busy = TRUE;
				// Enable Spi TX - data transfer will be performed on TX interrupt or Dtc
				Spi__Enable(SPI5);
				response = TRUE;
			}
		}
#endif
	return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method reads the data from the SPI incoming buffer.
 *    @details  Before reading a data from spi device, dummy write operation needs to performed.
 *    @image    html Spi_Read_Rx130x.jpg
 *    @param    spi : Defines the specific Spi device.
 *    @param    *buf: It specify the buffer where the read data should be copied to
 *    @param    size: It specify the no of bytes of data should be read
 *    @return   unsigned char
 *      @retval TRUE(1): if data reading from incoming reception FIFO is successful.
 *      @retval FALSE(0):if data reading from incoming reception FIFO is unsuccessful.
 *
 */
BOOL_TYPE Spi__Read(SPI_ENUM_DEF spi, uint8 * buf, uint16 size)
{
	BOOL_TYPE response;

	response = FALSE;
    uint8 count;

#if (SPI0_FEATURE == ENABLED)
	if(spi == SPI0)
	{
#if (SPI0_POLLING_MODE == DISABLED)
		if( (Dtc_Tx.CRA == 0) &&
				(Spi0_EOT == TRUE) )
#else
			if(Spi0_EOT == TRUE)
#endif
			{
#if(SPI0_TX_RX_MODE == 0)
				count = (Spi0_Rx_Write - Spi0_Rx_Read);
				if (size <= ((uint16)count))
				{
					for (count=0;count<size;count++)
					{
						buf[count] = (uint8)Spi0_Rx_Buffer[Spi0_Rx_Read];
						Spi0_Rx_Read++;
					}
					response = TRUE;
				}
#endif
			}
	}
#endif
#if (SPI5_FEATURE == ENABLED)
	if(spi == SPI5)
	{
#if (SPI5_POLLING_MODE == DISABLED)
	if( (Spi5_Dtc_Tx.CRA == 0) &&
			(Spi5_Busy == FALSE) )
#else
		if(Spi5_Busy == FALSE)
#endif
		{
#if(SPI5_TX_RX_MODE == 0)
			count = (Spi5_Rx_Write - Spi5_Rx_Read);
			if (size <= ((uint16)count))
			{
				for (count=0;count<size;count++)
				{
					buf[count] = (uint8)Spi5_Rx_Buffer[Spi5_Rx_Read];
					Spi5_Rx_Read++;
				}
				response = TRUE;
			}
#endif
		}
	}
#endif
	return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method checks the state of the specific Spi for specific request. Such as busy,
 *              idle or no bytes received in receive FIFO.
 *    @details  This method is used check the state of spi device (i.e. Busy or idle).Also checks,
 *              if data is received in receive FIFO based on the request
 *    @param    spi   : Defines the specific Spi device.
 *    @param    index : index enumerator defines what should be checked whether Spi state or
 *                      received buffer state.
 *    @return   unsigned char
 *              SPI_STATUS_DEF:
 *              Response: SPI_STATE_IDLE (0) means Spi device is free.
 *                        SPI_STATE_BUSY (1) means Spi device busy.
 *              SPI_STATUS_BUFFER_IN:
 *              Response: The no. bytes received in the receive FIFO.
 */
uint16 Spi__GetStatus(SPI_ENUM_DEF spi, SPI_STATUS_DEF index)
{
	uint16 response;

	response = (uint16)FALSE;

#if (SPI0_FEATURE == ENABLED)
	if(spi == SPI0)
	{
		switch (index)
		{
		case SPI_STATUS_STATE:
			response = (uint16)SPI_STATE_BUSY;
#if (SPI0_POLLING_MODE == DISABLED)
			if( (Dtc_Tx.CRA == 0) &&
					(Spi0_EOT == TRUE) )
#else
				if(Spi0_EOT == TRUE)
#endif
				{
					response = (uint16)SPI_STATE_IDLE;
				}
			break;
		case SPI_STATUS_BUFFER_IN:
#if(SPI0_TX_RX_MODE == 0)
			response = (uint16)(Spi0_Rx_Write - Spi0_Rx_Read);
#endif
			break;
		default:
			break;
		}
	}
#endif
#if (SPI5_FEATURE == ENABLED)
	if(spi == SPI5)
	{
		switch (index)
		{
		case SPI_STATUS_STATE:
			response = (uint16)SPI_STATE_BUSY;
#if (SPI5_POLLING_MODE == DISABLED)
	if( (Spi5_Dtc_Tx.CRA == 0) &&
			(Spi5_Busy == FALSE) )
#else
		if(Spi5_Busy == FALSE)
#endif
			{
				response = (uint16)SPI_STATE_IDLE;
			}
			break;
		case SPI_STATUS_BUFFER_IN:
#if(SPI5_TX_RX_MODE == 0)
			response = (uint16)(Spi5_Rx_Write - Spi5_Rx_Read);
#endif
			break;
		default:
			break;
		}
	}
#endif
	return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    It enables a specific Spi device.
 *    @details  This method is used to enable SPI module.
 *    @param    spi : specific spi device
 */
void Spi__Enable(SPI_ENUM_DEF spi)
{
#if (SPI0_FEATURE == ENABLED)
	if(spi == SPI0)
	{
		RSPI0.SPCR.BIT.SPTIE = 1;                   // ENABLED transmit interrupt
		RSPI0.SPCR.BIT.SPEIE = 1;                   // Enable SPI ERROR interrupt
		RSPI0.SPCR.BIT.SPE   = 1;                   // ENABLED SPI function
		RSPI0.SPCR2.BIT.SPIIE = 0;
#if(SPI0_TX_RX_MODE == 0)
		RSPI0.SPCR.BIT.SPRIE = 1;               //ENABLED receive interrupt
#else
		RSPI0.SPCR.BIT.SPRIE = 0;               //DISABLED receive interrupt
#endif
	}
#endif

#if (SPI5_FEATURE == ENABLED)
	if(spi == SPI5)
	{
		SCI5.SCR.BIT.TIE = TRUE;                   // TXI interrupt is disabled
		SCI5.SCR.BIT.TE = TRUE;                    // Serial transmission disabled
#if(SPI5_TX_RX_MODE == 0)
		SCI5.SCR.BIT.RIE = TRUE;                   // RXI and ERI interrupt are disabled
		SCI5.SCR.BIT.RE = TRUE;                    // Serial reception disabled
#endif
	}
#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    It disables a specific Spi device.
 *    @details  This method is used to disable SPI module.
 *    @param    spi : specific spi device
 */
void Spi__Disable(SPI_ENUM_DEF spi)
{
#if (SPI0_FEATURE == ENABLED)
	if(spi == SPI0)
	{
		RSPI0.SPCR.BIT.SPEIE = 0;                   //Disabled SPI error interrupt
		RSPI0.SPCR.BIT.SPRIE = 0;                   //Disabled receive interrupt
		RSPI0.SPCR.BIT.SPTIE = 0;                   //Disabled transmit interrupt
		RSPI0.SPCR2.BIT.SPIIE = 0;
		RSPI0.SPCR.BIT.SPE   = 0;                   //Disabled SPI function

#if (SPI0_POLLING_MODE == DISABLED)
		Dtc__Disable(DTCE_RSPI0_SPTI0);
#if(SPI0_TX_RX_MODE == 0)
		Dtc__Disable(DTCE_RSPI0_SPRI0);
#endif
#endif
	}
#endif

#if (SPI5_FEATURE == ENABLED)
	if(spi == SPI5)
	{
		SCI5.SCR.BIT.TIE = FALSE;                   // TXI interrupt is disabled
		SCI5.SCR.BIT.TE = FALSE;                    // Serial transmission disabled
		SCI5.SCR.BIT.TEIE = FALSE;                  // TEI interrupt request is disabled
#if(SPI5_TX_RX_MODE == 0)
		SCI5.SCR.BIT.RIE = FALSE;                   // RXI and ERI interrupt are disabled
		SCI5.SCR.BIT.RE = FALSE;                    // Serial reception disabled
#endif
#if (SPI5_POLLING_MODE == DISABLED)
		Dtc__Disable(DTCE_SCI5_TXI5);
#if(SPI5_TX_RX_MODE == 0)
		Dtc__Disable(DTCE_SCI5_RXI5);
#endif
#endif
	}
#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method clears transmit and receive buffers of a specific Spi.
 *    @image    html Spi_Clear_Rx130x.jpg
 *    @param    spi : specific spi device
 */
void Spi__Clear(SPI_ENUM_DEF spi)
{

#if (SPI0_FEATURE == ENABLED)
	if(spi == SPI0)
	{
		Spi0_EOT = TRUE;
#if(SPI0_TX_RX_MODE == 0)
		Spi0_Rx_Write = 0;
		Spi0_Rx_Read = 0;
#if (SPI0_POLLING_MODE == ENABLED)
		Spi0_Tx_Write = 0;
#endif
#endif
	}
#endif

#if (SPI5_FEATURE == ENABLED)
	if(spi == SPI5)
	{
		Spi5_Busy = FALSE;
#if(SPI5_TX_RX_MODE == 0)
		Spi5_Rx_Write = 0;
		Spi5_Rx_Read = 0;
#endif
	}
#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method reconfigures a specific Spi device with desired configuration.
 *    @details  This function changes the configuration of a specific SPI and must called after the Spi
 *              has being initialized.Every time that the Spi is initialized it starts with the default
 *              parameters.
 *    @image    html Spi_Setconfig_Rx130x.jpg
 *    @param    spi  : spi enumerator defines the which Spi device(i.e. SPI0 / SPI1).
 *    @param    pol  : pol enumerator defines the Spi clock polarity type.
 *    @param    edge : edge enumerator defines edge action for SCK clock.
 *    @param    order: order enumerator defines MSB bit transmitted first or LSB.
 */
void Spi__SetConfiguration(SPI_ENUM_DEF spi,SPI_POLARITY_TYPE pol,SPI_EDGE_TYPE edge,SPI_ORDER_TYPE order)
{
#if (SPI0_FEATURE == ENABLED)
	if(spi == SPI0)
	{
#if (SPI0_POLLING_MODE == DISABLED)
		if( (Dtc_Tx.CRA == 0) &&
				(Spi0_EOT == TRUE) )
#else
			if(Spi0_EOT == TRUE)
#endif
			{
				RSPI0.SPCMD0.BIT.CPHA = edge;            //DATA VARIATION ON ODD EDGE & SAMPLING ON EVEN EDGE
				RSPI0.SPCMD0.BIT.CPOL = pol;             //CLOCK POLARITY WHEN IDIAL
				RSPI0.SPCMD0.BIT.LSBF = order;           //order
			}
	}
#endif

#if (SPI5_FEATURE == ENABLED)
	if(spi == SPI5)
	{
		if(Spi5_Busy == FALSE)
		{
			//   RSPI0.SPCMD0.BIT.CPHA = edge;            //DATA VARIATION ON ODD EDGE & SAMPLING ON EVEN EDGE
			//   RSPI0.SPCMD0.BIT.CPOL = pol;             //CLOCK POLARITY WHEN IDIAL
			//   RSPI0.SPCMD0.BIT.LSBF = order;           //order
		}
	}
#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * 	  @brief 	This method is used to change the speed of the SPI peripheral in running time.
 * 	  @image    html Spi_SetSpeed_Rx62x.jpg
 * 	  @param 	spi
 * 	  @param 	speed index to the speed : SPI_SPEED_1,SPI_SPEED_2,SPI_SPEED_3,SPI_SPEED_4 or SPI_SPEED_5
 */
void Spi__SetSpeed(SPI_ENUM_DEF spi, SPI_SPEED_TYPE speed)
{
#if (SPI0_FEATURE == ENABLED)
	if(spi == SPI0)
	{
		switch (speed)
		{
		case SPI_SPEED_1:
			RSPI0.SPBR = SPI0_CLOCK_DIVIDER_SPEED1;           				//BIT RATE pclk=50Mhz/2 = 25Mbps
			RSPI0.SPCMD0.BIT.BRDV = BITRATE_DIVISION_SETTING1;
			break;
		case SPI_SPEED_2:
			RSPI0.SPBR = SPI0_CLOCK_DIVIDER_SPEED2;           				//BIT RATE pclk=50Mhz/4 = 12.5Mbps
			RSPI0.SPCMD0.BIT.BRDV = BITRATE_DIVISION_SETTING2;
			break;
		case SPI_SPEED_3:
			RSPI0.SPBR = SPI0_CLOCK_DIVIDER_SPEED3;           				//BIT RATE pclk=50Mhz/6 = 8.3Mbps
			RSPI0.SPCMD0.BIT.BRDV = BITRATE_DIVISION_SETTING3;
			break;
		case SPI_SPEED_4:
			RSPI0.SPBR = SPI0_CLOCK_DIVIDER_SPEED4;           				//BIT RATE pclk=50Mhz/8 = 6.2Mbps
			RSPI0.SPCMD0.BIT.BRDV = BITRATE_DIVISION_SETTING4;
			break;
		case SPI_SPEED_5:
			RSPI0.SPBR = SPI0_CLOCK_DIVIDER_SPEED5;           				//BIT RATE pclk=50Mhz/10 = 5Mbps
			RSPI0.SPCMD0.BIT.BRDV = BITRATE_DIVISION_SETTING5;
			break;
		default:
			RSPI0.SPBR = SPI0_CLOCK_DIVIDER;           				        //BIT RATE pclk=50Mhz =6.25Mbps
			RSPI0.SPCMD0.BIT.BRDV = BITRATE_DIVISION_SETTING;
			break;
		}
	}
#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles Spi Data Transmission in the polling mode
 *    @image
 *    @details
 */
void Spi__Handler(void)
{
#if (SPI0_POLLING_MODE == ENABLED)
	Spi0__TxInterruptHandler();
	Spi0__RxInterruptHandler();
	Spi0__IdleInterruptHandler();
	Spi0__ErrInterruptHandler();
#endif

#if (SPI5_POLLING_MODE == ENABLED)
    Spi5__TxInterruptHandler();
    Spi5__RxInterruptHandler();
    Spi5__ErrInterruptHandler();
#endif

}
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the Spi0 Error interrupt
 *    @details  This needs to be configured in the SRInterruptVector_prm.h file
 *              #define SRINTERRUPTVECTOR__SPIEI0          Spi0__ErrInterruptHandler
 *
 */
void Spi0__ErrInterruptHandler(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

	#if (SPI0_FEATURE == ENABLED)
		#if (SPI0_POLLING_MODE == ENABLED)
			if(IR(RSPI0, SPEI0) == 1)
			{
		#endif
				if(RSPI0.SPSR.BIT.OVRF)
				{
					RSPI0.SPSR.BIT.OVRF = 0;
				}
				if(RSPI0.SPSR.BIT.MODF)
				{
					RSPI0.SPSR.BIT.MODF = 0;
				}
				if(RSPI0.SPSR.BIT.PERF)
				{
					RSPI0.SPSR.BIT.PERF = 0;
				}
		#if (SPI0_POLLING_MODE == ENABLED)
				IR(RSPI0, SPEI0) = 0;
			}
		#endif
	#endif

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the Spi5 Error interrupt
 *    @details  This needs to be configured in the SRInterruptVector_prm.h file
 *              #define INTERRUPTVECTOR__SCI5_ERI5          Spi5__ErrInterruptHandler
 *
 */
void Spi5__ErrInterruptHandler(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

	#if (SPI5_FEATURE == ENABLED)

		if (SCI5.SSR.BIT.ORER == 1)
		{
			SCI5.SSR.BIT.ORER = 0;               // (not present in previous implementation)
		}
		SCI0.SCR.BYTE = 0;
		SCI0.SSR.BYTE = 0;
	#endif

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the Spi Receive interrupt
 *    @details  This needs to be configured in the InterruptVector_prm.h file as below-
 *              #define SRINTERRUPTVECTOR__SPRI0          Spi0__RxInterruptHandler
 */
void Spi0__RxInterruptHandler(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

	#if (SPI0_FEATURE == ENABLED)
		#if (SPI0_POLLING_MODE == DISABLED)
			#if(SPI0_TX_RX_MODE == 0)
				RSPI0.SPCR.BIT.SPRIE = 0;                   //Disabled receive interrupt
			#endif
		#else
			if(IR(RSPI0, SPRI0) == 1)
			{
				Spi0_Rx_Buffer[Spi0_Rx_Read] = (unsigned int)RSPI0.SPDR.WORD.H;
				Spi0_Rx_Read ++;
				IR(RSPI0, SPRI0) = 0;
				if (Spi0_Rx_Read == Spi0_Tx_Write)
				{
					if (RSPI0.SPCR.BIT.MSTR == 1)
					{
						RSPI0.SPCR2.BIT.SPIIE = 1;
					}
					Spi0_Rx_Read = 0;
				}
			}
		#endif
	#endif

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the Spi Receive interrupt
 *    @details  This needs to be configured in the InterruptVector_prm.h file as below-
 *              #define INTERRUPTVECTOR__SCI5_RXI5          Spi5__RxInterruptHandler
 */
void Spi5__RxInterruptHandler(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

	#if (SPI5_FEATURE == ENABLED)
        #if ((SPI5_TX_RX_MODE != 0) || (SPI5_POLLING_MODE == ENABLED))
		    SCI5.SCR.BIT.RE = FALSE;                   // Disable RX
			SCI5.SCR.BIT.RIE = FALSE;                   // Disable RX Interrupt
        #else
		   if (Spi5_Rx_Write <= SPI5_INCOMING_BUFFER_SIZE)
			   {
				Spi5_Rx_Buffer[Spi5_Rx_Write] = SCI5.RDR;
				Spi5_Rx_Write++;
				Spi5_Rx_Read = 0;
			   }

	  #endif
#endif


	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the Spi Transmission interrupt
 *    @details  This needs to be configured in the InterruptVector_prm.h file as below-
 *              #define SRINTERRUPTVECTOR__SPTI0          Spi0__TxInterruptHandler
 */
void Spi0__TxInterruptHandler(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

	#if (SPI0_FEATURE == ENABLED)
		#if (SPI0_POLLING_MODE == DISABLED)
			RSPI0.SPCR2.BIT.SPIIE = 1;
			RSPI0.SPCR.BIT.SPTIE = 0;
		#else
			if(IR(RSPI0, SPTI0) == 1)
			{
				RSPI0.SPDR.WORD.H = Spi0_Tx_Buffer[Spi0_Tx_Read];
				Spi0_Tx_Read ++;
				IR(RSPI0, SPTI0) = 0;
				if (Spi0_Tx_Read == Spi0_Tx_Write)
				{
					RSPI0.SPCR.BIT.SPTIE = 0;
					if (RSPI0.SPCR.BIT.MSTR == 1)
					{
						RSPI0.SPCR2.BIT.SPIIE = 1;
					}
					Spi0_Tx_Read = 0;
				}
			}
		#endif
	#endif

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the Spi Transmission interrupt
 *    @details  This needs to be configured in the InterruptVector_prm.h file as below-
 *              #define INTERRUPTVECTOR__SCI5_TXI5          Spi5__TxInterruptHandler
 */
void Spi5__TxInterruptHandler(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

	#if (SPI5_FEATURE == ENABLED)
        #if (SPI5_POLLING_MODE == ENABLED)
          if (Spi5_Tx_Read < Spi5_Tx_Write)
          {
             uint8 idx = Spi5_Tx_Read;
             Spi5_Tx_Read++;
             SCI5.TDR = Spi5_Tx_Buffer[idx];
          }
          else
        #endif
          {
             SCI5.SCR.BIT.TIE = FALSE;                     // TXI interrupt is disabled
             SCI5.SCR.BIT.TEIE = TRUE;                     // TX End interrupt is enabled
             SCI5.SSR.BIT.TEND = TRUE;                     // Force TEND event to complete data transfer
          }

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the Spi Transmission interrupt
 *    @details  This needs to be configured in the InterruptVector_prm.h file as below-
 *              #define INTERRUPTVECTOR__SCI5_TEI5          Spi5__TxEndInterruptHandler
 */
void Spi5__TxEndInterruptHandler(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

	#if (SPI5_FEATURE == ENABLED)
		SCI5.SCR.BIT.TEIE = FALSE;                   // TXI interrupt is disabled
		SCI5.SCR.BIT.TE = FALSE;                    // Serial transmission disabled
        Spi5_Busy = FALSE;
        SPI5_END_CALLBACK();
	#endif
#endif

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}
//----------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the Spi Ideal interrupt
 *    @details  This needs to be configured in the InterruptVector_prm.h file as below-
 *              #define SRINTERRUPTVECTOR__SPTI0          Spi0__IdleInterruptHandler
 */
void Spi0__IdleInterruptHandler(void)
{
	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_ENTER();
	#endif

	#if (SPI0_POLLING_MODE == DISABLED)
		RSPI0.SPCR2.BIT.SPIIE = 0;
	#if (SPI0_FEATURE == ENABLED)
		Spi0_EOT = TRUE;
		SPI0_END_CALLBACK();
	#endif
	#else
		if(TRUE == IR(RSPI0, SPII0))
		{
			RSPI0.SPCR.BIT.SPE = 0;
			RSPI0.SPCR2.BIT.SPIIE = 0;
			IR(RSPI0, SPII0) = 0;
	#if (SPI0_FEATURE == ENABLED)
			Spi0_Rx_Read = 0;
			Spi0_EOT = TRUE;
			SPI0_END_CALLBACK();
	#endif
		}
	#endif

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}


//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================
/**
 * @brief This method sets the Uart registers for a defined speed.
 * @param sci
 * @param speed
 */
#if (SPI5_FEATURE == ENABLED)
static void SpiSetBaudrate(void)
{
	// BRR = PCLKB / ( 8 * 2^(n-1) * Speed ), n = 0
	uint32 aux = Micro__GetClock()->PCLKB_Frequency + ( SPI5_SPEED * 4 / 2); // round to nearest
	aux /= ( SPI5_SPEED * 4); // 8 * 2^(-1)
	aux--;
	SCI5.SMR.BIT.CKS = 0;
	SCI5.BRR = (uint8) aux;

}
#endif

