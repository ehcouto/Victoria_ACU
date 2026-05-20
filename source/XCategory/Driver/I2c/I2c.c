/**
 *    @file     I2c.c
 *    @brief    I2c GDM module for RX130 implements the I2c Standard API (Application Programming Interface).
 *    @details  This module provides the interface to the application such as initialization of I2c,
 *              transmission and reception of serial data.
 * The I2c0 is available in the below port-pins of the RX24T Controllers
 * <pre>
 * |---------------------------------------------------|
 * |         I2C  COM            |  Port    |   Pin    |
 * |-----------------------------|----------|----------|
 * |             |    SDA        |   PORTB  |    2     |
 * |   I2c0      |---------------|----------|----------|
 * |             |    SCL        |   PORTB  |    1     |
 * |---------------------------------------------------|
 * </pre>
 * 
 * The I2c1 is available in the below port-pins of the RX24T Controllers
 * <pre>
 * |---------------------------------------------------|
 * |         I2C  COM            |  Port    |   Pin    |
 * |-----------------------------|----------|----------|
 * |             |    SDA        |  PORTD   |    3     |
 * |   I2c1      |---------------|----------|----------|
 * |             |    SCL        |  PORTD   |    5     |
 * |---------------------------------------------------|
 * </pre>
 *
 * The I2c5 is available in the below port-pins of the RX24T Controllers I2c5 is implemented on SCI5 port
 * <pre>
 *  ---------------------------------------------------|
 * |         I2C  COM            |  Port    |   Pin    |
 * |-----------------------------|----------|----------|
 * |             |    SDA        |  PORTB   |    5     |
 * |   I2c5      |---------------|----------|----------|
 * |             |    SCL        |  PORTB   |    6     |
 *  ---------------------------------------------------|
 * </pre>
 *  
 *   The I2c6 is available in the below port-pins of the R24T Controllers and I2c6 is implemented on SCI6 port.
 * (Check number of pins of target device for configuring this)
 * <pre>
 *  --------------------------------------------------------------|
 * |         I2C  COM            |  Port               |   Pin    |
 * |-----------------------------|---------------------|----------|
 * |             |    SDA        |  PORT8/PORTA/PORTB  |    1/5/1 |
 * |   I2c6      |---------------|---------------------|----------|
 * |             |    SCL        |  PORT8/PORTB/PORTB  |    1/0/2 |
 *  --------------------------------------------------------------|
 *  </pre>
 *
 * @copyright  Copyright 2013. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//-------------------------------------- Include Files ----------------------------------------------------------------
#include "SystemConfig.h"
#include "uc.h"
#include "Gpio.h"
#include "Micro.h"
#include "I2c.h"
#include <string.h>

//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------

#ifndef I2C_TX_BUFFER_BY_REF
    #define I2C_TX_BUFFER_BY_REF    DISABLED
#endif

typedef enum
{
    I2C_MODE_NONE,
    I2C_MODE_TRANSMITTER,
    I2C_MODE_RECEIVER

} I2C_CMD_DEF;

typedef enum
{
    I2C_INTERRUPT_IDLE,
    I2C_INTERRUPT_MASTER_MODE,
    I2C_INTERRUPT_MASTER_ADDRESS_SENT,
    I2C_INTERRUPT_MASTER_BYTE_SENT,
    I2C_INTERRUPT_MASTER_WAIT_STOP_SENDING,
    I2C_INTERRUPT_MASTER_RECEIVER_SELECTED,
    I2C_INTERRUPT_MASTER_BYTE_RECEIVED,
    I2C_INTERRUPT_MASTER_SET_STOP_RECEIVING,
    I2C_INTERRUPT_MASTER_WAIT_STOP_RECEIVING
} I2C_INTERRUPT_STATE_DEF;

typedef enum
{
    I2C_RECEIVES_IDLE = 0,
    I2C_RECEIVES_DATA,
    I2C_RECEIVES_STOPPING,
    I2C_RECEIVES_STOP
}I2C_RECEIVE_STATE_DEF;

#ifndef I2C0_SDA_OUTPUT_DELAY
    #define I2C0_SDA_OUTPUT_DELAY_CYCLES   7
#elif (I2C0_SDA_OUTPUT_DELAY > 0x1F)
    #error :"I2C0_SDA_OUTPUT_DELAY shall be from 0x00 to 0x1F. Recommended to have more then 300ns based on the peripheral clock"
#endif

#ifndef I2C1_SDA_OUTPUT_DELAY
    #define I2C1_SDA_OUTPUT_DELAY_CYCLES   7
#elif (I2C1_SDA_OUTPUT_DELAY > 0x1F)
    #error :"I2C1_SDA_OUTPUT_DELAY shall be from 0x00 to 0x1F. Recommended to have more then 300ns based on the peripheral clock"
#endif

#ifndef I2C5_SDA_OUTPUT_DELAY
    #define I2C5_SDA_OUTPUT_DELAY_CYCLES   7
#elif (I2C5_SDA_OUTPUT_DELAY > 0x1F)
    #error :"I2C5_SDA_OUTPUT_DELAY shall be from 0x00 to 0x1F. Recommended to have more then 300ns based on the peripheral clock"
#endif

#ifndef I2C6_SDA_OUTPUT_DELAY
    #define I2C6_SDA_OUTPUT_DELAY_CYCLES   7
#elif (I2C6_SDA_OUTPUT_DELAY > 0x1F)
    #error :"I2C6_SDA_OUTPUT_DELAY shall be from 0x00 to 0x1F. Recommended to have more then 300ns based on the peripheral clock"
#endif

#define SIMR3_HIGH_IMPEDENCE_ONLY                   (0xF0)
#define SIMR3_GENERATE_START_CONDITION              (0x51)
#define SIMR3_GENERATE_RESTART_CONDITION            (0x52)
#define SIMR3_GENERATE_STOP_CONDITION               (0x54)
#define SIMR3_INIT_VALUE                            (0x00)

#define CLOCK_TR_TIME_400                           0.0000003
#define CLOCK_TR_TIME                               0.000001
#define CLOCK_TF_TIME                               0.0000003
#define ENABLE_PRC1_BIT                             0xA502
#define DISABLE_PRC1_BIT                            0xA500
#define BIT_COUNTER_EIGHT_BIT                       0x87
#define BIT_COUNTER_NINE_BIT                        0x80


#if (I2C0_FEATURE==ENABLED)
    static uint8 I2c0_Addr;
    static I2C_STATE_TYPE I2c0_Busy;
    static I2C_ERROR_TYPE I2c0_Ack_Error;
    static I2C_CMD_DEF I2c0_Action;
    static uint16 I2c0_Tx_Pointer;
    static uint16 I2c0_Rx_Pointer;
    static uint16 I2c0_Size_Read;
    static uint16 I2c0_Size_Write;
    static uint8 I2c0_Buffer_In[I2C0_BUFFER_IN_SIZE];
    #if (I2C0_TX_BUFFER_BY_REF == DISABLED)
        static uint8 I2c0_Buffer_Out[I2C0_BUFFER_OUT_SIZE];
    #else
        static uint8 * I2c0_Buffer_Out;
    #endif
    static uint8 I2c0_Internal;
    static volatile uint8 I2c0_Flag;
    I2C_RECEIVE_STATE_DEF  I2c0_Recv_State;
#endif

#if(I2C1_FEATURE==ENABLED)
    static uint8 I2c1_Addr;
    static I2C_STATE_TYPE I2c1_Busy;
    static I2C_ERROR_TYPE I2c1_Ack_Error;
    static I2C_CMD_DEF I2c1_Action;
    static uint16 I2c1_Tx_Pointer;
    static uint16 I2c1_Rx_Pointer;
    static uint16 I2c1_Size_Read;
    static uint16 I2c1_Size_Write;
    static volatile uint8 I2c1_Completion_Flag;
    static uint8 I2c1_Buffer_In[I2C1_BUFFER_IN_SIZE];
    #if (I2C1_TX_BUFFER_BY_REF == DISABLED)
        static uint8 I2c1_Buffer_Out[I2C1_BUFFER_OUT_SIZE];
    #else
        static uint8 * I2c1_Buffer_Out;
    #endif
    static uint8 I2c1_Internal;
    static volatile uint8 I2c1_Flag;
#endif

#if(I2C5_FEATURE==ENABLED)
    static uint8 I2c5_Addr;
    static I2C_STATE_TYPE I2c5_Busy;
    static I2C_ERROR_TYPE I2c5_Ack_Error;
    static I2C_CMD_DEF I2c5_Action;
    static uint16 I2c5_Tx_Pointer;
    static uint16 I2c5_Rx_Pointer;
    static uint16 I2c5_Size_Read;
    static uint16 I2c5_Size_Write;
    static volatile uint8 I2c5_Completion_Flag;
    static uint8 I2c5_Buffer_In[I2C5_BUFFER_IN_SIZE];
    #if (I2C5_TX_BUFFER_BY_REF == DISABLED)
        static uint8 I2c5_Buffer_Out[I2C5_BUFFER_OUT_SIZE];
    #else
        static uint8 * I2c5_Buffer_Out;
    #endif
    static uint8 I2c5_Internal;
    static volatile uint8 I2c5_Flag;
#endif

#if(I2C6_FEATURE==ENABLED)
    static uint8 I2c6_Addr;
    static I2C_STATE_TYPE I2c6_Busy;
    static I2C_ERROR_TYPE I2c6_Ack_Error;
    static I2C_CMD_DEF I2c6_Action;
    static uint16 I2c6_Tx_Pointer;
    static uint16 I2c6_Rx_Pointer;
    static uint16 I2c6_Size_Read;
    static uint16 I2c6_Size_Write;
    static volatile uint8 I2c6_Completion_Flag;
    static uint8 I2c6_Buffer_In[I2C6_BUFFER_IN_SIZE];
    #if (I2C6_TX_BUFFER_BY_REF == DISABLED)
    static uint8 I2c6_Buffer_Out[I2C6_BUFFER_OUT_SIZE];
    #else
        static uint8 * I2c6_Buffer_Out;
    #endif
        static uint8 I2c6_Internal;
    static volatile uint8 I2c6_Flag;
#endif

#if((I2C1_FEATURE==ENABLED)|(I2C5_FEATURE==ENABLED)|(I2C6_FEATURE==ENABLED)|(I2C12_FEATURE==ENABLED))
   static const uint32 I2C_CONFIG[] = { 50000, 100000, 400000 };
#endif

//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
static void I2cWriteSlaveAddr(I2C_ENUM_TYPE i2c);
static void I2cSendStart(I2C_ENUM_TYPE i2c);
static void I2cSendRestart(I2C_ENUM_TYPE i2c);
static void I2cSetBaudrate(I2C_ENUM_TYPE i2c,I2C_SPEED_TYPE speed);

//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method initializes a specific I2c device with given parameter such as Speed, Address
 *              type and I2c device address address.
 *    @details  Before using I2c module this method should be called to initialize specific I2c.
 *              This method first reset I2c module then it initializes it with speed & addressing
 *              scheme i.e 7 or 10 bit slave addressing is used
 *    @param    i2c       : Defines the specific I2c device.
 *    @param    speed     : Defines the i2c bus speed
 *    @param    addr_type : Defines the addressing type used 7bits or 10bits
 *    @param    i2c_addr  : Defines the target i2c bus address
 *    @return   uint8
 *      @retval TRUE (1) is the device was initialized
 *      @retval FALSE (0) if the device wasn't able to be initialized
 */
