/**
 *  @file     InterruptVector.c
 *  @defgroup   CLASS_B
 *  @brief    This file contains the calling of interruptions functions
 *  @details  Interrupt function are called according to interrupt vector number.These interrupt
 *              function are defined in prm file and can be configured according to application.
 *
 *  @section    Applicable_Documents
 *                  List here all the applicable documents if needed. <tr>
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2015-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//-------------------------------------- Include Files ----------------------------------------------------------------
#include "C_Extensions.h"
#include "SRMain.h"
#include "InterruptVector_prv.h"

#ifndef INTERRUPT_VECTOR_RTOS
    #define INTERRUPT_VECTOR_RTOS   ENABLED
#endif

#if (INTERRUPT_VECTOR_RTOS == ENABLED)
    #include "RTOS.h"
#endif
//-------------------------------------- PRIVATE (Variables, Constants & Defines) -------------------------------------
#ifndef MICRO_RELOCATABLE_VECTOR_TABLE
    #define MICRO_RELOCATABLE_VECTOR_TABLE    DISABLED
#endif


__interrupt void InterruptVector__BUSERROR(void);
__interrupt void InterruptVector__FCU_FIFERR(void);
__interrupt void InterruptVector__FCU_FRDYI(void);
__interrupt void InterruptVector__ICU(void);
__interrupt void InterruptVector__CMT0(void);
__interrupt void InterruptVector__CMT1(void);
__interrupt void InterruptVector__CMT2(void);
__interrupt void InterruptVector__CMT3(void);
__interrupt void InterruptVector__CAC_FERRF(void);
__interrupt void InterruptVector__CAC_MENDF(void);
__interrupt void InterruptVector__CAC_OVFF(void);
__interrupt void InterruptVector__SPIEI0(void);
__interrupt void InterruptVector__SPRI0(void);
__interrupt void InterruptVector__SPTI0(void);
__interrupt void InterruptVector__SPII0(void);
__interrupt void InterruptVector__DOC_DOPCF(void);
__interrupt void InterruptVector__COMPB_COMPB0(void);
__interrupt void InterruptVector__COMPB_COMPB1(void);
__interrupt void InterruptVector__RTC_COUNTUP(void);
__interrupt void InterruptVector__ICU_IRQ0(void);
__interrupt void InterruptVector__ICU_IRQ1(void);
__interrupt void InterruptVector__ICU_IRQ2(void);
__interrupt void InterruptVector__ICU_IRQ3(void);
__interrupt void InterruptVector__ICU_IRQ4(void);
__interrupt void InterruptVector__ICU_IRQ5(void);
__interrupt void InterruptVector__ICU_IRQ6(void);
__interrupt void InterruptVector__ICU_IRQ7(void);
__interrupt void InterruptVector__LVD_LVD1_CMPA1(void);
__interrupt void InterruptVector__LVD_LVD2_CMPA2(void);
__interrupt void InterruptVector__RTC_ALM(void);
__interrupt void InterruptVector__RTC_PRD(void);
__interrupt void InterruptVector__S12AD_S12ADI(void);
__interrupt void InterruptVector__S12AD_GBADI(void);
__interrupt void InterruptVector__S12AD_GCADI(void);
__interrupt void InterruptVector__S12AD1_S12ADI1(void);
__interrupt void InterruptVector__S12AD1_GBADI1(void);
__interrupt void InterruptVector__S12AD1_GCADI1(void);
__interrupt void InterruptVector__S12AD2_S12ADI2(void);
__interrupt void InterruptVector__S12AD2_GBADI2(void);
__interrupt void InterruptVector__S12AD2_GCADI2(void);
__interrupt void InterruptVector__ELC_ELSR18I(void);
__interrupt void InterruptVector__ELC_ELSR19I(void);
__interrupt void InterruptVector__WDT_WOVI(void);
__interrupt void InterruptVector__MTU0_TGIA0(void);
__interrupt void InterruptVector__MTU0_TGIB0(void);
__interrupt void InterruptVector__MTU0_TGIC0(void);
__interrupt void InterruptVector__MTU0_TGID0(void);
__interrupt void InterruptVector__MTU0_TCIV0(void);
__interrupt void InterruptVector__MTU0_TGIE0(void);
__interrupt void InterruptVector__MTU0_TGIF0(void);
__interrupt void InterruptVector__MTU1_TGIA1(void);
__interrupt void InterruptVector__MTU1_TGIB1(void);
__interrupt void InterruptVector__MTU1_TCIV1(void);
__interrupt void InterruptVector__MTU1_TCIU1(void);
__interrupt void InterruptVector__MTU2_TGIA2(void);
__interrupt void InterruptVector__MTU2_TGIB2(void);
__interrupt void InterruptVector__MTU2_TCIV2(void);
__interrupt void InterruptVector__MTU2_TCIU2(void);
__interrupt void InterruptVector__MTU3_TGIA3(void);
__interrupt void InterruptVector__MTU3_TGIB3(void);
__interrupt void InterruptVector__MTU3_TGIC3(void);
__interrupt void InterruptVector__MTU3_TGID3(void);
__interrupt void InterruptVector__MTU3_TCIV3(void);
__interrupt void InterruptVector__MTU4_TGIA4(void);
__interrupt void InterruptVector__MTU4_TGIB4(void);
__interrupt void InterruptVector__MTU4_TGIC4(void);
__interrupt void InterruptVector__MTU4_TGID4(void);
__interrupt void InterruptVector__MTU4_TCIV4(void);
__interrupt void InterruptVector__MTU5_TGIW5(void);
__interrupt void InterruptVector__MTU6_TGIA6(void);
__interrupt void InterruptVector__MTU6_TGIB6(void);
__interrupt void InterruptVector__MTU6_TGIC6(void);
__interrupt void InterruptVector__MTU6_TGID6(void);
__interrupt void InterruptVector__MTU6_TCIV6(void);
__interrupt void InterruptVector__MTU7_TGIA7(void);
__interrupt void InterruptVector__MTU7_TGIB7(void);
__interrupt void InterruptVector__MTU7_TGIC7(void);
__interrupt void InterruptVector__MTU7_TGID7(void);
__interrupt void InterruptVector__MTU7_TCIV7(void);
__interrupt void InterruptVector__MTU9_TGIA9(void);
__interrupt void InterruptVector__MTU9_TGIB9(void);
__interrupt void InterruptVector__MTU9_TGIC9(void);
__interrupt void InterruptVector__MTU9_TGID9(void);
__interrupt void InterruptVector__MTU9_TCIV9(void);
__interrupt void InterruptVector__MTU9_TGIE9(void);
__interrupt void InterruptVector__MTU9_TGIF9(void);
__interrupt void InterruptVector__POE_OEI1(void);
__interrupt void InterruptVector__POE_OEI2(void);
__interrupt void InterruptVector__TMR0_CMIA0(void);
__interrupt void InterruptVector__TMR0_CMIB0(void);
__interrupt void InterruptVector__TMR0_OVI0(void);
__interrupt void InterruptVector__TMR1_CMIA1(void);
__interrupt void InterruptVector__TMR1_CMIB1(void);
__interrupt void InterruptVector__TMR1_OVI1(void);
__interrupt void InterruptVector__TMR2_CMIA2(void);
__interrupt void InterruptVector__TMR2_CMIB2(void);
__interrupt void InterruptVector__TMR2_OVI2(void);
__interrupt void InterruptVector__TMR3_CMIA3(void);
__interrupt void InterruptVector__TMR3_CMIB3(void);
__interrupt void InterruptVector__TMR3_OVI3(void);
__interrupt void InterruptVector__DMAC_DMAC0I(void);
__interrupt void InterruptVector__DMAC_DMAC1I(void);
__interrupt void InterruptVector__DMAC_DMAC2I(void);
__interrupt void InterruptVector__SCI0_ERI0(void);
__interrupt void InterruptVector__SCI0_RXI0(void);
__interrupt void InterruptVector__SCI0_TXI0(void);
__interrupt void InterruptVector__SCI0_TEI0(void);
__interrupt void InterruptVector__SCI1_ERI1(void);
__interrupt void InterruptVector__SCI1_RXI1(void);
__interrupt void InterruptVector__SCI1_TXI1(void);
__interrupt void InterruptVector__SCI1_TEI1(void);
__interrupt void InterruptVector__SCI2_ERI2(void);
__interrupt void InterruptVector__SCI2_RXI2(void);
__interrupt void InterruptVector__SCI2_TXI2(void);
__interrupt void InterruptVector__SCI2_TEI2(void);
__interrupt void InterruptVector__SCI3_ERI3(void);
__interrupt void InterruptVector__SCI3_RXI3(void);
__interrupt void InterruptVector__SCI3_TXI3(void);
__interrupt void InterruptVector__SCI3_TEI3(void);
__interrupt void InterruptVector__SCI4_ERI4(void);
__interrupt void InterruptVector__SCI4_RXI4(void);
__interrupt void InterruptVector__SCI4_TXI4(void);
__interrupt void InterruptVector__SCI4_TEI4(void);
__interrupt void InterruptVector__SCI5_ERI5(void);
__interrupt void InterruptVector__SCI5_RXI5(void);
__interrupt void InterruptVector__SCI5_TXI5(void);
__interrupt void InterruptVector__SCI5_TEI5(void);
__interrupt void InterruptVector__SCI6_ERI6(void);
__interrupt void InterruptVector__SCI6_RXI6(void);
__interrupt void InterruptVector__SCI6_TXI6(void);
__interrupt void InterruptVector__SCI6_TEI6(void);
__interrupt void InterruptVector__SCI7_ERI7(void);
__interrupt void InterruptVector__SCI7_RXI7(void);
__interrupt void InterruptVector__SCI7_TXI7(void);
__interrupt void InterruptVector__SCI7_TEI7(void);
__interrupt void InterruptVector__SCI8_ERI8(void);
__interrupt void InterruptVector__SCI8_RXI8(void);
__interrupt void InterruptVector__SCI8_TXI8(void);
__interrupt void InterruptVector__SCI8_TEI8(void);
__interrupt void InterruptVector__SCI9_ERI9(void);
__interrupt void InterruptVector__SCI9_RXI9(void);
__interrupt void InterruptVector__SCI9_TXI9(void);
__interrupt void InterruptVector__SCI9_TEI9(void);
__interrupt void InterruptVector__SCI10_ERI10(void);
__interrupt void InterruptVector__SCI10_RXI10(void);
__interrupt void InterruptVector__SCI10_TXI10(void);
__interrupt void InterruptVector__SCI10_TEI10(void);
__interrupt void InterruptVector__SCI11_ERI11(void);
__interrupt void InterruptVector__SCI11_RXI11(void);
__interrupt void InterruptVector__SCI11_TXI11(void);
__interrupt void InterruptVector__SCI11_TEI11(void);
__interrupt void InterruptVector__SCI12_ERI12(void);
__interrupt void InterruptVector__SCI12_RXI12(void);
__interrupt void InterruptVector__SCI12_TXI12(void);
__interrupt void InterruptVector__SCI12_TEI12(void);
__interrupt void InterruptVector__RIIC0_EEI0(void);
__interrupt void InterruptVector__RIIC0_RXI0(void);
__interrupt void InterruptVector__RIIC0_TXI0(void);
__interrupt void InterruptVector__RIIC0_TEI0(void);
void __NMI_handler(void);


//=====================================================================================================================
//-------------------------------------- Public Functions -------------------------------------------------------------
//=====================================================================================================================

// CMT-----------------------------------------------------
/**
 * @brief RTOS Task switching
 */
