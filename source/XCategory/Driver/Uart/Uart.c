/**
 *    @file     Uart.c
 *
 *    @brief    Uart GDM module for RX24T implements the Uart Standard API (Application Programming Interface).
 *
 *    @details  This module provides the interface to the application such as initialization of Uart,
 *              transmission and reception of serial data.
 *
 *    @copyright  Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */

//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "Uart.h"
#include "SRMicro.h"
#include "uc.h"
#include "Gpio.h"

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------

#ifndef UART1_POLLING_MODE
	#define UART1_POLLING_MODE 	    DISABLED
#endif

#ifndef UART5_POLLING_MODE
	#define UART5_POLLING_MODE   	DISABLED
#endif

#ifndef UART6_POLLING_MODE
	#define UART6_POLLING_MODE 	    DISABLED
#endif

typedef struct
{
    uint8 data              :8;
    uint8 parity_err        :1;
    uint8 frame_err         :1;
    uint8 noise             :1;
    uint8 overrun_err       :1;
    uint8 incomming_break   :1;
    uint8 unused            :3;
} DATA_REGISTER_TYPE;

#ifndef UART_FIFO_SIZE
    #define UART_FIFO_SIZE      22
#endif

#define   ENABLE_PRC1_BIT                0xA502
#define   DISABLE_PRC1_BIT               0xA500
#define   ENABLE_RXDESEL_BIT             0x80      //A falling edge on the RXDn pin is detected as the start bit.
#define   ENABLE_RE_TE_INTERRUPTS        0x30      // RX & Tx interrupts enable
#define   ENABLE_RE_RIE_TE_INTERRUPTS    0x70      // All Interrupts enable

typedef struct
{
    uint8 pt_write;
    uint8 pt_read;
    DATA_REGISTER_TYPE buffer[UART_FIFO_SIZE];          // the upper byte holds the flags, the lower byte holds the data
} UART_FIFO_TYPE;



#if(UART1_PERIPHERAL == ENABLED)
    #ifndef UART1_TX_PRIORITY
        #error:"UART1_TX_PRIORITY must define in Uart_Prm.h file"
    #endif
    #ifndef UART1_RX_PRIORITY
        #error:"UART1_RX_PRIORITY must define in Uart_Prm.h file"
    #endif
    #ifndef TXD1_PORT
       #error:"TXD1_PORT must define with assigned port in Uart_Prm.h file"
    #endif
    #ifndef TXD1_PIN
       #error:"TXD1_PIN must define with assigned pin in Uart_Prm.h file"
    #endif
    #ifndef RXD1_PORT
      #error:"RXD1_PORT must define with assigned port in Uart_Prm.h file"
   #endif
   #ifndef RXD1_PIN
      #error:"RXD1_PIN must define with assigned pin in Uart_Prm.h file"
   #endif

   static uint8 Uart1_Rx_Fifo_pt_write;
   static uint8 Uart1_Rx_Fifo_pt_read;
   static DATA_REGISTER_TYPE Uart1_Rx_Fifo_buffer[UART_FIFO_SIZE];

   static uint8 Uart1_Tx_Fifo_pt_write;
   static uint8 Uart1_Tx_Fifo_pt_read;
   static uint8 Uart1_Tx_Fifo_buffer[UART_FIFO_SIZE];

   static  DATA_REGISTER_TYPE Uart1_LastData;
   static UART_MEMORY_SEGMENT uint8 Uart1_Break;
#endif


#if(UART5_PERIPHERAL == ENABLED)
    #ifndef UART5_TX_PRIORITY
        #error:"UART5_TX_PRIORITY must define in Uart_Prm.h file"
    #endif
    #ifndef UART5_RX_PRIORITY
        #error:"UART5_RX_PRIORITY must define in Uart_Prm.h file"
    #endif
    #ifndef TXD5_PORT
       #error:"TXD5_PORT must define with assigned port in Uart_Prm.h file"
    #endif
    #ifndef TXD5_PIN
       #error:"TXD5_PIN must define with assigned pin in Uart_Prm.h file"
    #endif
    #ifndef RXD5_PORT
      #error:"RXD5_PORT must define with assigned port in Uart_Prm.h file"
    #endif
    #ifndef RXD5_PIN
      #error:"RXD5_PIN must define with assigned pin in Uart_Prm.h file"
    #endif
    static uint8 Uart5_Rx_Fifo_pt_write;
    static uint8 Uart5_Rx_Fifo_pt_read;
    static DATA_REGISTER_TYPE Uart5_Rx_Fifo_buffer[UART_FIFO_SIZE];

    static uint8 Uart5_Tx_Fifo_pt_write;
    static uint8 Uart5_Tx_Fifo_pt_read;
    static uint8 Uart5_Tx_Fifo_buffer[UART_FIFO_SIZE];

    static DATA_REGISTER_TYPE Uart5_LastData;
    static UART_MEMORY_SEGMENT uint8 Uart5_Break;
#endif

#if(UART6_PERIPHERAL == ENABLED)
    #ifndef UART6_TX_PRIORITY
        #error:"UART6_TX_PRIORITY must define in Uart_Prm.h file"
    #endif
    #ifndef UART6_RX_PRIORITY
        #error:"UART6_RX_PRIORITY must define in Uart_Prm.h file"
    #endif
    #ifndef TXD6_PORT
       #error:"TXD6_PORT must define with assigned port in Uart_Prm.h file"
    #endif
    #ifndef TXD6_PIN
       #error:"TXD6_PIN must define with assigned pin in Uart_Prm.h file"
    #endif
    #ifndef RXD6_PORT
      #error:"RXD6_PORT must define with assigned port in Uart_Prm.h file"
    #endif
    #ifndef RXD6_PIN
      #error:"RXD6_PIN must define with assigned pin in Uart_Prm.h file"
    #endif
    static uint8 Uart6_Rx_Fifo_pt_write;
    static uint8 Uart6_Rx_Fifo_pt_read;
    static DATA_REGISTER_TYPE Uart6_Rx_Fifo_buffer[UART_FIFO_SIZE];

    static uint8 Uart6_Tx_Fifo_pt_write;
    static uint8 Uart6_Tx_Fifo_pt_read;
    static uint8 Uart6_Tx_Fifo_buffer[UART_FIFO_SIZE];

    static DATA_REGISTER_TYPE Uart6_LastData;
    static UART_MEMORY_SEGMENT uint8 Uart6_Break;
#endif

#if(UART12_PERIPHERAL == ENABLED)
    #ifndef UART12_TX_PRIORITY
        #error:"UART12_TX_PRIORITY must define in Uart_Prm.h file"
    #endif
    #ifndef UART12_RX_PRIORITY
        #error:"UART12_RX_PRIORITY must define in Uart_Prm.h file"
    #endif
    #ifndef TXD12_PORT
       #error:"TXD12_PORT must define with assigned port in Uart_Prm.h file"
    #endif
    #ifndef TXD12_PIN
       #error:"TXD12_PIN must define with assigned pin in Uart_Prm.h file"
    #endif
    #ifndef RXD12_PORT
      #error:"RXD12_PORT must define with assigned port in Uart_Prm.h file"
    #endif
    #ifndef RXD12_PIN
      #error:"RXD12_PIN must define with assigned pin in Uart_Prm.h file"
    #endif

    static uint8 Uart12_Rx_Fifo_pt_write;
    static uint8 Uart12_Rx_Fifo_pt_read;
    static DATA_REGISTER_TYPE Uart12_Rx_Fifo_buffer[UART_FIFO_SIZE];

    static uint8 Uart12_Tx_Fifo_pt_write;
    static uint8 Uart12_Tx_Fifo_pt_read;
    static uint8 Uart12_Tx_Fifo_buffer[UART_FIFO_SIZE];

    static DATA_REGISTER_TYPE Uart12_LastData;
    static UART_MEMORY_SEGMENT uint8 Uart12_Break;
#endif

typedef struct
{
    uint32 speed;
    uint8 abcs;
    uint8 divider;
    uint8 divider_low_speed;
} SCI_CONFIG_TYPE;

static const  SCI_CONFIG_TYPE SCI_CONFIG[]=
{
    {1200,0,2,2},
    {2400,0,1,0},
    {4800,0,1,0},
    {9600,0,1,0},
    {19200,0,0,0},
    {38400,0,0,0},
    {57600,1,0,0},
    {115200,1,0,0},
    {230400,1,0,0}
};

typedef st_sci_t __sfr SCI_TYPE;
//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
static void UartSetBaudrate(SCI_TYPE volatile * sci,UART_SPEED_DEF speed);

//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method initializes a specific Uart with given configuration such as baud rate (i.e. speed),
 *              stop bits and parity. It also initializes the uart module variables.
 *    @details  Before using Uart module this method should be called to initialize specific Uart.
 *    @param    uart    : Defines the Uart COM port
 *    @param    speed   : Defines the baud rate for Uart
 *    @param    stops   : Defines the stop bit for uart
 *    @param    parity  : Defines the parity bit for uart
 *    @image    html 	UART_Initilize.JPG.jpg
 *    @return   uint8
 *    @retval TRUE (1)    : If the uart is successfully initialized.
 *    @retval FALSE(0)   : Failed to initialize the Uart.
 */
