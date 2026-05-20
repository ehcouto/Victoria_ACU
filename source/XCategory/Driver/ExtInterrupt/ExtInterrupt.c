/**
 *  @file       
 *
 *  @brief      This module handles the External Interrupts
 *
 *  @details    Detailed description of the file contents
 *
 *  @section    Applicable_Documents
 *				List here all the applicable documents if needed. <tr>
 *
 *  Port-bit for External Interrupts channels
 *
 *  -------------------------------------------------------- -------------------------
 * |                 |  REMAP 0   |  REMAP 1   |  REMAP 2   |  REMAP 3   |  REMAP 4   |
 * | EXT_IRQ CHANNEL |------------|------------|------------|------------|------------|
 * |                 | PORT | PIN | PORT | PIN | PORT | PIN | PORT | PIN | PORT | PIN |
 * |-----------------|------|-----|------|-----|------|-----|------------|------------
 * |      IRQ0       |PORTE |  5  |PORT5 |  2  |PORT1 |  0  |
 * |-----------------|------|-----|------|-----|------|-----|------------
 * |      IRQ1       |PORTE |  4  |PORTA |  5  |PORT5 |  3  |PORT1 |  1  |
 * |-----------------|------|-----|------|-----|------|-----|------|-----|
 * |      IRQ2       |PORT0 |  0  |PORTE |  3  |PORTD |  4  |PORT5 |  4  |
 * |-----------------|------|-----| -----|-----|------|-----|------------
 * |      IRQ3       |PORTD |  5  |PORTB |  4  |PORT5 |  5  |
 * |-----------------|------|-----| -----|-----|------|-----|
 * |      IRQ4       |PORT0 |  1  |PORT9 |  6  |PORT6 |  0  |
 * |-----------------|------|-----| -----|-----|------|-----|-------------------------
 * |      IRQ5       |PORT0 |  2  |PORT6 |  1  |PORT7 |  0  |PORTB |  6  |PORTD |  6  |
 * |-----------------|------|-----| -----|-----|------|-----|-------------------------
 * |      IRQ6       |PORT2 |  1  |PORT3 |  1  |PORT6 |  2  |
 * |-----------------|------|-----| -----|-----|------|-----|
 * |      IRQ7       |PORT2 |  0  |PORT3 |  0  |PORT6 |  3  |
 *  ------------------------------</-----|-----|------------ <pre>
 *
 *  @copyright  Copyright 2016. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------


//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "ExtInterrupt.h"
#include "ExtInterrupt_prv.h"
#include "SRMicro.h"
#include "Gpio.h"



//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
//#define EXTINTERRUPT_GPIO_PORT_NUM              7

#define EXTERNAL_INTERRUPT_NUM                  8                  //Totla no of interrupts in Rx24T
#define PORT_PIN_BASE                           0x8C140            //Starting address of pin function control register
#define ISEL_ENABLE                             0x40               //set port pin as interrupt

#define MAX_PIN 8

typedef struct
{
    GPIO_PORT_TYPE port;
    uint8 pin;
    EXTINTERRUPT_CALLBACK_FUNCTION_TYPE ext_func;
}EXTINTERRUPT_TYPE;

static const  int EXTINTERRUPT_PRIORITY[MAX_PIN] =   {
														 EXTINT_IRQ0_PRIORITY,
														 EXTINT_IRQ1_PRIORITY,
														 EXTINT_IRQ2_PRIORITY,
														 EXTINT_IRQ3_PRIORITY,
														 EXTINT_IRQ4_PRIORITY,
														 EXTINT_IRQ5_PRIORITY,
														 EXTINT_IRQ6_PRIORITY,
														 EXTINT_IRQ7_PRIORITY,
													};
//static const EXTINTERRUPT_TYPE EXTINTERRUPT_LINE_TABLE[EXTINTERRUPT_TOTAL_LINE] = EXTINTERRUPT_LINE_LIST;
//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 *  @brief      It Initializes the module ExtInterrupt and its variables
 *
 */
void ExtInterrupt__Initialize(void)
 {
	uint8 i;

	ICU.IER[IER_ICU_IRQ0].BYTE = 0x00;							//Clear All Interrupt Request Enable Register

	for (i = 0; i < EXTERNAL_INTERRUPT_NUM; i++)
	{
		ICU.IRQCR[i].BIT.IRQMD = 0x2; 							//Default set to Rising edge - IRQ Control Register
		ICU.IPR[IPR_ICU_IRQ0 + i].BIT.IPR = 0;					//Interrupt Priority Register, 0 Lowest priority
		ICU.IR[IR_ICU_IRQ0 + i].BIT.IR = FALSE;				    // Interrupt request reg: Flase- No interrupt request is generated
	}
}
//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief - This API sets the Trigger method
 * @param chnl
 * @param port
 * @param pin
 * @param remap
 * @param trig_mode
 * @return
 */
PASS_FAIL_TYPE ExtInterrupt__Config(EXTINT_CHNL_TYPE chnl, GPIO_PORT_TYPE port, uint8 pin, uint8 remap, EXTINT_TRG_TYPE trig_mode)
{
	PASS_FAIL_TYPE response;
	volatile GPIO_TYPE * port_ptr;
	uint8* port_pin_access;
	port_pin_access = (uint8 *) PORT_PIN_BASE;           // Bas e address of port pin function register
	response = FAIL;
	if ((uint8) chnl < MAX_PIN)
	{
		MPC.PWPR.BIT.B0WI = 0;
		MPC.PWPR.BIT.PFSWE = 1;

		port_pin_access[(port)*8 + pin] =ISEL_ENABLE;

		MPC.PWPR.BIT.PFSWE = 0;
		MPC.PWPR.BIT.B0WI = 1;
		port_ptr = (volatile GPIO_TYPE *) GPIO_REG[port];
		port_ptr->PMR.BYTE |= GPIO_SET_MASK[pin];         // Set Pin as interrupt pin
		port_ptr->PDR.BYTE &= GPIO_CLR_MASK[pin];         // Set as Input pin

		if (trig_mode != EXTINT_TRG_DISABLE)
		{
			response = PASS;

			if (trig_mode == EXTINT_TRG_RISE)
			{
				ICU.IRQCR[chnl].BIT.IRQMD = 0x2;			//For External Interrupt Rising edge
			}
			else if (trig_mode == EXTINT_TRG_FALL)
			{
				ICU.IRQCR[chnl].BIT.IRQMD = 0x1;			//For External Interrupt Falling edge
			}
			else if (trig_mode == EXTINT_TRG_BOTH)
			{
				ICU.IRQCR[chnl].BIT.IRQMD = 0x3;			//For External Interrupt Both Rising and Falling edge
			}
		}

	    ICU.IER[IER_ICU_IRQ0].BYTE |= 1 << chnl;                             //Configure the PIN used as EXTI line - Interrupt Request Enable register
		ICU.IPR[IPR_ICU_IRQ0 + chnl].BIT.IPR = EXTINTERRUPT_PRIORITY[chnl];	 //Assign External Interrupt Priority
	}

	return (response);
}

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================