#pragma vector = IR_CMT0_CMI0
__interrupt void InterruptVector__CMT0(void)
{
    #if (INTERRUPT_VECTOR_RTOS == ENABLED)
        OS_EnterNestableInterrupt();
    #else
        __enable_interrupt();
    #endif

    SRMain__TimerISR();
    #if (INTERRUPT_VECTOR_RTOS == ENABLED)
        OS_TICK_Handle();
    #endif

    #if (INTERRUPT_VECTOR_RTOS == ENABLED)
        OS_LeaveNestableInterrupt();
    #endif
}

// BSC-----------------------------------------------------
#ifdef INTERRUPTVECTOR__BUSERROR
#pragma vector = IR_BSC_BUSERR
__interrupt void InterruptVector__BUSERROR(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_BUSERROR
        __enable_interrupt();
    #endif

    INTERRUPTVECTOR__BUSERROR();
}
#endif

// FCU-----------------------------------------------------
#ifdef INTERRUPTVECTOR__FCU_FIFERR
#pragma vector = IR_FCU_FIFERR
__interrupt void InterruptVector__FCU_FIFERR(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_FCU_FIFERR
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__FCU_FIFERR();
}
#endif

#ifdef INTERRUPTVECTOR__FCU_FRDYI
#pragma vector = IR_FCU_FRDYI
__interrupt void InterruptVector__FCU_FRDYI(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_FCU_FRDYI
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__FCU_FRDYI();
}
#endif

// ICU-----------------------------------------------------
#ifdef INTERRUPTVECTOR__ICU
#pragma vector = IR_ICU_SWINT
__interrupt void InterruptVector__ICU(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_ICU
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__ICU();
}
#endif

#ifdef INTERRUPTVECTOR__CMT1
#pragma vector = IR_CMT1_CMI1
__interrupt void InterruptVector__CMT1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_CMT1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__CMT1();
}
#endif