BOOL_TYPE I2c__Initialize(I2C_ENUM_TYPE i2c ,I2C_SPEED_TYPE speed ,I2C_ADRESS_TYPE addr_type ,uint8 i2c_addr )
{
    BOOL_TYPE response = FALSE;

#if(I2C0_FEATURE==ENABLED)
    if (i2c == I2C0)
    {
        SYSTEM.PRCR.WORD = ENABLE_PRC1_BIT;
        MSTP_RIIC0 = 0;                              // I2C MODEL ENABLED
        SYSTEM.PRCR.WORD = DISABLE_PRC1_BIT;
        I2c0_Addr = i2c_addr;                        // Set the SLAVE ADDRESS address
        I2c0_Flag = 0;
        I2c__Clear(i2c);                             // clear the registers & flags
        if (I2c__ResetBus(I2C0) == FALSE)            // check the port pin status
        {
            I2c0_Ack_Error = I2C_ERROR_NONE;         // if both pins is not in high condition (reset)
            response = FALSE;                        // response is fail
        }
        else
        {
            ((volatile GPIO_TYPE *) GPIO_REG[I2C0_PORT_CLOCK])->PODR.BIT.I2C0_PIN_CLOCK = 0;
            ((volatile GPIO_TYPE *) GPIO_REG[I2C0_PORT_CLOCK])->PDR.BIT.I2C0_PIN_CLOCK = 0;             // I2C clock
            ((volatile GPIO_TYPE *) GPIO_REG[I2C0_PORT_CLOCK])->PMR.BIT.I2C0_PIN_CLOCK = TRUE;
            ((volatile GPIO_TYPE *) GPIO_REG[I2C0_PORT_CLOCK])->PCR.BIT.I2C0_PIN_CLOCK = TRUE;

            // Configure I2C0 Clock pin as Open drain - when used in TX mode
            #if (I2C0_CLOCK_PIN <= 3)
                ((volatile ODR_TYPE *) ODR_REG[I2C0_PORT_CLOCK])->ODR0.BYTE |= (1 << (I2C0_CLOCK_PIN * 2));
            #else
                ((volatile ODR_TYPE *) ODR_REG[I2C0_PORT_CLOCK])->ODR1.BYTE |= (1 << ((I2C0_CLOCK_PIN - 4) * 2));
            #endif

            ((volatile GPIO_TYPE *) GPIO_REG[I2C0_PORT_DATA])->PODR.BIT.I2C0_PIN_DATA = 0; // I2C DATA pin HIGH (INITIAL VALUE)
            ((volatile GPIO_TYPE *) GPIO_REG[I2C0_PORT_DATA])->PDR.BIT.I2C0_PIN_DATA = 0; // I2C DATA  PIN CONFIGURE AS INPUT
            ((volatile GPIO_TYPE *) GPIO_REG[I2C0_PORT_DATA])->PMR.BIT.I2C0_PIN_DATA = TRUE; // I2C DATA  PIN AS PERIPHERAL FUNCTION
            ((volatile GPIO_TYPE *) GPIO_REG[I2C0_PORT_DATA])->PCR.BIT.I2C0_PIN_DATA = TRUE; // ALL INTERNAL PULL UP DISABLED

            // Configure I2C0 Data pin as Open drain - when used in TX mode
            #if (I2C0_DATA_PIN <= 3)
                ((volatile ODR_TYPE *) ODR_REG[I2C0_PORT_DATA])->ODR0.BYTE |= (1 << (I2C0_DATA_PIN * 2));
            #else
                ((volatile ODR_TYPE *) ODR_REG[I2C0_PORT_DATA])->ODR1.BYTE |= (1 << ((I2C0_DATA_PIN - 4) * 2));
            #endif

            MPC.PWPR.BIT.B0WI = 0;
            MPC.PWPR.BIT.PFSWE = TRUE;

            MPC.I2C0_MPC_CLOCK.BIT.PSEL = I2C0_VALUE_MPC_CLOCK;     // CLOCK  P1-2  = 0xFF
            MPC.I2C0_MPC_DATA.BIT.PSEL = I2C0_VALUE_MPC_DATA;       // DATA   P1-3  = 0xFF

            MPC.PWPR.BIT.PFSWE = 0;
            MPC.PWPR.BIT.B0WI = TRUE;

            RIIC0.ICCR1.BIT.ICE = 0;                // RIIC FUNCTION DISABLED
            RIIC0.ICCR1.BIT.IICRST = TRUE;                // RESET ALL INTERNAL REGISTER
            RIIC0.ICCR1.BIT.IICRST = 0;                // CANCEL RIIC INTERNAL RESET
            RIIC0.ICSR2.BIT.STOP = 0;                  // STOP FLAG CLEAR
            RIIC0.ICMR1.BIT.MTWP = TRUE;               // enables a value tobe written in the MST & TRS
            RIIC0.ICMR1.BIT.BCWP = TRUE;               // enables a value tobe written in the BC[2:0]
            if (addr_type == I2C_ADDR_7BITS)
            {
                RIIC0.ICMR1.BYTE = BIT_COUNTER_EIGHT_BIT;  // BIT COUNTER 8 BIT
            }
            else
            {
                RIIC0.ICMR1.BYTE = BIT_COUNTER_NINE_BIT;   // BIT COUNTER 9 BIT
            }

            RIIC0.ICMR2.BIT.DLCS = 0;                               // INTERNAL REFRENCE CLOCK FOR SDA DELAY
            RIIC0.ICMR2.BIT.SDDL = I2C0_SDA_OUTPUT_DELAY_CYCLES;    // NO DATA OUTPUT DELAY COUNTER.
            RIIC0.ICFER.BIT.NFE = 0;                                // NOICE FILTER CIRCUIT DISABLED
            RIIC0.ICFER.BIT.MALE = TRUE;                               // Master arbitration lost acknowledge enabled
            RIIC0.ICFER.BIT.NALE = TRUE;                              // NACK transmition arbitration lost detection enabled
            RIIC0.ICFER.BIT.SALE = TRUE;                               // Slave arbitration lost detection enabled
            RIIC0.ICMR3.BIT.ACKWP = TRUE;                              // Allowed to write in Acknowledge bit
            RIIC0.SARU0.BIT.FS = 0;
            RIIC0.SARU0.BIT.SVA = 0;
            I2cSetBaudrate(I2C0, speed);
            ICU.IER[IER_RIIC0_RXI0].BIT.IEN7 = TRUE;       // RECEIVE DATA FULL INTERRUPT
            ICU.IER[IER_RIIC0_TXI0].BIT.IEN0 = TRUE;       // TRANSMIT DATA EMPTY INTERRUPT
            ICU.IER[IER_RIIC0_EEI0].BIT.IEN6 = TRUE;       // ERROR INTERRUPT
            ICU.IPR[IPR_RIIC0_RXI0].BYTE = I2C0_INTERRUPT_PRIORITY;          // RECEIVE INTERRUPT PRIORITY
            ICU.IPR[IPR_RIIC0_TXI0].BYTE = I2C0_INTERRUPT_PRIORITY;          // TRANSMIT INTERRUPT PRIORITY
            ICU.IPR[IPR_RIIC0_EEI0].BYTE = I2C0_INTERRUPT_PRIORITY;          // ERROR INTERRUPT PRIORITY
            response = TRUE;
        }
    }
#endif
#if(I2C1_FEATURE==ENABLED)
    if (i2c == I2C1)
    {
        SYSTEM.PRCR.WORD = ENABLE_PRC1_BIT;
        MSTP_SCI1 = 0;                              // I2C MODEL CLOCK ENABLED
        SYSTEM.PRCR.WORD = DISABLE_PRC1_BIT;
        I2c1_Addr = i2c_addr;                        // Set the SLAVE ADDRESS address
        I2c1_Flag = TRUE;
        I2c__Clear(i2c);                             // clear the registers & flags
        if (I2c__ResetBus(I2C1) == FALSE)            // check the port pin status
        {
            I2c1_Ack_Error = I2C_ERROR_NONE;         // if both pins is not in high condition (reset)
            response = FALSE;                        // response is fail
        }
        else
        {
            float32 aux;

            ((volatile GPIO_TYPE *) GPIO_REG[I2C1_PORT_CLOCK])->PODR.BIT.I2C1_PIN_CLOCK = 0;
            ((volatile GPIO_TYPE *) GPIO_REG[I2C1_PORT_CLOCK])->PDR.BIT.I2C1_PIN_CLOCK = 0;          // I2C clock
            ((volatile GPIO_TYPE *) GPIO_REG[I2C1_PORT_CLOCK])->PMR.BIT.I2C1_PIN_CLOCK = TRUE;
            ((volatile GPIO_TYPE *) GPIO_REG[I2C1_PORT_CLOCK])->PCR.BIT.I2C1_PIN_CLOCK = TRUE;

            // Configure I2C1 Clock pin as Open drain - when used in TX mode
            #if (I2C1_CLOCK_PIN <= 3)
                ((volatile ODR_TYPE *) ODR_REG[I2C1_PORT_CLOCK])->ODR0.BYTE |= (1 << (I2C1_CLOCK_PIN * 2));
            #else
                ((volatile ODR_TYPE *) ODR_REG[I2C1_PORT_CLOCK])->ODR1.BYTE |= (1 << ((I2C1_CLOCK_PIN - 4) * 2));
            #endif

            ((volatile GPIO_TYPE *) GPIO_REG[I2C1_PORT_DATA])->PODR.BIT.I2C1_PIN_DATA = 0;          // I2C DATA pin HIGH (INITIAL VALUE)
            ((volatile GPIO_TYPE *) GPIO_REG[I2C1_PORT_DATA])->PDR.BIT.I2C1_PIN_DATA = 0;           // I2C DATA  PIN CONFIGURE AS INPUT
            ((volatile GPIO_TYPE *) GPIO_REG[I2C1_PORT_DATA])->PMR.BIT.I2C1_PIN_DATA = TRUE;        // I2C DATA  PIN AS FEATURE FUNCTION
            ((volatile GPIO_TYPE *) GPIO_REG[I2C1_PORT_DATA])->PCR.BIT.I2C1_PIN_DATA = TRUE;        // ALL INTERNAL PULL UP DISABLED

            // Configure I2C1 Data pin as Open drain - when used in TX mode
            #if (I2C1_DATA_PIN <= 3)
                ((volatile ODR_TYPE *) ODR_REG[I2C1_PORT_DATA])->ODR0.BYTE |= (1 << (I2C1_DATA_PIN * 2));
            #else
                ((volatile ODR_TYPE *) ODR_REG[I2C1_PORT_DATA])->ODR1.BYTE |= (1 << ((I2C1_DATA_PIN - 4) * 2));
            #endif

            IEN(SCI1, TXI1)= 0U;
            IEN(SCI1, TEI1)= 0U;

            /* Enable RXI interrupt */
            IEN(SCI1, RXI1)= 0U;

            MPC.PWPR.BIT.B0WI = 0;
            MPC.PWPR.BIT.PFSWE = TRUE;

            MPC.I2C1_MPC_CLOCK.BIT.PSEL = I2C1_VALUE_MPC_CLOCK;     // CLOCK  P1-2  = 0xFF
            MPC.I2C1_MPC_DATA.BIT.PSEL = I2C1_VALUE_MPC_DATA;       // DATA   P1-3  = 0xFF

            MPC.PWPR.BIT.PFSWE = 0;
            MPC.PWPR.BIT.B0WI = TRUE;
            SCI1.SCR.BIT.TIE = FALSE;               // TXI interrupt is disabled
            SCI1.SCR.BIT.RIE = FALSE;               // RXI and ERI interrupt are disabled
            SCI1.SCR.BIT.TE = FALSE;                // Serial transmission disabled
            SCI1.SCR.BIT.RE = FALSE;                // Serial reception disabled
            SCI1.SCR.BIT.TEIE = FALSE;              // TEI interrupt request is disabled
            SCI1.SCR.BIT.CKE = 0x00;                // on-chip baud rate generator
            SCI1.SCR.BIT.MPIE = FALSE;              // Normal operation
            SCI1.SEMR.BIT.ABCS = 0;                 // 16 base clock cycles for 1-bit period
            SCI1.SEMR.BIT.NFEN = TRUE;              // Enables noise cancellation for the RXDn
            SCI1.SIMR3.BYTE = SIMR3_HIGH_IMPEDENCE_ONLY;             // SSDA, SSCL place as High Impedance
            SCI1.SCMR.BIT.SDIR = TRUE;              // transfer with LSB-first
            SCI1.SCMR.BIT.SMIF = FALSE;             // serial communications interface mode
            SCI1.SCMR.BIT.SINV = FALSE;             // no bit inversion
            aux = ((float32) Micro__GetClock()->PCLKB_Frequency / (float32) (64 * 0.5 * I2C_CONFIG[speed]));
            aux--;
            SCI1.BRR = (uint8) (aux + 0.5);
            SCI1.SEMR.BIT.NFEN = 0;
            SCI1.SNFR.BIT.NFCS = 0;
            SCI1.SMR.BIT.CM = TRUE;                     // synchronous mode
            SCI1.SIMR1.BIT.IICM = TRUE;                 // Simple I2C mode
            SCI1.SIMR1.BIT.IICDL = I2C1_SDA_OUTPUT_DELAY_CYCLES;                   // SDA output delay
            SCI1.SIMR2.BIT.IICINTM = TRUE;              // Reception transmit Interrupt
            SCI1.SIMR2.BIT.IICCSC = TRUE;               // Syncronization with the clock signal
            SCI1.SIMR2.BIT.IICACKT = TRUE;              // ACK transmition
            IEN(SCI1, TXI1)= TRUE;
            IPR(SCI1, TXI1)= I2C1_INTERRUPT_PRIORITY;       //lowest priority
            IEN(SCI1, RXI1)= TRUE;
            IPR(SCI1, RXI1)= I2C1_INTERRUPT_PRIORITY;       //lowest priority
            IEN(SCI1, TEI1)= TRUE;
            IPR(SCI1, TEI1)= I2C1_INTERRUPT_PRIORITY;       //lowest priority
            IR(SCI1,RXI1)= 0x0;                             /* Clear SCI1 RXI0 interrupt flag */
            SCI1.SCR.BYTE = 0xF4;                           // TIE,RIE,TE,RE=1 , MPIE=0,TEIE=0,CKE=0
            response = TRUE;
        }
    }
#endif
#if(I2C5_FEATURE==ENABLED)
    if (i2c == I2C5)
    {
        SYSTEM.PRCR.WORD = ENABLE_PRC1_BIT;
        MSTP_SCI5 = 0;                              // I2C MODEL CLOCK ENABLED
        SYSTEM.PRCR.WORD = DISABLE_PRC1_BIT;
        I2c5_Addr = i2c_addr;                        // Set the SLAVE ADDRESS address
        I2c5_Flag = TRUE;
        I2c__Clear(i2c);                             // clear the registers & flags
        if (I2c__ResetBus(I2C5) == FALSE)            // check the port pin status
        {
            I2c5_Ack_Error = I2C_ERROR_NONE;         // if both pins is not in high condition (reset)
            response = FALSE;                        // response is fail
        }
        else
        {
            float32 aux;

            ((volatile GPIO_TYPE *) GPIO_REG[I2C5_PORT_CLOCK])->PODR.BIT.I2C5_PIN_CLOCK = 0;
            ((volatile GPIO_TYPE *) GPIO_REG[I2C5_PORT_CLOCK])->PDR.BIT.I2C5_PIN_CLOCK = 0;          // I2C clock
            ((volatile GPIO_TYPE *) GPIO_REG[I2C5_PORT_CLOCK])->PMR.BIT.I2C5_PIN_CLOCK = TRUE;
            ((volatile GPIO_TYPE *) GPIO_REG[I2C5_PORT_CLOCK])->PCR.BIT.I2C5_PIN_CLOCK = TRUE;

            // Configure I2C5 Clock pin as Open drain - when used in TX mode
            #if (I2C5_CLOCK_PIN <= 3)
                ((volatile ODR_TYPE *) ODR_REG[I2C5_PORT_CLOCK])->ODR0.BYTE |= (1 << (I2C5_CLOCK_PIN * 2));
            #else
                ((volatile ODR_TYPE *) ODR_REG[I2C5_PORT_CLOCK])->ODR1.BYTE |= (1 << ((I2C5_CLOCK_PIN - 4) * 2));
            #endif

            ((volatile GPIO_TYPE *) GPIO_REG[I2C5_PORT_DATA])->PODR.BIT.I2C5_PIN_DATA = 0;          // I2C DATA pin HIGH (INITIAL VALUE)
            ((volatile GPIO_TYPE *) GPIO_REG[I2C5_PORT_DATA])->PDR.BIT.I2C5_PIN_DATA = 0;           // I2C DATA  PIN CONFIGURE AS INPUT
            ((volatile GPIO_TYPE *) GPIO_REG[I2C5_PORT_DATA])->PMR.BIT.I2C5_PIN_DATA = TRUE;        // I2C DATA  PIN AS FEATURE FUNCTION
            ((volatile GPIO_TYPE *) GPIO_REG[I2C5_PORT_DATA])->PCR.BIT.I2C5_PIN_DATA = TRUE;        // ALL INTERNAL PULL UP DISABLED

            // Configure I2C5 Data pin as Open drain - when used in TX mode
            #if (I2C5_DATA_PIN <= 3)
                ((volatile ODR_TYPE *) ODR_REG[I2C5_PORT_DATA])->ODR0.BYTE |= (1 << (I2C5_DATA_PIN * 2));
            #else
                ((volatile ODR_TYPE *) ODR_REG[I2C5_PORT_DATA])->ODR1.BYTE |= (1 << ((I2C5_DATA_PIN - 4) * 2));
            #endif

            IEN(SCI5, TXI5)= 0U;
            IEN(SCI5, TEI5)= 0U;

            /* Enable RXI interrupt */
            IEN(SCI5, RXI5)= 0U;

            MPC.PWPR.BIT.B0WI = 0;
            MPC.PWPR.BIT.PFSWE = TRUE;

            MPC.I2C5_MPC_CLOCK.BIT.PSEL = I2C5_VALUE_MPC_CLOCK;     // CLOCK  P1-2  = 0xFF
            MPC.I2C5_MPC_DATA.BIT.PSEL = I2C5_VALUE_MPC_DATA;       // DATA   P1-3  = 0xFF

            MPC.PWPR.BIT.PFSWE = 0;
            MPC.PWPR.BIT.B0WI = TRUE;
            SCI5.SCR.BIT.TIE = FALSE;               // TXI interrupt is disabled
            SCI5.SCR.BIT.RIE = FALSE;               // RXI and ERI interrupt are disabled
            SCI5.SCR.BIT.TE = FALSE;                // Serial transmission disabled
            SCI5.SCR.BIT.RE = FALSE;                // Serial reception disabled
            SCI5.SCR.BIT.TEIE = FALSE;              // TEI interrupt request is disabled
            SCI5.SCR.BIT.CKE = 0x00;                // on-chip baud rate generator
            SCI5.SCR.BIT.MPIE = FALSE;              // Normal operation
            SCI5.SEMR.BIT.ABCS = 0;                 // 16 base clock cycles for 1-bit period
            SCI5.SEMR.BIT.NFEN = TRUE;              // Enables noise cancellation for the RXDn
            SCI5.SIMR3.BYTE = SIMR3_HIGH_IMPEDENCE_ONLY;             // SSDA, SSCL place as High Impedance
            SCI5.SCMR.BIT.SDIR = TRUE;              // transfer with LSB-first
            SCI5.SCMR.BIT.SMIF = FALSE;             // serial communications interface mode
            SCI5.SCMR.BIT.SINV = FALSE;             // no bit inversion
            aux = ((float32) Micro__GetClock()->PCLKB_Frequency / (float32) (64 * 0.5 * I2C_CONFIG[speed]));
            aux--;
            SCI5.BRR = (uint8) (aux + 0.5);
            SCI5.SEMR.BIT.NFEN = 0;
            SCI5.SNFR.BIT.NFCS = 0;
            SCI5.SMR.BIT.CM = TRUE;                     // synchronous mode
            SCI5.SIMR1.BIT.IICM = TRUE;                 // Simple I2C mode
            SCI5.SIMR1.BIT.IICDL = I2C5_SDA_OUTPUT_DELAY_CYCLES;
            SCI5.SIMR2.BIT.IICINTM = TRUE;              // Reception transmit Interrupt
            SCI5.SIMR2.BIT.IICCSC = TRUE;               // Syncronization with the clock signal
            SCI5.SIMR2.BIT.IICACKT = TRUE;              // ACK transmition
            IEN(SCI5, TXI5)= TRUE;
            IPR(SCI5, TXI5)= I2C5_INTERRUPT_PRIORITY;       //lowest priority
            IEN(SCI5, RXI5)= TRUE;
            IPR(SCI5, RXI5)= I2C5_INTERRUPT_PRIORITY;       //lowest priority
            IEN(SCI5, TEI5)= TRUE;
            IPR(SCI5, TEI5)= I2C5_INTERRUPT_PRIORITY;       //lowest priority
            IR(SCI5,RXI5)= 0x0; /* Clear SCI5 RXI0 interrupt flag */
            SCI5.SCR.BYTE = 0xF4;                           // TIE,RIE,TE,RE=1 , MPIE=0,TEIE=0,CKE=0
            response = TRUE;
        }
    }
#endif
#if(I2C6_FEATURE==ENABLED)
    if (i2c == I2C6)
    {
        SYSTEM.PRCR.WORD = ENABLE_PRC1_BIT;
        MSTP_SCI6 = 0;                              // I2C MODEL CLOCK ENABLED
        SYSTEM.PRCR.WORD = DISABLE_PRC1_BIT;
        I2c6_Addr = i2c_addr;                        // Set the SLAVE ADDRESS address
        I2c6_Flag = TRUE;
        I2c__Clear(i2c);                             // clear the registers & flags
        if (I2c__ResetBus(I2C6) == FALSE)            // check the port pin status
        {
            I2c6_Ack_Error = I2C_ERROR_NONE;         // if both pins is not in high condition (reset)
            response = FALSE;                        // response is fail
        }
        else
        {
            float32 aux;

            ((volatile GPIO_TYPE *) GPIO_REG[I2C6_PORT_CLOCK])->PODR.BIT.I2C6_PIN_CLOCK = 0;
            ((volatile GPIO_TYPE *) GPIO_REG[I2C6_PORT_CLOCK])->PDR.BIT.I2C6_PIN_CLOCK = 0;          // I2C clock
            ((volatile GPIO_TYPE *) GPIO_REG[I2C6_PORT_CLOCK])->PMR.BIT.I2C6_PIN_CLOCK = TRUE;
            ((volatile GPIO_TYPE *) GPIO_REG[I2C6_PORT_CLOCK])->PCR.BIT.I2C6_PIN_CLOCK = TRUE;

            // Configure I2C6 Clock pin as Open drain - when used in TX mode
            #if (I2C6_CLOCK_PIN <= 3)
                ((volatile ODR_TYPE *) ODR_REG[I2C6_PORT_CLOCK])->ODR0.BYTE |= (1 << (I2C6_CLOCK_PIN * 2));
            #else
                ((volatile ODR_TYPE *) ODR_REG[I2C6_PORT_CLOCK])->ODR1.BYTE |= (1 << ((I2C6_CLOCK_PIN - 4) * 2));
            #endif

            ((volatile GPIO_TYPE *) GPIO_REG[I2C6_PORT_DATA])->PODR.BIT.I2C6_PIN_DATA = 0;          // I2C DATA pin HIGH (INITIAL VALUE)
            ((volatile GPIO_TYPE *) GPIO_REG[I2C6_PORT_DATA])->PDR.BIT.I2C6_PIN_DATA = 0;           // I2C DATA  PIN CONFIGURE AS INPUT
            ((volatile GPIO_TYPE *) GPIO_REG[I2C6_PORT_DATA])->PMR.BIT.I2C6_PIN_DATA = TRUE;        // I2C DATA  PIN AS FEATURE FUNCTION
            ((volatile GPIO_TYPE *) GPIO_REG[I2C6_PORT_DATA])->PCR.BIT.I2C6_PIN_DATA = TRUE;        // ALL INTERNAL PULL UP DISABLED

            // Configure I2C6 Data pin as Open drain - when used in TX mode
            #if (I2C6_DATA_PIN <= 3)
                ((volatile ODR_TYPE *) ODR_REG[I2C6_PORT_DATA])->ODR0.BYTE |= (1 << (I2C6_DATA_PIN * 2));
            #else
                ((volatile ODR_TYPE *) ODR_REG[I2C6_PORT_DATA])->ODR1.BYTE |= (1 << ((I2C6_DATA_PIN - 4) * 2));
            #endif

            IEN(SCI6, TXI6)= 0U;
            IEN(SCI6, TEI6)= 0U;

            /* Enable RXI interrupt */
            IEN(SCI6, RXI6)= 0U;

            MPC.PWPR.BIT.B0WI = 0;
            MPC.PWPR.BIT.PFSWE = TRUE;

            MPC.I2C6_MPC_CLOCK.BIT.PSEL = I2C6_VALUE_MPC_CLOCK;     // CLOCK  P1-2  = 0xFF
            MPC.I2C6_MPC_DATA.BIT.PSEL = I2C6_VALUE_MPC_DATA;       // DATA   P1-3  = 0xFF

            MPC.PWPR.BIT.PFSWE = 0;
            MPC.PWPR.BIT.B0WI = TRUE;
            SCI6.SCR.BIT.TIE = FALSE;               // TXI interrupt is disabled
            SCI6.SCR.BIT.RIE = FALSE;               // RXI and ERI interrupt are disabled
            SCI6.SCR.BIT.TE = FALSE;                // Serial transmission disabled
            SCI6.SCR.BIT.RE = FALSE;                // Serial reception disabled
            SCI6.SCR.BIT.TEIE = FALSE;              // TEI interrupt request is disabled
            SCI6.SCR.BIT.CKE = 0x00;                // on-chip baud rate generator
            SCI6.SCR.BIT.MPIE = FALSE;              // Normal operation
            SCI6.SEMR.BIT.ABCS = 0;                 // 16 base clock cycles for 1-bit period
            SCI6.SEMR.BIT.NFEN = TRUE;              // Enables noise cancellation for the RXDn
            SCI6.SIMR3.BYTE = SIMR3_HIGH_IMPEDENCE_ONLY;             // SSDA, SSCL place as High Impedance
            SCI6.SCMR.BIT.SDIR = TRUE;              // transfer with LSB-first
            SCI6.SCMR.BIT.SMIF = FALSE;             // serial communications interface mode
            SCI6.SCMR.BIT.SINV = FALSE;             // no bit inversion
            aux = ((float32) Micro__GetClock()->PCLKB_Frequency / (float32) (64 * 0.5 * I2C_CONFIG[speed]));
            aux--;
            SCI6.BRR = (uint8) (aux + 0.5);
            SCI6.SEMR.BIT.NFEN = 0;
            SCI6.SNFR.BIT.NFCS = 0;
            SCI6.SMR.BIT.CM = TRUE;                     // synchronous mode
            SCI6.SIMR1.BIT.IICM = TRUE;                 // Simple I2C mode
            SCI6.SIMR1.BIT.IICDL = I2C6_SDA_OUTPUT_DELAY_CYCLES;                   // No output delay
            SCI6.SIMR2.BIT.IICINTM = TRUE;              // Reception transmit Interrupt
            SCI6.SIMR2.BIT.IICCSC = TRUE;               // Syncronization with the clock signal
            SCI6.SIMR2.BIT.IICACKT = TRUE;              // ACK transmition
            IEN(SCI6, TXI6)= TRUE;
            IPR(SCI6, TXI6)= I2C6_INTERRUPT_PRIORITY;       //lowest priority
            IEN(SCI6, RXI6)= TRUE;
            IPR(SCI6, RXI6)= I2C6_INTERRUPT_PRIORITY;       //lowest priority
            IEN(SCI6, TEI6)= TRUE;
            IPR(SCI6, TEI6)= I2C6_INTERRUPT_PRIORITY;       //lowest priority
            IR(SCI6,RXI6)= 0x0;                             /* Clear SCI6 RXI0 interrupt flag */
            SCI6.SCR.BYTE = 0xF4;                           // TIE,RIE,TE,RE=1 , MPIE=0,TEIE=0,CKE=0
            response = TRUE;
        }
    }
#endif

    return (response);
}

