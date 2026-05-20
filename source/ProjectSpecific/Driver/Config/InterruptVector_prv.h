/**
 *    @file     InterruptVector_prv.h
 *    @defgroup   CLASS_B
 *  @brief    This file contains configurable section for handling ISR routines in application.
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
#ifndef INTERRUPTVECTOR_PRV_H_
    #define INTERRUPTVECTOR_PRV_H_

#include "LowPower.h"
#include "Micro.h"
#include "SRMain.h"
#include "ExtInterrupt.h"
#include "Uart.h"
#include "SRMCPwm.h"
#include "SRMCAtod.h"
#include "Timer.h"
#include "IntMgr.h"
//#include "Spi.h"
//#include "I2c.h"

extern void  _stext();

#define INTERRUPT_VECTOR_RTOS   ENABLED
//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================
/**
 * Serviced by Drivers
 */
#if(MICRO_SR_FEATURE_TEST == ENABLED)
    #define   INTERRUPTVECTOR__CAC_MENDF          Micro__IndependentClockISR
#endif


#if(EXTINTERRUPT_CH0_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__ICU_IRQ0               IntMgr__ExtInterruptIRQ0
#endif
#if(EXTINTERRUPT_CH1_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__ICU_IRQ1               IntMgr__ExtInterruptIRQ1
#endif
#if(EXTINTERRUPT_CH2_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__ICU_IRQ2               IntMgr__ExtInterruptIRQ2
#endif
#if(EXTINTERRUPT_CH3_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__ICU_IRQ3               IntMgr__ExtInterruptIRQ3
#endif
#if(EXTINTERRUPT_CH4_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__ICU_IRQ4               IntMgr__ExtInterruptIRQ4
#endif
#if(EXTINTERRUPT_CH5_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__ICU_IRQ5               IntMgr__ExtInterruptIRQ5
#endif
#if(EXTINTERRUPT_CH6_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__ICU_IRQ6               IntMgr__ExtInterruptIRQ6
#endif
#if(EXTINTERRUPT_CH7_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__ICU_IRQ7               IntMgr__ExtInterruptIRQ7
#endif

#define   INTERRUPTVECTOR__S12AD1_S12ADI1         SRMCAtod__ISR

#if(TIMER0_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__MTU0_TGIA0         IntMgr__Timer0IrqHandler
    #define   INTERRUPTVECTOR__MTU0_TGIB0         IntMgr__Timer0IrqHandler
    #define   INTERRUPTVECTOR__MTU0_TGIC0         IntMgr__Timer0IrqHandler
    #define   INTERRUPTVECTOR__MTU0_TGID0         IntMgr__Timer0IrqHandler
  //#define   INTERRUPTVECTOR__MTU0_TCIV0         Micro__Trap
  //#define   INTERRUPTVECTOR__MTU0_TGIE0         Micro__Trap
  //#define   INTERRUPTVECTOR__MTU0_TGIF0         Micro__Trap
#endif
#if(TIMER1_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__MTU1_TGIA1         IntMgr__Timer1IrqHandler
    #define   INTERRUPTVECTOR__MTU1_TGIB1         IntMgr__Timer1IrqHandler
  //#define   INTERRUPTVECTOR__MTU1_TCIV1         Micro__Trap
  //#define   INTERRUPTVECTOR__MTU1_TCIU1         Micro__Trap
#endif
#if(TIMER2_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__MTU2_TGIA2         LowPower__Timer2IrqHandler
    #define   INTERRUPTVECTOR__MTU2_TGIB2         IntMgr__Timer2IrqHandler
  //#define   INTERRUPTVECTOR__MTU2_TCIV2         Micro__Trap
  //#define   INTERRUPTVECTOR__MTU2_TCIU2         Micro__Trap
#endif
#if(TIMER3_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__MTU3_TGIA3         IntMgr__Timer3IrqHandler
    #define   INTERRUPTVECTOR__MTU3_TGIB3         IntMgr__Timer3IrqHandler
    #define   INTERRUPTVECTOR__MTU3_TGIC3         IntMgr__Timer3IrqHandler
    #define   INTERRUPTVECTOR__MTU3_TGID3         IntMgr__Timer3IrqHandler
    #define   INTERRUPTVECTOR__MTU3_TCIV3         IntMgr__Timer3IrqHandler