#ifdef INTERRUPTVECTOR__CMT2
#pragma vector = IR_CMT2_CMI2
__interrupt void InterruptVector__CMT2(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_CMT2
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__CMT2();
}
#endif

#ifdef INTERRUPTVECTOR__CMT3
#pragma vector = IR_CMT3_CMI3
__interrupt void InterruptVector__CMT3(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_CMT3
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__CMT3();
}
#endif

// CAC-----------------------------------------------------
#ifdef INTERRUPTVECTOR__CAC_FERRF
#pragma vector = IR_CAC_FERRF
__interrupt void InterruptVector__CAC_FERRF(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_CAC_FERRF
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__CAC_FERRF();
}
#endif

#ifdef INTERRUPTVECTOR__CAC_MENDF
#pragma vector = IR_CAC_MENDF
__interrupt void InterruptVector__CAC_MENDF(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_CAC_MENDF
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__CAC_MENDF();
}
#endif

#ifdef INTERRUPTVECTOR__CAC_OVFF
#pragma vector = IR_CAC_OVFF
__interrupt void InterruptVector__CAC_OVFF(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_CAC_OVFF
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__CAC_OVFF();
}
#endif

// RSPI0-----------------------------------------------------
#ifdef INTERRUPTVECTOR__SPIEI0
#pragma vector = IR_RSPI0_SPEI0
__interrupt void InterruptVector__SPIEI0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SPIEI0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SPIEI0();
}
#endif

#ifdef INTERRUPTVECTOR__SPRI0
#pragma vector = IR_RSPI0_SPRI0
__interrupt void InterruptVector__SPRI0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SPRI0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SPRI0();
}
#endif

#ifdef INTERRUPTVECTOR__SPTI0
#pragma vector = IR_RSPI0_SPTI0
__interrupt void InterruptVector__SPTI0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SPTI0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SPTI0();
}
#endif

#ifdef INTERRUPTVECTOR__SPII0
#pragma vector = IR_RSPI0_SPII0
__interrupt void InterruptVector__SPII0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SPII0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SPII0();
}
#endif

// DOC-----------------------------------------------------
#ifdef INTERRUPTVECTOR__DOC_DOPCF
#pragma vector = IR_DOC_DOPCF
__interrupt void InterruptVector__DOC_DOPCF(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_DOC_DOPCF
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__DOC_DOPCF();
}
#endif
// CMPB-----------------------------------------------------
#ifdef INTERRUPTVECTOR__COMPB_COMPB0
#pragma vector = IR_COMPB_COMPB0
__interrupt void InterruptVector__COMPB_COMPB0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_COMPB_COMPB0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__COMPB_COMPB0();
}
#endif

#ifdef INTERRUPTVECTOR__COMPB_COMPB1
#pragma vector = IR_COMPB_COMPB1
__interrupt void InterruptVector__COMPB_COMPB1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_COMPB_COMPB1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__COMPB_COMPB1();
}
#endif

// RTC-----------------------------------------------------
#ifdef INTERRUPTVECTOR__RTC_COUNTUP
#pragma vector = IR_RTC_COUNTUP
__interrupt void InterruptVector__RTC_COUNTUP(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_RTC_COUNTUP
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__RTC_COUNTUP();
}
#endif

// ICU-----------------------------------------------------
#ifdef INTERRUPTVECTOR__ICU_IRQ0
#pragma vector = IR_ICU_IRQ0
__interrupt void InterruptVector__ICU_IRQ0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_ICU_IRQ0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__ICU_IRQ0();
}
#endif

#ifdef INTERRUPTVECTOR__ICU_IRQ1
#pragma vector = IR_ICU_IRQ1
__interrupt void InterruptVector__ICU_IRQ1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_ICU_IRQ1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__ICU_IRQ1();
}
#endif

#ifdef INTERRUPTVECTOR__ICU_IRQ2
#pragma vector = IR_ICU_IRQ2
__interrupt void InterruptVector__ICU_IRQ2(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_ICU_IRQ2
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__ICU_IRQ2();
}
#endif

#ifdef INTERRUPTVECTOR__ICU_IRQ3
#pragma vector = IR_ICU_IRQ3
__interrupt void InterruptVector__ICU_IRQ3(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_ICU_IRQ3
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__ICU_IRQ3();
}
#endif

#ifdef INTERRUPTVECTOR__ICU_IRQ4
#pragma vector = IR_ICU_IRQ4
__interrupt void InterruptVector__ICU_IRQ4(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_ICU_IRQ4
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__ICU_IRQ4();
}
#endif

#ifdef INTERRUPTVECTOR__ICU_IRQ5
#pragma vector = IR_ICU_IRQ5
__interrupt void InterruptVector__ICU_IRQ5(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_ICU_IRQ5
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__ICU_IRQ5();
}
#endif

#ifdef INTERRUPTVECTOR__ICU_IRQ6
#pragma vector = IR_ICU_IRQ6
__interrupt void InterruptVector__ICU_IRQ6(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_ICU_IRQ6
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__ICU_IRQ6();
}
#endif

#ifdef INTERRUPTVECTOR__ICU_IRQ7
#pragma vector = IR_ICU_IRQ7
__interrupt void InterruptVector__ICU_IRQ7(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_ICU_IRQ7
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__ICU_IRQ7();
}
#endif

// LVD/CMPA-----------------------------------------------------
#ifdef INTERRUPTVECTOR__LVD_LVD1_CMPA1
#pragma vector = IR_LVD_LVD1
__interrupt void InterruptVector__LVD_LVD1_CMPA1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_LVD_LVD1_CMPA1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__LVD_LVD1_CMPA1();
}
#endif

#ifdef INTERRUPTVECTOR__LVD_LVD2_CMPA2
#pragma vector = IR_LVD_LVD2
__interrupt void InterruptVector__LVD_LVD2_CMPA2(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_LVD_LVD2_CMPA2
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__LVD_LVD2_CMPA2();
}
#endif

// RTC-----------------------------------------------------
#ifdef INTERRUPTVECTOR__RTC_ALM
#pragma vector = IR_RTC_ALM
__interrupt void InterruptVector__RTC_ALM(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_RTC_ALM
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__RTC_ALM();
}
#endif

#ifdef INTERRUPTVECTOR__RTC_PRD
#pragma vector = IR_RTC_PRD
__interrupt void InterruptVector__RTC_PRD(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_RTC_PRD
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__RTC_PRD();
}
#endif

// S12AD-----------------------------------------------------
#ifdef INTERRUPTVECTOR__S12AD_S12ADI
#pragma vector = IR_S12AD_S12ADI
__interrupt void InterruptVector__S12AD_S12ADI(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_S12AD_S12ADI
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__S12AD_S12ADI();
}
#endif

#ifdef INTERRUPTVECTOR__S12AD_GBADI
#pragma vector = IR_S12AD_GBADI
__interrupt void InterruptVector__S12AD_GBADI(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_S12AD_GBADI
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__S12AD_GBADI();
}
#endif

