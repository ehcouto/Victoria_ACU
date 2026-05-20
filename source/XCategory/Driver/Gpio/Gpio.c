/**
 *  @file
 *  @defgroup   CLASS_B
 *  @brief      Gpio module implemented for Renesas Rx24T family.
 *
 *  @details    Gpio GDM implementation for Rx24Tx Controllers
 *
 *  @section    Applicable_Documents
 *                  List here all the applicable documents if needed. <tr>
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2016. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */

//-------------------------------------- Include Files ----------------------------------------------------------------
#include "Gpio.h"
#include "uc.h"
#include "Micro.h"
#include "SRSystemConfig.h"

#if (CLASSB_FEATURE == ENABLED)
     #ifndef GPIO_SR_FEATURE_TEST
        #define GPIO_SR_FEATURE_TEST                       ENABLED
    #endif
#else
    #ifndef GPIO_SR_FEATURE_TEST
        #define GPIO_SR_FEATURE_TEST                           DISABLED
    #endif
#endif

#if (GPIO_SR_FEATURE_TEST == ENABLED)
    #include "SRException.h"
#endif

//-------------------------------------- PUBLIC (Variables) -----------------------------------------------------------


//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------

#define GPIO_MAX_PIN    8

#define PORT_PIN_BASE                 ((uint8 *) 0x8C140)
#define ISEL_SET_MASK                 0x40
#define ASEL_SET_MASK                 0x80
unsigned char const GPIO_SET_MASK[] = { 0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40,0x80 };
unsigned char const GPIO_CLR_MASK[] = { 0xFE, 0xFD, 0xFB, 0xF7, 0xEF, 0xDF,	0xBF, 0x7F };
volatile GPIO_TYPE __sfr * const GPIO_REG[] = { GPIO0, GPIO1, GPIO2, GPIO3, GPIO4, GPIO5, GPIO6, GPIO7, GPIO8, GPIO9, GPIOA, GPIOB, 0, GPIOD, GPIOE };
volatile ODR_TYPE __sfr * const ODR_REG[] = { ODR_PORT0, ODR_PORT1, ODR_PORT2, ODR_PORT3, 0, 0, 0, ODR_PORT7, ODR_PORT8, ODR_PORT9, ODR_PORTA,ODR_PORTB, 0, ODR_PORTD, ODR_PORTE };

//-------------------------------------- PRIVATE (Function Prototypes) ------------------------------------------------
#ifndef GPIO_PROTECTION_FEATURE
    // By default the feature is ENABLED
    #define GPIO_PROTECTION_FEATURE   ENABLED
#endif

#if ((defined(PORT0_PDR_DEFAULT) && defined(PORT0_MASK)) || (defined(PORT0_PMR_DEFAULT) && defined(PORT0_PMR_MASK)) ||  \
     (defined(PORT1_PDR_DEFAULT) && defined(PORT1_MASK)) || (defined(PORT1_PMR_DEFAULT) && defined(PORT1_PMR_MASK)) ||  \
     (defined(PORT2_PDR_DEFAULT) && defined(PORT2_MASK)) || (defined(PORT2_PMR_DEFAULT) && defined(PORT2_PMR_MASK)) ||  \
     (defined(PORT3_PDR_DEFAULT) && defined(PORT3_MASK)) || (defined(PORT3_PMR_DEFAULT) && defined(PORT3_PMR_MASK)) ||  \
     (defined(PORT4_PDR_DEFAULT) && defined(PORT4_MASK)) || (defined(PORT4_PMR_DEFAULT) && defined(PORT4_PMR_MASK)) ||  \
     (defined(PORT5_PDR_DEFAULT) && defined(PORT5_MASK)) || (defined(PORT5_PMR_DEFAULT) && defined(PORT5_PMR_MASK)) ||  \
     (defined(PORT6_PDR_DEFAULT) && defined(PORT6_MASK)) || (defined(PORT6_PMR_DEFAULT) && defined(PORT6_PMR_MASK)) ||  \
     (defined(PORT7_PDR_DEFAULT) && defined(PORT7_MASK)) || (defined(PORT7_PMR_DEFAULT) && defined(PORT7_PMR_MASK)) ||  \
     (defined(PORT8_PDR_DEFAULT) && defined(PORT8_MASK)) || (defined(PORT8_PMR_DEFAULT) && defined(PORT8_PMR_MASK)) ||  \
     (defined(PORT9_PDR_DEFAULT) && defined(PORT9_MASK)) || (defined(PORT9_PMR_DEFAULT) && defined(PORT9_PMR_MASK)) ||  \
     (defined(PORTA_PDR_DEFAULT) && defined(PORTA_MASK)) || (defined(PORTA_PMR_DEFAULT) && defined(PORTA_PMR_MASK)) ||  \
     (defined(PORTB_PDR_DEFAULT) && defined(PORTB_MASK)) || (defined(PORTB_PMR_DEFAULT) && defined(PORTB_PMR_MASK)) ||  \
     (defined(PORTC_PDR_DEFAULT) && defined(PORTC_MASK)) || (defined(PORTC_PMR_DEFAULT) && defined(PORTC_PMR_MASK)) ||  \
     (defined(PORTD_PDR_DEFAULT) && defined(PORTD_MASK)) || (defined(PORTD_PMR_DEFAULT) && defined(PORTD_PMR_MASK)) ||  \
     (defined(PORTE_PDR_DEFAULT) && defined(PORTE_MASK)) || (defined(PORTE_PMR_DEFAULT) && defined(PORTE_PMR_MASK)) ||  \
     (defined(PORTF_PDR_DEFAULT) && defined(PORTF_MASK)) || (defined(PORTF_PMR_DEFAULT) && defined(PORTF_PMR_MASK)) ||  \
     (defined(PORTH_PDR_DEFAULT) && defined(PORTH_MASK)) || (defined(PORTH_PMR_DEFAULT) && defined(PORTH_PMR_MASK)) ||  \
     (defined(PORTJ_PDR_DEFAULT) && defined(PORTJ_MASK)) || (defined(PORTJ_PMR_DEFAULT) && defined(PORTJ_PMR_MASK)) ||  \
     (defined(PORTK_PDR_DEFAULT) && defined(PORTK_MASK)) || (defined(PORTK_PMR_DEFAULT) && defined(PORTK_PMR_MASK)) ||  \
     (defined(PORTL_PDR_DEFAULT) && defined(PORTL_MASK)) || (defined(PORTL_PMR_DEFAULT) && defined(PORTL_PMR_MASK)))