BOOL_TYPE Uart__Initialize(UART_ENUM_DEF uart, UART_SPEED_DEF speed, UART_STOP_DEF stops, UART_PARITY_DEF parity )
 {
    BOOL_TYPE response = FALSE;

    Uart__Clear(uart);
    #if (UART1_PERIPHERAL == ENABLED)
        if (uart == COM1)
        {
            ((volatile GPIO_TYPE *)GPIO_REG[TXD1_PORT])->PODR.BIT.TXD1_PIN = TRUE;           // UART TX pin high
            ((volatile GPIO_TYPE *)GPIO_REG[TXD1_PORT])->PDR.BIT.TXD1_PIN = TRUE;            // UART TX pin configured as output

            ((volatile GPIO_TYPE *)GPIO_REG[RXD1_PORT])->PDR.BIT.RXD1_PIN = 0;            // UART RX pin configured as input
            ((volatile GPIO_TYPE *)GPIO_REG[RXD1_PORT])->PMR.BIT.RXD1_PIN = TRUE;
            ((volatile GPIO_TYPE *)GPIO_REG[TXD1_PORT])->PMR.BIT.TXD1_PIN = TRUE;


            MPC.PWPR.BIT.B0WI = 0;                     // Enable PWPR write mode
            MPC.PWPR.BIT.PFSWE = TRUE;                 // Enable setting for peripheral clock

            MPC.TXD1_MPC.BYTE = TXD1_VALUE_MPC;        // Set pin as SCI TX pin
            MPC.RXD1_MPC.BYTE = RXD1_VALUE_MPC;        // Set pin as SCI RX pin

            MPC.PWPR.BIT.PFSWE = 0;
            MPC.PWPR.BIT.B0WI = TRUE;

            SYSTEM.PRCR.WORD = ENABLE_PRC1_BIT;         // Enable writing to clock register
            MSTP_SCI1 = 0;                              // Clock enable for SCI1
            SYSTEM.PRCR.WORD = DISABLE_PRC1_BIT;

            SCI1.SCR.BIT.TIE = FALSE;                   // TXI interrupt is disabled
            SCI1.SCR.BIT.RIE = FALSE;                   // RXI and ERI interrupt are disabled
            SCI1.SCR.BIT.TE = FALSE;                    // Serial transmission disabled
            SCI1.SCR.BIT.RE = FALSE;                    // Serial reception disabled
            SCI1.SCR.BIT.TEIE = FALSE;                  // TEI interrupt request is disabled
            SCI1.SCR.BIT.CKE = 0x00;                    // On chip baud rate generator
            SCI1.SCR.BIT.MPIE = FALSE;                   // Set normal reception
            // Normal operation
            SCI1.SEMR.BIT.ABCS = SCI_CONFIG[speed].abcs;// 16 base clock cycles for 1-bit period                    ;
            SCI1.SEMR.BIT.NFEN = 0;                     // Disable noise cancellation for the RXDn
            SCI1.SEMR.BYTE |= ENABLE_RXDESEL_BIT;       // enable edge detection. Falling Edge detected as start bit
            SCI1.SMR.BIT.CM = FALSE;                    // Asynchronous mode
            SCI1.SMR.BIT.CHR = FALSE;                   // Serial communication 8bits

            switch (stops)
            {
                case UART_STOP_BIT_2:
                    SCI1.SMR.BIT.STOP = TRUE;               // 2 Stop bits
                    break;
                case UART_STOP_BIT_1:
                default:
                    SCI1.SMR.BIT.STOP = FALSE;              // 1 Stop bit
                    break;
            }

            // Parity configuration
            switch (parity)
            {
                case UART_PARITY_EVEN:
                    SCI1.SMR.BIT.PE = TRUE;                 // Parity enables
                    SCI1.SMR.BIT.PM = FALSE;                // Parity even
                    break;
                case UART_PARITY_ODD:
                    SCI1.SMR.BIT.PE = TRUE;                 // Parity enables
                    SCI1.SMR.BIT.PM = TRUE;                 // Parity odd
                    break;
                case UART_PARITY_NONE:
                default:
                    SCI1.SMR.BIT.PE = FALSE;                // Parity disables
                    break;
            }

            SCI1.SMR.BIT.MP = FALSE;                    // Multi-processor communications function disabled
            SCI1.SCMR.BIT.SMIF = FALSE;                 // serial communications interface mode
            SCI1.SCMR.BIT.SINV = FALSE;                 // no bit inversion
            SCI1.SCMR.BIT.SDIR = FALSE;                 // transfer with LSB-first
            SCI1.SCMR.BIT.BCP2 = FALSE;                 // base clock pulse 2
            UartSetBaudrate(&SCI1, speed);
            #if (UART1_POLLING_MODE == ENABLED)
                SCI1.SCR.BYTE = ENABLE_RE_RIE_TE_INTERRUPTS;                       // Serial TX and RX enabled
            #else
                SCI1.SCR.BYTE = ENABLE_RE_TE_INTERRUPTS;    // Serial TX and RX Interrupt enabled
                SCI1.SCR.BIT.RIE = TRUE;                    // RXI and ERI interrupt are enabled
                IEN(SCI1, TXI1) = TRUE;                     // Enable transmit interrupt
                IPR(SCI1, TXI1) = UART1_TX_PRIORITY;        //lowest priority
                IEN(SCI1, ERI1) = TRUE;
                IPR(SCI1, ERI1) = UART1_RX_PRIORITY;        //lowest priority
                IEN(SCI1, RXI1) = TRUE;						// Enable receive interrupt
                IPR(SCI1, RXI1) = UART1_RX_PRIORITY;        //lowest priority
            #endif
        }
    #endif

    #if (UART5_PERIPHERAL == ENABLED)
        if (uart == COM5)
        {
            ((volatile GPIO_TYPE *)GPIO_REG[TXD5_PORT])->PODR.BIT.TXD5_PIN = TRUE;           // UART TX pin high
            ((volatile GPIO_TYPE *)GPIO_REG[TXD5_PORT])->PDR.BIT.TXD5_PIN = TRUE;            // UART TX pin configured as output
            ((volatile GPIO_TYPE *)GPIO_REG[RXD5_PORT])->PDR.BIT.RXD5_PIN = 0;               // UART RX pin configured as input
            ((volatile GPIO_TYPE *)GPIO_REG[RXD5_PORT])->PMR.BIT.RXD5_PIN = TRUE;
            ((volatile GPIO_TYPE *)GPIO_REG[TXD5_PORT])->PMR.BIT.TXD5_PIN = TRUE;
            MPC.PWPR.BIT.B0WI = 0;					   // Enable PWPR write mode
            MPC.PWPR.BIT.PFSWE = TRUE;                 // Enable setting for peripheral clock

            MPC.TXD5_MPC.BYTE = TXD5_VALUE_MPC;        // Set pin as SCI TX pin
            MPC.RXD5_MPC.BYTE = RXD5_VALUE_MPC;        // Set pin as SCI RX pin

            MPC.PWPR.BIT.PFSWE = 0;
            MPC.PWPR.BIT.B0WI = TRUE;

            SYSTEM.PRCR.WORD = ENABLE_PRC1_BIT;         // Enable writing to clock register
            MSTP_SCI5 = 0;                              // Clock enable for SCI5
            SYSTEM.PRCR.WORD = DISABLE_PRC1_BIT;
            SCI5.SCR.BIT.TIE = FALSE;                   // TXI interrupt is disabled
            SCI5.SCR.BIT.RIE = FALSE;                   // RXI and ERI interrupt are disabled
            SCI5.SCR.BIT.TE = FALSE;                    // Serial transmission disabled
            SCI5.SCR.BIT.RE = FALSE;                    // Serial reception disabled
            SCI5.SCR.BIT.TEIE = FALSE;                  // TEI interrupt request is disabled
            SCI5.SCR.BIT.CKE = 0x00;                    // on-chip baud rate generator
            SCI5.SCR.BIT.MPIE = FALSE;					// Set normal reception
            SCI5.SEMR.BIT.ABCS = SCI_CONFIG[speed].abcs;// 16 base clock cycles for 1-bit period
            SCI5.SEMR.BIT.NFEN = 0;                     // Disable noise cancellation for the RXDn
            SCI5.SEMR.BYTE |= ENABLE_RXDESEL_BIT;       // enable edge detection. Falling Edge detected as start bit
            SCI5.SMR.BIT.CM = FALSE;                    // Asynchronous mode
            SCI5.SMR.BIT.CHR = FALSE;                   // Serial communication 8bits

            switch (stops)
            {
                case UART_STOP_BIT_2:
                    SCI5.SMR.BIT.STOP = TRUE;               // 2 Stop bits
                    break;
                case UART_STOP_BIT_1:
                default:
                    SCI5.SMR.BIT.STOP = FALSE;              // 1 Stop bit
                    break;
            }

            switch (parity)
            {
                case UART_PARITY_EVEN:
                    SCI5.SMR.BIT.PE = TRUE;                 // Parity enables
                    SCI5.SMR.BIT.PM = FALSE;                // Parity even
                    break;
                case UART_PARITY_ODD:
                    SCI5.SMR.BIT.PE = TRUE;                 // Parity enables
                    SCI5.SMR.BIT.PM = TRUE;                 // Parity odd
                    break;
                case UART_PARITY_NONE:
                default:
                    SCI5.SMR.BIT.PE = FALSE;                // Parity disables
                    break;
            }

            SCI5.SMR.BIT.MP = FALSE;                    // Multi-processor communications function disabled
            SCI5.SCMR.BIT.SMIF = FALSE;                 // serial communications interface mode
            SCI5.SCMR.BIT.SINV = FALSE;                 // no bit inversion
            SCI5.SCMR.BIT.SDIR = FALSE;                 // transfer with LSB-first
            SCI5.SCMR.BIT.BCP2 = FALSE;                 // base clock pulse 2
            UartSetBaudrate(&SCI5, speed);
            #if (UART5_POLLING_MODE == ENABLED)
                SCI5.SCR.BYTE = ENABLE_RE_RIE_TE_INTERRUPTS;                       // Serial TX and RX enabled
            #else
                IEN(SCI5, TXI5) = TRUE;
                IPR(SCI5, TXI5) = UART5_TX_PRIORITY;        //lowest priority
                IEN(SCI5, ERI5) = TRUE;
                IPR(SCI5, ERI5) = UART5_RX_PRIORITY;        //lowest priority
                IEN(SCI5, RXI5) = TRUE;
                IPR(SCI5, RXI5) = UART5_RX_PRIORITY;        //lowest priority
                SCI5.SCR.BYTE = ENABLE_RE_TE_INTERRUPTS;                       // Serial TX and RX enabled
                SCI5.SCR.BIT.RIE = TRUE;                    // RXI and ERI interrupt are enabled
            #endif
        }
        #endif

    #if (UART6_PERIPHERAL == ENABLED)
        if (uart == COM6)
        {
            ((volatile GPIO_TYPE *)GPIO_REG[TXD6_PORT])->PODR.BIT.TXD6_PIN = TRUE;           // UART TX pin high
            ((volatile GPIO_TYPE *)GPIO_REG[TXD6_PORT])->PDR.BIT.TXD6_PIN = TRUE;            // UART TX pin configured as output
            ((volatile GPIO_TYPE *)GPIO_REG[RXD6_PORT])->PDR.BIT.RXD6_PIN = 0;               // UART RX pin configured as input
            ((volatile GPIO_TYPE *)GPIO_REG[RXD6_PORT])->PMR.BIT.RXD6_PIN = TRUE;
            ((volatile GPIO_TYPE *)GPIO_REG[TXD6_PORT])->PMR.BIT.TXD6_PIN = TRUE;

            MPC.PWPR.BIT.B0WI = 0;
            MPC.PWPR.BIT.PFSWE = TRUE;

            MPC.TXD6_MPC.BYTE = TXD6_VALUE_MPC;         // Set pin as SCI TX pin
            MPC.RXD6_MPC.BYTE = RXD6_VALUE_MPC;         // Set pin as SCI RX pin

            MPC.PWPR.BIT.PFSWE = 0;
            MPC.PWPR.BIT.B0WI = TRUE;

            SYSTEM.PRCR.WORD = ENABLE_PRC1_BIT;
            MSTP_SCI6 = 0;								// Enable writing to clock register
            SYSTEM.PRCR.WORD = DISABLE_PRC1_BIT;

            SCI6.SCR.BIT.TIE = FALSE;                   // TXI interrupt is disabled
            SCI6.SCR.BIT.RIE = FALSE;                   // RXI and ERI interrupt are disabled
            SCI6.SCR.BIT.TE = FALSE;                    // Serial transmission disabled
            SCI6.SCR.BIT.RE = FALSE;                    // Serial reception disabled
            SCI6.SCR.BIT.TEIE = FALSE;                  // TEI interrupt request is disabled
            SCI6.SCR.BIT.CKE = 0x00;                    // On chip baud rate generator
            SCI6.SCR.BIT.MPIE = FALSE;					// Set normal reception
            SCI6.SEMR.BIT.ABCS = SCI_CONFIG[speed].abcs;// 16 base clock cycles for 1-bit period
            SCI6.SEMR.BIT.NFEN = 0;                     // Disable noise cancellation for the RXDn
            SCI6.SEMR.BYTE |= ENABLE_RXDESEL_BIT;       // enable edge detection. Falling Edge detected as start bit
            SCI6.SMR.BIT.CM = FALSE;                	// Asynchronous mode
            SCI6.SMR.BIT.CHR = FALSE;					// Serial communication 8bits

            switch (stops)
            {
                case UART_STOP_BIT_2:
                    SCI6.SMR.BIT.STOP = TRUE;            // 2 Stop bits
                    break;
                case UART_STOP_BIT_1:
                default:
                    SCI6.SMR.BIT.STOP = FALSE;           // 1 Stop bit
                    break;
            }

            switch (parity)
            {
                case UART_PARITY_EVEN:
                    SCI6.SMR.BIT.PE = TRUE;                	 // Parity enables
                    SCI6.SMR.BIT.PM = FALSE;               	 // Parity even
                    break;
                case UART_PARITY_ODD:
                    SCI6.SMR.BIT.PE = TRUE;                  // Parity enables
                    SCI6.SMR.BIT.PM = TRUE;                  // Parity odd
                    break;
                case UART_PARITY_NONE:
                default:
                    SCI6.SMR.BIT.PE = FALSE;                 // Parity disables
                    break;
            }

            SCI6.SMR.BIT.MP = FALSE;                     // Multi-processor communications function disabled
            SCI6.SCMR.BIT.SMIF = FALSE;                  // serial communications interface mode
            SCI6.SCMR.BIT.SINV = FALSE;                  // no bit inversion
            SCI6.SCMR.BIT.SDIR = FALSE;                  // transfer with LSB-first
            SCI6.SCMR.BIT.BCP2 = FALSE;                  // base clock pulse 2
            UartSetBaudrate(&SCI6, speed);
            #if (UART6_POLLING_MODE == ENABLED)
                SCI6.SCR.BYTE = ENABLE_RE_RIE_TE_INTERRUPTS; // Serial TX and RX enabled
            #else
                SCI6.SCR.BYTE = ENABLE_RE_TE_INTERRUPTS;     // Serial TX and RX enabled
                SCI6.SCR.BIT.RIE = TRUE;                     // RXI and ERI interrupt are enabled
                IEN(SCI6, TXI6) = TRUE;
                IPR(SCI6, TXI6) = UART6_TX_PRIORITY;         //lowest priority
                IEN(SCI6, ERI6) = TRUE;
                IPR(SCI6, ERI6) = UART6_RX_PRIORITY;         //lowest priority
                IEN(SCI6, RXI6) = TRUE;
                IPR(SCI6, RXI6) = UART6_RX_PRIORITY;         //lowest priority
            #endif
        }
    #endif
    return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method clears transmit and receive FIFO buffers of a specific uart.
 *    @param    uart    : Defines the Uart COM port
 *    @image    html 	UART_Clear.JPG.jpg
 */
void Uart__Clear(UART_ENUM_DEF uart)
{
    MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();

    MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
    #if(UART1_PERIPHERAL == ENABLED)
        if (uart == COM1)
        {
            Uart1_Rx_Fifo_pt_write = 0;     			 // Clear all transmit and receive variables of UART1
            Uart1_Rx_Fifo_pt_read = 0;
            Uart1_Tx_Fifo_pt_write = 0;
            Uart1_Tx_Fifo_pt_read = 0;
            Uart1_Break = FALSE;
            Uart1_LastData.data = 0;
            Uart1_LastData.frame_err = 0;
            Uart1_LastData.incomming_break = 0;
            Uart1_LastData.noise = 0;
            Uart1_LastData.overrun_err = 0;
            Uart1_LastData.parity_err = 0;
            Uart1_LastData.unused = 0;
        }
    #endif
    #if(UART5_PERIPHERAL == ENABLED)
        if (uart == COM5)
        {
            Uart5_Rx_Fifo_pt_write = 0; 				// Clear all transmit and receive variables of UART5
            Uart5_Rx_Fifo_pt_read = 0;
            Uart5_Tx_Fifo_pt_write = 0;
            Uart5_Tx_Fifo_pt_read = 0;
            Uart5_Break = FALSE;
            Uart5_LastData.data = 0;
            Uart5_LastData.frame_err = 0;
            Uart5_LastData.incomming_break = 0;
            Uart5_LastData.noise = 0;
            Uart5_LastData.overrun_err = 0;
            Uart5_LastData.parity_err = 0;
            Uart5_LastData.unused = 0;
        }
    #endif
    #if(UART6_PERIPHERAL == ENABLED)
        if (uart == COM6)
        {
            Uart6_Rx_Fifo_pt_write = 0;					// Clear all transmit and receive variables of UART6
            Uart6_Rx_Fifo_pt_read = 0;
            Uart6_Tx_Fifo_pt_write = 0;
            Uart6_Tx_Fifo_pt_read = 0;
            Uart6_Break = FALSE;
            Uart6_LastData.data = 0;
            Uart6_LastData.frame_err = 0;
            Uart6_LastData.incomming_break = 0;
            Uart6_LastData.noise = 0;
            Uart6_LastData.overrun_err = 0;
            Uart6_LastData.parity_err = 0;
            Uart6_LastData.unused = 0;
        }
    #endif
    MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method clears transmit FIFO buffers of a specific uart.
 *    @param    uart    : Defines the Uart COM port
 */
void Uart__ClearTx(UART_ENUM_DEF uart)
{
    MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();

    MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
    #if(UART1_PERIPHERAL == ENABLED)
        if (uart == COM1)
        {
            Uart1_Tx_Fifo_pt_write = 0;  				// Clear all transmit variables of UART1
            Uart1_Tx_Fifo_pt_read = 0;
            Uart1_Break = FALSE;
        }
    #endif

    #if(UART5_PERIPHERAL == ENABLED)
        if (uart == COM5)
        {
            Uart5_Tx_Fifo_pt_write = 0;				   // Clear all transmit variables of UART5
            Uart5_Tx_Fifo_pt_read = 0;
            Uart5_Break = FALSE;
        }
    #endif

    #if(UART6_PERIPHERAL == ENABLED)
        if (uart == COM6)
        {
            Uart6_Tx_Fifo_pt_write = 0;  			   // Clear all transmit variables of UART6
            Uart6_Tx_Fifo_pt_read = 0;
            Uart6_Break = FALSE;
        }
    #endif
    MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method enables transmission, reception or both depending on option for
 *              specific uart.
 *    @details  This method enables an option (UART_OPTION_ALL,UART_OPTION_TX_EN,UART_OPTION_RX_EN)
 *              for a specific Uart.
 *    @image    html 	 UART_Enable.JPG.jpg
 *    @param    uart   : Defines the Specific Uart COM port
 *    @param    option : Defines the option to enable the transmitter, receiver or both of the
 *                       specific Uart.
 */
void Uart__Enable(UART_ENUM_DEF uart,UART_ENABLE_OPTIONS_DEF option)
 {

	#if (UART1_PERIPHERAL == ENABLED)
		if (uart == COM1)
		{
			switch (option)
			{
			case UART_OPTION_ALL:
				SCI1.SCR.BIT.TE = TRUE;                 // Serial transmission enabled
				SCI1.SCR.BIT.RE = TRUE;                 // Serial reception enabled
				#if (UART1_POLLING_MODE == DISABLED)
				SCI1.SCR.BIT.TIE = TRUE;                // Serial transmission interrupt enabled
				SCI1.SCR.BIT.RIE = TRUE;                // Serial reception interrupt enabled
				#endif
				break;
			case UART_OPTION_TX_EN:
				SCI1.SCR.BIT.TE = TRUE;                 // Serial transmission enabled
				#if (UART1_POLLING_MODE == DISABLED)
				SCI1.SCR.BIT.TIE = TRUE;                // Serial transmission interrupt enabled
				#endif
				break;
			case UART_OPTION_RX_EN:
				SCI1.SCR.BIT.RE = TRUE;                 // Serial reception enabled
				#if (UART1_POLLING_MODE == DISABLED)
				SCI1.SCR.BIT.RIE = TRUE;                // Serial reception interrupt enabled
				#endif
				break;
			default:
				break;
			}
		}
	#endif

	#if (UART5_PERIPHERAL == ENABLED)
		if (uart == COM5)
		{
			switch (option)
			{
			case UART_OPTION_ALL:
				SCI5.SCR.BIT.TE = TRUE;                 // Serial transmission enabled
				SCI5.SCR.BIT.RE = TRUE;                 // Serial reception enabled
				#if (UART5_POLLING_MODE == DISABLED)
				SCI5.SCR.BIT.TIE = TRUE;                // Serial transmission interrupt enabled
				SCI5.SCR.BIT.RIE = TRUE;                // Serial reception interrupt enabled
				#endif
				break;
			case UART_OPTION_TX_EN:
				SCI5.SCR.BIT.TE = TRUE;                 // Serial transmission enabled
				#if (UART5_POLLING_MODE == DISABLED)
				SCI5.SCR.BIT.TIE = TRUE;                // Serial transmission interrupt enabled
				#endif
				break;
			case UART_OPTION_RX_EN:
				SCI5.SCR.BIT.RE = TRUE;                 // Serial reception enabled
				#if (UART5_POLLING_MODE == DISABLED)
				SCI5.SCR.BIT.RIE = TRUE;                // Serial reception interrupt enabled
				#endif
				break;
			default:
				break;
			}
		}
	#endif

	#if (UART6_PERIPHERAL == ENABLED)
		if (uart == COM6)
		{
			switch (option)
			{
			case UART_OPTION_ALL:
				SCI6.SCR.BIT.TE = TRUE;                 // Serial transmission enabled
				SCI6.SCR.BIT.RE = TRUE;                 // Serial reception enabled
				#if (UART6_POLLING_MODE == DISABLED)
				SCI6.SCR.BIT.TIE = TRUE;                // Serial transmission interrupt enabled
				SCI6.SCR.BIT.RIE = TRUE;                // Serial reception interrupt enabled
				#endif
				break;
			case UART_OPTION_TX_EN:
				SCI6.SCR.BIT.TE = TRUE;                 // Serial transmission enabled
                #if (UART6_POLLING_MODE == DISABLED)
				SCI6.SCR.BIT.TIE = TRUE;                // Serial transmission interrupt enabled
                #endif
				break;
			case UART_OPTION_RX_EN:
				SCI6.SCR.BIT.RE = TRUE;                 // Serial reception enabled
                #if (UART6_POLLING_MODE == DISABLED)
				SCI6.SCR.BIT.RIE = TRUE;                // Serial reception interrupt enabled
                #endif
				break;
			default:
				break;
			}
		}
	#endif


}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method disables transmission, reception or both depending on option for
 *              specific uart.
 *    @details  This method disables an option (UART_OPTION_ALL,UART_OPTION_TX_EN,UART_OPTION_RX_EN)
 *              for a specific Uart.
 *    @image    html 	UART_Disable.JPG
 *    @param    uart   : Defines the Specific Uart COM port
 *    @param    option : Defines the option to disable the transmitter, receiver or both of the
 *                       specific Uart.
 */
void Uart__Disable(UART_ENUM_DEF uart,UART_ENABLE_OPTIONS_DEF option)
 {
	#if (UART1_PERIPHERAL == ENABLED)
		if (uart == COM1)
		{
			switch (option)
			{
			case UART_OPTION_ALL:
				SCI1.SCR.BIT.TE = FALSE;                // Serial transmission disabled
				SCI1.SCR.BIT.RE = FALSE;                // Serial reception disabled
				break;
			case UART_OPTION_TX_EN:
				SCI1.SCR.BIT.TE = FALSE;                // Serial transmission disabled
				break;
			case UART_OPTION_RX_EN:
				SCI1.SCR.BIT.RE = FALSE;                // Serial reception disabled
				break;
			default:
				break;
			}
		}
	#endif

	#if (UART5_PERIPHERAL == ENABLED)
		if (uart == COM5)
		{
			switch (option)
			{
			case UART_OPTION_ALL:
				SCI5.SCR.BIT.TE = FALSE;                // Serial transmission disabled
				SCI5.SCR.BIT.RE = FALSE;                // Serial reception disabled
				break;
			case UART_OPTION_TX_EN:
				SCI5.SCR.BIT.TE = FALSE;                // Serial transmission disabled
				break;
			case UART_OPTION_RX_EN:
				SCI5.SCR.BIT.RE = FALSE;                // Serial reception disabled
				break;
			default:
				break;
			}
		}
	#endif

	#if (UART6_PERIPHERAL == ENABLED)
		if (uart == COM6)
		{
			switch (option)
			{
			case UART_OPTION_ALL:
				SCI6.SCR.BIT.TE = FALSE;                // Serial transmission disabled
				SCI6.SCR.BIT.RE = FALSE;                // Serial reception disabled
				break;
			case UART_OPTION_TX_EN:
				SCI6.SCR.BIT.TE = FALSE;                // Serial transmission disabled
				break;
			case UART_OPTION_RX_EN:
				SCI6.SCR.BIT.RE = FALSE;                // Serial reception disabled
				break;
			default:
				break;
			}
		}
	#endif

}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method writes data from ‘source’ (buffer address mentioned by the Application) to
 *              the ‘destination’ (Transmission FIFO) as per the size mentioned to the specific Uart
 *              and also returns the response for the write operation.
 *    @details  The data in the Transmitter FIFO is sent to other Uart node through the
 *              specified Uart COM port whenever the Transmitter is free.
 *              Before writing into the Transmitter FIFO check for the FIFO availability using
 *              Uart__GetStatus() API to avoid the over writing on the existing data.
 *    @param    uart : Defines the Specific Uart COM port.
 *    @param    buf : Indicates the buffer’s address which contains the data to be sent.
 *    @param    size : Defines the number of bytes to be sent.
 *    @image    html 	Uart_Write.JPG
 *    @return   uint8
 *    	@retval   TRUE  (1): If the data written in the transmission FIFO is successful.
 *    	@retval   FALSE (0): If data written in the transmission FIFO is failed.
 */
BOOL_TYPE Uart__Write(UART_ENUM_DEF uart, uint8 * buf,uint8 size)
 {

    BOOL_TYPE response;
    uint8 count;
    uint8 pt;

	response = FALSE;
	#if (UART1_PERIPHERAL == ENABLED)
		if (uart == COM1)
		{
			response = TRUE;
			pt = Uart1_Tx_Fifo_pt_write;
			for (count = 0; count < size; count++)
			{
				Uart1_Tx_Fifo_buffer[pt] = *buf;            			//Copy data into Uart1_Tx_Fifo_buffer
				buf++;
				pt++;
				if (pt >= UART_FIFO_SIZE)
				{
					pt = 0;
				}
			}
        Uart1_Tx_Fifo_pt_write = pt;
        #if (UART1_POLLING_MODE == DISABLED)
            if ((SCI1.SCR.BIT.TIE == FALSE) ||
				(SCI1.SSR.BIT.TEND == TRUE))
            {
                SCI1.SCR.BIT.TIE = TRUE;
                pt = Uart1_Tx_Fifo_pt_read;
                count = Uart1_Tx_Fifo_buffer[pt];
                pt++;
                if (pt >= UART_FIFO_SIZE)
                {
                    pt = 0;
                }
                Uart1_Tx_Fifo_pt_read = pt;
                SCI1.TDR = count;
            }
        #endif
		}

	#endif


	#if (UART5_PERIPHERAL == ENABLED)
		if (uart == COM5)
		{
			response = TRUE;
			pt = Uart5_Tx_Fifo_pt_write;
			for (count = 0; count < size; count++)
			{
				Uart5_Tx_Fifo_buffer[pt] = *buf;                           //Copy data into Uart5_Tx_Fifo_buffer
				buf++;
				pt++;
				if (pt >= UART_FIFO_SIZE)
				{
					pt = 0;
				}
			}
        Uart5_Tx_Fifo_pt_write = pt;

        #if (UART5_POLLING_MODE == DISABLED)
            if ((SCI5.SCR.BIT.TIE == FALSE) ||
    				(SCI5.SSR.BIT.TEND == TRUE))
            {
                SCI5.SCR.BIT.TIE = TRUE;
                pt = Uart5_Tx_Fifo_pt_read;
                count = Uart5_Tx_Fifo_buffer[pt];
                pt++;
                if (pt >= UART_FIFO_SIZE)
                {
                    pt = 0;
                }
                Uart5_Tx_Fifo_pt_read = pt;
                SCI5.TDR = count;
            }
        #endif
		}

	#endif

	#if (UART6_PERIPHERAL == ENABLED)
		if (uart == COM6)
		{
			response = TRUE;
			pt = Uart6_Tx_Fifo_pt_write;
			for (count = 0; count < size; count++)
			{
				Uart6_Tx_Fifo_buffer[pt] = *buf;                          //Copy data into Uart6_Tx_Fifo_buffer
				buf++;
				pt++;
				if (pt >= UART_FIFO_SIZE)
				{
					pt = 0;
				}
			}
			Uart6_Tx_Fifo_pt_write = pt;
			#if (UART6_POLLING_MODE == DISABLED)
				if ((SCI6.SCR.BIT.TIE == FALSE) ||
					(SCI6.SSR.BIT.TEND == TRUE))
				{
					SCI6.SCR.BIT.TIE = TRUE;
					pt = Uart6_Tx_Fifo_pt_read;
					count = Uart6_Tx_Fifo_buffer[pt];
					pt++;
					if (pt >= UART_FIFO_SIZE)
					{
						pt = 0;
					}
					Uart6_Tx_Fifo_pt_read = pt;
					SCI6.TDR = count;
				}
			#endif
		}
	#endif

	Uart__Enable(uart, UART_OPTION_TX_EN);                            // Enable specific  UART
	return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method reads data from ‘reception FIFO’ and copies to the
 *              ‘address of the buffer’ mentioned by the Application as per the size and
 *              also returns the response for the read operation.
 *    @details  Before reading the Reception FIFO check for the data availability in the
 *              Receiver FIFO using Uart__GetStatus() API.
 *    @param    uart : Defines the Speci fic Uart COM port.
 *    @param    buf : Indicates the buffer’s address
 *    @param    size : Defines the number of bytes to be sent.
 *    @image    html 	Uart_Read.JPG
 *    @return   uint8
 *      @retval TRUE (1) : If data reading from receive FIFO is successful. The amount of bytes
 *                         requested was available to read
 *      @retval FALSE (0): If data reading from receive FIFO is unsuccessful. There was not
 *                         enough data to be read, fewer bytes than the size requested
 */
BOOL_TYPE Uart__Read(UART_ENUM_DEF uart, uint8 * buf,uint8 size)
 {
    BOOL_TYPE response;
	uint8 count;
	uint8 pt;

	response = TRUE;

	for (count = 0; count < size; count++)
	{
		if (response == TRUE)
		{

	#if (UART1_PERIPHERAL == ENABLED)
			if (uart == COM1)
			{
				if (Uart1_Rx_Fifo_pt_write != Uart1_Rx_Fifo_pt_read)
				{
					pt = Uart1_Rx_Fifo_pt_read;                                    // Copy data and flags from Rx buffer
					Uart1_LastData.data = Uart1_Rx_Fifo_buffer[pt].data;
					Uart1_LastData.frame_err = Uart1_Rx_Fifo_buffer[pt].frame_err;
					Uart1_LastData.incomming_break = Uart1_Rx_Fifo_buffer[pt].incomming_break;
					Uart1_LastData.noise = Uart1_Rx_Fifo_buffer[pt].noise;
					Uart1_LastData.parity_err = Uart1_Rx_Fifo_buffer[pt].parity_err;
					*buf = Uart1_LastData.data;                                     // Copy data into application buffer
					buf++;
					pt++;
					if (pt >= UART_FIFO_SIZE)
					{
						pt = 0;
					}
					Uart1_Rx_Fifo_pt_read = pt;


					response = TRUE;
				}
				else
				{
					response = FALSE;
				}
			}
	#endif


#if (UART5_PERIPHERAL == ENABLED)
        if (uart == COM5)
        {
            if (Uart5_Rx_Fifo_pt_write != Uart5_Rx_Fifo_pt_read)
            {
                pt = Uart5_Rx_Fifo_pt_read;                                           // Copy data and flags from Rx buffer
                Uart5_LastData.data = Uart5_Rx_Fifo_buffer[pt].data;
                Uart5_LastData.frame_err = Uart5_Rx_Fifo_buffer[pt].frame_err;
                Uart5_LastData.incomming_break = Uart5_Rx_Fifo_buffer[pt].incomming_break;
                Uart5_LastData.noise = Uart5_Rx_Fifo_buffer[pt].noise;
                Uart5_LastData.parity_err = Uart5_Rx_Fifo_buffer[pt].parity_err;
                *buf = Uart5_LastData.data;                                           // Copy data into application buffer
                buf++;
                pt++;
                if (pt >= UART_FIFO_SIZE)
                {
                    pt = 0;
                }
                Uart5_Rx_Fifo_pt_read = pt;


                response = TRUE;
            }
            else
            {
                response = FALSE;
            }
        }
#endif

#if (UART6_PERIPHERAL == ENABLED)
        if (uart == COM6)
        {
            if (Uart6_Rx_Fifo_pt_write != Uart6_Rx_Fifo_pt_read)
            {
                pt = Uart6_Rx_Fifo_pt_read;                                             // Copy data and flags from Rx buffer
                Uart6_LastData.data = Uart6_Rx_Fifo_buffer[pt].data;
                Uart6_LastData.frame_err = Uart6_Rx_Fifo_buffer[pt].frame_err;
                Uart6_LastData.incomming_break = Uart6_Rx_Fifo_buffer[pt].incomming_break;
                Uart6_LastData.noise = Uart6_Rx_Fifo_buffer[pt].noise;
                Uart6_LastData.parity_err = Uart6_Rx_Fifo_buffer[pt].parity_err;
                pt++;
                *buf = Uart6_LastData.data;                                             // Copy data into application buffer
                buf++;
                if (pt >= UART_FIFO_SIZE)
                {
                    pt = 0;
                }
                Uart6_Rx_Fifo_pt_read = pt;


                response = TRUE;
            }
            else
            {
                response = FALSE;
            }
        }
#endif



		}
	}
	return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method writes one byte of data into the Uart transmission FIFO.
 *    @details  Before writing into the Transmitter FIFO check for the FIFO availability using
 *              Uart__GetStatus() API to avoid the over writing on the existing data.
 *    @param    uart : Defines the Specific Uart COM port.
 *    @param    data : data to be written into the transmission FIFO.
 *    @image    html 	Uart_Write_Byte.JPG
 *    @return   uint8
 *      @retval TRUE (1) : If data writing into transmission FIFO is successful.
 *      @retval FALSE (0): If data writing into transmission FIFO is unsuccessful.
 */
BOOL_TYPE Uart__WriteByte(UART_ENUM_DEF uart,uint8 data)
 {
    BOOL_TYPE response;

	response = FALSE;
    response = Uart__Write(uart, &data, 1);                            // Write one byte data
	return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method reads one byte of data from Uart receiver FIFO.
 *    @details  Before reading the Receiver FIFO check for the data availability in the Receiver FIFO
 *              using Uart__GetStatus() API.
 *    @param    uart : Defines the Specific Uart COM port.
 *    @image    html 	Uart_Read_Byte.JPG
 *    @return   uint8: data read from UART receive FIFO
 */
uint8 Uart__ReadByte(UART_ENUM_DEF uart)
{
    uint8 response;

    response = 0;
    Uart__Read(uart,&response,1);                                    // read one byte data
    return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method starts sending break signal through a specific uart.
 *    @details  Break signal should be sent If the Uart Node requires more time to participate in
 *              the Uart communication.The break signal should be released once the node is ready
 *              to participate in the communication.The Break signal should not be hold for the long time.
 *    @image    html 	Uart_Send_Break.JPG
 *    @param    uart : Defines the Specific Uart COM port.
 */
void Uart__SendBreak(UART_ENUM_DEF uart)
 {

	#if (UART1_PERIPHERAL == ENABLED)
		if (uart == COM1)
		{
			SCI1.SCR.BIT.TE = FALSE;
            SCI1.SCR.BIT.RE = FALSE;
            SCI1.SCR.BIT.RIE = FALSE;
			((volatile GPIO_TYPE *)GPIO_REG[TXD1_PORT])->PMR.BIT.TXD1_PIN = 0;
			((volatile GPIO_TYPE *)GPIO_REG[TXD1_PORT])->PDR.BIT.TXD1_PIN = TRUE;           // UART TX pin configured as output
			((volatile GPIO_TYPE *)GPIO_REG[TXD1_PORT])->PODR.BIT.TXD1_PIN = 0;             // UART TX pin low
			Uart1_Break = TRUE;
		}
	#endif


	#if (UART5_PERIPHERAL == ENABLED)
		if (uart == COM5)
		{
			SCI5.SCR.BIT.TE = FALSE;
            SCI5.SCR.BIT.RE = FALSE;
            SCI5.SCR.BIT.RIE = FALSE;
			((volatile GPIO_TYPE *)GPIO_REG[TXD5_PORT])->PMR.BIT.TXD5_PIN = 0;
			((volatile GPIO_TYPE *)GPIO_REG[TXD5_PORT])->PDR.BIT.TXD5_PIN = TRUE;          // UART TX pin configured as output
			((volatile GPIO_TYPE *)GPIO_REG[TXD5_PORT])->PODR.BIT.TXD5_PIN = 0;             // UART TX pin low
			Uart5_Break = TRUE;
		}
	#endif

	#if (UART6_PERIPHERAL == ENABLED)
		if (uart == COM6)
		{
			SCI6.SCR.BIT.TE = FALSE;
            SCI6.SCR.BIT.RE = FALSE;
            SCI6.SCR.BIT.RIE = FALSE;
			((volatile GPIO_TYPE *)GPIO_REG[TXD6_PORT])->PMR.BIT.TXD6_PIN = 0;
			((volatile GPIO_TYPE *)GPIO_REG[TXD6_PORT])->PDR.BIT.TXD6_PIN = TRUE;          // UART TX pin configured as output
			((volatile GPIO_TYPE *)GPIO_REG[TXD6_PORT])->PODR.BIT.TXD6_PIN = 0;             // UART TX pin low
			Uart6_Break = TRUE;
		}
	#endif

}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This procedure stops sending a break signal through a specific Uart.
 *    @details  The break signal should be release once the node is ready to participate in
 *              the communication.
 *    @image    html 	Uart_Send_Break.JPG
 *    @param    uart : Defines the Specific Uart COM port.
 */
void Uart__StopBreak(UART_ENUM_DEF uart)
 {

	#if (UART1_PERIPHERAL == ENABLED)
		if (uart == COM1)
		{
			((volatile GPIO_TYPE *)GPIO_REG[TXD1_PORT])->PODR.BIT.TXD1_PIN = TRUE;    // Set pin as output pin
			Uart1_Break = FALSE;
			((volatile GPIO_TYPE *)GPIO_REG[TXD1_PORT])->PMR.BIT.TXD1_PIN = TRUE;     // Set Pin as UART1 Tx pin
			SCI1.SCR.BIT.TE = TRUE;
            SCI1.SCR.BIT.RE = TRUE;
            SCI1.SCR.BIT.RIE = TRUE;
		}
	#endif


	#if (UART5_PERIPHERAL == ENABLED)
		if (uart == COM5)
		{
			((volatile GPIO_TYPE *)GPIO_REG[TXD5_PORT])->PODR.BIT.TXD5_PIN = TRUE;    // Set pin as output pin
			Uart5_Break = FALSE;
			((volatile GPIO_TYPE *)GPIO_REG[TXD5_PORT])->PMR.BIT.TXD5_PIN = TRUE;     // Set Pin as UART5 Tx pin
			SCI5.SCR.BIT.TE = TRUE;
            SCI5.SCR.BIT.RE = TRUE;
            SCI5.SCR.BIT.RIE = TRUE;
		}
	#endif

	#if (UART6_PERIPHERAL == ENABLED)
		if (uart == COM6)
		{
			((volatile GPIO_TYPE *)GPIO_REG[TXD6_PORT])->PODR.BIT.TXD6_PIN = TRUE;     // Set pin as output pin
			Uart6_Break = FALSE;
			((volatile GPIO_TYPE *)GPIO_REG[TXD6_PORT])->PMR.BIT.TXD6_PIN = TRUE;      // Set Pin as UART6 Tx pin
			SCI6.SCR.BIT.TE = TRUE;
            SCI6.SCR.BIT.RE = TRUE;
            SCI6.SCR.BIT.RIE = TRUE;
		}
	#endif

}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method checks the status of the specific Uart.
 *    @details  This method checks the break in, break out signal, transmit and receive
 *              FIFO availability for writing and reading, transmit FIFO empty and error status
 *              of received frame.
 *    @param    uart : Defines the Specific Uart COM port.
 *    @param    index : Index enumerator defines which status should be checked for specific Uart.
 *
 *    @return   UART_STATUS_BREAK_IN:\n
 *              Response:   TRUE (1) = If it detects the Break signal sent by other node.\n
 *                          FALSE (0) = No break signal is detected.\n
 *              UART_STATUS_BREAK_OUT:\n
 *              Response:   TRUE (1) = A break signal is sent;\n
 *                          FALSE (0) = No break signal is sent;\n
 *              UART_STATUS_TX_EMPTY:\n
 *              Response:   TRUE (1) = The transmission FIFO is empty;\n
 *                          FALSE (0) = The transmission FIFO is not empty;\n
 *              UART_STATUS_TX_AVAILABLE:\n
 *              Response:   The response is the free space in the Transmission FIFO\n
 *                          If the response is 1 means the only one byte is free in the Tx FIFO,\n
 *                          if response is 10 means only 10 bytes are free in the Tx FIFO.\n
 *              UART_STATUS_RX_AVAILABLE:\n
 *              Response:   The amount of bytes available in the Reception FIFO;\n
 *                          If the response is 1 means the only one byte is available to read the Rx FIFO,\n
 *                          If response is 10 means only 10 bytes are available to read the the Rx FIFO.\n
 *              UART_STATUS_ERROR:\n
 *              Response:   TRUE (1) = Error detected (Over run, Framing, Parity or noise error)\n
 *                          FALSE (0) = No error detected.
 */
uint8 Uart__GetStatus(UART_ENUM_DEF uart,UART_STATUS_DEF index)
{
    uint8 response;

    response = FALSE;

    // UART_Rx_Write_Index and UART_Tx_Read_Index variables values gets updated from the Uart Interrupt which runs at the highest priority in asynchronous way
    // The value shall be copied to the local variable and perform the operation instead of relying on the variable which is changing its value based on the interrupt
    uint8 local_uart_write_index = 0;
    uint8 local_uart_read_index = 0;

    #if (UART1_PERIPHERAL == ENABLED)
        if (uart == COM1)
        {
            switch(index)
            {
                case UART_STATUS_BREAK_IN:
                    if(Uart1_LastData.incomming_break == TRUE)
                    {
                        response = TRUE;
                    }
                    break;
                case UART_STATUS_BREAK_OUT:
                    response = Uart1_Break;
                break;
                case UART_STATUS_TX_EMPTY:
                    if(Uart1_Tx_Fifo_pt_write ==  Uart1_Tx_Fifo_pt_read)
                    {
                        response = TRUE;
                    }
                    break;
                case UART_STATUS_TX_AVAILABLE:
                    local_uart_read_index = Uart1_Tx_Fifo_pt_read;
                    local_uart_write_index = Uart1_Tx_Fifo_pt_write;
                    if (local_uart_read_index <= local_uart_write_index)
                    {
                        response = (UART_FIFO_SIZE - local_uart_write_index) + local_uart_read_index - 1;
                    }
                    else
                    {
                        response = local_uart_read_index - local_uart_write_index - 1;
                    }
                    break;
                case UART_STATUS_RX_AVAILABLE:
                    local_uart_read_index = Uart1_Rx_Fifo_pt_read;
                    local_uart_write_index = Uart1_Rx_Fifo_pt_write;
                    if (local_uart_read_index <= local_uart_write_index)
                    {
                        response = local_uart_write_index - local_uart_read_index;
                    }
                    else
                    {
                        response = (UART_FIFO_SIZE -  local_uart_read_index) + local_uart_write_index;
                    }
                    break;
                case UART_STATUS_ERROR:
                    if((Uart1_LastData.overrun_err)||   // Overrun error
                    (Uart1_LastData.noise)||            // Noisy error
                    (Uart1_LastData.frame_err)||        // Frame error
                    (Uart1_LastData.parity_err))        // Parity error
                    {
                        response = TRUE;
                    }
                    break;

                case UART_STATUS_RX_PIN:
                    response = GPIO_REG[RXD1_PORT]->PIDR.BIT.RXD1_PIN;
                    break;

                default:
                    break;
            }
        }
    #endif
    #if (UART5_PERIPHERAL == ENABLED)
        if (uart == COM5)
        {
            switch(index)
            {
                case UART_STATUS_BREAK_IN:
                    if(Uart5_LastData.incomming_break == TRUE)
                    {
                        response = TRUE;
                    }
                    break;
                case UART_STATUS_BREAK_OUT:
                    response = Uart5_Break;
                break;
                case UART_STATUS_TX_EMPTY:
                    if(Uart5_Tx_Fifo_pt_write ==  Uart5_Tx_Fifo_pt_read)
                    {
                        response = TRUE;
                    }
                    break;
                case UART_STATUS_TX_AVAILABLE:
                    local_uart_read_index = Uart5_Tx_Fifo_pt_read;
                    local_uart_write_index = Uart5_Tx_Fifo_pt_write;
                    if (local_uart_read_index <= Uart5_Tx_Fifo_pt_write)
                    {
                        response = (UART_FIFO_SIZE - Uart5_Tx_Fifo_pt_write) + local_uart_read_index - 1;
                    }
                    else
                    {
                        response = local_uart_read_index - Uart5_Tx_Fifo_pt_write - 1;
                    }
                    break;
                case UART_STATUS_RX_AVAILABLE:
                    local_uart_read_index = Uart5_Rx_Fifo_pt_read;
                    local_uart_write_index = Uart5_Rx_Fifo_pt_write;
                    if (local_uart_read_index <= local_uart_write_index)
                    {
                        response = local_uart_write_index - local_uart_read_index;
                    }
                    else
                    {
                        response = (UART_FIFO_SIZE -  local_uart_read_index) + local_uart_write_index;
                    }
                    break;
                case UART_STATUS_ERROR:
                    if((Uart5_LastData.overrun_err)||   // Overrun error
                    (Uart5_LastData.noise)||            // Noisy error
                    (Uart5_LastData.frame_err)||        // Frame error
                    (Uart5_LastData.parity_err))        // Parity error
                    {
                        response = TRUE;
                    }
                    break;

                case UART_STATUS_RX_PIN:
                    response = GPIO_REG[RXD5_PORT]->PIDR.BIT.RXD5_PIN;
                    break;

                default:
                    break;
            }
        }
    #endif

    #if (UART6_PERIPHERAL == ENABLED)
        if (uart == COM6)
        {
            switch(index)
            {
                case UART_STATUS_BREAK_IN:
                    if(Uart6_LastData.incomming_break == TRUE)
                    {
                        response = TRUE;
                    }
                    break;
                case UART_STATUS_BREAK_OUT:
                    response = Uart6_Break;
                break;
                case UART_STATUS_TX_EMPTY:
                    if(Uart6_Tx_Fifo_pt_write ==  Uart6_Tx_Fifo_pt_read)
                    {
                        response = TRUE;
                    }
                    break;
                case UART_STATUS_TX_AVAILABLE:
                    local_uart_read_index = Uart6_Tx_Fifo_pt_read;
                    local_uart_write_index = Uart6_Tx_Fifo_pt_write;
                    if (local_uart_read_index <= local_uart_write_index)
                    {
                        response = (UART_FIFO_SIZE - local_uart_write_index) + local_uart_read_index - 1;
                    }
                    else
                    {
                        response = local_uart_read_index - local_uart_write_index - 1;
                    }
                    break;
                case UART_STATUS_RX_AVAILABLE:
                    local_uart_read_index = Uart6_Rx_Fifo_pt_read;
                    local_uart_write_index = Uart6_Rx_Fifo_pt_write;
                    if (Uart6_Rx_Fifo_pt_read <= local_uart_write_index)
                    {
                        response = local_uart_write_index - local_uart_read_index;
                    }
                    else
                    {
                        response = (UART_FIFO_SIZE -  local_uart_read_index) + local_uart_write_index;
                    }
                    break;
                case UART_STATUS_ERROR:
                    if((Uart6_LastData.overrun_err)||   // Overrun error
                    (Uart6_LastData.noise)||            // Noisy error
                    (Uart6_LastData.frame_err)||        // Frame error
                    (Uart6_LastData.parity_err))        // Parity error
                    {
                        response = TRUE;
                    }
                    break;

                case UART_STATUS_RX_PIN:
                    response = GPIO_REG[RXD6_PORT]->PIDR.BIT.RXD6_PIN;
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
 *    @brief    This method handles Uart Data Transmission and also the break signal
 *    @image    html Uart_Handler.JPG
 *    @details  The break signal has highest priority then the Data Transmission.If the application
 *              requests for the Break signal transmission then handler inserts break signal after
 *              completion of the ongoing transmission and stops the further Data transmission
 *              until the Break signal is resumed.This method checks if there is data in transmit FIFO.
 *              If data is present then this method transmits the data on Uart.
 */
void Uart__Handler(void)
{
    uint8 data;
    uint8 pt;

    #if (UART1_PERIPHERAL == ENABLED)
        #if (UART1_POLLING_MODE == ENABLED)
            Uart__Uart1ErrISR();
            Uart__Uart1RxISR();
            Uart__Uart1TxISR();
        #else
        if((Uart1_Break == 0) &&
            (Uart1_Tx_Fifo_pt_write != Uart1_Tx_Fifo_pt_read) && // Is there something to be sent?
            ((SCI1.SCR.BIT.TIE == FALSE) ||
				(SCI1.SSR.BIT.TEND == TRUE)))
        {
            pt = Uart1_Tx_Fifo_pt_read;
            SCI1.SCR.BIT.TIE = TRUE;
            data = Uart1_Tx_Fifo_buffer[pt];
            pt++;
            if (pt >= UART_FIFO_SIZE)
            {
                pt = 0;
            }
            Uart1_Tx_Fifo_pt_read = pt;
            SCI1.TDR = data;
        }
        #endif
    #endif

    #if (UART5_PERIPHERAL == ENABLED)
        #if (UART5_POLLING_MODE == ENABLED)
            Uart__Uart5ErrISR();
            Uart__Uart5RxISR();
            Uart__Uart5TxISR();
        #else
        if ((Uart5_Break == 0) &&
            (Uart5_Tx_Fifo_pt_write != Uart5_Tx_Fifo_pt_read) && // Is there something to be sent?
            ((SCI5.SCR.BIT.TIE == FALSE) ||
				(SCI5.SSR.BIT.TEND == TRUE)))
        {
            pt = Uart5_Tx_Fifo_pt_read;
            SCI5.SCR.BIT.TIE = TRUE;
            data = Uart5_Tx_Fifo_buffer[pt];
            pt++;
            if (pt >= UART_FIFO_SIZE)
            {
                pt = 0;
            }
            Uart5_Tx_Fifo_pt_read = pt;
            SCI5.TDR = data;
        }
        #endif
    #endif

    #if (UART6_PERIPHERAL == ENABLED)
        #if (UART6_POLLING_MODE == ENABLED)
            Uart__Uart6ErrISR();
            Uart__Uart6RxISR();
            Uart__Uart6TxISR();
        #else
        if ((Uart6_Break == 0) &&
            (Uart6_Tx_Fifo_pt_write != Uart6_Tx_Fifo_pt_read) && // Is there something to be sent?
            ((SCI6.SCR.BIT.TIE == FALSE) ||
    			(SCI6.SSR.BIT.TEND == TRUE)))
        {
            pt = Uart6_Tx_Fifo_pt_read;
            SCI6.SCR.BIT.TIE = TRUE;
            data = Uart6_Tx_Fifo_buffer[pt];
            pt++;
            if (pt >= UART_FIFO_SIZE)
            {
                pt = 0;
            }
            Uart6_Tx_Fifo_pt_read = pt;
            SCI6.TDR = data;
        }
        #endif
    #endif

}
//---------------------------------------------------------------------------------------------------------------------
/**
 * 	@brief    This method handles the Uart1 error interrupts.
 *  @details  This needs to be configured in the InterruptVector_prm.h or SRInterruptVector_prm.h file as below depend upon
 *  		  Class-B or without Class-B project
 *  		  Class-B
 *            #define SRINTERRUPTVECTOR__SCI1_ERI1      Uart__Uart1ErrISR
 *
 *			  without Class-B
 *            #define INTERRUPTVECTOR__SCI1_ERI1      	Uart__Uart1ErrISR
 *
 *            This ISR is called whenever the data is received in the UART1.UxRB_LOW register.
 *
 */
void Uart__Uart1ErrISR(void)
{
    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_ENTER();
    #endif

    #if (UART1_PERIPHERAL == ENABLED)
        if ((SCI1.SSR.BIT.FER == TRUE) ||
            (SCI1.SSR.BIT.ORER == TRUE))
        {
            uint8 pt = Uart1_Rx_Fifo_pt_write;
            DATA_REGISTER_TYPE *buf_ptr = &Uart1_Rx_Fifo_buffer[pt];

            buf_ptr->parity_err = 0;
            buf_ptr->frame_err = 0;
            buf_ptr->noise = 0;
            buf_ptr->overrun_err = 0;
            buf_ptr->incomming_break = 0;
            buf_ptr->data = SCI1.RDR;
            // Frame Error detection may be due to an Incoming Break signal
            if ((SCI1.SSR.BIT.FER == TRUE) &&
                (buf_ptr->data == 0))
            {
                buf_ptr->incomming_break = TRUE;
            }

            // Overrun or Incoming break
            if((SCI1.SSR.BIT.ORER == TRUE) ||
                (buf_ptr->incomming_break == TRUE))
            {
                pt++;
                if (pt >= UART_FIFO_SIZE)
                {
                    pt = 0;
                }
                Uart1_Rx_Fifo_pt_write = pt;
                #if (UART1_POLLING_MODE == DISABLED)
                    #ifdef UART1_IRQ_ISR_ENABLE
                        UART1_IRQ_ISR_ENABLE();
                        SCI1.SCR.BIT.RE = FALSE;
                    #endif
                #endif
            }
            SCI1.SSR.BIT.FER = 0;
            SCI1.SSR.BIT.ORER = 0;
        }

    #else
        SCI1.SCR.BYTE = 0;
        SCI1.SSR.BYTE = 0;
    #endif

    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_EXIT();
    #endif

}
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the Uart1 receive interrupt.
 *    @details  This needs to be configured in the InterruptVector_prm.h or SRInterruptVector_prm.h file as below depend upon
 *    			Class-B or without Class-B project
 *
 *      		Class-B
 *              #define SRINTERRUPTVECTOR__SCI1_RXI1      	Uart__Uart1RxISR
 *
 *              Without Class-B
 *              #define INTERRUPTVECTOR__SCI1_RXI1      	Uart__Uart1RxISR
 *
 *              This ISR is called whenever the data is received in the UART1.UxRB_LOW register.
 */
void Uart__Uart1RxISR(void)
{
    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_ENTER();
    #endif

    #if (UART1_PERIPHERAL == ENABLED)
        #if(UART1_POLLING_MODE == ENABLED)
            if(IR(SCI1, RXI1) == TRUE)
            {
                if((SCI1.SSR.BIT.ORER == 0) &&
                   (SCI1.SSR.BIT.FER == 0) && (SCI1.SSR.BIT.PER == 0))
            #endif
                {
                    uint8 pt = Uart1_Rx_Fifo_pt_write;
                    DATA_REGISTER_TYPE *buf_ptr = &Uart1_Rx_Fifo_buffer[pt];
                    pt++;
                    if (pt >= UART_FIFO_SIZE)
                    {
                        pt = 0;
                    }
                    Uart1_Rx_Fifo_pt_write = pt;
                    buf_ptr->parity_err = 0;
                    buf_ptr->frame_err = 0;
                    buf_ptr->noise = 0;
                    buf_ptr->overrun_err = 0;
                    buf_ptr->incomming_break = 0;
                    buf_ptr->data = SCI1.RDR;
                    IR(SCI1, RXI1)=0;
                }
            #if(UART1_POLLING_MODE == ENABLED)
                    //	IR(SCI0, RXI0)=0;
                }
            #endif
    #else
        SCI1.SCR.BYTE = 0;
        SCI1.SSR.BYTE = 0;
    #endif

    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_EXIT();
    #endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the Uart1 Transmit interrupt.
 *    @details  This needs to be configured in the InterruptVector_prm.h or SRInterruptVector_prm.h file as below depend upon
 *    			Class-B or without Class-B project
 *
 *    			Class-B
 *              ##define SRINTERRUPTVECTOR__SCI1_TXI1      	Uart__Uart1TxISR
 *
 *              Without Class-B
 *              ##define INTERRUPTVECTOR__SCI1_TXI1      	Uart__Uart1TxISR
 *
 */
void Uart__Uart1TxISR(void)
{
    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_ENTER();
    #endif

    #if (UART1_PERIPHERAL == ENABLED)

        #if(UART1_POLLING_MODE == ENABLED)
            if(SCI1.SSR.BIT.TEND == TRUE)
        #endif
            {
                uint8 pt = Uart1_Tx_Fifo_pt_read;
                if ((Uart1_Break == FALSE) &&
                    (Uart1_Tx_Fifo_pt_write != pt)) // Is there something to be sent?
                {
                    uint8 data = Uart1_Tx_Fifo_buffer[pt];
                    pt++;
                    if (pt >= UART_FIFO_SIZE)
                    {
                        pt = 0;
                    }
                    Uart1_Tx_Fifo_pt_read = pt;
                    SCI1.TDR = data;
                }
                else
                {
                    SCI1.SCR.BIT.TIE = 0;
                }
            }

    #else
        SCI1.SCR.BYTE = 0;
        SCI1.SSR.BYTE = 0;
    #endif

    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_EXIT();
    #endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief   	This method handles an IRQ in order to manage the Break signal on Wide for COM1
 * 	@details	This needs to be configured in the InterruptVector_prm.h or SRInterruptVector_prm.h file as below depend upon
 *    			Class-B or without Class-B project
 *
 *    			Class-B
 *              #define SRINTERRUPTVECTOR__ICU_IRQ6       	Uart__Uart1IRQBreakEnd
 *
 *              Without Class-B
 *              #define INTERRUPTVECTOR__ICU_IRQ6       	Uart__Uart1IRQBreakEnd
 */
void Uart__Uart1IRQBreakEnd(void)
{
    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_ENTER();
    #endif

    #if (UART1_POLLING_MODE == DISABLED)
        #ifdef UART1_IRQ_ISR_HANDLING
            UART1_IRQ_ISR_HANDLING();
            SCI1.RDR;
            SCI1.SCR.BIT.RE = TRUE;
        #endif
    #endif

    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_EXIT();
    #endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief    This method handles the Uart5 error interrupts.
 *  @details  This needs to be configured in the InterruptVector_prm.h or SRInterruptVector_prm.h file as below depend upon
 *            Class-B or without Class-B project
 *            Class-B
 *            #define SRINTERRUPTVECTOR__SCI5_ERI5      Uart__Uart5ErrISR
 *
 *            without Class-B
 *            #define INTERRUPTVECTOR__SCI5_ERI5        Uart__Uart5ErrISR
 *
 *            This ISR is called whenever the data is received in the UART5.UxRB_LOW register.
 *
 */
void Uart__Uart5ErrISR(void)
{
    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_ENTER();
    #endif

    #if (UART5_PERIPHERAL == ENABLED)
        if ((SCI5.SSR.BIT.FER == TRUE) ||
            (SCI5.SSR.BIT.ORER == TRUE))
        {
            uint8 pt = Uart5_Rx_Fifo_pt_write;
            DATA_REGISTER_TYPE *buf_ptr = &Uart5_Rx_Fifo_buffer[pt];

            buf_ptr->parity_err = 0;
            buf_ptr->frame_err = 0;
            buf_ptr->noise = 0;
            buf_ptr->overrun_err = 0;
            buf_ptr->incomming_break = 0;
            buf_ptr->data = SCI5.RDR;
            // Frame Error detection may be due to an Incoming Break signal
            if ((SCI5.SSR.BIT.FER == TRUE) &&
                (buf_ptr->data == 0))
            {
                buf_ptr->incomming_break = TRUE;
            }

            // Overrun or Incoming break
            if((SCI5.SSR.BIT.ORER == TRUE) ||
                (buf_ptr->incomming_break == TRUE))
            {
                pt++;
                if (pt >= UART_FIFO_SIZE)
                {
                    pt = 0;
                }
                Uart5_Rx_Fifo_pt_write = pt;
                #if (UART5_POLLING_MODE == DISABLED)
                    #ifdef UART5_IRQ_ISR_ENABLE
                        UART5_IRQ_ISR_ENABLE();
                        SCI5.SCR.BIT.RE = FALSE;
                    #endif
                #endif
            }
            SCI5.SSR.BIT.FER = 0;
            SCI5.SSR.BIT.ORER = 0;
        }
    #else
        SCI5.SCR.BYTE = 0;
        SCI5.SSR.BYTE = 0;
    #endif

    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_EXIT();
    #endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the Uart5 receive interrupt.
 *    @details  This needs to be configured in the InterruptVector_prm.h or SRInterruptVector_prm.h file as below depend upon
 *              Class-B or without Class-B project
 *
 *              Class-B
 *              #define SRINTERRUPTVECTOR__SCI5_RXI5        Uart__Uart5RxISR
 *
 *              Without Class-B
 *              #define INTERRUPTVECTOR__SCI5_RXI5          Uart__Uart5RxISR
 *
 *              This ISR is called whenever the data is received in the UART5.UxRB_LOW register.
 */
void Uart__Uart5RxISR(void)
{
    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_ENTER();
    #endif

    #if (UART5_PERIPHERAL == ENABLED)
        #if(UART5_POLLING_MODE == ENABLED)
            if(IR(SCI5, RXI5) == 1)
            {
                if((SCI5.SSR.BIT.ORER == 0) &&
                   (SCI5.SSR.BIT.FER == 0) && (SCI5.SSR.BIT.PER == 0))
        #endif
                {
                    uint8 pt = Uart5_Rx_Fifo_pt_write;
                    DATA_REGISTER_TYPE *buf_ptr = &Uart5_Rx_Fifo_buffer[pt];
                    pt++;
                    if (pt >= UART_FIFO_SIZE)
                    {
                        pt = 0;
                    }
                    Uart5_Rx_Fifo_pt_write = pt;
                    buf_ptr->parity_err = 0;
                    buf_ptr->frame_err = 0;
                    buf_ptr->noise = 0;
                    buf_ptr->overrun_err = 0;
                    buf_ptr->incomming_break = 0;
                    buf_ptr->data = SCI5.RDR;
                    IR(SCI5, RXI5)=0;
                }
        #if(UART5_POLLING_MODE == ENABLED)
            }
        #endif
    #else
        SCI5.SCR.BYTE = 0;
        SCI5.SSR.BYTE = 0;
    #endif

	#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
		ISR_MONITOR_EXIT();
	#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the Uart5 Transmit interrupt.
 *    @details  This needs to be configured in the InterruptVector_prm.h or SRInterruptVector_prm.h file as below depend upon
 *              Class-B or without Class-B project
 *
 *              Class-B
 *              ##define SRINTERRUPTVECTOR__SCI5_TXI5       Uart__Uart5TxISR
 *
 *              Without Class-B
 *              ##define INTERRUPTVECTOR__SCI5_TXI5         Uart__Uart5TxISR
 *
 */
void Uart__Uart5TxISR(void)
{
    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_ENTER();
    #endif

    #if (UART5_PERIPHERAL == ENABLED)
        #if(UART5_POLLING_MODE == ENABLED)
            if(SCI5.SSR.BIT.TEND == 1)
        #endif
            {
                uint8 pt = Uart5_Tx_Fifo_pt_read;
                if ((Uart5_Break == FALSE) &&
                    (Uart5_Tx_Fifo_pt_write != pt)) // Is there something to be sent?
                {
                    uint8 data = Uart5_Tx_Fifo_buffer[pt];
                    pt++;
                    if (pt >= UART_FIFO_SIZE)
                    {
                        pt = 0;
                    }
                    Uart5_Tx_Fifo_pt_read = pt;
                    SCI5.TDR = data;
                }
                else
                {
                    SCI5.SCR.BIT.TIE = 0;
                }
            }
    #else
        SCI5.SCR.BYTE = 0;
        SCI5.SSR.BYTE = 0;
    #endif

    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_EXIT();
    #endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      This method handles an IRQ in order to manage the Break signal on Wide for COM5
 *  @details    This needs to be configured in the InterruptVector_prm.h or SRInterruptVector_prm.h file as below depend upon
 *              Class-B or without Class-B project
 *
 *              Class-B
 *              #define SRINTERRUPTVECTOR__ICU_IRQ6         Uart__Uart5IRQBreakEnd
 *
 *              Without Class-B
 *              #define INTERRUPTVECTOR__ICU_IRQ6           Uart__Uart5IRQBreakEnd
 */
void Uart__Uart5IRQBreakEnd(void)
 {
    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_ENTER();
    #endif

    #if (UART5_POLLING_MODE == DISABLED)
        #ifdef UART5_IRQ_ISR_HANDLING
            UART5_IRQ_ISR_HANDLING();
            SCI5.RDR;
            SCI5.SCR.BIT.RE = TRUE;
        #endif
    #endif

    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_EXIT();
    #endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief    This method handles the Uart6 error interrupts.
 *  @details  This needs to be configured in the InterruptVector_prm.h or SRInterruptVector_prm.h file as below depend upon
 *            Class-B or without Class-B project
 *            Class-B
 *            #define SRINTERRUPTVECTOR__SCI6_ERI6      Uart__Uart6ErrISR
 *
 *            without Class-B
 *            #define INTERRUPTVECTOR__SCI6_ERI6        Uart__Uart6ErrISR
 *
 *            This ISR is called whenever the data is received in the UART6.UxRB_LOW register.
 *
 */
void Uart__Uart6ErrISR(void)
{
    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_ENTER();
    #endif

    #if (UART6_PERIPHERAL == ENABLED)
        if ((SCI6.SSR.BIT.FER == TRUE) ||
            (SCI6.SSR.BIT.ORER == TRUE))
        {
            uint8 pt = Uart6_Rx_Fifo_pt_write;
            DATA_REGISTER_TYPE *buf_ptr = &Uart6_Rx_Fifo_buffer[pt];

            buf_ptr->parity_err = 0;
            buf_ptr->frame_err = 0;
            buf_ptr->noise = 0;
            buf_ptr->overrun_err = 0;
            buf_ptr->incomming_break = 0;
            buf_ptr->data = SCI6.RDR;
            // Frame Error detection may be due to an Incoming Break signal
            if ((SCI6.SSR.BIT.FER == TRUE) &&
                (buf_ptr->data == 0))
            {
                buf_ptr->incomming_break = TRUE;
            }

            // Overrun or Incoming break
            if((SCI6.SSR.BIT.ORER == TRUE) ||
                (buf_ptr->incomming_break == TRUE))
            {
                pt++;
                if (pt >= UART_FIFO_SIZE)
                {
                    pt = 0;
                }
                Uart6_Rx_Fifo_pt_write = pt;
                #if (UART6_POLLING_MODE == DISABLED)
                    #ifdef UART6_IRQ_ISR_ENABLE
                        UART6_IRQ_ISR_ENABLE();
                        SCI6.SCR.BIT.RE = FALSE;
                    #endif
                #endif
            }
            SCI6.SSR.BIT.FER = 0;
            SCI6.SSR.BIT.ORER = 0;
        }
    #else
        SCI6.SCR.BYTE = 0;
        SCI6.SSR.BYTE = 0;
    #endif

    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_EXIT();
    #endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the Uart6 receive interrupt.
 *    @details  This needs to be configured in the InterruptVector_prm.h or SRInterruptVector_prm.h file as below depend upon
 *              Class-B or without Class-B project
 *
 *              Class-B
 *              #define SRINTERRUPTVECTOR__SCI6_RXI6        Uart__Uart6RxISR
 *
 *              Without Class-B
 *              #define INTERRUPTVECTOR__SCI6_RXI6          Uart__Uart6RxISR
 *
 *              This ISR is called whenever the data is received in the UART6.UxRB_LOW register.
 */
void Uart__Uart6RxISR(void)
{
    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_ENTER();
    #endif

    #if (UART6_PERIPHERAL == ENABLED)
        #if(UART6_POLLING_MODE == ENABLED)
            if(IR(SCI6, RXI6) == TRUE)
            {
                if((SCI6.SSR.BIT.ORER == 0) &&
                   (SCI6.SSR.BIT.FER == 0) && (SCI6.SSR.BIT.PER == 0))
            #endif
                {
                    uint8 pt = Uart6_Rx_Fifo_pt_write;
                    DATA_REGISTER_TYPE *buf_ptr = &Uart6_Rx_Fifo_buffer[pt];
                    pt++;
                    if (pt >= UART_FIFO_SIZE)
                    {
                        pt = 0;
                    }
                    Uart6_Rx_Fifo_pt_write = pt;
                    buf_ptr->parity_err = 0;
                    buf_ptr->frame_err = 0;
                    buf_ptr->noise = 0;
                    buf_ptr->overrun_err = 0;
                    buf_ptr->incomming_break = 0;
                    buf_ptr->data = SCI6.RDR;
                    IR(SCI6, RXI6)=0;
                }
            #if(UART6_POLLING_MODE == ENABLED)
                }
            #endif
        #else
            SCI6.SCR.BYTE = 0;
            SCI6.SSR.BYTE = 0;
        #endif

    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_EXIT();
    #endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the Uart6 Transmit interrupt.
 *    @details  This needs to be configured in the InterruptVector_prm.h or SRInterruptVector_prm.h file as below depend upon
 *              Class-B or without Class-B project
 *
 *              Class-B
 *              ##define SRINTERRUPTVECTOR__SCI6_TXI6       Uart__Uart6TxISR
 *
 *              Without Class-B
 *              ##define INTERRUPTVECTOR__SCI6_TXI6         Uart__Uart6TxISR
 *
 */
void Uart__Uart6TxISR(void)
{
    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_ENTER();
    #endif

    #if (UART6_PERIPHERAL == ENABLED)
        #if(UART6_POLLING_MODE == ENABLED)
            if(SCI6.SSR.BIT.TEND == 1)
        #endif
        {
            uint8 pt = Uart6_Tx_Fifo_pt_read;
            if ((Uart6_Break == FALSE) &&
                (Uart6_Tx_Fifo_pt_write != pt)) // Is there something to be sent?
            {
                uint8 data = Uart6_Tx_Fifo_buffer[pt];
                pt++;
                if (pt >= UART_FIFO_SIZE)
                {
                    pt = 0;
                }
                Uart6_Tx_Fifo_pt_read = pt;
                SCI6.TDR = data;
            }
            else
            {
                SCI6.SCR.BIT.TIE = 0;
            }
        }
    #else
        SCI6.SCR.BYTE = 0;
        SCI6.SSR.BYTE = 0;
    #endif
    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_EXIT();
    #endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      This method handles an IRQ in order to manage the Break signal on Wide for COM6
 *  @details    This needs to be configured in the InterruptVector_prm.h or SRInterruptVector_prm.h file as below depend upon
 *              Class-B or without Class-B project
 *
 *              Class-B
 *              #define SRINTERRUPTVECTOR__ICU_IRQ6         Uart__Uart6IRQBreakEnd
 *
 *              Without Class-B
 *              #define INTERRUPTVECTOR__ICU_IRQ6           Uart__Uart6IRQBreakEnd
 */
void Uart__Uart6IRQBreakEnd(void)
 {
    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_ENTER();
    #endif

    #if (UART6_POLLING_MODE == DISABLED)
        #ifdef UART6_IRQ_ISR_HANDLING
            UART6_IRQ_ISR_HANDLING();
            SCI6.RDR;
            SCI6.SCR.BIT.RE = TRUE;
        #endif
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
static void UartSetBaudrate(SCI_TYPE volatile * sci,UART_SPEED_DEF speed)
{
	//CLOCK_CONFIG
    uint32 aux;

    if (speed > B230400)
    {
        speed = B9600;
    }

    aux = SCI_CONFIG[speed].speed;
    if (SCI_CONFIG[speed].abcs == 0)
     {
         aux *= 64;
     }
     else
     {
         aux *= 32;
     }

    if (Micro__GetClock()->ClockSource == MICRO_LI_CLOCK)
    {
        //low speed mode

         switch (SCI_CONFIG[speed].divider_low_speed)
         {
             case 1:
                 aux *= 2;
                 break;
             case 2:
                 aux *= 8;
                 break;
             case 3:
                 aux *= 32;
                 break;
             case 0:
             default:
                 aux /= 2;
                 break;
         }
         sci->SMR.BIT.CKS = SCI_CONFIG[speed].divider_low_speed;
    }
    else
    {
        switch (SCI_CONFIG[speed].divider)
        {
            case 1:
                aux *= 2;
                break;
            case 2:
                aux *= 8;
                break;
            case 3:
                aux *= 32;
                break;
            case 0:
            default:
                aux /= 2;
                break;
        }
        sci->SMR.BIT.CKS = SCI_CONFIG[speed].divider;
    }
    // Round to nearest
    aux = (Micro__GetClock()->PCLKB_Frequency + (aux/2)) / aux;
    aux--;
    sci->BRR = (uint8) aux;
}