#ifdef INTERRUPTVECTOR__S12AD_GCADI
#pragma vector = IR_S12AD_GCADI
__interrupt void InterruptVector__S12AD_GCADI(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_S12AD_GCADI
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__S12AD_GCADI();
}
#endif

// S12AD1-----------------------------------------------------
#ifdef INTERRUPTVECTOR__S12AD1_S12ADI1
#pragma vector = IR_S12AD1_S12ADI1
__interrupt void InterruptVector__S12AD1_S12ADI1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_S12AD_S12ADI1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__S12AD1_S12ADI1();
}
#endif

#ifdef INTERRUPTVECTOR__S12AD1_GBADI1
#pragma vector = IR_S12AD1_GBADI1
__interrupt void InterruptVector__S12AD1_GBADI1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_S12AD1_GBADI1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__S12AD1_GBADI1();
}
#endif

#ifdef INTERRUPTVECTOR__S12AD1_GCADI1
#pragma vector = IR_S12AD1_GCADI1
__interrupt void InterruptVector__S12AD1_GCADI1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_S12AD1_GCADI1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__S12AD1_GCADI1();
}
#endif

// S12AD2-----------------------------------------------------
#ifdef INTERRUPTVECTOR__S12AD2_S12ADI2
#pragma vector = IR_S12AD2_S12ADI2
__interrupt void InterruptVector__S12AD2_S12ADI2(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_S12AD2_S12ADI2
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__S12AD2_S12ADI2();
}
#endif

#ifdef INTERRUPTVECTOR__S12AD2_GBADI2
#pragma vector = IR_S12AD2_GBADI2
__interrupt void InterruptVector__S12AD2_GBADI2(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_S12AD2_GBADI2
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__S12AD2_GBADI2();
}
#endif

#ifdef INTERRUPTVECTOR__S12AD2_GCADI2
#pragma vector = IR_S12AD2_GCADI2
__interrupt void InterruptVector__S12AD2_GCADI2(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_S12AD2_GCADI2
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__S12AD2_GCADI2();
}
#endif

// ELC-----------------------------------------------------
#ifdef INTERRUPTVECTOR__ELC_ELSR18I
#pragma vector = IR_ELC_ELSR18I
__interrupt void InterruptVector__ELC_ELSR18I(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_ELC_ELSR18I
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__ELC_ELSR18I();
}
#endif

#ifdef INTERRUPTVECTOR__S12AD_ELC_ELSR19I
#pragma vector = IR_ELC_ELSR19I
__interrupt void InterruptVector__ELC_ELSR19I(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_ELC_ELSR19I
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__S12AD_ELC_ELSR19I();
}
#endif


// IWDT-----------------------------------------------------
#ifdef INTERRUPTVECTOR__WDT_WOVI
//#pragma vector = IR_WDT_WOVI
//__interrupt void InterruptVector__WDT_WOVI(void)
//{
//    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_WDT_WOVI
//        __enable_interrupt();
//    #endif
//    INTERRUPTVECTOR__WDT_WOVI();
//}
#endif


// MTU-----------------------------------------------------
#ifdef INTERRUPTVECTOR__MTU0_TGIA0
#pragma vector = IR_MTU0_TGIA0
__interrupt void InterruptVector__MTU0_TGIA0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU0_TGIA0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU0_TGIA0();
}
#endif

#ifdef INTERRUPTVECTOR__MTU0_TGIB0
#pragma vector = IR_MTU0_TGIB0
__interrupt void InterruptVector__MTU0_TGIB0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU0_TGIB0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU0_TGIB0();
}
#endif

#ifdef INTERRUPTVECTOR__MTU0_TGIC0
#pragma vector = IR_MTU0_TGIC0
__interrupt void InterruptVector__MTU0_TGIC0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU0_TGIC0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU0_TGIC0();
}
#endif

#ifdef INTERRUPTVECTOR__MTU0_TGID0
#pragma vector = IR_MTU0_TGID0
__interrupt void InterruptVector__MTU0_TGID0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU0_TGID0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU0_TGID0();
}
#endif

#ifdef INTERRUPTVECTOR__MTU0_TCIV0
#pragma vector = IR_MTU0_TCIV0
__interrupt void InterruptVector__MTU0_TCIV0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU0_TCIV0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU0_TCIV0();
}
#endif

#ifdef INTERRUPTVECTOR__MTU0_TGIE0
#pragma vector = IR_MTU0_TGIE0
__interrupt void InterruptVector__MTU0_TGIE0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU0_TGIE0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU0_TGIE0();
}
#endif

#ifdef INTERRUPTVECTOR__MTU0_TGIF0
#pragma vector = IR_MTU0_TGIF0
__interrupt void InterruptVector__MTU0_TGIF0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU0_TGIF0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU0_TGIF0();
}
#endif

#ifdef INTERRUPTVECTOR__MTU1_TGIA1
#pragma vector = IR_MTU1_TGIA1
__interrupt void InterruptVector__MTU1_TGIA1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU1_TGIA1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU1_TGIA1();
}
#endif

#ifdef INTERRUPTVECTOR__MTU1_TGIB1
#pragma vector = IR_MTU1_TGIB1
__interrupt void InterruptVector__MTU1_TGIB1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU1_TGIB1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU1_TGIB1();
}
#endif

#ifdef INTERRUPTVECTOR__MTU1_TCIV1
#pragma vector = IR_MTU1_TCIV1
__interrupt void InterruptVector__MTU1_TCIV1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU1_TCIV1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU1_TCIV1();
}
#endif

#ifdef INTERRUPTVECTOR__MTU1_TCIU1
#pragma vector = IR_MTU1_TCIU1
__interrupt void InterruptVector__MTU1_TCIU1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU1_TCIU1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU1_TCIU1();
}
#endif

#ifdef INTERRUPTVECTOR__MTU2_TGIA2
#pragma vector = IR_MTU2_TGIA2
__interrupt void InterruptVector__MTU2_TGIA2(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU2_TGIA2
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU2_TGIA2();
}
#endif

#ifdef INTERRUPTVECTOR__MTU2_TGIB2
#pragma vector = IR_MTU2_TGIB2
__interrupt void InterruptVector__MTU2_TGIB2(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU2_TGIB2
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU2_TGIB2();

}
#endif

#ifdef INTERRUPTVECTOR__MTU2_TCIV2
#pragma vector = IR_MTU2_TCIV2
__interrupt void InterruptVector__MTU2_TCIV2(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU2_TCIV2
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU2_TCIV2();
}
#endif

#ifdef INTERRUPTVECTOR__MTU2_TCIU2
#pragma vector = IR_MTU2_TCIU2
__interrupt void InterruptVector__MTU2_TCIU2(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU2_TCIU2
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU2_TCIU2();
}
#endif