//--------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    It checks if I2C bus is released or not if not then it resets I2C bus.
 *    @details  This method checks for bus status whether it is released or not.
 *              If bus is not released then it resets the I2c bus.
 *    @param    i2c  : Defines the specific I2c device.PLMokn999
 *    @return uint8 result
 *      @retval TRUE (1) means I2c bus is released (i.e. I2c bus is reset)
 *      @retval FALSE (0) means I2c bus is not released (i.e. I2c bus is not  reset)
 */
BOOL_TYPE I2c__ResetBus(I2C_ENUM_TYPE i2c )
{
    BOOL_TYPE response;
    uint8 count;
    uint8 aux;

    response = FALSE;

    I2c__Disable(i2c);

#if(I2C0_FEATURE==ENABLED)
    if (i2c == I2C0)
    {
        ((volatile GPIO_TYPE *) GPIO_REG[I2C0_PORT_CLOCK])->PODR.BIT.I2C0_PIN_CLOCK = 0;
        ((volatile GPIO_TYPE *) GPIO_REG[I2C0_PORT_CLOCK])->PDR.BIT.I2C0_PIN_CLOCK = 0;             // I2C clock
        ((volatile GPIO_TYPE *) GPIO_REG[I2C0_PORT_CLOCK])->PMR.BIT.I2C0_PIN_CLOCK = TRUE;
        ((volatile GPIO_TYPE *) GPIO_REG[I2C0_PORT_CLOCK])->PCR.BIT.I2C0_PIN_CLOCK = TRUE;

        // Configure I2C0 Clock pin as Open drain - when used in TX mode
        #if (I2C0_CLOCK_PIN <= 3)
            ((volatile ODR_TYPE *) ODR_REG[I2C0_PORT_CLOCK])->ODR0.BYTE |= (1 << (I2C0_CLOCK_PIN * 2));
        #else
            ((volatile ODR_TYPE *) ODR_REG[I2C0_PORT_CLOCK])->ODR1.BYTE |= (1 << ((I2C0_CLOCK_PIN - 4) * 2));
        #endif


        ((volatile GPIO_TYPE *) GPIO_REG[I2C0_PORT_DATA])->PODR.BIT.I2C0_PIN_DATA = 0;  // I2C DATA pin HIGH (INITIAL VALUE)
        ((volatile GPIO_TYPE *) GPIO_REG[I2C0_PORT_DATA])->PDR.BIT.I2C0_PIN_DATA = 0;   // I2C DATA  PIN CONFIGURE AS INPUT
        ((volatile GPIO_TYPE *) GPIO_REG[I2C0_PORT_DATA])->PMR.BIT.I2C0_PIN_DATA = TRUE; // I2C DATA  PIN AS PERIPHERAL FUNCTION
        ((volatile GPIO_TYPE *) GPIO_REG[I2C0_PORT_DATA])->PCR.BIT.I2C0_PIN_DATA = TRUE;    // ALL INTERNAL PULL UP DISABLED

        // Configure I2C0 Data pin as Open drain - when used in TX mode
        #if (I2C0_DATA_PIN <= 3)
            ((volatile ODR_TYPE *) ODR_REG[I2C0_PORT_DATA])->ODR0.BYTE |= (1 << (I2C0_DATA_PIN * 2));
        #else
            ((volatile ODR_TYPE *) ODR_REG[I2C0_PORT_DATA])->ODR1.BYTE |= (1 << ((I2C0_DATA_PIN - 4) * 2));
        #endif

        if (Gpio__PinRead(I2C0_PORT_CLOCK, I2C0_CLOCK_PIN) == 0)
        {
            // nothing to do the slave is holding the clock line down
            response = FALSE;
        }
        else
        {
            aux = Gpio__PinRead(I2C0_PORT_DATA, I2C0_DATA_PIN);
            Gpio__PinWrite(I2C0_PORT_CLOCK, I2C0_CLOCK_PIN, TRUE);
            Gpio__PinConfig(I2C0_PORT_CLOCK, I2C0_CLOCK_PIN, OUTPUT_OPEN_DRAIN);
            aux = Gpio__PinRead(I2C0_PORT_DATA, I2C0_DATA_PIN);
            count = 0;
            while ((aux == FALSE) && (count < 10))
            {
                Gpio__PinWrite(I2C0_PORT_CLOCK, I2C0_CLOCK_PIN, FALSE);
                Micro__DelayNumNops(10);
                Gpio__PinWrite(I2C0_PORT_CLOCK, I2C0_CLOCK_PIN, TRUE);
                Micro__DelayNumNops(10);
                aux = Gpio__PinRead(I2C0_PORT_DATA, I2C0_DATA_PIN);
                count++;
            }
            response = (BOOL_TYPE) aux;
        }
        }
#endif
#if(I2C1_FEATURE==ENABLED)
    if (i2c == I2C1)
    {
        ((volatile GPIO_TYPE *) GPIO_REG[I2C1_PORT_CLOCK])->PODR.BIT.I2C1_PIN_CLOCK = 0;
        ((volatile GPIO_TYPE *) GPIO_REG[I2C1_PORT_CLOCK])->PDR.BIT.I2C1_PIN_CLOCK = 0;          // I2C clock
        ((volatile GPIO_TYPE *) GPIO_REG[I2C1_PORT_CLOCK])->PMR.BIT.I2C1_PIN_CLOCK = TRUE;
        ((volatile GPIO_TYPE *) GPIO_REG[I2C1_PORT_CLOCK])->PCR.BIT.I2C1_PIN_CLOCK = TRUE;

        // Configure I2C1 Clock pin as Open drain - when used in TX mode
        #if (I2C1_CLOCK_PIN <= 3)
            ((volatile ODR_TYPE *) ODR_REG[I2C1_PORT_CLOCK])->ODR0.BYTE |= (1 << (I2C1_CLOCK_PIN * 2));
        #else
            ((volatile ODR_TYPE *) ODR_REG[I2C1_PORT_CLOCK])->ODR1.BYTE |= (1 << ((I2C1_CLOCK_PIN - 4) * 2));
        #endif

        ((volatile GPIO_TYPE *) GPIO_REG[I2C1_PORT_DATA])->PODR.BIT.I2C1_PIN_DATA = 0;      // I2C DATA pin HIGH (INITIAL VALUE)
        ((volatile GPIO_TYPE *) GPIO_REG[I2C1_PORT_DATA])->PDR.BIT.I2C1_PIN_DATA = 0;       // I2C DATA  PIN CONFIGURE AS INPUT
        ((volatile GPIO_TYPE *) GPIO_REG[I2C1_PORT_DATA])->PMR.BIT.I2C1_PIN_DATA = TRUE;    // I2C DATA  PIN AS FEATURE FUNCTION
        ((volatile GPIO_TYPE *) GPIO_REG[I2C1_PORT_DATA])->PCR.BIT.I2C1_PIN_DATA = TRUE;    // ALL INTERNAL PULL UP DISABLED

        // Configure I2C1 Data pin as Open drain - when used in TX mode
        #if (I2C1_DATA_PIN <= 3)
            ((volatile ODR_TYPE *) ODR_REG[I2C1_PORT_DATA])->ODR0.BYTE |= (1 << (I2C1_DATA_PIN * 2));
        #else
            ((volatile ODR_TYPE *) ODR_REG[I2C1_PORT_DATA])->ODR1.BYTE |= (1 << ((I2C1_DATA_PIN - 4) * 2));
        #endif


        // Below steps helps in resetting the I2c channel if the bus is in stuck condition
        SCI1.SCR.BYTE &= 0xCF;              // TE and RE bits disabled
        SCI1.SIMR3.BYTE = SIMR3_HIGH_IMPEDENCE_ONLY;            //SIMR3 register to 0xF0h to release the bus
        SCI1.SSR.BIT.RDRF = 0;
        SCI1.SCR.BYTE |= 0x30;              // TE and RE bits enabled

        if (Gpio__PinRead(I2C1_PORT_CLOCK, I2C1_CLOCK_PIN) == 0)
        {
            // nothing to do the slave is holding the clock line down
            response = FALSE;
        }
        else
        {
            aux = Gpio__PinRead(I2C1_PORT_DATA, I2C1_DATA_PIN);
            Gpio__PinWrite(I2C1_PORT_CLOCK, I2C1_CLOCK_PIN, TRUE);
            Gpio__PinConfig(I2C1_PORT_CLOCK, I2C1_CLOCK_PIN, OUTPUT_OPEN_DRAIN);
            aux = Gpio__PinRead(I2C1_PORT_DATA, I2C1_DATA_PIN);
            count = 0;
            while ((aux == FALSE) && (count < 10))
            {
                Gpio__PinWrite(I2C1_PORT_CLOCK, I2C1_CLOCK_PIN, FALSE);
                Micro__DelayNumNops(10);
                Gpio__PinWrite(I2C1_PORT_CLOCK, I2C1_CLOCK_PIN, TRUE);
                Micro__DelayNumNops(10);
                aux = Gpio__PinRead(I2C1_PORT_DATA, I2C1_DATA_PIN);
                count++;
            }
            response = (BOOL_TYPE) aux;
        }
    }
#endif
#if(I2C5_FEATURE==ENABLED)
    if (i2c == I2C5)
    {
        ((volatile GPIO_TYPE *) GPIO_REG[I2C5_PORT_CLOCK])->PODR.BIT.I2C5_PIN_CLOCK = 0;
        ((volatile GPIO_TYPE *) GPIO_REG[I2C5_PORT_CLOCK])->PDR.BIT.I2C5_PIN_CLOCK = 0;          // I2C clock
        ((volatile GPIO_TYPE *) GPIO_REG[I2C5_PORT_CLOCK])->PMR.BIT.I2C5_PIN_CLOCK = TRUE;
        ((volatile GPIO_TYPE *) GPIO_REG[I2C5_PORT_CLOCK])->PCR.BIT.I2C5_PIN_CLOCK = TRUE;

        // Configure I2C5 Clock pin as Open drain - when used in TX mode
        #if (I2C5_CLOCK_PIN <= 3)
            ((volatile ODR_TYPE *) ODR_REG[I2C5_PORT_CLOCK])->ODR0.BYTE |= (1 << (I2C5_CLOCK_PIN * 2));
        #else
            ((volatile ODR_TYPE *) ODR_REG[I2C5_PORT_CLOCK])->ODR1.BYTE |= (1 << ((I2C5_CLOCK_PIN - 4) * 2));
        #endif

        ((volatile GPIO_TYPE *) GPIO_REG[I2C5_PORT_DATA])->PODR.BIT.I2C5_PIN_DATA = 0; // I2C DATA pin HIGH (INITIAL VALUE)
        ((volatile GPIO_TYPE *) GPIO_REG[I2C5_PORT_DATA])->PDR.BIT.I2C5_PIN_DATA = 0; // I2C DATA  PIN CONFIGURE AS INPUT
        ((volatile GPIO_TYPE *) GPIO_REG[I2C5_PORT_DATA])->PMR.BIT.I2C5_PIN_DATA = TRUE; // I2C DATA  PIN AS FEATURE FUNCTION
        ((volatile GPIO_TYPE *) GPIO_REG[I2C5_PORT_DATA])->PCR.BIT.I2C5_PIN_DATA = TRUE;   // ALL INTERNAL PULL UP DISABLED

        // Configure I2C5 Data pin as Open drain - when used in TX mode
        #if (I2C5_DATA_PIN <= 3)
            ((volatile ODR_TYPE *) ODR_REG[I2C5_PORT_DATA])->ODR0.BYTE |= (1 << (I2C5_DATA_PIN * 2));
        #else
            ((volatile ODR_TYPE *) ODR_REG[I2C5_PORT_DATA])->ODR1.BYTE |= (1 << ((I2C5_DATA_PIN - 4) * 2));
        #endif

        // Below steps helps in resetting the I2c channel if the bus is in stuck condition
        SCI5.SCR.BYTE &= 0xCF;              // TE and RE bits disabled
        SCI5.SIMR3.BYTE = SIMR3_HIGH_IMPEDENCE_ONLY;            //SIMR3 register to 0xF0h to release the bus
        SCI5.SSR.BIT.RDRF = 0;
        SCI5.SCR.BYTE |= 0x30;              // TE and RE bits enabled

        if (Gpio__PinRead(I2C5_PORT_CLOCK, I2C5_CLOCK_PIN) == 0)
        {
            // nothing to do the slave is holding the clock line down
            response = FALSE;
        }
        else
        {
            aux = Gpio__PinRead(I2C5_PORT_DATA, I2C5_DATA_PIN);
            Gpio__PinWrite(I2C5_PORT_CLOCK, I2C5_CLOCK_PIN, TRUE);
            Gpio__PinConfig(I2C5_PORT_CLOCK, I2C5_CLOCK_PIN, OUTPUT_OPEN_DRAIN);
            aux = Gpio__PinRead(I2C5_PORT_DATA, I2C5_DATA_PIN);
            count = 0;
            while ((aux == FALSE) && (count < 10))
            {
                Gpio__PinWrite(I2C5_PORT_CLOCK, I2C5_CLOCK_PIN, FALSE);
                Micro__DelayNumNops(10);
                Gpio__PinWrite(I2C5_PORT_CLOCK, I2C5_CLOCK_PIN, TRUE);
                Micro__DelayNumNops(10);
                aux = Gpio__PinRead(I2C5_PORT_DATA, I2C5_DATA_PIN);
                count++;
            }
            response = (BOOL_TYPE) aux;
        }
    }
#endif
#if(I2C6_FEATURE==ENABLED)
    if (i2c == I2C6)
    {
        ((volatile GPIO_TYPE *) GPIO_REG[I2C6_PORT_CLOCK])->PODR.BIT.I2C6_PIN_CLOCK = 0;
        ((volatile GPIO_TYPE *) GPIO_REG[I2C6_PORT_CLOCK])->PDR.BIT.I2C6_PIN_CLOCK = 0;          // I2C clock
        ((volatile GPIO_TYPE *) GPIO_REG[I2C6_PORT_CLOCK])->PMR.BIT.I2C6_PIN_CLOCK = TRUE;
        ((volatile GPIO_TYPE *) GPIO_REG[I2C6_PORT_CLOCK])->PCR.BIT.I2C6_PIN_CLOCK = TRUE;

        // Configure I2C6 Clock pin as Open drain - when used in TX mode
        #if (I2C6_CLOCK_PIN <= 3)
            ((volatile ODR_TYPE *) ODR_REG[I2C6_PORT_CLOCK])->ODR0.BYTE |= (1 << (I2C6_CLOCK_PIN * 2));
        #else
            ((volatile ODR_TYPE *) ODR_REG[I2C6_PORT_CLOCK])->ODR1.BYTE |= (1 << ((I2C6_CLOCK_PIN - 4) * 2));
        #endif

        ((volatile GPIO_TYPE *) GPIO_REG[I2C6_PORT_DATA])->PODR.BIT.I2C6_PIN_DATA = 0; // I2C DATA pin HIGH (INITIAL VALUE)
        ((volatile GPIO_TYPE *) GPIO_REG[I2C6_PORT_DATA])->PDR.BIT.I2C6_PIN_DATA = 0; // I2C DATA  PIN CONFIGURE AS INPUT
        ((volatile GPIO_TYPE *) GPIO_REG[I2C6_PORT_DATA])->PMR.BIT.I2C6_PIN_DATA = TRUE; // I2C DATA  PIN AS FEATURE FUNCTION
        ((volatile GPIO_TYPE *) GPIO_REG[I2C6_PORT_DATA])->PCR.BIT.I2C6_PIN_DATA = TRUE;   // ALL INTERNAL PULL UP DISABLED

        // Configure I2C6 Data pin as Open drain - when used in TX mode
        #if (I2C6_DATA_PIN <= 3)
            ((volatile ODR_TYPE *) ODR_REG[I2C6_PORT_DATA])->ODR0.BYTE |= (1 << (I2C6_DATA_PIN * 2));
        #else
            ((volatile ODR_TYPE *) ODR_REG[I2C6_PORT_DATA])->ODR1.BYTE |= (1 << ((I2C6_DATA_PIN - 4) * 2));
        #endif

        // Below steps helps in resetting the I2c channel if the bus is in stuck condition
        SCI6.SCR.BYTE &= 0xCF;              // TE and RE bits disabled
        SCI6.SIMR3.BYTE = SIMR3_HIGH_IMPEDENCE_ONLY;            //SIMR3 register to 0xF0h to release the bus
        SCI6.SSR.BIT.RDRF = 0;
        SCI6.SCR.BYTE |= 0x30;              // TE and RE bits enabled

        if (Gpio__PinRead(I2C6_PORT_CLOCK, I2C6_CLOCK_PIN) == 0)
        {
            // nothing to do the slave is holding the clock line down
            response = FALSE;
        }
        else
        {
            aux = Gpio__PinRead(I2C6_PORT_DATA, I2C6_DATA_PIN);
            Gpio__PinWrite(I2C6_PORT_CLOCK, I2C6_CLOCK_PIN, TRUE);
            Gpio__PinConfig(I2C6_PORT_CLOCK, I2C6_CLOCK_PIN, OUTPUT_OPEN_DRAIN);
            aux = Gpio__PinRead(I2C6_PORT_DATA, I2C6_DATA_PIN);
            count = 0;
            while ((aux == FALSE) && (count < 10))
            {
                Gpio__PinWrite(I2C6_PORT_CLOCK, I2C6_CLOCK_PIN, FALSE);
                Micro__DelayNumNops(10);
                Gpio__PinWrite(I2C6_PORT_CLOCK, I2C6_CLOCK_PIN, TRUE);
                Micro__DelayNumNops(10);
                aux = Gpio__PinRead(I2C6_PORT_DATA, I2C6_DATA_PIN);
                count++;
            }
            response = (BOOL_TYPE) aux;
        }
    }
#endif
    return (response);
}