static uint8 UpdateMaskedRegister(uint8 current,uint8 mask, uint8 value);
#endif

#if (GPIO_SR_FEATURE_TEST == ENABLED)
    static BOOL_TYPE GpioCheckPinConfig(GPIO_PORT_TYPE port,uint8 pin,GPIO_PIN_MODE_TYPE type);
#endif

//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    It Initializes the module Gpio and its variables
 *    @details  Assigns default configuration to port register and calls to Gpio__RefreshConfig
 *              to set default configuration for data direction register of ports as specified
 *              the Gpio_prm.h file
 */
void Gpio__Initialize(void)
{
    MPC.PWPR.BIT.B0WI = 0;
    MPC.PWPR.BIT.PFSWE = 1;

    #ifdef PORT0_PODR_DEFAULT
        GPIO0->PODR.BYTE = PORT0_PODR_DEFAULT;
    #endif

    #ifdef PORT1_PODR_DEFAULT
        GPIO1->PODR.BYTE = PORT1_PODR_DEFAULT;
    #endif

    #ifdef PORT2_PODR_DEFAULT
        GPIO2->PODR.BYTE = PORT2_PODR_DEFAULT;
    #endif

    #ifdef PORT3_PODR_DEFAULT
        GPIO3->PODR.BYTE = PORT3_PODR_DEFAULT;
    #endif

    #ifdef PORT4_PODR_DEFAULT
        GPIO4->PODR.BYTE = PORT4_PODR_DEFAULT;
    #endif

    #ifdef PORT5_PODR_DEFAULT
        GPIO5->PODR.BYTE = PORT5_PODR_DEFAULT;
    #endif

    #ifdef PORT6_PODR_DEFAULT
        GPIO6->PODR.BYTE = PORT6_PODR_DEFAULT;
    #endif

    #ifdef PORT7_PODR_DEFAULT
        GPIO7->PODR.BYTE = PORT7_PODR_DEFAULT;
    #endif

    #ifdef PORT8_PODR_DEFAULT
        GPIO8->PODR.BYTE = PORT8_PODR_DEFAULT;
    #endif

    #ifdef PORT9_PODR_DEFAULT
        GPIO9->PODR.BYTE = PORT9_PODR_DEFAULT;
    #endif

    #ifdef PORTA_PODR_DEFAULT
        GPIOA->PODR.BYTE = PORTA_PODR_DEFAULT;
    #endif

    #ifdef PORTB_PODR_DEFAULT
        GPIOB->PODR.BYTE = PORTB_PODR_DEFAULT;
    #endif

    #ifdef PORTC_PODR_DEFAULT
        GPIOC->PODR.BYTE= PORTC_PODR_DEFAULT;
    #endif

    #ifdef PORTD_PODR_DEFAULT
        GPIOD->PODR.BYTE = PORTD_PODR_DEFAULT;
    #endif

    #ifdef PORTE_PODR_DEFAULT
        GPIOE->PODR.BYTE = PORTE_PODR_DEFAULT;
    #endif

    Gpio__RefreshConfig();

}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method refreshes the default configuration of the port bits.
 *    @details  Configures port data direction registers as specified in the Gpio_prm.h file
 *              Interrupt are disabled before assigning value to register and enabled after
 *              value is assigned
 */