#ifdef INTERRUPTVECTOR__MTU3_TGIA3
#pragma vector = IR_MTU3_TGIA3
__interrupt void InterruptVector__MTU3_TGIA3(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU3_TGIA3
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU3_TGIA3();
}
#endif

#ifdef INTERRUPTVECTOR__MTU3_TGIB3
#pragma vector = IR_MTU3_TGIB3
__interrupt void InterruptVector__MTU3_TGIB3(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU3_TGIB3
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU3_TGIB3();
}
#endif

#ifdef INTERRUPTVECTOR__MTU3_TGIC3
#pragma vector = IR_MTU3_TGIC3
__interrupt void InterruptVector__MTU3_TGIC3(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU3_TGIC3
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU3_TGIC3();
}
#endif

#ifdef INTERRUPTVECTOR__MTU3_TGID3
#pragma vector = IR_MTU3_TGID3
__interrupt void InterruptVector__MTU3_TGID3(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU3_TGID3
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU3_TGID3();
}
#endif

#ifdef INTERRUPTVECTOR__MTU3_TCIV3
#pragma vector = IR_MTU3_TCIV3
__interrupt void InterruptVector__MTU3_TCIV3(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU3_TCIV3
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU3_TCIV3();
}
#endif

#ifdef INTERRUPTVECTOR__MTU4_TGIA4
#pragma vector = IR_MTU4_TGIA4
__interrupt void InterruptVector__MTU4_TGIA4(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU4_TGIA4
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU4_TGIA4();
}
#endif

#ifdef INTERRUPTVECTOR__MTU4_TGIB4
#pragma vector = IR_MTU4_TGIB4
__interrupt void InterruptVector__MTU4_TGIB4(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU4_TGIB4
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU4_TGIB4();
}
#endif

#ifdef INTERRUPTVECTOR__MTU4_TGIC4
#pragma vector = IR_MTU4_TGIC4
__interrupt void InterruptVector__MTU4_TGIC4(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU4_TGIC4
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU4_TGIC4();
}
#endif

#ifdef INTERRUPTVECTOR__MTU4_TGID4
#pragma vector = IR_MTU4_TGID4
__interrupt void InterruptVector__MTU4_TGID4(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU4_TGID4
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU4_TGID4();
}
#endif

#ifdef INTERRUPTVECTOR__MTU4_TCIV4
#pragma vector = IR_MTU4_TCIV4
__interrupt void InterruptVector__MTU4_TCIV4(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU4_TCIV4
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU4_TCIV4();
}
#endif

#ifdef INTERRUPTVECTOR__MTU5_TGIU5
#pragma vector = IR_MTU5_TGIU5
__interrupt void Interrupt__MTU5_TGIU5(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU5_TGIU5
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU5_TGIU5();
}
#endif

#ifdef INTERRUPTVECTOR__MTU5_TGIV5
#pragma vector = IR_MTU5_TGIV5
__interrupt void Interrupt__MTU5_TGIV5(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU5_TGIV5
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU5_TGIV5();
}
#endif

#ifdef INTERRUPTVECTOR__MTU5_TGIW5
#pragma vector = IR_MTU5_TGIW5
__interrupt void InterruptVector__MTU5_TGIW5(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU5_TGIW5
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU5_TGIW5();
}
#endif

#ifdef INTERRUPTVECTOR__MTU6_TGIA6
#pragma vector = IR_MTU6_TGIA6
__interrupt void InterruptVector__MTU6_TGIA6(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU6_TGIA6
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU6_TGIA6();
}
#endif

#ifdef INTERRUPTVECTOR__MTU6_TGIB6
#pragma vector = IR_MTU6_TGIB6
__interrupt void InterruptVector__MTU6_TGIB6(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU6_TGIB6
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU6_TGIB6();
}
#endif

#ifdef INTERRUPTVECTOR__MTU6_TGIC6
#pragma vector = IR_MTU6_TGIC6
__interrupt void InterruptVector__MTU6_TGIC6(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU6_TGIC6
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU6_TGIC6();
}
#endif

#ifdef INTERRUPTVECTOR__MTU6_TGID6
#pragma vector = IR_MTU6_TGID6
__interrupt void InterruptVector__MTU6_TGID6(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU6_TGID6
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU6_TGID6();
}
#endif

#ifdef INTERRUPTVECTOR__MTU6_TCIV6
#pragma vector = IR_MTU6_TCIV6
__interrupt void InterruptVector__MTU6_TCIV6(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU6_TCIV6
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU6_TCIV6();
}
#endif

#ifdef INTERRUPTVECTOR__MTU7_TGIA7
#pragma vector = IR_MTU7_TGIA7
__interrupt void InterruptVector__MTU7_TGIA7(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU7_TGIA7
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU7_TGIA7();
}
#endif

#ifdef INTERRUPTVECTOR__MTU7_TGIB7
#pragma vector = IR_MTU7_TGIB7
__interrupt void InterruptVector__MTU7_TGIB7(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU7_TGIB7
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU7_TGIB7();
}
#endif

#ifdef INTERRUPTVECTOR__MTU7_TGIC7
#pragma vector = IR_MTU7_TGIC7
__interrupt void InterruptVector__MTU7_TGIC7(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU6_TGIC6
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU7_TGIC7();
}
#endif

#ifdef INTERRUPTVECTOR__MTU7_TGID7
#pragma vector = IR_MTU7_TGID7
__interrupt void InterruptVector__MTU7_TGID7(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU7_TGID7
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU7_TGID7();
}
#endif

#ifdef INTERRUPTVECTOR__MTU7_TCIV7
#pragma vector = IR_MTU7_TCIV7
__interrupt void InterruptVector__MTU7_TCIV7(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU7_TCIV7
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU7_TCIV7();
}
#endif

#ifdef INTERRUPTVECTOR__MTU9_TGIA9
#pragma vector = IR_MTU9_TGIA9
__interrupt void InterruptVector__MTU9_TGIA9(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU9_TGIA9
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU9_TGIA9();
}
#endif

#ifdef INTERRUPTVECTOR__MTU9_TGIB9
#pragma vector = IR_MTU9_TGIB9
__interrupt void InterruptVector__MTU9_TGIB9(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU9_TGIB9
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU9_TGIB9();
}
#endif

#ifdef INTERRUPTVECTOR__MTU9_TGIC9
#pragma vector = IR_MTU9_TGIC9
__interrupt void InterruptVector__MTU9_TGIC9(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU9_TGIC9
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU9_TGIC9();
}
#endif

#ifdef INTERRUPTVECTOR__MTU9_TGID9
#pragma vector = IR_MTU9_TGID9
__interrupt void InterruptVector__MTU9_TGID9(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU9_TGID9
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU9_TGID9();
}
#endif