//---------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief   It clear a specific I2c data and state machines
 *    @details This method is used to clear I2C data & I2C state machines
 *    @param    i2c  : Defines the specific I2c device.
 */
void I2c__Clear(I2C_ENUM_TYPE i2c )
{
#if(I2C0_FEATURE==ENABLED)
    if (i2c == I2C0)
    {
        I2c0_Busy = I2C_STATE_IDLE;
        I2c0_Action = I2C_MODE_NONE;
        I2c0_Ack_Error = I2C_ERROR_NONE;
        I2c0_Tx_Pointer = 0;
        I2c0_Rx_Pointer = 0;
        I2c0_Size_Read  = 0;
        I2c0_Size_Write = 0;
        I2c0_Recv_State = I2C_RECEIVES_IDLE;
    }
#endif
#if(I2C1_FEATURE==ENABLED)
    if (i2c == I2C1)
    {
        I2c1_Busy = I2C_STATE_IDLE;
        I2c1_Action = I2C_MODE_NONE;
        I2c1_Ack_Error = I2C_ERROR_NONE;
        I2c1_Tx_Pointer = 0;
        I2c1_Rx_Pointer = 0;
        I2c1_Completion_Flag = FALSE;
        I2c1_Size_Read = 0;
        I2c1_Size_Write = 0;
        memset(&I2c1_Buffer_Out, 0, sizeof(I2c1_Buffer_Out));
        memset(&I2c1_Buffer_In, 0, sizeof(I2c1_Buffer_In));
    }
#endif
#if(I2C5_FEATURE==ENABLED)
    if (i2c == I2C5)
    {
        I2c5_Busy = I2C_STATE_IDLE;
        I2c5_Action = I2C_MODE_NONE;
        I2c5_Ack_Error = I2C_ERROR_NONE;
        I2c5_Tx_Pointer = 0;
        I2c5_Rx_Pointer = 0;
        I2c5_Completion_Flag = FALSE;
        I2c5_Size_Read = 0;
        I2c5_Size_Write = 0;
        memset(&I2c5_Buffer_Out, 0, sizeof(I2c5_Buffer_Out));
        memset(&I2c5_Buffer_In, 0, sizeof(I2c5_Buffer_In));
    }
#endif
#if(I2C6_FEATURE==ENABLED)
    if (i2c == I2C6)
    {
        I2c6_Busy = I2C_STATE_IDLE;
        I2c6_Action = I2C_MODE_NONE;
        I2c6_Ack_Error = I2C_ERROR_NONE;
        I2c6_Tx_Pointer = 0;
        I2c6_Rx_Pointer = 0;
        I2c6_Completion_Flag = FALSE;
        I2c6_Size_Read = 0;
        I2c6_Size_Write = 0;
        memset(&I2c6_Buffer_Out, 0, sizeof(I2c6_Buffer_Out));
        memset(&I2c6_Buffer_In, 0, sizeof(I2c6_Buffer_In));
    }
#endif
}