void Gpio__RefreshConfig(void)
{
    #if (GPIO_PROTECTION_FEATURE == ENABLED)
		MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();

		MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
    #endif

    #ifdef PORT0_PDR_DEFAULT
        #ifdef PORT0_MASK
            GPIO0->PDR.BYTE = UpdateMaskedRegister(GPIO0->PDR.BYTE,PORT0_MASK, PORT0_PDR_DEFAULT);
        #else
            GPIO0->PDR.BYTE = PORT0_PDR_DEFAULT;
        #endif
    #endif

    #ifdef PORT0_PMR_DEFAULT
        #ifdef PORT0_PMR_MASK
            GPIO0->PMR.BYTE = UpdateMaskedRegister(GPIO0->PMR.BYTE,PORT0_PMR_MASK, PORT0_PMR_DEFAULT);
        #else
            GPIO0->PMR.BYTE = PORT0_PMR_DEFAULT;
        #endif
    #endif

    #ifdef PORT1_PDR_DEFAULT
        #ifdef PORT1_MASK
            GPIO1->PDR.BYTE = UpdateMaskedRegister(GPIO1->PDR.BYTE,PORT1_MASK, PORT1_PDR_DEFAULT);
        #else
            GPIO1->PDR.BYTE = PORT1_PDR_DEFAULT;
        #endif
    #endif

    #ifdef PORT1_PMR_DEFAULT
        #ifdef PORT1_PMR_MASK
            GPIO1->PMR.BYTE = UpdateMaskedRegister(GPIO1->PMR.BYTE,PORT1_PMR_MASK, PORT1_PMR_DEFAULT);
        #else
            GPIO1->PMR.BYTE = PORT1_PMR_DEFAULT;
        #endif
    #endif

    #ifdef PORT2_PDR_DEFAULT
        #ifdef PORT2_MASK
            GPIO2->PDR.BYTE = UpdateMaskedRegister(GPIO2->PDR.BYTE,PORT2_MASK, PORT2_PDR_DEFAULT);
        #else
            GPIO2->PDR.BYTE = PORT2_PDR_DEFAULT;
        #endif
    #endif

    #ifdef PORT2_PMR_DEFAULT
        #ifdef PORT2_PMR_MASK
            GPIO2->PMR.BYTE = UpdateMaskedRegister(GPIO2->PMR.BYTE,PORT2_PMR_MASK, PORT2_PMR_DEFAULT);
        #else
            GPIO2->PMR.BYTE = PORT2_PMR_DEFAULT;
        #endif
    #endif


    #ifdef PORT3_PDR_DEFAULT
        #ifdef PORT3_MASK
            GPIO3->PDR.BYTE = UpdateMaskedRegister(GPIO3->PDR.BYTE,PORT3_MASK, PORT3_PDR_DEFAULT);
        #else
            GPIO3->PDR.BYTE = PORT3_PDR_DEFAULT;
        #endif
    #endif

    #ifdef PORT3_PMR_DEFAULT
        #ifdef PORT3_PMR_MASK
            GPIO3->PMR.BYTE = UpdateMaskedRegister(GPIO3->PMR.BYTE,PORT3_PMR_MASK, PORT3_PMR_DEFAULT);
        #else
            GPIO3->PMR.BYTE = PORT3_PMR_DEFAULT;
        #endif
    #endif

    #ifdef PORT4_PDR_DEFAULT
        #ifdef PORT4_MASK
            GPIO4->PDR.BYTE = UpdateMaskedRegister(GPIO4->PDR.BYTE,PORT4_MASK, PORT4_PDR_DEFAULT);
        #else
            GPIO4->PDR.BYTE = PORT4_PDR_DEFAULT;
        #endif
    #endif

    #ifdef PORT4_PMR_DEFAULT
        #ifdef PORT4_PMR_MASK
            GPIO4->PMR.BYTE = UpdateMaskedRegister(GPIO4->PMR.BYTE,PORT4_PMR_MASK, PORT4_PMR_DEFAULT);
        #else
            GPIO4->PMR.BYTE = PORT4_PMR_DEFAULT;
        #endif
    #endif

    #ifdef PORT5_PDR_DEFAULT
        #ifdef PORT5_MASK
            GPIO5->PDR.BYTE = UpdateMaskedRegister(GPIO5->PDR.BYTE,PORT5_MASK, PORT5_PDR_DEFAULT);
        #else
            GPIO5->PDR.BYTE = PORT5_PDR_DEFAULT;
        #endif
    #endif

    #ifdef PORT5_PMR_DEFAULT
        #ifdef PORT5_PMR_MASK
            GPIO5->PMR.BYTE = UpdateMaskedRegister(GPIO5->PMR.BYTE,PORT5_PMR_MASK, PORT5_PMR_DEFAULT);
        #else
            GPIO5->PMR.BYTE = PORT5_PMR_DEFAULT;
        #endif
    #endif

    #ifdef PORT6_PDR_DEFAULT
        #ifdef PORT6_MASK
            GPIO6->PDR.BYTE = UpdateMaskedRegister(GPIO6->PDR.BYTE,PORT6_MASK, PORT6_PDR_DEFAULT);
        #else
            GPIO6->PDR.BYTE = PORT6_PDR_DEFAULT;
        #endif
    #endif

    #ifdef PORT6_PMR_DEFAULT
        #ifdef PORT6_ICR_MASK
            GPIO6->PMR.BYTE = UpdateMaskedRegister(GPIO6->PMR.BYTE,PORT6_PMR_MASK, PORT6_PMR_DEFAULT);
        #else
            GPIO6->PMR.BYTE = PORT6_PMR_DEFAULT;
        #endif
    #endif

    #ifdef PORT7_PDR_DEFAULT
        #ifdef PORT7_MASK
            GPIO7->PDR.BYTE = UpdateMaskedRegister(GPIO7->PDR.BYTE,PORT7_MASK, PORT7_PDR_DEFAULT);
        #else
            GPIO7->PDR.BYTE = PORT7_PDR_DEFAULT;
        #endif
    #endif

    #ifdef PORT7_PMR_DEFAULT
        #ifdef PORT7_PMR_MASK
            GPIO7->PMR.BYTE = UpdateMaskedRegister(GPIO7->PMR.BYTE,PORT7_PMR_MASK, PORT7_PMR_DEFAULT);
        #else
            GPIO7->PMR.BYTE = PORT7_PMR_DEFAULT;
        #endif
    #endif

    #ifdef PORT8_PDR_DEFAULT
        #ifdef PORT8_MASK
            GPIO8->PDR.BYTE = UpdateMaskedRegister(GPIO8->PDR.BYTE,PORT8_MASK, PORT8_PDR_DEFAULT);
        #else
            GPIO8->PDR.BYTE = PORT8_PDR_DEFAULT;
        #endif
    #endif

    #ifdef PORT8_PMR_DEFAULT
        #ifdef PORT8_PMR_MASK
            GPIO8->PMR.BYTE = UpdateMaskedRegister(GPIO8->PMR.BYTE,PORT8_PMR_MASK, PORT8_PMR_DEFAULT);
        #else
            GPIO8->PMR.BYTE = PORT8_PMR_DEFAULT;
        #endif
    #endif

    #ifdef PORT9_PDR_DEFAULT
        #ifdef PORT9_MASK
            GPIO9->PDR.BYTE = UpdateMaskedRegister(GPIO9->PDR.BYTE,PORT9_MASK, PORT9_PDR_DEFAULT);
        #else
            GPIO9->PDR.BYTE = PORT9_PDR_DEFAULT;
        #endif
    #endif

    #ifdef PORT9_PMR_DEFAULT
        #ifdef PORT9_PMR_MASK
            GPIO9->PMR.BYTE = UpdateMaskedRegister(GPIO9->PMR.BYTE,PORT9_PMR_MASK, PORT9_PMR_DEFAULT);
        #else
            GPIO9->PMR.BYTE = PORT9_PMR_DEFAULT;
        #endif
    #endif

    #ifdef PORTA_PDR_DEFAULT
        #ifdef PORTA_MASK
            GPIOA->PDR.BYTE = UpdateMaskedRegister(GPIOA->PDR.BYTE,PORTA_MASK, PORTA_PDR_DEFAULT);
        #else
            GPIOA->PDR.BYTE = PORTA_PDR_DEFAULT;
        #endif
    #endif

    #ifdef PORTA_PMR_DEFAULT
        #ifdef PORTA_PMR_MASK
            GPIOA->PMR.BYTE = UpdateMaskedRegister(GPIOA->PMR.BYTE,PORTA_PMR_MASK, PORTA_PMR_DEFAULT);
        #else
            GPIOA->PMR.BYTE = PORTA_PMR_DEFAULT;
        #endif
    #endif

    #ifdef PORTB_PDR_DEFAULT
        #ifdef PORTB_MASK
            GPIOB->PDR.BYTE = UpdateMaskedRegister(GPIOB->PDR.BYTE,PORTB_MASK, PORTB_PDR_DEFAULT);
        #else
            GPIOB->PDR.BYTE = PORTB_PDR_DEFAULT;
        #endif
    #endif

    #ifdef PORTB_PMR_DEFAULT
        #ifdef PORTB_PMR_MASK
            GPIOB->PMR.BYTE = UpdateMaskedRegister(GPIOB->PMR.BYTE,PORTB_PMR_MASK, PORTB_PMR_DEFAULT);
        #else
            GPIOB->PMR.BYTE = PORTB_PMR_DEFAULT;
        #endif
    #endif

    #ifdef PORTC_PDR_DEFAULT
        #ifdef PORTC_MASK
            GPIOC->PDR.BYTE = UpdateMaskedRegister(GPIOC->PDR.BYTE,PORTC_MASK, PORTC_PDR_DEFAULT);
        #else
            GPIOC->PDR.BYTE = PORTC_PDR_DEFAULT;
        #endif
    #endif

    #ifdef PORTC_PMR_DEFAULT
        #ifdef PORTC_PMR_MASK
            GPIOC->PMR.BYTE = UpdateMaskedRegister(GPIOC->PMR.BYTE,PORTC_PMR_MASK, PORTC_PMR_DEFAULT);
        #else
            GPIOC->PMR.BYTE = PORTC_PMR_DEFAULT;
        #endif
    #endif

    #ifdef PORTD_PDR_DEFAULT
        #ifdef PORTD_MASK
            GPIOD->PDR.BYTE = UpdateMaskedRegister(GPIOD->PDR.BYTE,PORTD_MASK, PORTD_PDR_DEFAULT);
        #else
            GPIOD->PDR.BYTE = PORTD_PDR_DEFAULT;
        #endif
    #endif

    #ifdef PORTD_PMR_DEFAULT
        #ifdef PORTD_PMR_MASK
            GPIOD->PMR.BYTE = UpdateMaskedRegister(GPIOD->PMR.BYTE,PORTD_PMR_MASK, PORTD_PMR_DEFAULT);
        #else
            GPIOD->PMR.BYTE = PORTD_PMR_DEFAULT;
        #endif
    #endif

    #ifdef PORTE_PDR_DEFAULT
        #ifdef PORTE_MASK
            GPIOE->PDR.BYTE = UpdateMaskedRegister(GPIOE->PDR.BYTE,PORTE_MASK, PORTE_PDR_DEFAULT);
        #else
            GPIOE->PDR.BYTE = PORTE_PDR_DEFAULT;
        #endif
    #endif

    #ifdef PORTE_PMR_DEFAULT
        #ifdef PORTE_PMR_MASK
            GPIOE->PMR.BYTE = UpdateMaskedRegister(GPIOE->PMR.BYTE,PORTE_PMR_MASK, PORTE_PMR_DEFAULT);
        #else
            GPIOE->PMR.BYTE = PORTE_PMR_DEFAULT;
        #endif
    #endif


    #if (GPIO_PROTECTION_FEATURE == ENABLED)
		MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();
    #endif
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method configures port pin to particular state
 *    @details  Port pin are configured particular state as par the parameter are passed.
 *              Interrupt are disabled  before writing into register and enabled after writing
 *    @param    port: Defines the specific port
 *    @param    pin:  Defines the specific pin
 *    @param    type: Defines the specific type the selected pin will configure as
 */
void Gpio__PinConfig(GPIO_PORT_TYPE port,uint8 pin,GPIO_PIN_MODE_TYPE type)
{
    volatile GPIO_TYPE __sfr * port_ptr;
    volatile ODR_TYPE __sfr * portodr_ptr;
	#if (GPIO_PROTECTION_FEATURE == ENABLED)
    	MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();
	#endif

    if (Gpio__Validate(port,pin) == PASS)
    {
        port_ptr = GPIO_REG[port];
        portodr_ptr = ODR_REG[port];

        #if (GPIO_PROTECTION_FEATURE == ENABLED)
        	MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
        #endif

        switch (type)
        {
            case SPECIAL_FUNCTION_OPEN_DRAIN:
                port_ptr->PMR.BYTE |= GPIO_SET_MASK[pin];
                if (pin <= 3)
                {
                    portodr_ptr->ODR0.BYTE |= (1 << (pin * 2));
                }
                else
                {
                    portodr_ptr->ODR1.BYTE |= (1 << ((pin - 4) * 2));
                }
                if (port < PORTD)
                {
                	PORT_PIN_BASE[port * 8 + pin] &= ~ISEL_SET_MASK;
                }
                else
                {
                	PORT_PIN_BASE[(port + 1) * 8 + pin] &= ~ISEL_SET_MASK;
                }

                break;
            case SPECIAL_FUNCTION_PUSH_PULL:

                port_ptr->PMR.BYTE |= GPIO_SET_MASK[pin];
                if (pin <= 3)
                {
                    portodr_ptr->ODR0.BYTE &= ~(1 << (pin * 2));
                }
                else
                {
                    portodr_ptr->ODR1.BYTE &= ~(1 << ((pin - 4) * 2));
                }
                if (port < PORTD)
                {
                	PORT_PIN_BASE[port * 8 + pin] |= ISEL_SET_MASK;
                }
                else
                {
                	PORT_PIN_BASE[(port + 1) * 8 + pin] |= ISEL_SET_MASK;
                }

                break;
            case OUTPUT_OPEN_DRAIN:
                port_ptr->PDR.BYTE |= GPIO_SET_MASK[pin];
                port_ptr->PMR.BYTE &= GPIO_CLR_MASK[pin];
                if (pin <= 3)
                {
                    portodr_ptr->ODR0.BYTE |= (1 << (pin * 2));
                }
                else
                {
                    portodr_ptr->ODR1.BYTE |= (1 << ((pin - 4) * 2));
                }
                if (port < PORTD)
                {
                	PORT_PIN_BASE[port * 8 + pin] &= ~ISEL_SET_MASK;
                }
                else
                {
                	PORT_PIN_BASE[(port + 1) * 8 + pin] &= ~ISEL_SET_MASK;
                }

                break;
            case OUTPUT_PUSHPULL:
                port_ptr->PDR.BYTE |= GPIO_SET_MASK[pin];
                port_ptr->PMR.BYTE &= GPIO_CLR_MASK[pin];
                if (pin <= 3)
                {
                    portodr_ptr->ODR0.BYTE &=~(1 << (pin * 2));
                }
                else
                {
                    portodr_ptr->ODR1.BYTE &= ~(1 << ((pin - 4) * 2));
                }
                if (port < PORTD)
                {
                	PORT_PIN_BASE[port * 8 + pin] &= ~ISEL_SET_MASK;
                }
                else
                {
                	PORT_PIN_BASE[(port + 1) * 8 + pin] &= ~ISEL_SET_MASK;
                }
                break;
            case INPUT_ANALOG:
                port_ptr->PDR.BYTE &= GPIO_CLR_MASK[pin];
                port_ptr->PMR.BYTE &= GPIO_CLR_MASK[pin];
                port_ptr->PCR.BYTE &= GPIO_CLR_MASK[pin];
                if (port < PORTD)
                {
                	PORT_PIN_BASE[port * 8 + pin] &= ~ISEL_SET_MASK;
                }
                else
                {
                	PORT_PIN_BASE[(port + 1) * 8 + pin] &= ~ISEL_SET_MASK;
                }
                if (port < PORTD)
                {
                	PORT_PIN_BASE[port * 8 + pin] |= ASEL_SET_MASK;
                }
                else
                {
                	PORT_PIN_BASE[(port + 1) * 8 + pin] |= ASEL_SET_MASK;
                }

                break;
            case INPUT_PULLDOWN:
            case INPUT_FLOAT:
                port_ptr->PDR.BYTE &= GPIO_CLR_MASK[pin];
                port_ptr->PMR.BYTE &= GPIO_CLR_MASK[pin];
                port_ptr->PCR.BYTE &= GPIO_CLR_MASK[pin];
                if (port < PORTD)
                {
                	PORT_PIN_BASE[port * 8 + pin] &= ~ISEL_SET_MASK;
                }
                else
                {
                	PORT_PIN_BASE[(port + 1) * 8 + pin] &= ~ISEL_SET_MASK;
                }
                break;

            case INPUT_PULLUP:
                port_ptr->PDR.BYTE &= GPIO_CLR_MASK[pin];
                port_ptr->PMR.BYTE &= GPIO_CLR_MASK[pin];
                port_ptr->PCR.BYTE |= GPIO_SET_MASK[pin];
                if (port < PORTD)
                {
                	PORT_PIN_BASE[port * 8 + pin] &= ~ISEL_SET_MASK;
                }
                else
                {
                	PORT_PIN_BASE[(port + 1) * 8 + pin] &= ~ISEL_SET_MASK;
                }
                break;

            default:
                port_ptr->PDR.BYTE &= GPIO_CLR_MASK[pin];
                port_ptr->PMR.BYTE &= GPIO_CLR_MASK[pin];
                break;
        }

        #if (GPIO_PROTECTION_FEATURE == ENABLED)
        	MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();
        #endif

    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method writes in a Port bit
 *    @details  Interrupt are disabled before assigning value to register and enabled after
 *              value is assigned
 *    @param    port: Defines the specific port
 *    @param    pin :  Defines the specific pin
 *    @param    value: Defines the value to be written on the port-bit
 */
void Gpio__PinWrite(GPIO_PORT_TYPE port,uint8 pin,BOOL_TYPE value)
{
    volatile GPIO_TYPE * port_ptr;
	#if (GPIO_PROTECTION_FEATURE == ENABLED)
    	MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();
	#endif
    if (Gpio__Validate(port,pin) == PASS)
    {
        port_ptr = (volatile GPIO_TYPE *)GPIO_REG[port];
        #if (GPIO_PROTECTION_FEATURE == ENABLED)
        MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
        #endif
        if (value)
        {
            port_ptr->PODR.BYTE |= GPIO_SET_MASK[pin];
        }
        else
        {
            port_ptr->PODR.BYTE &= GPIO_CLR_MASK[pin];
        }
        #if (GPIO_PROTECTION_FEATURE == ENABLED)
        	MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();
        #endif
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method reads from a Port bit.
 *    @param    port: Defines the specific port
 *    @param    pin:  Defines the specific pin
 *    @return   pin status ON or OFF
 */
BOOL_TYPE Gpio__PinRead(GPIO_PORT_TYPE port,uint8 pin)
{
    if (Gpio__Validate(port,pin) == PASS)
    {
        if (BIT_TEST(GPIO_REG[port]->PIDR.BYTE,pin))          // If the related port-bit is in HIGH level
        {
            return(TRUE);                           // Change the response to TRUE
        }
    }
    return (FALSE);
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method configures an entire port
 *    @details  Port are configured to particular state as par the parameter are passed.
 *              Interrupt are disabled  before writing into register and enabled after writing
 *    @param    port: Defines the specific port
 *    @param    type: Defines the specific type the selected port will configure as
 */
void Gpio__PortConfig(GPIO_PORT_TYPE port,GPIO_PIN_MODE_TYPE type)
{
    volatile GPIO_TYPE __sfr * port_ptr;
    volatile ODR_TYPE __sfr * portodr_ptr;
    if (Gpio__Validate(port, 0) == PASS)
    {
        port_ptr = GPIO_REG[port];
        portodr_ptr = ODR_REG[port];
        switch (type)
        {
            case SPECIAL_FUNCTION_OPEN_DRAIN:
                port_ptr->PMR.BYTE = 0xFF;

                portodr_ptr->ODR0.BYTE = 0xFF;

                portodr_ptr->ODR1.BYTE = 0xFF;
                break;
            case SPECIAL_FUNCTION_PUSH_PULL:

                port_ptr->PMR.BYTE = 0xFF;
                portodr_ptr->ODR0.BYTE = 0x00;

                portodr_ptr->ODR1.BYTE = 0x00;

                break;
            case OUTPUT_OPEN_DRAIN:
                port_ptr->PDR.BYTE = 0xFF;
                port_ptr->PMR.BYTE = 0x00;

                portodr_ptr->ODR0.BYTE = 0xFF;

                portodr_ptr->ODR1.BYTE = 0xFF;

                break;
            case OUTPUT_PUSHPULL:
                port_ptr->PDR.BYTE = 0xFF;
                port_ptr->PMR.BYTE = 0x00;

                portodr_ptr->ODR0.BYTE = 0x00;
                portodr_ptr->ODR1.BYTE = 0x00;
                break;
            case INPUT_ANALOG:
                port_ptr->PDR.BYTE = 0x00;
                port_ptr->PMR.BYTE = 0x00;
                port_ptr->PCR.BYTE = 0x00;

                break;
            case INPUT_PULLDOWN:
            case INPUT_FLOAT:
                port_ptr->PDR.BYTE = 0x00;
                port_ptr->PMR.BYTE = 0x00;
                port_ptr->PCR.BYTE = 0x00;
                break;
            case INPUT_PULLUP:
                port_ptr->PDR.BYTE = 0x00;
                port_ptr->PMR.BYTE = 0x00;
                port_ptr->PCR.BYTE = 0xFF;
                break;

            default:
                port_ptr->PDR.BYTE = 0x00;
                port_ptr->PMR.BYTE = 0x00;
                break;
        }
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method writes to a port
 *    @param    port: Defines the specific port
 *    @param    mask: mask will specify which bit is to be affected of port(1 = will be affected, 0 = won't be affected)
 *    @param    value: Defines the value to be written on the port
 */
void Gpio__PortWrite(GPIO_PORT_TYPE port,PORT_DATA_TYPE mask, PORT_DATA_TYPE value)
{
    volatile GPIO_TYPE __sfr * port_ptr;
	#if (GPIO_PROTECTION_FEATURE == ENABLED)
    	MICRO_DECLARE_INTERRUPT_CONTEXT_LOCAL();
	#endif
    if (Gpio__Validate(port,0) == PASS)
    {

        port_ptr = GPIO_REG[port];
        PORT_DATA_TYPE aux;
        aux = mask & (~value);                          // it generates a sub-mask to clear bits

        #if (GPIO_PROTECTION_FEATURE == ENABLED)
        MICRO_SAVE_INTERRUPT_CONTEXT_LOCAL();
        #endif

        port_ptr->PODR.BYTE &= (~aux);                        // It clears the bits supposed to be clear
        aux = mask & value;                             // it generates a sub-mask to set bits
        port_ptr->PODR.BYTE |=  aux;                          // it sets the bits supposed to be set


        #if (GPIO_PROTECTION_FEATURE == ENABLED)
        	MICRO_RESTORE_INTERRUPT_CONTEXT_LOCAL();
        #endif
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method reads a port
 *    @param    port: Defines the specific port
 *    @return   read value of port
 */
PORT_DATA_TYPE Gpio__PortRead(GPIO_PORT_TYPE port)
{
    if (Gpio__Validate(port,0) == PASS)
    {
        return ((PORT_DATA_TYPE)GPIO_REG[port]->PIDR.BYTE);
    }
    else
    {
        return (0);
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * @brief This API validates the port and pin supported by the micro
 * @param port
 * @param pin
 * @return
 */
PASS_FAIL_TYPE Gpio__Validate(GPIO_PORT_TYPE port, uint8 pin)
{
    if ((port < GPIO_PORT_NUM) &&
        (pin < GPIO_MAX_PIN))
    {
        return (PASS);
    }
    else
    {
        return (FAIL);
    }
}

//---------------------------------------------------------------------------------------------------------------------
/**
 * Verify the configuration and state of a pin.
 * @param port = The port that has the pin.
 * @param pin = The pin number on the port.
 * @param type = The expected pin configuration.
 * @param state = The expected pin state.
 * @return TRUE if the configuration and output state matches what was expected; otherwise FALSE.
 */
BOOL_TYPE Gpio__CheckConfig(GPIO_PORT_TYPE port, uint8 pin, GPIO_PIN_MODE_TYPE type, BOOL_TYPE state)
{
    #if (GPIO_SR_FEATURE_TEST == ENABLED)
        BOOL_TYPE retval = FALSE;
        if (Gpio__Validate(port, pin) == PASS)
        {
            if (GpioCheckPinConfig(port, pin, type))
            {
                if ((type == OUTPUT_PUSHPULL) ||
                    ((type == OUTPUT_OPEN_DRAIN) && (state == FALSE)))
                {
                    // Read the actual pin state.
                    BOOL_TYPE aux = FALSE;
                    if (GPIO_REG[port]->PIDR.BYTE & GPIO_SET_MASK[pin])
                    {
                        aux = TRUE;
                    }

                    // Check if the actual pin state matches the expected pin state.
                    if (aux != state)
                    {
                        retval = FALSE;
                        //generate an exception when the GPIO data is corrupted
                        SRException__Queue(SREXCEPTION_GPIO_DATA_CORRUPTION, port, pin);
                    }
                    else
                    {
                        retval = TRUE;
                    }
                }
                else
                {
                    retval = TRUE;                      // If pin is configured other than output then it should return TRUE.
                }
            }
            else
            {
                //generate an exception if the configuration is mismatched
                SRException__Queue(SREXCEPTION_GPIO_CONFIGURATION_CORRUPTION, port, pin);
            }
        }
        return (retval);
    #else
        return TRUE;
    #endif
}

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================

#if ((defined(PORT0_PDR_DEFAULT) && defined(PORT0_MASK)) || (defined(PORT0_PMR_DEFAULT) && defined(PORT0_PMR_MASK)) ||  \
     (defined(PORT1_PDR_DEFAULT) && defined(PORT1_MASK)) || (defined(PORT1_PMR_DEFAULT) && defined(PORT1_PMR_MASK)) ||  \
     (defined(PORT2_PDR_DEFAULT) && defined(PORT2_MASK)) || (defined(PORT2_PMR_DEFAULT) && defined(PORT2_PMR_MASK)) ||  \
     (defined(PORT3_PDR_DEFAULT) && defined(PORT3_MASK)) || (defined(PORT3_PMR_DEFAULT) && defined(PORT3_PMR_MASK)) ||  \
     (defined(PORT4_PDR_DEFAULT) && defined(PORT4_MASK)) || (defined(PORT4_PMR_DEFAULT) && defined(PORT4_PMR_MASK)) ||  \
     (defined(PORT5_PDR_DEFAULT) && defined(PORT5_MASK)) || (defined(PORT5_PMR_DEFAULT) && defined(PORT5_PMR_MASK)) ||  \
     (defined(PORT6_PDR_DEFAULT) && defined(PORT6_MASK)) || (defined(PORT6_PMR_DEFAULT) && defined(PORT6_PMR_MASK)) ||  \
     (defined(PORT7_PDR_DEFAULT) && defined(PORT7_MASK)) || (defined(PORT7_PMR_DEFAULT) && defined(PORT7_PMR_MASK)) ||  \
     (defined(PORT8_PDR_DEFAULT) && defined(PORT8_MASK)) || (defined(PORT8_PMR_DEFAULT) && defined(PORT8_PMR_MASK)) ||  \
     (defined(PORT9_PDR_DEFAULT) && defined(PORT9_MASK)) || (defined(PORT9_PMR_DEFAULT) && defined(PORT9_PMR_MASK)) ||  \
     (defined(PORTA_PDR_DEFAULT) && defined(PORTA_MASK)) || (defined(PORTA_PMR_DEFAULT) && defined(PORTA_PMR_MASK)) ||  \
     (defined(PORTB_PDR_DEFAULT) && defined(PORTB_MASK)) || (defined(PORTB_PMR_DEFAULT) && defined(PORTB_PMR_MASK)) ||  \
     (defined(PORTC_PDR_DEFAULT) && defined(PORTC_MASK)) || (defined(PORTC_PMR_DEFAULT) && defined(PORTC_PMR_MASK)) ||  \
     (defined(PORTD_PDR_DEFAULT) && defined(PORTD_MASK)) || (defined(PORTD_PMR_DEFAULT) && defined(PORTD_PMR_MASK)) ||  \
     (defined(PORTE_PDR_DEFAULT) && defined(PORTE_MASK)) || (defined(PORTE_PMR_DEFAULT) && defined(PORTE_PMR_MASK)) ||  \
     (defined(PORTF_PDR_DEFAULT) && defined(PORTF_MASK)) || (defined(PORTF_PMR_DEFAULT) && defined(PORTF_PMR_MASK)) ||  \
     (defined(PORTH_PDR_DEFAULT) && defined(PORTH_MASK)) || (defined(PORTH_PMR_DEFAULT) && defined(PORTH_PMR_MASK)) ||  \
     (defined(PORTJ_PDR_DEFAULT) && defined(PORTJ_MASK)) || (defined(PORTJ_PMR_DEFAULT) && defined(PORTJ_PMR_MASK)) ||  \
     (defined(PORTK_PDR_DEFAULT) && defined(PORTK_MASK)) || (defined(PORTK_PMR_DEFAULT) && defined(PORTK_PMR_MASK)) ||  \
     (defined(PORTL_PDR_DEFAULT) && defined(PORTL_MASK)) || (defined(PORTL_PMR_DEFAULT) && defined(PORTL_PMR_MASK)))
//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    This method updates a byte based on a mask
 *    @param    current: port data directions current value
 *    @param    mask: mask will specify which bit is to be affected of port(1 = will be affected, 0 = won't be affected
 *    @param    value: new value to be set port data direction register
 *    @return   uint8 updated register
 */
static uint8 UpdateMaskedRegister(uint8 current,uint8 mask, uint8 value)
{
    uint8 reg;
    uint8 aux;
    aux = mask & (~value);                          // it generates a sub-mask to clear bits
    reg = current & (~aux);
    aux = mask & value;                             // it generates a sub-mask to set bits
    reg = reg | aux;                                // it sets the bits supposed to be set
    return (reg);
}
#endif


//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief    Check the configuration of a Gpio Port bit
 *    @details  This function is used to determine whether the particular Gpio pin was configured properly.
 *  @details  Port are configured to particular state as par the parameter are passed.
 *                        Pin position is obtained by updating table SR_GPIO_PINS_DEF in SRGpio_prm.h
 *    @return   BOOL_TYPE
 *              @retval TRUE(1)  means configuration matches
 *              @retval FALSE(0) means configuration different them the expected.
 */
#if (GPIO_SR_FEATURE_TEST == ENABLED)
static BOOL_TYPE GpioCheckPinConfig(GPIO_PORT_TYPE port,uint8 pin,GPIO_PIN_MODE_TYPE type)
{
    BOOL_TYPE retval = FALSE;
    volatile GPIO_TYPE __sfr * port_ptr = GPIO_REG[port];
    volatile ODR_TYPE __sfr * odr_ptr = ODR_REG[port];
    switch (type)
    {
        case SPECIAL_FUNCTION_OPEN_DRAIN:
        case OUTPUT_OPEN_DRAIN:
            retval = (BOOL_TYPE)((port_ptr->PDR.BYTE & GPIO_SET_MASK[pin]) != 0);
            if (pin < 4)
            {
                retval &= (BOOL_TYPE)((odr_ptr->ODR0.BYTE & GPIO_SET_MASK[2 * pin]) != 0);        //lint !e923 Suppress Info: cast from pointer to unsigned long [Encompasses MISRA 2004 Rule 11.1], [MISRA 2004 Rule 11.3]
            }
            else
            {
                retval &= (BOOL_TYPE)((odr_ptr->ODR1.BYTE & GPIO_SET_MASK[2 * (pin - 4)]) != 0);  //lint !e923 Suppress Info: cast from pointer to unsigned long [Encompasses MISRA 2004 Rule 11.1], [MISRA 2004 Rule 11.3]
            }
            break;

        case SPECIAL_FUNCTION_PUSH_PULL:
        case OUTPUT_PUSHPULL:
            retval = (BOOL_TYPE)((port_ptr->PDR.BYTE & GPIO_SET_MASK[pin]) != 0);
            if (pin < 4)
            {
                retval &= (BOOL_TYPE)((odr_ptr->ODR0.BYTE & GPIO_SET_MASK[2 * pin]) == 0);        //lint !e923 Suppress Info: cast from pointer to unsigned long [Encompasses MISRA 2004 Rule 11.1], [MISRA 2004 Rule 11.3]
            }
            else
            {
                retval &= (BOOL_TYPE)((odr_ptr->ODR1.BYTE & GPIO_SET_MASK[2 * (pin - 4)]) == 0);  //lint !e923 Suppress Info: cast from pointer to unsigned long [Encompasses MISRA 2004 Rule 11.1], [MISRA 2004 Rule 11.3]
            }
            break;

        case INPUT_ANALOG:
            if ((port_ptr->PDR.BYTE & GPIO_SET_MASK[pin]) == 0)
            {
                retval = TRUE;
            }
            break;

        case INPUT_FLOAT:
        case INPUT_PULLUP:
        case INPUT_PULLDOWN:
            if ((port_ptr->PDR.BYTE & GPIO_SET_MASK[pin]) == 0)
            {
                retval = TRUE;
            }
            break;

        default:
            break;
    }
    return (retval);
}
#endif