#ifdef INTERRUPTVECTOR__MTU9_TCIV9
#pragma vector = IR_MTU9_TCIV9
__interrupt void InterruptVector__MTU9_TCIV9(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU9_TCIV9
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU9_TCIV9();
}
#endif

#ifdef INTERRUPTVECTOR__MTU9_TGIE9
#pragma vector = IR_MTU9_TGIE9
__interrupt void InterruptVector__MTU9_TGIE9(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU9_TGIE9
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU9_TGIE9();
}
#endif

#ifdef INTERRUPTVECTOR__MTU9_TGIF9
#pragma vector = IR_MTU9_TGIF9
__interrupt void InterruptVector__MTU9_TGIF9(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_MTU9_TGIF9
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__MTU9_TGIF9();
}
#endif


// POE-------------------------------------------------------------------------
#ifdef INTERRUPTVECTOR__POE_OEI1
#pragma vector = IR_POE_OEI1
__interrupt void InterruptVector__POE_OEI1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_POE_OEI1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__POE_OEI1();
}
#endif

#ifdef INTERRUPTVECTOR__POE_OEI2
#pragma vector = IR_POE_OEI2
__interrupt void InterruptVector__POE_OEI2(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_POE_OEI2
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__POE_OEI2();
}
#endif

//TMR-----------------------------------------------------
#ifdef INTERRUPTVECTOR__TMR0_CMIA0
#pragma vector = IR_TMR0_CMIA0
__interrupt void InterruptVector__TMR0_CMIA0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_TMR0_CMIA0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__TMR0_CMIA0();
}
#endif

#ifdef INTERRUPTVECTOR__TMR0_CMIB0
#pragma vector = IR_TMR0_CMIB0
__interrupt void InterruptVector__TMR0_CMIB0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_TMR0_CMIB0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__TMR0_CMIB0();
}
#endif

#ifdef INTERRUPTVECTOR__TMR0_OVI0
#pragma vector = IR_TMR0_OVI0
__interrupt void InterruptVector__TMR0_OVI0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_TMR0_OVI0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__TMR0_OVI0();
}
#endif

//-------------
#ifdef INTERRUPTVECTOR__TMR1_CMIA1
#pragma vector = IR_TMR1_CMIA1
__interrupt void InterruptVector__TMR1_CMIA1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_TMR1_CMIA1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__TMR1_CMIA1();
}
#endif

#ifdef INTERRUPTVECTOR__TMR1_CMIB1
#pragma vector = IR_TMR1_CMIB1
__interrupt void InterruptVector__TMR1_CMIB1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_TMR1_CMIB1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__TMR1_CMIB1();
}
#endif

#ifdef INTERRUPTVECTOR__TMR1_OVI1
#pragma vector = IR_TMR1_OVI1
__interrupt void InterruptVector__TMR1_OVI1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_TMR1_OVI1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__TMR1_OVI1();
}
#endif

//------------
#ifdef INTERRUPTVECTOR__TMR2_CMIA2
#pragma vector = IR_TMR2_CMIA2
__interrupt void InterruptVector__TMR2_CMIA2(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_TMR2_CMIA2
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__TMR2_CMIA2();
}
#endif

#ifdef INTERRUPTVECTOR__TMR2_CMIB2
#pragma vector = IR_TMR2_CMIB2
__interrupt void InterruptVector__TMR2_CMIB2(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_TMR2_CMIB2
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__TMR2_CMIB2();
}
#endif

#ifdef INTERRUPTVECTOR__TMR2_OVI2
#pragma vector = IR_TMR2_OVI2
__interrupt void InterruptVector__TMR2_OVI2(void)
{
    #ifndef INTERRUPTVECTOR__NOT_TMR2_OVI2
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__TMR2_OVI2();
}
#endif

//------------
#ifdef INTERRUPTVECTOR__TMR3_CMIA3
#pragma vector = IR_TMR3_CMIA3
__interrupt void InterruptVector__TMR3_CMIA3(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_TMR3_CMIA3
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__TMR3_CMIA3();
}
#endif

#ifdef INTERRUPTVECTOR__TMR3_CMIB3
#pragma vector = IR_TMR3_CMIB3
__interrupt void InterruptVector__TMR3_CMIB3(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_TMR3_CMIB3
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__TMR3_CMIB3();
}
#endif

#ifdef INTERRUPTVECTOR__TMR3_OVI3
#pragma vector = IR_TMR3_OVI3
__interrupt void InterruptVector__TMR3_OVI3(void)
{
    #ifndef INTERRUPTVECTOR__NOT_TMR3_OVI3
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__TMR3_OVI3();
}
#endif


// SCI2, SCI3, SCI4 -----------------------------------

// DMA ---------------------------------------------------------
#ifdef INTERRUPTVECTOR__DMAC_DMAC0I
#pragma vector = IR_DMAC_DMAC0I
__interrupt void InterruptVector__DMAC_DMAC0I(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_DMAC_DMAC0I
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__DMAC_DMAC0I();
}
#endif

#ifdef INTERRUPTVECTOR__DMAC_DMAC1I
#pragma vector = IR_DMAC_DMAC1I
__interrupt void InterruptVector__DMAC_DMAC1I(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_DMAC_DMAC1I
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__DMAC_DMAC1I();
}
#endif

#ifdef INTERRUPTVECTOR__DMAC_DMAC2I
#pragma vector = IR_DMAC_DMAC2I
__interrupt void InterruptVector__DMAC_DMAC2I(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_DMAC_DMAC2I
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__DMAC_DMAC2I();
}
#endif

// SCI7, SCI10, SCI0, SCI1, SCI5, SCI6, SCI8, SCI9, SCI12 ---------------------------------------------------------


//-------------------------------------------------
#ifdef INTERRUPTVECTOR__SCI0_ERI0
#pragma vector = IR_SCI0_ERI0
__interrupt void InterruptVector__SCI0_ERI0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI0_ERI0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI0_ERI0();
}
#endif

#ifdef INTERRUPTVECTOR__SCI0_RXI0
#pragma vector = IR_SCI0_RXI0
__interrupt void InterruptVector__SCI0_RXI0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI0_RXI0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI0_RXI0();
}
#endif

#ifdef INTERRUPTVECTOR__SCI0_TXI0
#pragma vector = IR_SCI0_TXI0
__interrupt void InterruptVector__SCI0_TXI0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI0_TXI0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI0_TXI0();
}
#endif

#ifdef INTERRUPTVECTOR__SCI0_TEI0
#pragma vector = IR_SCI0_TEI0
__interrupt void InterruptVector__SCI0_TEI0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI0_TEI0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI0_TEI0();
}
#endif

#ifdef INTERRUPTVECTOR__SCI1_ERI1
//-----------------------------------------------
#pragma vector = IR_SCI1_ERI1
__interrupt void InterruptVector__SCI1_ERI1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI1_ERI1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI1_ERI1();
}
#endif