//--------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    It enables a specific I2c
 *    @param    i2c  : Defines the specific I2c device.
 */
void I2c__Enable(I2C_ENUM_TYPE i2c )
{
#if(I2C0_FEATURE==ENABLED)
    if(i2c == I2C0)
    {
        RIIC0.ICIER.BIT.RIE = TRUE; // RECEIVE INTERRUPT ENABLE
        RIIC0.ICIER.BIT.TIE = TRUE;// TRANSMIT INTERRUPT ENABLE
        RIIC0.ICIER.BIT.STIE = TRUE;
        RIIC0.ICIER.BIT.NAKIE = TRUE;
        RIIC0.ICIER.BIT.TEIE = TRUE;
        RIIC0.ICIER.BIT.ALIE = TRUE;
        RIIC0.ICCR1.BIT.ICE = TRUE;// RIIC FUNCTION ENABLED
    }
#endif
#if(I2C1_FEATURE==ENABLED)
    if (i2c == I2C1)
    {
        SCI1.SCR.BIT.TE = TRUE;                 // Serial transmission enabled
        SCI1.SCR.BIT.RE = TRUE;                 // Serial reception enabled
        SCI1.SCR.BIT.TIE = TRUE;                // Serial transmission interrupt enabled
        SCI1.SCR.BIT.RIE = TRUE;                // Serial reception interrupt enabled
        SCI1.SCR.BIT.TEIE = TRUE;               //Serial transmit idle  interrupt enabled
    }
#endif
#if(I2C5_FEATURE==ENABLED)
    if (i2c == I2C5)
    {
        SCI5.SCR.BIT.TE = TRUE;                 // Serial transmission enabled
        SCI5.SCR.BIT.RE = TRUE;                 // Serial reception enabled
        SCI5.SCR.BIT.TIE = TRUE;                // Serial transmission interrupt enabled
        SCI5.SCR.BIT.RIE = TRUE;                // Serial reception interrupt enabled
        SCI5.SCR.BIT.TEIE = TRUE;               //Serial transmit idle  interrupt enabled
    }
#endif
#if(I2C6_FEATURE==ENABLED)
    if (i2c == I2C6)
    {
        SCI6.SCR.BIT.TE = TRUE;                 // Serial transmission enabled
        SCI6.SCR.BIT.RE = TRUE;                 // Serial reception enabled
        SCI6.SCR.BIT.TIE = TRUE;                // Serial transmission interrupt enabled
        SCI6.SCR.BIT.RIE = TRUE;                // Serial reception interrupt enabled
        SCI6.SCR.BIT.TEIE = TRUE;               //Serial transmit idle  interrupt enabled
    }
#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    It disables a specific I2c.
 *    @param    i2c  : Defines the specific I2c device.
 */
void I2c__Disable(I2C_ENUM_TYPE i2c )
{
#if(I2C0_FEATURE==ENABLED)
    if(i2c == I2C0)
    {
        RIIC0.ICIER.BIT.RIE = 0; // RECEIVE INTERRUPT ENABLE
        RIIC0.ICIER.BIT.TIE = 0;// TRANSMIT INTERRUPT ENABLE
        RIIC0.ICIER.BIT.STIE = 0;
        RIIC0.ICIER.BIT.NAKIE = 0;
        RIIC0.ICIER.BIT.TEIE = 0;
        RIIC0.ICIER.BIT.TMOIE = 0;
        RIIC0.ICIER.BIT.ALIE = 0;
        RIIC0.ICCR1.BIT.ICE = 0;// RIIC FUNCTION ENABLED
    }
#endif
#if(I2C1_FEATURE==ENABLED)
    if (i2c == I2C1)
    {
        SCI1.SCR.BIT.TE = FALSE;                 // Serial transmission disabled
        SCI1.SCR.BIT.RE = FALSE;                 // Serial reception disabled
        SCI1.SCR.BIT.TIE = FALSE;                // Serial transmission interrupt disabled
        SCI1.SCR.BIT.RIE = FALSE;                // Serial reception interrupt disabled
        SCI1.SCR.BIT.TEIE = FALSE;               // Serial transmit idle  interrupt disabled
    }
#endif
#if(I2C5_FEATURE==ENABLED)
    if (i2c == I2C5)
    {
        SCI5.SCR.BIT.TE = FALSE;                 // Serial transmission disabled
        SCI5.SCR.BIT.RE = FALSE;                 // Serial reception disabled
        SCI5.SCR.BIT.TIE = FALSE;                // Serial transmission interrupt disabled
        SCI5.SCR.BIT.RIE = FALSE;                // Serial reception interrupt disabled
        SCI5.SCR.BIT.TEIE = FALSE;               // Serial transmit idle  interrupt disabled
    }
#endif
#if(I2C6_FEATURE==ENABLED)
    if (i2c == I2C6)
    {
        SCI6.SCR.BIT.TE = FALSE;                 // Serial transmission disabled
        SCI6.SCR.BIT.RE = FALSE;                 // Serial reception disabled
        SCI6.SCR.BIT.TIE = FALSE;                // Serial transmission interrupt disabled
        SCI6.SCR.BIT.RIE = FALSE;                // Serial reception interrupt disabled
        SCI6.SCR.BIT.TEIE = FALSE;               // Serial transmit idle  interrupt disabled
    }
#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief   It peforms I2c write operation
 *    @details This method is used to perform write operation with device connected to I2C bus.
 *    @param    i2c  : Defines the specific I2c device.
 *    @param    internal_address : first byte to be send in the data frame
 *    @param    buf  : It's a point to the buffer which contains the data to be write
 *    @param    size : It defined the amount of bytes should be write.
 *    @return   uint8
 *      @retval TRUE(1) means success (The I2c Service accepts the request)
 *      @retval FALSE(0) means fail (The I2c Service refuses the request : It's busy)
 */
BOOL_TYPE I2c__Write(I2C_ENUM_TYPE i2c ,uint8 internal_address ,uint8 * buf ,uint16 size )
{
    BOOL_TYPE response = FALSE;

#if(I2C0_FEATURE==ENABLED)
    if(i2c == I2C0)
    {
        if (I2c0_Busy == I2C_STATE_IDLE)
        {
            if (size <= I2C0_BUFFER_OUT_SIZE)
            {
                I2c0_Buffer_Out[0] = internal_address;
                memcpy(&I2c0_Buffer_Out[1], buf, size);
                response = I2c__WriteThenRead(i2c, I2c0_Buffer_Out, size + 1, 0);
            }
        }
    }
#endif
#if(I2C1_FEATURE==ENABLED)
    if (i2c == I2C1)
    {
        if (I2c1_Busy == I2C_STATE_IDLE)
        {
            if (size <= I2C1_BUFFER_OUT_SIZE)
            {
                I2c1_Buffer_Out[0] = internal_address;
                memcpy(&I2c1_Buffer_Out[1], buf, size);
                response = I2c__WriteThenRead(i2c, I2c1_Buffer_Out, size + 1, 0);
            }
        }
    }
#endif
#if(I2C5_FEATURE==ENABLED)
    if (i2c == I2C5)
    {
        if (I2c5_Busy == I2C_STATE_IDLE)
        {
            if (size <= I2C5_BUFFER_OUT_SIZE)
            {
                I2c5_Buffer_Out[0] = internal_address;
                memcpy(&I2c5_Buffer_Out[1], buf, size);
                response = I2c__WriteThenRead(i2c, I2c5_Buffer_Out, size + 1, 0);
            }
        }
    }
#endif
#if(I2C6_FEATURE==ENABLED)
    if (i2c == I2C6)
    {
        if (I2c6_Busy == I2C_STATE_IDLE)
        {
            if (size <= I2C6_BUFFER_OUT_SIZE)
            {
                I2c6_Buffer_Out[0] = internal_address;
                memcpy(&I2c6_Buffer_Out[1], buf, size);
                response = I2c__WriteThenRead(i2c, I2c6_Buffer_Out, size + 1, 0);
            }
        }
    }
#endif

return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    It is used to write on I2c bus in blocking way
 *    @details  This method keeps on checking IIC state and depending on I2c state it keeps on
 *              writing on I2c bus
 *    @param    i2c              : Defines the specific I2c device.
 *    @param    internal_address : first byte to be send in the data frame
 *    @param    buf              : It points to the buffer which contains the data to be written
 *    @param    size             : It defines the amount of bytes should be written
 *    @return uint8
 *      @retval TRUE(1) means success (The I2c Service accepts the request)
 *      @retval FALSE(0) means fail (The I2c Service refuses the request : It's busy)
 */
BOOL_TYPE I2c__BlockingWrite(I2C_ENUM_TYPE i2c ,uint8 internal_address ,uint8 * buf ,uint16 size )
{
    uint8 wait_end;
    BOOL_TYPE response;
    response = I2c__Write(i2c, internal_address, buf, size);
    if (response == TRUE)
    {
        wait_end = TRUE;
        while (wait_end == TRUE)
        {
            if (I2c__GetStatus(i2c, I2C_STATUS_ERROR) == I2C_ERROR_ACK)
            {
                response = FALSE;
                wait_end = FALSE;
            }

            if (I2c__GetStatus(i2c, I2C_STATUS_STATE) == I2C_STATE_IDLE)
            {
                response = TRUE;
                wait_end = FALSE;
            }

        }
    }
    return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    It is used to perform I2c read operation
 *    @details  This method is used to perform I2c read operation
 *    @param    i2c  : Defines the specific I2c device.
 *    @param    buf  : It is a pointer to Buffer where data to be read is stored
 *    @param    size : It defines the amount of bytes to be read
 *    @return   uint8
 *      @retval TRUE(1) means I2c read operation is executed successfully
 *      @retval FALSE(0) means I2c read operation is not executed successfully
 */
BOOL_TYPE I2c__Read(I2C_ENUM_TYPE i2c ,uint8 * buf ,uint16 size )
{
    BOOL_TYPE response = FALSE;

#if(I2C0_FEATURE==ENABLED)
    if(i2c == I2C0)
    {
        if (I2c0_Busy == I2C_STATE_IDLE)
        {
            if ((size > 0) && (size <= I2C0_BUFFER_IN_SIZE))
            {
                memcpy(buf, I2c0_Buffer_In, size);
                I2c0_Size_Read = 0;
                I2c0_Rx_Pointer = 0;
                response = TRUE;

                }
            }
        }
#endif
#if(I2C1_FEATURE==ENABLED)
    if (i2c == I2C1)
    {
        if (I2c1_Busy == I2C_STATE_IDLE)
        {
            if ((size > 0) && (size <= I2C1_BUFFER_IN_SIZE))
            {
                memcpy(buf, I2c1_Buffer_In, size);
                I2c1_Size_Read = 0;
                I2c1_Rx_Pointer = 0;
                response = TRUE;
            }
        }
    }
#endif
#if(I2C5_FEATURE==ENABLED)
    if (i2c == I2C5)
    {
        if (I2c5_Busy == I2C_STATE_IDLE)
        {
            if ((size > 0) && (size <= I2C5_BUFFER_IN_SIZE))
            {
                memcpy(buf, I2c5_Buffer_In, size);
                I2c5_Size_Read = 0;
                I2c5_Rx_Pointer = 0;
                response = TRUE;

            }
        }
    }
#endif
#if(I2C6_FEATURE==ENABLED)
    if (i2c == I2C6)
    {
        if (I2c6_Busy == I2C_STATE_IDLE)
        {
            if ((size > 0) && (size <= I2C6_BUFFER_IN_SIZE))
            {
                memcpy(buf, I2c6_Buffer_In, size);
                I2c6_Size_Read = 0;
                I2c6_Rx_Pointer = 0;
                response = TRUE;

            }
        }
    }
#endif
    return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    It request for I2c read operation.
 *    @details  This method is used to request I2c read operation
 *    @param    i2c  : Defines the specific I2c device.
 *    @param    size : It defines the amount of bytes will be read
 *    @return   uint8
 *      @retval   TRUE(1) means requested operation is successfully executed
 *      @retval   FALSE(0) means requested operation is not successfully executed
 */
BOOL_TYPE I2c__RequestRead(I2C_ENUM_TYPE i2c ,uint16 size )
{
    return (I2c__WriteThenRead(i2c,NULL,0,size));
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *
 *     @brief    This method reads data from a I2c target in a blocking way (the function just returns
 *               when the process is finished).
 *     @details  Care must be taken while using this method to read on I2c bus, with the amount of bytes
 *               requested as well as the time required to read it.
 *     @param    i2c  : Defines the specific I2c device.
 *     @param    buf  : It is a pointer to the Buffer where the read data is stored
 *     @param    size : It defines the amount of bytes to be read
 *     @return   uint8
 *       @retval   TRUE(1) = Requested operation is successfully executed
 *       @retval   FALSE(0)= Requested operation is not successfully executed
 */
BOOL_TYPE I2c__BlockingRead(I2C_ENUM_TYPE i2c ,uint8 * buf ,uint16 size )
{
    BOOL_TYPE response = I2c__RequestRead(i2c, size);

    if (response == TRUE)
    {
        uint8 wait_end = TRUE;
        while (wait_end == TRUE)
        {
            if (I2c__GetStatus(i2c, I2C_STATUS_ERROR) == I2C_ERROR_ACK)
            {
                response = FALSE;
                wait_end = FALSE;
            }

            if (I2c__GetStatus(i2c, I2C_STATUS_STATE) == I2C_STATE_IDLE)
            {
                response = TRUE;
                wait_end = FALSE;
            }
        }
        if (response == TRUE)
        {
            response = I2c__Read(i2c, buf, size);
        }
    }
    return (response);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * Start an optional buffer write followed by an optional buffer read.
 * @param i2c = The I2C peripheral to use.
 * @param write_buf = A pointer to the data to write to the slave device.
 * @param write_size = The number of bytes to write to the slave device.
 * @param read_size = The number of bytes to read from the slave device.
 * @return TRUE if a write or read has been started.
 */
BOOL_TYPE I2c__WriteThenRead(I2C_ENUM_TYPE i2c, uint8* write_buf, uint16 write_size, uint16 read_size)
{
    BOOL_TYPE response = FALSE;
#if (I2C0_FEATURE == ENABLED)
    if (i2c == I2C0)
    {
        if (I2c0_Busy == I2C_STATE_IDLE)
        {
            I2c__Disable(I2C0);
            // Assume no write or read is requested.
            I2c0_Tx_Pointer = 0;
            I2c0_Size_Write = 0;
            I2c0_Rx_Pointer = 0;
            I2c0_Size_Read = 0;

            // Prepare to write if appropriate.
            if ((write_size > 0) &&             // Validate the number of bytes to write.
                    (write_size <= I2C0_BUFFER_OUT_SIZE))
            {
                I2c0_Internal = write_buf[0];
                I2c0_Size_Write = write_size-1;    // Save the number of bytes to write.
#if (I2C_BY_REFERENCE == ENABLED)
                I2c0_Buffer_Out = &write_buf[1];
#else
                memcpy(I2c0_Buffer_Out, &write_buf[1], I2c0_Size_Write);
#endif

                I2c0_Action = I2C_MODE_TRANSMITTER;
                I2c0_Ack_Error = I2C_ERROR_NONE;
                response = TRUE;
            }

            // Prepare to read if appropriate.
            if ((read_size > 0) &&              // Validate the number of bytes to read.
                    (read_size <= I2C0_BUFFER_IN_SIZE))
            {
                I2c0_Size_Read = read_size;
                if (write_size == 0)
                {
                    I2c0_Action = I2C_MODE_RECEIVER;
                }
                I2c0_Ack_Error = I2C_ERROR_NONE;
                response = TRUE;
            }

            if (response == TRUE)
            {
                I2cSendStart(I2C0);
                I2c0_Busy = I2C_STATE_BUSY;     // I2C0 bus is now busy.
            }
        }
    }
#endif


#if (I2C1_FEATURE == ENABLED)
    if (i2c == I2C1)
    {
        if (I2c1_Busy == I2C_STATE_IDLE)
        {
            // Assume no write or read is requested.
            I2c1_Tx_Pointer = 0;
            I2c1_Size_Write = 0;
            I2c1_Rx_Pointer = 0;
            I2c1_Size_Read = 0;

            // Prepare to write if appropriate.
            if ((write_size > 0) &&             // Validate the number of bytes to write.
                    (write_size <= I2C1_BUFFER_OUT_SIZE))
            {
                I2c1_Internal = write_buf[0];
                I2c1_Size_Write = write_size-1;    // Save the number of bytes to write.
#if (I2C_BY_REFERENCE == ENABLED)
                I2c1_Buffer_Out = &write_buf[1];
#else
                memcpy(I2c1_Buffer_Out, &write_buf[1], I2c1_Size_Write);
#endif

                I2c1_Action = I2C_MODE_TRANSMITTER;
                I2c1_Ack_Error = I2C_ERROR_NONE;
                response = TRUE;
            }

            // Prepare to read if appropriate.
            if ((read_size > 0) &&              // Validate the number of bytes to read.
                    (read_size <= I2C1_BUFFER_IN_SIZE))
            {
                I2c1_Size_Read = read_size;
                if (write_size == 0)
                {
                    I2c1_Action = I2C_MODE_RECEIVER;
                    SCI1.SCR.BIT.RIE = FALSE;               // RIE bit in SCR should be 0 before generating Start condition
                }
                I2c1_Ack_Error = I2C_ERROR_NONE;
                response = TRUE;
            }

            if (response == TRUE)
            {
                I2cSendStart(I2C1);
                I2c1_Busy = I2C_STATE_BUSY;     // I2C1 bus is now busy.
            }
        }
    }
#endif

#if (I2C5_FEATURE == ENABLED)
    if (i2c == I2C5)
    {
        if (I2c5_Busy == I2C_STATE_IDLE)
        {
            // Assume no write or read is requested.
            I2c5_Tx_Pointer = 0;
            I2c5_Size_Write = 0;
            I2c5_Rx_Pointer = 0;
            I2c5_Size_Read = 0;

            // Prepare to write if appropriate.
            if ((write_size > 0) &&             // Validate the number of bytes to write.
                    (write_size <= I2C5_BUFFER_OUT_SIZE))
            {
                I2c5_Internal = write_buf[0];
                I2c5_Size_Write = write_size-1;    // Save the number of bytes to write.
#if (I2C_BY_REFERENCE == ENABLED)
                I2c5_Buffer_Out = &write_buf[1];
#else
                memcpy(I2c5_Buffer_Out, &write_buf[1], I2c5_Size_Write);
#endif

                I2c5_Action = I2C_MODE_TRANSMITTER;
                I2c5_Ack_Error = I2C_ERROR_NONE;
                response = TRUE;
            }

            // Prepare to read if appropriate.
            if ((read_size > 0) &&              // Validate the number of bytes to read.
                    (read_size <= I2C5_BUFFER_IN_SIZE))
            {
                I2c5_Size_Read = read_size;
                if (write_size == 0)
                {
                    I2c5_Action = I2C_MODE_RECEIVER;
                    SCI5.SCR.BIT.RIE = FALSE;
                }
                I2c5_Ack_Error = I2C_ERROR_NONE;
                response = TRUE;
            }

            if (response == TRUE)
            {
                I2cSendStart(I2C5);
                I2c5_Busy = I2C_STATE_BUSY;     // I2C5 bus is now busy.
            }
        }
    }
#endif

#if (I2C6_FEATURE == ENABLED)
    if (i2c == I2C6)
    {
        if (I2c6_Busy == I2C_STATE_IDLE)
        {
            // Assume no write or read is requested.
            I2c6_Tx_Pointer = 0;
            I2c6_Size_Write = 0;
            I2c6_Rx_Pointer = 0;
            I2c6_Size_Read = 0;

            // Prepare to write if appropriate.
            if ((write_size > 0) &&             // Validate the number of bytes to write.
                    (write_size <= I2C6_BUFFER_OUT_SIZE))
            {
                I2c6_Internal = write_buf[0];
                I2c6_Size_Write = write_size-1;    // Save the number of bytes to write.
#if (I2C_BY_REFERENCE == ENABLED)
                I2c6_Buffer_Out = &write_buf[1];
#else
                memcpy(I2c6_Buffer_Out, &write_buf[1], I2c6_Size_Write);
#endif

                I2c6_Action = I2C_MODE_TRANSMITTER;
                I2c6_Ack_Error = I2C_ERROR_NONE;
                response = TRUE;
            }

            // Prepare to read if appropriate.
            if ((read_size > 0) &&              // Validate the number of bytes to read.
                    (read_size <= I2C6_BUFFER_IN_SIZE))
            {
                I2c6_Size_Read = read_size;
                if (write_size == 0)
                {
                    I2c6_Action = I2C_MODE_RECEIVER;
                    SCI6.SCR.BIT.RIE = FALSE;
                }
                I2c6_Ack_Error = I2C_ERROR_NONE;
                response = TRUE;
            }

            if (response == TRUE)
            {
                I2cSendStart(I2C6);
                I2c6_Busy = I2C_STATE_BUSY;     // I2C6 bus is now busy.
            }
        }
    }
#endif

   return response;
}
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the I2c0 Rx interruption.
 */
void I2c0__RxInterruptHandler(void )
{
    volatile uint8 dummy;

#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_ENTER();
#endif

#if(I2C0_FEATURE==ENABLED)
    if (I2c0_Flag == TRUE)
    {
        if ((2U == I2c0_Size_Read) || (1U == I2c0_Size_Read))
        {
            RIIC0.ICMR3.BIT.WAIT = TRUE;
        }

        if (1U == I2c0_Size_Read)
        {
            RIIC0.ICMR3.BIT.RDRFS = TRUE;
            RIIC0.ICMR3.BIT.ACKWP = TRUE;
            RIIC0.ICMR3.BIT.ACKBT = TRUE;
        }

        // Dummy read to release SCL
        dummy = RIIC0.ICDRR;

        I2c0_Recv_State = I2C_RECEIVES_DATA;

        if (1U == I2c0_Size_Read)
        {
            I2c0_Recv_State = I2C_RECEIVES_STOPPING;
        }
        I2c0_Flag = FALSE;
    }
    else if (I2C_RECEIVES_DATA == I2c0_Recv_State)
    {
        if (I2c0_Rx_Pointer < I2c0_Size_Read)
        {
            if (I2c0_Rx_Pointer == (I2c0_Size_Read - 3))
            {
                RIIC0.ICMR3.BIT.WAIT = TRUE;
            }
            else if (I2c0_Rx_Pointer == (I2c0_Size_Read - 2))
            {
                RIIC0.ICMR3.BIT.RDRFS = TRUE;
                RIIC0.ICMR3.BIT.ACKWP = TRUE;
                RIIC0.ICMR3.BIT.ACKBT = TRUE;
                I2c0_Recv_State = I2C_RECEIVES_STOPPING;
            }

            I2c0_Buffer_In[I2c0_Rx_Pointer] = RIIC0.ICDRR;
            I2c0_Rx_Pointer++;
        }
    }
    else if (I2C_RECEIVES_STOPPING == I2c0_Recv_State)
    {
        RIIC0.ICIER.BIT.SPIE = TRUE;
        RIIC0.ICIER.BIT.RIE = FALSE;
        RIIC0.ICSR2.BIT.STOP = FALSE;
        RIIC0.ICCR2.BIT.SP = TRUE;

        I2c0_Buffer_In[I2c0_Rx_Pointer] = RIIC0.ICDRR;
        I2c0_Rx_Pointer++;

        RIIC0.ICMR3.BIT.ACKWP = TRUE;
        RIIC0.ICMR3.BIT.ACKBT = TRUE;
        RIIC0.ICMR3.BIT.WAIT = FALSE;

        I2c0_Recv_State = I2C_RECEIVES_STOP;
    }
#endif

#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_EXIT();
#endif
    //lint -e438
}
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the I2c1 Rx interruption.
 */
void I2c1__RxInterruptHandler(void )
{
    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_ENTER();
    #endif
    #if (I2C1_FEATURE==ENABLED)
        if (I2c1_Flag == TRUE)
        {
            I2c1_Flag = FALSE;
        }
        if (I2c1_Rx_Pointer < I2c1_Size_Read)
        {
            volatile uint8 data;

            if ((I2c1_Rx_Pointer + 1) >= I2c1_Size_Read)
            {
                SCI1.SCR.BIT.RE = FALSE;                   // Disable RX
            }
            data = SCI1.RDR;
            I2c1_Buffer_In[I2c1_Rx_Pointer] = data;
            I2c1_Rx_Pointer++;
        }
        else
        {
            SCI1.SCR.BIT.RE = FALSE;                   // Disable RX
        }
    #endif
    #if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
        ISR_MONITOR_EXIT();
    #endif
    //lint -e438
}
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the I2c5 Rx interruption.
 */
void I2c5__RxInterruptHandler(void )
{
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_ENTER();
#endif
#if (I2C5_FEATURE==ENABLED)
    if (I2c5_Flag == TRUE)
    {
        I2c5_Flag = FALSE;
    }
    if (I2c5_Rx_Pointer < I2c5_Size_Read)
    {
        volatile uint8 data;

        if ((I2c5_Rx_Pointer + 1) >= I2c5_Size_Read)
        {
            SCI5.SCR.BIT.RE = FALSE;                   // Disable RX
        }
        data = SCI5.RDR;
        I2c5_Buffer_In[I2c5_Rx_Pointer] = data;
        I2c5_Rx_Pointer++;
    }
    else
    {
        SCI5.SCR.BIT.RE = FALSE;                   // Disable RX
    }
#endif
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_EXIT();
#endif
    //lint -e438
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the I2c6 Rx interruption.
 */
void I2c6__RxInterruptHandler(void )
{
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_ENTER();
#endif
#if (I2C6_FEATURE==ENABLED)
    if (I2c6_Flag == TRUE)
    {
        I2c6_Flag = FALSE;
    }
    if (I2c6_Rx_Pointer < I2c6_Size_Read)
    {
        volatile uint8 data;

        if ((I2c6_Rx_Pointer + 1) >= I2c6_Size_Read)
        {
            SCI6.SCR.BIT.RE = FALSE;                   // Disable RX
        }
        data = SCI6.RDR;
        I2c6_Buffer_In[I2c6_Rx_Pointer] = data;
        I2c6_Rx_Pointer++;
    }
    else
    {
        SCI6.SCR.BIT.RE = FALSE;                   // Disable RX
    }
#endif
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_EXIT();
#endif
    //lint -e438
}

//---------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the I2c0 Tx interruption.
 */
void I2c0__TxInterruptHandler(void )
{
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_ENTER();
#endif
#if(I2C0_FEATURE==ENABLED)
    if (I2c0_Action == I2C_MODE_RECEIVER)
    {
        RIIC0.ICIER.BIT.TIE = FALSE;
        RIIC0.ICIER.BIT.TEIE = FALSE;
    }
    else
    {
        if (I2c0_Flag == TRUE)
        {
            RIIC0.ICDRT = I2c0_Internal;
            I2c0_Flag = FALSE;
        }
        else if (I2c0_Size_Write && (I2c0_Tx_Pointer <= I2c0_Size_Write))
        {
            //  This code increments first and then send the data elated to pointer-1 to keep as the last instruction the access to ICDRT
            I2c0_Tx_Pointer++;
            RIIC0.ICDRT = I2c0_Buffer_Out[I2c0_Tx_Pointer-1];
        }
        else if(I2c0_Rx_Pointer < I2c0_Size_Read)
        {
            I2c0_Action = I2C_MODE_RECEIVER;
            I2cSendRestart(I2C0);
        }
        else
        {

            RIIC0.ICSR2.BIT.STOP = 0;
            RIIC0.ICCR2.BIT.SP = TRUE;
            RIIC0.ICIER.BIT.SPIE = TRUE;
            RIIC0.ICIER.BIT.TIE = FALSE;
            RIIC0.ICIER.BIT.TEIE = FALSE;
            RIIC0.ICSR2.BIT.TEND = 0;
        }
    }
#endif
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_EXIT();
#endif
}
//---------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the I2c1 Tx interruption.
 */
void I2c1__TxInterruptHandler(void )
{
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_ENTER();
#endif
#if(I2C1_FEATURE == ENABLED)
    if (I2c1_Action == I2C_MODE_RECEIVER)           //This if part represents Receiver part
    {
        if (I2c1_Rx_Pointer >= I2c1_Size_Read)
        {
            SCI1.SIMR3.BYTE = SIMR3_GENERATE_STOP_CONDITION;
            I2c1_Completion_Flag = TRUE;
        }
        else if (SCI1.SISR.BIT.IICACKR == FALSE)
        {
            SCI1.SIMR2.BIT.IICACKT = 0;
            SCI1.SCR.BIT.RE = TRUE;                 // Serial reception enabled
            SCI1.SCR.BIT.RIE = TRUE;                // Serial reception interrupt enabled
            if ((I2c1_Rx_Pointer + 1) >= I2c1_Size_Read)
            {
                SCI1.SIMR2.BIT.IICACKT = TRUE;
                SCI1.TDR = 0xFF;
            }
            else
            {
                SCI1.TDR = 0xFF;
            }
        }
        else if (SCI1.SISR.BIT.IICACKR)
        {
            SCI1.SIMR3.BYTE = SIMR3_GENERATE_STOP_CONDITION;
            I2c1_Completion_Flag = TRUE;
        }
    }
    else                                          //This else part is responsible for transmitter
    {
        if (I2c1_Flag == TRUE)
        {
            SCI1.TDR = I2c1_Internal;
            I2c1_Flag = FALSE;

        }
        else if (I2c1_Size_Write == 0)
        {
            if (SCI1.SISR.BIT.IICACKR == FALSE)
            {
                SCI1.SIMR3.BYTE = SIMR3_GENERATE_STOP_CONDITION;
                I2c1_Completion_Flag = TRUE;
            }
        }
        else if (I2c1_Tx_Pointer < I2c1_Size_Write)
        {
            //  This code increments first and then send the data elated to pointer-1 to keep as the last instruction the access to ICDRT

            if (SCI1.SISR.BIT.IICACKR == FALSE)
            {
                I2c1_Tx_Pointer++;
                SCI1.TDR = I2c1_Buffer_Out[I2c1_Tx_Pointer-1];

            }
            else
            {
                SCI1.SIMR3.BYTE = SIMR3_GENERATE_STOP_CONDITION;
                I2c1_Completion_Flag = TRUE;
            }
        }
        else if(I2c1_Rx_Pointer < I2c1_Size_Read)
        {
            I2c1_Action = I2C_MODE_RECEIVER;
            I2cSendRestart(I2C1);
        }
        else
        {
            SCI1.SIMR3.BYTE = SIMR3_GENERATE_STOP_CONDITION;
            I2c1_Completion_Flag = TRUE;
        }
    }
#endif
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_EXIT();
#endif
}
//---------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the I2c5 Tx interruption.
 */
void I2c5__TxInterruptHandler(void )
{
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_ENTER();
#endif
#if(I2C5_FEATURE == ENABLED)
    if (I2c5_Action == I2C_MODE_RECEIVER)           //This if part represents Receiver part
    {

        if (I2c5_Rx_Pointer >= I2c5_Size_Read)
        {
            SCI5.SIMR3.BYTE = SIMR3_GENERATE_STOP_CONDITION;
            I2c5_Completion_Flag = TRUE;

        }
        else if (SCI5.SISR.BIT.IICACKR == FALSE)
        {
            SCI5.SIMR2.BIT.IICACKT = 0;
            SCI5.SCR.BIT.RE = TRUE;                 // Serial reception enabled
            SCI5.SCR.BIT.RIE = TRUE;                // Serial reception interrupt enabled
            if ((I2c5_Rx_Pointer + 1) >= I2c5_Size_Read)
            {
                SCI5.SIMR2.BIT.IICACKT = 1;
                SCI5.TDR = 0xFF;
            }
            else
            {
                SCI5.TDR = 0xFF;
            }
        }
        else if (SCI5.SISR.BIT.IICACKR)
        {
            SCI5.SIMR3.BYTE = SIMR3_GENERATE_STOP_CONDITION;
            I2c5_Completion_Flag = TRUE;
        }
    }
    else                                          //This else part is responsible for transmitter
    {
        if (I2c5_Flag == TRUE)
        {
            SCI5.TDR = I2c5_Internal;
            I2c5_Flag = FALSE;
        }
        else  if (I2c5_Size_Write == 0)
        {
            if (SCI5.SISR.BIT.IICACKR == FALSE)
            {
                SCI5.SIMR3.BYTE = SIMR3_GENERATE_STOP_CONDITION;
                I2c5_Completion_Flag = TRUE;
            }
        }
        else if (I2c5_Tx_Pointer < I2c5_Size_Write)
        {
            //  This code increments first and then send the data elated to pointer-1 to keep as the last instruction the access to ICDRT

            if (SCI5.SISR.BIT.IICACKR == FALSE)
            {
                I2c5_Tx_Pointer++;
                SCI5.TDR = I2c5_Buffer_Out[I2c5_Tx_Pointer - 1];

            }
            else
            {
                SCI5.SIMR3.BYTE = SIMR3_GENERATE_STOP_CONDITION;
                I2c5_Completion_Flag = TRUE;
            }
        }
        else if(I2c5_Rx_Pointer < I2c5_Size_Read)
        {
            I2c5_Action = I2C_MODE_RECEIVER;
            I2cSendRestart(I2C5);
        }
        else
        {
            SCI5.SIMR3.BYTE = SIMR3_GENERATE_STOP_CONDITION;
            I2c5_Completion_Flag = TRUE;
        }
    }
#endif
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_EXIT();
#endif
}

//---------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the I2c6 Tx interruption.
 */
void I2c6__TxInterruptHandler(void )
{
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_ENTER();
#endif
#if(I2C6_FEATURE == ENABLED)
    if (I2c6_Action == I2C_MODE_RECEIVER)           //This if part represents Receiver part
    {

        if (I2c6_Rx_Pointer >= I2c6_Size_Read)
        {
            SCI6.SIMR3.BYTE = SIMR3_GENERATE_STOP_CONDITION;
            I2c6_Completion_Flag = TRUE;
        }
        else if (SCI6.SISR.BIT.IICACKR == FALSE)
        {
            SCI6.SIMR2.BIT.IICACKT = 0;
            SCI6.SCR.BIT.RE = TRUE;                 // Serial reception enabled
            SCI6.SCR.BIT.RIE = TRUE;                // Serial reception interrupt enabled
            if ((I2c6_Rx_Pointer + 1) >= I2c6_Size_Read)
            {
                SCI6.SIMR2.BIT.IICACKT = 1;
                SCI6.TDR = 0xFF;
            }
            else
            {
                SCI6.TDR = 0xFF;
            }
        }
        else if (SCI6.SISR.BIT.IICACKR)
        {
            SCI6.SIMR3.BYTE = SIMR3_GENERATE_STOP_CONDITION;
            I2c6_Completion_Flag = TRUE;
        }
    }
    else                                          //This else part is responsible for transmitter
    {
        if (I2c6_Flag == TRUE)
        {
            SCI6.TDR = I2c6_Internal;
            I2c6_Flag = FALSE;

        }
        else  if (I2c6_Size_Write == 0)
        {
            if (SCI6.SISR.BIT.IICACKR == FALSE)
            {
                SCI6.SIMR3.BYTE = SIMR3_GENERATE_STOP_CONDITION;
                I2c6_Completion_Flag = TRUE;
            }
        }
        else if (I2c6_Tx_Pointer < I2c6_Size_Write)
        {
            //  This code increments first and then send the data elated to pointer-1 to keep as the last instruction the access to ICDRT

            if (SCI6.SISR.BIT.IICACKR == FALSE)
            {
                I2c6_Tx_Pointer++;
                SCI6.TDR = I2c6_Buffer_Out[I2c6_Tx_Pointer - 1];

            }
            else
            {
                SCI6.SIMR3.BYTE = SIMR3_GENERATE_STOP_CONDITION;
                I2c6_Completion_Flag = TRUE;
            }
        }
        else if(I2c6_Rx_Pointer < I2c6_Size_Read)
        {
            I2c6_Action = I2C_MODE_RECEIVER;
            I2cSendRestart(I2C6);
        }
        else
        {
            SCI6.SIMR3.BYTE = SIMR3_GENERATE_STOP_CONDITION;
            I2c6_Completion_Flag = TRUE;
        }
    }
#endif
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_EXIT();
#endif
}

//---------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the I2c Error interruption.
 */
void I2c0__ErrInterruptHandler(void )
{
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_ENTER();
#endif
#if(I2C0_FEATURE==ENABLED)
    if (RIIC0.ICSR2.BIT.AL == TRUE)
    {
        RIIC0.ICSR2.BIT.AL = 0;
        I2c0_Busy = I2C_STATE_IDLE;
        I2c0_Ack_Error = I2C_ERROR_BUS_LOCKED;
        I2c__Disable(I2C0);
    }
    else if (RIIC0.ICSR2.BIT.NACKF == TRUE)
    {
        I2c0_Ack_Error = I2C_ERROR_ACK;
        // ack error
        RIIC0.ICIER.BIT.SPIE = TRUE;
        RIIC0.ICIER.BIT.TIE = FALSE;
        RIIC0.ICIER.BIT.TEIE = FALSE;

        RIIC0.ICSR2.BIT.STOP = 0;
        RIIC0.ICCR2.BIT.SP = TRUE;
        RIIC0.ICSR2.BIT.TEND = 0;
        RIIC0.ICSR2.BIT.NACKF = 0;
    }
    else if (RIIC0.ICSR2.BIT.STOP == TRUE)
    {
        RIIC0.ICMR3.BIT.RDRFS = 0U;
        RIIC0.ICMR3.BIT.ACKWP = 1U;
        RIIC0.ICMR3.BIT.ACKBT = 0U;
        RIIC0.ICSR2.BIT.NACKF = 0U;
        RIIC0.ICSR2.BIT.STOP = 0U;
        RIIC0.ICIER.BIT.SPIE = 0U;
        I2c0_Busy = I2C_STATE_IDLE;
        I2c__Disable(I2C0);
    }
    else if (RIIC0.ICSR2.BIT.START == TRUE)
    {
        RIIC0.ICSR2.BIT.START = 0;
        RIIC0.ICIER.BIT.STIE = 0U;
        I2cWriteSlaveAddr(I2C0);
    }
#endif
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_EXIT();
#endif
}

//---------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the I2c1 interruption.
 */
void I2c1__TeiInterruptHandler(void )
{
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_ENTER();
#endif
#if(I2C1_FEATURE==ENABLED)

    if (I2c1_Completion_Flag == FALSE)
    {
        SCI1.SIMR3.BYTE = SIMR3_INIT_VALUE;
        I2cWriteSlaveAddr(I2C1);
    }
    else
    {
        SCI1.SIMR3.BYTE = SIMR3_HIGH_IMPEDENCE_ONLY;
        I2c1_Busy = I2C_STATE_IDLE;
    }
#endif
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_EXIT();
#endif
}

//---------------------------------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method handles the I2c5 interruption.
 */
void I2c5__TeiInterruptHandler(void )
{
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_ENTER();
#endif
#if(I2C5_FEATURE==ENABLED)
    if (I2c5_Completion_Flag == FALSE)
    {
        SCI5.SIMR3.BYTE = SIMR3_INIT_VALUE;
        I2cWriteSlaveAddr(I2C5);
    }
    else
    {
        SCI5.SIMR3.BYTE = SIMR3_HIGH_IMPEDENCE_ONLY;
        I2c5_Busy = I2C_STATE_IDLE;
    }
#endif
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_EXIT();
#endif
}

/**
 *    @brief    This method handles the I2c6 interruption.
 */
void I2c6__TeiInterruptHandler(void )
{
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_ENTER();
#endif
#if(I2C6_FEATURE==ENABLED)
    if (I2c6_Completion_Flag == FALSE)
    {
        SCI6.SIMR3.BYTE = SIMR3_INIT_VALUE;
        I2cWriteSlaveAddr(I2C6);
    }
    else
    {
        SCI6.SIMR3.BYTE = SIMR3_HIGH_IMPEDENCE_ONLY;
        I2c6_Busy = I2C_STATE_IDLE;
    }
#endif
#if (SYSTEM_ENABLE_ISRMONITOR == ENABLED)
    ISR_MONITOR_EXIT();
#endif
}


//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method return the current I2C Service Status
 *    @details  This method is used to get status of I2c device.
 *    @param    i2c   : Defines the specific I2c device.
 *    @param    index : Defines the requests the method I2c__GetStatus supports,
 *                      each type of request returns specific information.
 *    @return   uint8
 *      @retval (I2C_STATE_IDLE, I2C_STATE_BUSY or I2C_STATE_ERROR)
 */
uint16 I2c__GetStatus(I2C_ENUM_TYPE i2c ,I2C_STATUS_TYPE index )
{
    uint16 response;
    response = (uint16) FALSE;
#if(I2C0_FEATURE==ENABLED)
    if (i2c == I2C0)
    {
        switch (index)
        {
            case I2C_STATUS_STATE:
                response = (uint16) I2c0_Busy;
                break;
            case I2C_STATUS_BUFFER_IN:
                response = (((I2c0_Size_Read) && (I2c0_Rx_Pointer==I2c0_Size_Read))? 1 : 0);
                break;
            case I2C_STATUS_ERROR:
                response = (uint16) I2c0_Ack_Error;
                break;
            default:
                break;
        }
     }
#endif
#if(I2C1_FEATURE==ENABLED)
    if (i2c == I2C1)
    {
        switch (index)
        {
            case I2C_STATUS_STATE:
                response = (uint16) I2c1_Busy;
                break;
            case I2C_STATUS_BUFFER_IN:
                response = (((I2c1_Size_Read) && (I2c1_Rx_Pointer==I2c1_Size_Read))? 1 : 0);
                break;
            case I2C_STATUS_ERROR:
                response = (uint16) I2c1_Ack_Error;
                break;
            default:
                break;
        }
    }
#endif
#if(I2C5_FEATURE==ENABLED)
    if (i2c == I2C5)
    {
        switch (index)
        {
            case I2C_STATUS_STATE:
                response = (uint16) I2c5_Busy;
                break;
            case I2C_STATUS_BUFFER_IN:
                response = (((I2c5_Size_Read) && (I2c5_Rx_Pointer==I2c5_Size_Read))? 1 : 0);
                break;
            case I2C_STATUS_ERROR:
                response = (uint16) I2c5_Ack_Error;
                break;
            default:
                break;
        }
    }
#endif
#if(I2C6_FEATURE==ENABLED)
    if (i2c == I2C6)
    {
        switch (index)
        {
            case I2C_STATUS_STATE:
                response = (uint16) I2c6_Busy;
                break;
            case I2C_STATUS_BUFFER_IN:
                response = (((I2c6_Size_Read) && (I2c6_Rx_Pointer==I2c6_Size_Read))? 1 : 0);
                break;
            case I2C_STATUS_ERROR:
                response = (uint16) I2c6_Ack_Error;
                break;
            default:
                break;
        }
    }
#endif
    return (response);
}

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================
/**
 *    @brief    This method is used to start the  I2c communication between master and slave
 *    @details  It is used to  initiate the data sending from either master side or from receiver side
 *    @param    i2c      : Defines the specific I2c device.
 */
static void I2cSendStart(I2C_ENUM_TYPE i2c )
{
#if(I2C0_FEATURE==ENABLED)
    if (i2c == I2C0)
    {
        RIIC0.ICSR2.BIT.STOP = 0;
        I2c0_Ack_Error = I2C_ERROR_NONE;
        RIIC0.ICIER.BIT.RIE = 0;                      // RECEIVE INTERRUPT ENABLE
        RIIC0.ICIER.BIT.TIE = 0;                      // TRANSMIT INTERRUPT ENABLE
        RIIC0.ICIER.BIT.STIE = TRUE;
        RIIC0.ICIER.BIT.NAKIE = TRUE;
        RIIC0.ICIER.BIT.TEIE = 0;
        RIIC0.ICIER.BIT.TMOIE = 0;
        RIIC0.ICIER.BIT.ALIE = TRUE;
        RIIC0.ICCR1.BIT.ICE = TRUE;
        RIIC0.ICSR2.BIT.NACKF = 0;
        RIIC0.ICCR2.BIT.ST = TRUE;
    }
#endif
#if(I2C1_FEATURE==ENABLED)
    if (i2c == I2C1)
    {
        //Reset the I2c Channel
        SCI1.SCR.BYTE &= 0xCF;              // TE and RE bits disabled
        SCI1.SIMR3.BYTE = SIMR3_HIGH_IMPEDENCE_ONLY;            //SIMR3 register to 0xF0h to release the bus
        SCI1.SSR.BIT.RDRF = 0;
        SCI1.SCR.BYTE |= 0x30;              // TE and RE bits enabled
        SCI1.SISR.BIT.IICACKR = 0;                  // clear NACK
        SCI1.SIMR3.BYTE = SIMR3_GENERATE_START_CONDITION;

        I2c1_Completion_Flag = FALSE;
    }
#endif
#if(I2C5_FEATURE==ENABLED)
    if (i2c == I2C5)
    {
        //Reset the I2c Channel
        SCI5.SCR.BYTE &= 0xCF;                              // TE and RE bits disabled
        SCI5.SIMR3.BYTE = SIMR3_HIGH_IMPEDENCE_ONLY;        //SIMR3 register to 0xF0h to release the bus
        SCI5.SSR.BIT.RDRF = 0;
        SCI5.SCR.BYTE |= 0x30;                              // TE and RE bits enabled
        SCI5.SISR.BIT.IICACKR = 0;                          // clear NACK
        SCI5.SIMR3.BYTE = SIMR3_GENERATE_START_CONDITION;

        I2c5_Completion_Flag = FALSE;
    }
#endif
#if(I2C6_FEATURE==ENABLED)
    if (i2c == I2C6)
    {
        //Reset the I2c Channel
        SCI6.SCR.BYTE &= 0xCF;                              // TE and RE bits disabled
        SCI6.SIMR3.BYTE = SIMR3_HIGH_IMPEDENCE_ONLY;        //SIMR3 register to 0xF0h to release the bus
        SCI6.SSR.BIT.RDRF = 0;
        SCI6.SCR.BYTE |= 0x30;                              // TE and RE bits enabled
        SCI6.SISR.BIT.IICACKR = 0;                          // clear NACK
        SCI6.SIMR3.BYTE = SIMR3_GENERATE_START_CONDITION;

        I2c6_Completion_Flag = FALSE;
    }
#endif
}
/**
 *    @brief    This method is used to re-start the  I2c communication between master and slave
 *    @details  It is used to  initiate the data sending from either master side or from receiver side
 *    @param    i2c      : Defines the specific I2c device.
 */
static void I2cSendRestart(I2C_ENUM_TYPE i2c )
{
#if(I2C0_FEATURE==ENABLED)
    if (i2c == I2C0)
    {
        RIIC0.ICSR2.BIT.STOP = FALSE;
        I2c0_Ack_Error = I2C_ERROR_NONE;
        RIIC0.ICCR2.BIT.SP = FALSE;
        RIIC0.ICSR2.BIT.TEND = FALSE;
        RIIC0.ICIER.BIT.RIE = FALSE;
        RIIC0.ICIER.BIT.TIE = FALSE;
        RIIC0.ICIER.BIT.STIE = TRUE;
        RIIC0.ICIER.BIT.NAKIE = TRUE;
        RIIC0.ICIER.BIT.TEIE = FALSE;
        RIIC0.ICIER.BIT.TMOIE = FALSE;
        RIIC0.ICIER.BIT.ALIE = TRUE;
        RIIC0.ICCR1.BIT.ICE = TRUE;
        RIIC0.ICSR2.BIT.NACKF = FALSE;
        RIIC0.ICCR2.BIT.RS = TRUE;
    }
#endif
#if(I2C1_FEATURE==ENABLED)
    if (i2c == I2C1)
    {
        //Reset the I2c Channel
        SCI1.SSR.BIT.RDRF = 0;
        SCI1.SISR.BIT.IICACKR = 0;                  // ACK received
        SCI1.SIMR3.BYTE = SIMR3_GENERATE_RESTART_CONDITION;

        I2c1_Completion_Flag = FALSE;
    }
#endif
#if(I2C5_FEATURE==ENABLED)
    if (i2c == I2C5)
    {
        //Reset the I2c Channel
        SCI5.SSR.BIT.RDRF = 0;
         SCI5.SISR.BIT.IICACKR = 0;                          // ACK received
        SCI5.SIMR3.BYTE = SIMR3_GENERATE_RESTART_CONDITION;

        I2c5_Completion_Flag = FALSE;
    }
#endif
#if(I2C6_FEATURE==ENABLED)
    if (i2c == I2C6)
    {
        //Reset the I2c Channel
        SCI6.SSR.BIT.RDRF = 0;
        SCI6.SISR.BIT.IICACKR = 0;                          // ACK received
        SCI6.SIMR3.BYTE = SIMR3_GENERATE_RESTART_CONDITION;

        I2c6_Completion_Flag = FALSE;
    }
#endif
}
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method request the I2c Service to read or write from the I2C slave.
 *              It sets I2c address for write or read operation
 *    @details  It set the read or write operation for I2c service and sends the address for
 *              requested service to slave I2c device.
 *    @param    i2c      : Defines the specific I2c device.
 *    @param    address  : Defines the target address
 *    @param    direction: Defines the bit READ / WRITE
 *    @return uint8
 *      @retval TRUE(1) means success (The I2c Service accepts the request)
 *      @retval FALSE(0) means fail (The I2c Service refuses the request : It's Busy)
 */
static void I2cWriteSlaveAddr(I2C_ENUM_TYPE i2c )
{
    uint8 addr;
#if(I2C0_FEATURE == ENABLED)
    if(i2c == I2C0)
    {
        addr = I2c0_Addr;
        I2c0_Flag = TRUE;
        if (I2c0_Action == I2C_MODE_RECEIVER)
        {
            addr |= 0x1;                             // Set the address bit0 for read
            RIIC0.ICIER.BIT.RIE = TRUE;                 // RECEIVE INTERRUPT ENABLE
        }
        else
        {
            addr &= 0xFE;                            // Reset the address bit0 for write */
            RIIC0.ICIER.BIT.TIE = TRUE;                 // TRANSMIT INTERRUPT ENABLE
        }
        RIIC0.ICDRT = addr;
    }
#endif
#if(I2C1_FEATURE == ENABLED)
    if (i2c == I2C1)
    {
        addr = I2c1_Addr;
        I2c1_Flag = TRUE;
        if (I2c1_Action == I2C_MODE_RECEIVER)
        {
            addr |= 0x1;                             // Set the address bit0 for read
            SCI1.SCR.BIT.TIE = TRUE;                 // TRANSMIT INTERRUPT ENABLE

        }
        else
        {
            addr &= 0xFE;                            // Reset the address bit0 for write */
            SCI1.SCR.BIT.TIE = TRUE;                 // TRANSMIT INTERRUPT ENABLE
            SCI1.SCR.BIT.RIE = FALSE;                 // TRANSMIT INTERRUPT ENABLE
        }
        SCI1.TDR = addr;
    }
#endif
#if(I2C5_FEATURE == ENABLED)
    if (i2c == I2C5)
    {
        addr = I2c5_Addr;
        I2c5_Flag = TRUE;
        if (I2c5_Action == I2C_MODE_RECEIVER)
        {
            addr |= 0x1;                             // Set the address bit0 for read
            SCI5.SCR.BIT.TIE = TRUE;                 // TRANSMIT INTERRUPT ENABLE
        }
        else
        {
            addr &= 0xFE;                            // Reset the address bit0 for write */
            SCI5.SCR.BIT.TIE = TRUE;                 // TRANSMIT INTERRUPT ENABLE
            SCI5.SCR.BIT.RIE = FALSE;                 // TRANSMIT INTERRUPT ENABLE
        }
        SCI5.TDR = addr;
    }
#endif
#if(I2C6_FEATURE == ENABLED)
    if (i2c == I2C6)
    {
        addr = I2c6_Addr;
        I2c6_Flag = TRUE;
        if (I2c6_Action == I2C_MODE_RECEIVER)
        {
            addr |= 0x1;                             // Set the address bit0 for read
            SCI6.SCR.BIT.TIE = TRUE;                 // TRANSMIT INTERRUPT ENABLE

        }
        else
        {
            addr &= 0xFE;                            // Reset the address bit0 for write */
            SCI6.SCR.BIT.TIE = TRUE;                 // TRANSMIT INTERRUPT ENABLE
            SCI6.SCR.BIT.RIE = FALSE;                 // TRANSMIT INTERRUPT ENABLE
        }
        SCI6.TDR = addr;
    }
#endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method is used to  set the baud rate according to the speed given by the user
 *    @details  It is used to  set the baud rate for the communication depending upon the clock freaquency,speed,division scale
 *    @param    i2c      : Defines the specific I2c device.
 */

static void I2cSetBaudrate(I2C_ENUM_TYPE i2c,I2C_SPEED_TYPE speed)
{
    static uint32 aux = 0;
    float32 frequency;
    float32 transferrate;
    uint8 divider;
    uint8 b_aux;
    divider = 0;
    aux = (Micro__GetClock()->PCLKB_Frequency);
    switch (speed)
    {
        case I2C_50KHZ:
            frequency = 50000;
            if ((aux >= 1000000)&&(aux < 16000000))
            {
                 divider = 2;
                 if(aux >= 12500000)
                 {
                     divider = 3;
                 }
            }
            if ((aux >= 16000000)&&(aux < 25000000))
            {
                divider = 3;
            }
            if ((aux >= 25000000)&&(aux <= 35000000))
            {
                divider = 4;
            }
            if (aux > 35000000)
            {
                divider = 5;
            }
            break;
        case I2C_400KHZ:
            frequency = 400000;

            if ((aux >= 1000000) && (aux < 25000000))
            {
                divider = 0;
            }
            if ((aux >= 25000000) && (aux <= 35000000))
            {
                divider = 1;
            }
            if (aux > 35000000)
            {
                divider = 2;
            }
            break;
        case I2C_100KHZ:
        default:
            frequency = 100000;
            if ((aux >= 1000000) && (aux < 16000000))
            {
                divider = 1;
            }
            if ((aux >= 16000000) && (aux <= 35000000))
            {
                divider = 2;
            }
            if (aux > 35000000)
            {
                divider = 3;
            }
            break;
    }
    aux >>= divider;

    transferrate = ((1.0 / frequency) - (float) CLOCK_TF_TIME);
    if (speed == I2C_400KHZ)
    {
        transferrate -= (float32) CLOCK_TR_TIME_400;
        transferrate *= (float32) aux;
        b_aux = (uint8) ((transferrate / 3.3) + 0.5);
    }
    else
    {
        transferrate -= (float32) CLOCK_TR_TIME;
        transferrate *= (float32) aux;
        b_aux = (uint8) ((transferrate / 2.2) + 0.5);
    }

    if (b_aux > 31)
    {
        b_aux = 31;
    }
    RIIC0.ICBRH.BIT.BRH =b_aux;
    RIIC0.ICMR1.BIT.CKS =divider; // CLOCK COUNT

    b_aux = (uint8) transferrate - b_aux;

    if (b_aux > 31)
    {
        b_aux = 31;
    }
    RIIC0.ICBRL.BIT.BRL =b_aux;
}