#endif
#if(TIMER4_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__MTU4_TGIA4         SRMCPwm__PwmISR
    #define   INTERRUPTVECTOR__MTU4_TGIB4         SRMCPwm__PwmISR
    #define   INTERRUPTVECTOR__MTU4_TGIC4         SRMCPwm__PwmISR
    #define   INTERRUPTVECTOR__MTU4_TGID4         SRMCPwm__PwmISR
    #define   INTERRUPTVECTOR__MTU4_TCIV4         SRMCPwm__PwmISR
#endif
#if(TIMER5_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__MTU5_TGIU5         IntMgr__Timer5IrqHandler
    #define   INTERRUPTVECTOR__MTU5_TGIV5         IntMgr__Timer5IrqHandler
    #define   INTERRUPTVECTOR__MTU5_TGIW5         IntMgr__Timer5IrqHandler
#endif
#if(TIMER6_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__MTU6_TGIA6         IntMgr__Timer6IrqHandler
    #define   INTERRUPTVECTOR__MTU6_TGIB6         IntMgr__Timer6IrqHandler
    #define   INTERRUPTVECTOR__MTU6_TGIC6         IntMgr__Timer6IrqHandler
    #define   INTERRUPTVECTOR__MTU6_TGID6         IntMgr__Timer6IrqHandler
    #define   INTERRUPTVECTOR__MTU6_TCIV6         IntMgr__Timer6IrqHandler
#endif
#if(TIMER7_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__MTU7_TGIA7         IntMgr__Timer7IrqHandler
    #define   INTERRUPTVECTOR__MTU7_TGIB7         IntMgr__Timer7IrqHandler
    #define   INTERRUPTVECTOR__MTU7_TGIC7         IntMgr__Timer7IrqHandler
    #define   INTERRUPTVECTOR__MTU7_TGID7         IntMgr__Timer7IrqHandler
  //#define   INTERRUPTVECTOR__MTU7_TCIV7         Micro__Trap
#endif
#if(TIMER9_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__MTU9_TGIA9         IntMgr__Timer9IrqHandler
    #define   INTERRUPTVECTOR__MTU9_TGIB9         IntMgr__Timer9IrqHandler
    #define   INTERRUPTVECTOR__MTU9_TGIC9         IntMgr__Timer9IrqHandler
    #define   INTERRUPTVECTOR__MTU9_TGID9         IntMgr__Timer9IrqHandler
    #define   INTERRUPTVECTOR__MTU9_TCIV9         IntMgr__Timer9IrqHandler
    #define   INTERRUPTVECTOR__MTU9_TGIE9         IntMgr__Timer9IrqHandler
    #define   INTERRUPTVECTOR__MTU9_TGIF9         IntMgr__Timer9IrqHandler
#endif

#if(UART1_PERIPHERAL == ENABLED)
    #define   INTERRUPTVECTOR__SCI1_ERI1            Uart__Uart1ErrISR
    #define   INTERRUPTVECTOR__SCI1_RXI1            Uart__Uart1RxISR
    #define   INTERRUPTVECTOR__SCI1_TXI1            Uart__Uart1TxISR
  //#define   INTERRUPTVECTOR__SCI1_TEI1            Micro__Trap
#elif(SPI1_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__SCI1_ERI1            Spi1__ErrInterruptHandler
    #define   INTERRUPTVECTOR__SCI1_RXI1            Spi1__RxInterruptHandler
    #define   INTERRUPTVECTOR__SCI1_TXI1            Spi1__TxInterruptHandler
    #define   INTERRUPTVECTOR__SCI1_TEI1            Micro__Trap
#elif(I2C1_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__SCI1_ERI1            Micro__Trap
    #define   INTERRUPTVECTOR__SCI1_RXI1            I2c1__RxInterruptHandler
    #define   INTERRUPTVECTOR__SCI1_TXI1            I2c1__TxInterruptHandler
    #define   INTERRUPTVECTOR__SCI1_TEI1            I2c1__TeiInterruptHandler