#ifdef INTERRUPTVECTOR__SCI1_RXI1
#pragma vector = IR_SCI1_RXI1
__interrupt void InterruptVector__SCI1_RXI1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI1_RXI1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI1_RXI1();
}
#endif

#ifdef INTERRUPTVECTOR__SCI1_TXI1
#pragma vector = IR_SCI1_TXI1
__interrupt void InterruptVector__SCI1_TXI1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI1_TXI1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI1_TXI1();
}
#endif

#ifdef INTERRUPTVECTOR__SCI1_TEI1
#pragma vector = IR_SCI1_TEI1
__interrupt void InterruptVector__SCI1_TEI1(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI1_TEI1
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI1_TEI1();
}
#endif

//--------------------------------
#ifdef INTERRUPTVECTOR__SCI2_ERI2
#pragma vector = IR_SCI2_ERI2
__interrupt void InterruptVector__SCI2_ERI2(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI2_ERI2
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI2_ERI2();
}
#endif

#ifdef INTERRUPTVECTOR__SCI2_RXI2
#pragma vector = IR_SCI2_RXI2
__interrupt void InterruptVector__SCI2_RXI2(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI2_RXI2
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI2_RXI2();
}
#endif

#ifdef INTERRUPTVECTOR__SCI2_TXI2
#pragma vector = IR_SCI2_TXI2
__interrupt void InterruptVector__SCI2_TXI2(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI2_TXI2
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI2_TXI2();
}
#endif

#ifdef INTERRUPTVECTOR__SCI2_TEI2
#pragma vector = IR_SCI2_TEI2
__interrupt void InterruptVector__SCI2_TEI2(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI2_TEI2
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI2_TEI2();
}
#endif
//-------------
#ifdef INTERRUPTVECTOR__SCI3_ERI3
#pragma vector = IR_SCI3_ERI3
__interrupt void InterruptVector__SCI3_ERI3(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI3_ERI3
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI3_ERI3();
}
#endif

#ifdef INTERRUPTVECTOR__SCI3_RXI3
#pragma vector = IR_SCI3_RXI3
__interrupt void InterruptVector__SCI3_RXI3(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI3_RXI3
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI3_RXI3();
}
#endif

#ifdef INTERRUPTVECTOR__SCI3_TXI3
#pragma vector = IR_SCI3_TXI3
__interrupt void InterruptVector__SCI3_TXI3(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI3_TXI3
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI3_TXI3();
}
#endif

#ifdef INTERRUPTVECTOR__SCI3_TEI3
#pragma vector = IR_SCI3_TEI3
__interrupt void InterruptVector__SCI3_TEI3(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI3_TEI3
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI3_TEI3();
}
#endif

#ifdef INTERRUPTVECTOR__SCI4_ERI4
//-------------
#pragma vector = IR_SCI4_ERI4
__interrupt void InterruptVector__SCI4_ERI4(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI4_ERI4
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI4_ERI4();
}
#endif

#ifdef INTERRUPTVECTOR__SCI4_RXI4
#pragma vector = IR_SCI4_RXI4
__interrupt void InterruptVector__SCI4_RXI4(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI4_RXI4
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI4_RXI4();
}
#endif

#ifdef INTERRUPTVECTOR__SCI4_TXI4
#pragma vector = IR_SCI4_TXI4
__interrupt void InterruptVector__SCI4_TXI4(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI4_TXI4
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI4_TXI4();
}
#endif

#ifdef INTERRUPTVECTOR__SCI4_TEI4
#pragma vector = IR_SCI4_TEI4
__interrupt void InterruptVector__SCI4_TEI4(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI4_TEI4
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI4_TEI4();
}
#endif

//-----------------------------------------------
#ifdef INTERRUPTVECTOR__SCI5_ERI5
#pragma vector = IR_SCI5_ERI5
__interrupt void InterruptVector__SCI5_ERI5(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI5_ERI5
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI5_ERI5();
}
#endif

#ifdef INTERRUPTVECTOR__SCI5_RXI5
#pragma vector = IR_SCI5_RXI5
__interrupt void InterruptVector__SCI5_RXI5(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI5_RXI5
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI5_RXI5();
}
#endif

#ifdef INTERRUPTVECTOR__SCI5_TXI5
#pragma vector = IR_SCI5_TXI5
__interrupt void InterruptVector__SCI5_TXI5(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI5_TXI5
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI5_TXI5();
}
#endif

#ifdef INTERRUPTVECTOR__SCI5_TEI5
#pragma vector = IR_SCI5_TEI5
__interrupt void InterruptVector__SCI5_TEI5(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI5_TEI5
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI5_TEI5();
}
#endif

#ifdef INTERRUPTVECTOR__SCI6_ERI6
//-----------------------------------------------
#pragma vector = IR_SCI6_ERI6
__interrupt void InterruptVector__SCI6_ERI6(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI6_ERI6
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI6_ERI6();
}
#endif

#ifdef INTERRUPTVECTOR__SCI6_RXI6
#pragma vector = IR_SCI6_RXI6
__interrupt void InterruptVector__SCI6_RXI6(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI6_RXI6
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI6_RXI6();
}
#endif

#ifdef INTERRUPTVECTOR__SCI6_TXI6
#pragma vector = IR_SCI6_TXI6
__interrupt void InterruptVector__SCI6_TXI6(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI6_TXI6
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI6_TXI6();
}
#endif

#ifdef INTERRUPTVECTOR__SCI6_TEI6
#pragma vector = IR_SCI6_TEI6
__interrupt void InterruptVector__SCI6_TEI6(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI6_TEI6
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI6_TEI6();
}
#endif

//-------------
#ifdef INTERRUPTVECTOR__SCI7_ERI7
#pragma vector = IR_SCI7_ERI7
__interrupt void InterruptVector__SCI7_ERI7(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI7_ERI7
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI7_ERI7();
}
#endif

#ifdef INTERRUPTVECTOR__SCI7_RXI7
#pragma vector = IR_SCI7_RXI7
__interrupt void InterruptVector__SCI7_RXI7(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI7_RXI7
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI7_RXI7();
}
#endif

#ifdef INTERRUPTVECTOR__SCI7_TXI7
#pragma vector = IR_SCI7_TXI7
__interrupt void InterruptVector__SCI7_TXI7(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI7_TXI7
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI7_TXI7();
}
#endif

#ifdef INTERRUPTVECTOR__SCI7_TEI7
#pragma vector = IR_SCI7_TEI7
__interrupt void InterruptVector__SCI7_TEI7(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI7_TEI7
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI7_TEI7();
}
#endif

#ifdef INTERRUPTVECTOR__SCI8_ERI8
//-----------------------------------------------
#pragma vector = IR_SCI8_ERI8
__interrupt void InterruptVector__SCI8_ERI8(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI8_ERI8
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI8_ERI8();
}
#endif

#ifdef INTERRUPTVECTOR__SCI8_RXI8
#pragma vector = IR_SCI8_RXI8
__interrupt void InterruptVector__SCI8_RXI8(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI8_RXI8
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI8_RXI8();
}
#endif

#ifdef INTERRUPTVECTOR__SCI8_TXI8
#pragma vector = IR_SCI8_TXI8
__interrupt void InterruptVector__SCI8_TXI8(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI8_TXI8
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI8_TXI8();
}
#endif

#ifdef INTERRUPTVECTOR__SCI8_TEI8
#pragma vector = IR_SCI8_TEI8
__interrupt void InterruptVector__SCI8_TEI8(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI8_TEI8
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI8_TEI8();
}
#endif

//-----------------------------------------------
#ifdef INTERRUPTVECTOR__SCI9_ERI9
#pragma vector = IR_SCI9_ERI9
__interrupt void InterruptVector__SCI9_ERI9(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI9_ERI9
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI9_ERI9();
}
#endif

#ifdef INTERRUPTVECTOR__SCI9_RXI9
#pragma vector = IR_SCI9_RXI9
__interrupt void InterruptVector__SCI9_RXI9(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI9_RXI9
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI9_RXI9();
}
#endif

#ifdef INTERRUPTVECTOR__SCI9_TXI9
#pragma vector = IR_SCI9_TXI9
__interrupt void InterruptVector__SCI9_TXI9(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI9_TXI9
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI9_TXI9();
}
#endif

#ifdef INTERRUPTVECTOR__SCI9_TEI9
#pragma vector = IR_SCI9_TEI9
__interrupt void InterruptVector__SCI9_TEI9(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI9_TEI9
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI9_TEI9();
}
#endif
//-------------------------------------------------
#ifdef INTERRUPTVECTOR__SCI10_ERI10
#pragma vector = IR_SCI10_ERI10
__interrupt void InterruptVector__SCI10_ERI10(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI10_ERI10
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI10_ERI10();
}
#endif

#ifdef INTERRUPTVECTOR__SCI10_RXI10
#pragma vector = IR_SCI10_RXI10
__interrupt void InterruptVector__SCI10_RXI10(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI10_RXI10
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI10_RXI10();
}
#endif

#ifdef INTERRUPTVECTOR__SCI10_TXI10
#pragma vector = IR_SCI10_TXI10
__interrupt void InterruptVector__SCI10_TXI10(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI10_TXI10
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI10_TXI10();
}
#endif

#ifdef INTERRUPTVECTOR__SCI10_TEI10
#pragma vector = IR_SCI10_TEI10
__interrupt void InterruptVector__SCI10_TEI10(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI10_TEI10
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI10_TEI10();
}
#endif

//-----------------------------------------------
#ifdef INTERRUPTVECTOR__SCI11_ERI11
#pragma vector = IR_SCI11_ERI11
__interrupt void InterruptVector__SCI11_ERI11(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI11_ERI11
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI11_ERI11();
}
#endif

#ifdef INTERRUPTVECTOR__SCI11_RXI11
#pragma vector = IR_SCI11_RXI11
__interrupt void InterruptVector__SCI11_RXI11(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI11_RXI11
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI11_RXI11();
}
#endif

#ifdef INTERRUPTVECTOR__SCI11_TXI11
#pragma vector = IR_SCI11_TXI11
__interrupt void InterruptVector__SCI11_TXI11(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI11_TXI11
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI11_TXI11();
}
#endif

#ifdef INTERRUPTVECTOR__SCI11_TEI11
#pragma vector = IR_SCI11_TEI11
__interrupt void InterruptVector__SCI11_TEI11(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI11_TEI11
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI11_TEI11();
}
#endif

//-----------------------------------------------
#ifdef INTERRUPTVECTOR__SCI12_ERI12
#pragma vector = IR_SCI12_ERI12
__interrupt void InterruptVector__SCI12_ERI12(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI12_ERI12
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI12_ERI12();
}
#endif

#ifdef INTERRUPTVECTOR__SCI12_RXI12
#pragma vector = IR_SCI12_RXI12
__interrupt void InterruptVector__SCI12_RXI12(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI12_RXI12
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI12_RXI12();
}
#endif

#ifdef INTERRUPTVECTOR__SCI12_TXI12
#pragma vector = IR_SCI12_TXI12
__interrupt void InterruptVector__SCI12_TXI12(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI12_TXI12
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI12_TXI12();
}
#endif

#ifdef INTERRUPTVECTOR__SCI12_TEI12
#pragma vector = IR_SCI12_TEI12
__interrupt void InterruptVector__SCI12_TEI12(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_SCI12_TEI12
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__SCI12_TEI12();
}
#endif

// RIIC0-----------------------------------------------
#ifdef INTERRUPTVECTOR__RIIC0_EEI0
#pragma vector = IR_RIIC0_EEI0
__interrupt void InterruptVector__RIIC0_EEI0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_RIIC0_EEI0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__RIIC0_EEI0();
}
#endif

#ifdef INTERRUPTVECTOR__RIIC0_RXI0
#pragma vector = IR_RIIC0_RXI0
__interrupt void InterruptVector__RIIC0_RXI0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_RIIC0_RXI0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__RIIC0_RXI0();
}
#endif

#ifdef INTERRUPTVECTOR__RIIC0_TXI0
#pragma vector = IR_RIIC0_TXI0
__interrupt void InterruptVector__RIIC0_TXI0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_RIIC0_TXI0
        __enable_interrupt();
    #endif
    INTERRUPTVECTOR__RIIC0_TXI0();
}
#endif

#ifdef INTERRUPTVECTOR__RIIC0_TEI0
#pragma vector = IR_RIIC0_TEI0
__interrupt void InterruptVector__RIIC0_TEI0(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_RIIC0_TEI0
       __enable_interrupt();
    #endif
    INTERRUPTVECTOR__RIIC0_TEI0();
}
#endif

#if( MICRO_RELOCATABLE_VECTOR_TABLE == ENABLED)
void __NMI_handler(void)
{
    #ifndef INTERRUPTVECTOR__NOT_PREEMPTIVE_NMI
        __enable_interrupt();
    #endif

    #if((LOW_VOLTAGE_MONITOR_1_FEATURE == ENABLED)||(LOW_VOLTAGE_MONITOR_2_FEATURE == ENABLED))
        if((SYSTEM.LVD1SR.BIT.LVD1DET)||
           (SYSTEM.LVD2SR.BIT.LVD2DET))
        {
            VM_INTERRUPTION();
        }
    #endif
}
#endif

//=====================================================================================================================
//-------------------------------------- Private Functions ------------------------------------------------------------
//=====================================================================================================================