#endif
#if(UART5_PERIPHERAL == ENABLED)
    #define   INTERRUPTVECTOR__SCI5_ERI5            Uart__Uart5ErrISR
    #define   INTERRUPTVECTOR__SCI5_RXI5            Uart__Uart5RxISR
    #define   INTERRUPTVECTOR__SCI5_TXI5            Uart__Uart5TxISR
  //#define   INTERRUPTVECTOR__SCI5_TEI5             Micro__Trap
#elif(SPI5_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__SCI5_ERI5            Spi5__ErrInterruptHandler
    #define   INTERRUPTVECTOR__SCI5_RXI5            Spi5__RxInterruptHandler
    #define   INTERRUPTVECTOR__SCI5_TXI5            Spi5__TxInterruptHandler
    #define   INTERRUPTVECTOR__SCI5_TEI5            Micro__Trap
#elif(I2C5_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__SCI5_ERI5            Micro__Trap
    #define   INTERRUPTVECTOR__SCI5_RXI5            I2c5__RxInterruptHandler
    #define   INTERRUPTVECTOR__SCI5_TXI5            I2c5__TxInterruptHandler
    #define   INTERRUPTVECTOR__SCI5_TEI5            I2c5__TeiInterruptHandler
#endif
#if(UART6_PERIPHERAL == ENABLED)
    #define   INTERRUPTVECTOR__SCI6_ERI6            Uart__Uart6ErrISR
    #define   INTERRUPTVECTOR__SCI6_RXI6            Uart__Uart6RxISR
    #define   INTERRUPTVECTOR__SCI6_TXI6            Uart__Uart6TxISR
    #define   INTERRUPTVECTOR__SCI6_TEI6            Micro__Trap
#elif(SPI6_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__SCI6_ERI6            Spi6__ErrInterruptHandler
    #define   INTERRUPTVECTOR__SCI6_RXI6            Spi6__RxInterruptHandler
    #define   INTERRUPTVECTOR__SCI6_TXI6            Spi6__TxInterruptHandler
    #define   INTERRUPTVECTOR__SCI6_TEI6            Micro__Trap
#elif(I2C6_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__SCI6_ERI6            Micro__Trap
    #define   INTERRUPTVECTOR__SCI6_RXI6            I2c6__RxInterruptHandler
    #define   INTERRUPTVECTOR__SCI6_TXI6            I2c6__TxInterruptHandler
    #define   INTERRUPTVECTOR__SCI6_TEI6            I2c6__TeiInterruptHandler
#endif
#if(I2C0_FEATURE == ENABLED)
    #define   INTERRUPTVECTOR__RIIC0_EEI0           I2c0__ErrInterruptHandler
    #define   INTERRUPTVECTOR__RIIC0_RXI0           I2c0__RxInterruptHandler
    #define   INTERRUPTVECTOR__RIIC0_TXI0           I2c0__TxInterruptHandler
    #define   INTERRUPTVECTOR__RIIC0_TEI0           Micro__Trap
#endif


/**
 * ISR's not supported by Drivers
 * Keep commented the unused ISR's for code optimization
 *
 */
//#define   INTERRUPTVECTOR__BUSERROR               Micro__Trap
//#define   INTERRUPTVECTOR__FCU_FRDYI              Micro__Trap
//#define   INTERRUPTVECTOR__ICU                    Micro__Trap
//#define   INTERRUPTVECTOR__CMT1                   Micro__Trap
//#define   INTERRUPTVECTOR__CMT2                   Micro__Trap
//#define   INTERRUPTVECTOR__CMT3                   Micro__Trap
//#define   INTERRUPTVECTOR__CAC_FERRF              Micro__Trap
//#define   INTERRUPTVECTOR__CAC_OVFF               Micro__Trap
//#define   INTERRUPTVECTOR__SPIEI0                 Micro__Trap
//#define   INTERRUPTVECTOR__SPRI0                  Micro__Trap
//#define   INTERRUPTVECTOR__SPTI0                  Micro__Trap
//#define   INTERRUPTVECTOR__SPII0                  Micro__Trap
//#define   INTERRUPTVECTOR__DOC_DOPCF              Micro__Trap
//#define   INTERRUPTVECTOR__LVD_LVD1_CMPA1         Micro__Trap
//#define   INTERRUPTVECTOR__LVD_LVD2_CMPA2         Micro__Trap
//#define   INTERRUPTVECTOR__S12AD_S12ADI           SRMCAtod__ISR
//#define   INTERRUPTVECTOR__S12AD_GBADI            Micro__Trap
//#define   INTERRUPTVECTOR__S12AD_GCADI            Micro__Trap
//#define   INTERRUPTVECTOR__S12AD1_GBADI1           Micro__Trap
//#define   INTERRUPTVECTOR__S12AD1_GCADI1           Micro__Trap
//#define   INTERRUPTVECTOR__CMPC0                  Micro__Trap
//#define   INTERRUPTVECTOR__CMPC1                  Micro__Trap
//#define   INTERRUPTVECTOR__CMPC2                  Micro__Trap
//#define   INTERRUPTVECTOR__S12AD2_S12ADI2          Micro__Trap
//#define   INTERRUPTVECTOR__S12AD2_GBADI2           Micro__Trap
//#define   INTERRUPTVECTOR__S12AD2_GCADI2           Micro__Trap
//#define   INTERRUPTVECTOR__POE_OEI1               Micro__Trap
//#define   INTERRUPTVECTOR__POE_OEI2               Micro__Trap
//#define   INTERRUPTVECTOR__POE_OEI3               Micro__Trap
//#define   INTERRUPTVECTOR__POE_OEI4               Micro__Trap
//#define   INTERRUPTVECTOR__POE_OEI5               Micro__Trap
//#define   INTERRUPTVECTOR__CMPC3                  Micro__Trap
//#define   INTERRUPTVECTOR__TMR0_CMIA0             Micro__Trap
//#define   INTERRUPTVECTOR__TMR0_CMIB0             Micro__Trap
//#define   INTERRUPTVECTOR__TMR0_OVI0              Micro__Trap
//#define   INTERRUPTVECTOR__TMR1_CMIA1             Micro__Trap
//#define   INTERRUPTVECTOR__TMR1_CMIB1             Micro__Trap
//#define   INTERRUPTVECTOR__TMR1_OVI1              Micro__Trap
//#define   INTERRUPTVECTOR__TMR2_CMIA2             Micro__Trap
//#define   INTERRUPTVECTOR__TMR2_CMIB2             Micro__Trap
//#define   INTERRUPTVECTOR__TMR2_OVI2              Micro__Trap
//#define   INTERRUPTVECTOR__TMR3_CMIA3             Micro__Trap
//#define   INTERRUPTVECTOR__TMR3_CMIB3             Micro__Trap
//#define   INTERRUPTVECTOR__TMR3_OVI3              Micro__Trap
//#define   INTERRUPTVECTOR__TMR4_CMIA4             Micro__Trap
//#define   INTERRUPTVECTOR__TMR4_CMIB4             Micro__Trap
//#define   INTERRUPTVECTOR__TMR4_OVI4              Micro__Trap
//#define   INTERRUPTVECTOR__TMR5_CMIA5             Micro__Trap
//#define   INTERRUPTVECTOR__TMR5_CMIB5             Micro__Trap
//#define   INTERRUPTVECTOR__TMR5_OVI5              Micro__Trap
//#define   INTERRUPTVECTOR__TMR6_CMIA6             Micro__Trap
//#define   INTERRUPTVECTOR__TMR6_CMIB6             Micro__Trap
//#define   INTERRUPTVECTOR__TMR6_OVI6              Micro__Trap
//#define   INTERRUPTVECTOR__TMR7_CMIA7             Micro__Trap
//#define   INTERRUPTVECTOR__TMR8_CMIB7             Micro__Trap
//#define   INTERRUPTVECTOR__TMR7_OVI7              Micro__Trap


#endif // INTERRUPTVECTOR_PRV_H_
