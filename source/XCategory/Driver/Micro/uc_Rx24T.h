/**
 *  @file
 *  @defgroup   CLASS_B
 *  @brief    This file contains Global microcontroller port and register
 *              definitions of Rx24T.
 *
 *  @section    Applicable_Documents
 *                  List here all the applicable documents if needed. <tr>
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2015-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//-------------------------------------- Include Files ----------------------------------------------------------------
#ifndef UC_RX24TX_H
#define UC_RX24TX_H

#include "Compiler_defs.h"
#include "uc_RX24T_prm.h"

/* IAR file generator: v1.0 */

/*********************************************************************************
*
* Device     : RX/RX200/RX24T
*
* File Name  : iodefine.h
*
* Abstract   : Definition of I/O Register.
*
* History    : 0.5  (2015-06-15)  [Hardware Manual Revision : 0.50]
*            : 1.0  (2015-10-26)  [Hardware Manual Revision : 1.00]
*            : 1.0A (2016-02-26)  [Hardware Manual Revision : 1.00]
*            : 1.0B (2016-08-03)  [Hardware Manual Revision : 1.00]
*            : 1.0C (2016-11-24)  [Hardware Manual Revision : 1.10]
*            : 1.0D (2016-12-06)  [Hardware Manual Revision : 1.10]
*            : 1.0E (2017-01-06)  [Hardware Manual Revision : 1.10]
*            : 1.0F (2017-01-25)  [Hardware Manual Revision : 1.10]
*            : 1.0G (2017-01-26)  [Hardware Manual Revision : 1.10]
*            : 1.0H (2017-01-26)  [Hardware Manual Revision : 1.10]
*
* NOTE       : THIS IS A TYPICAL EXAMPLE.
*
* Copyright (C) 2016 (2015) Renesas Electronics Corporation.
*
*********************************************************************************/
/********************************************************************************/
/*                                                                              */
/*  DESCRIPTION : Definition of ICU Register                                    */
/*  CPU TYPE    : RX24T                                                         */
/*                                                                              */
/*  Usage : IR,DTCER,IER,IPR of ICU Register                                    */
/*     The following IR, DTCE, IEN, IPR macro functions simplify usage.         */
/*     The bit access operation is "Bit_Name(interrupt source,name)".           */
/*     A part of the name can be omitted.                                       */
/*     for example :                                                            */
/*       IR(MTU0,TGIA0) = 0;     expands to :                                   */
/*         ICU.IR[114].BIT.IR = 0;                                              */
/*                                                                              */
/*       DTCE(ICU,IRQ0) = 1;     expands to :                                   */
/*         ICU.DTCER[64].BIT.DTCE = 1;                                          */
/*                                                                              */
/*       IEN(CMT0,CMI0) = 1;     expands to :                                   */
/*         ICU.IER[0x03].BIT.IEN4 = 1;                                          */
/*                                                                              */
/*       IPR(MTU1,TGIA1) = 2;    expands to :                                   */
/*       IPR(MTU1,TGI  ) = 2;    TGIA1,TGIB1 share IPR level.                   */
/*         ICU.IPR[121].BIT.IPR = 2;                                            */
/*                                                                              */
/*       IPR(SCI1,ERI1) = 3;     expands to :                                   */
/*       IPR(SCI1,    ) = 3;     SCI1 uses single IPR for all sources.          */
/*         ICU.IPR[218].BIT.IPR = 3;                                            */
/*                                                                              */
/*  Usage : #pragma interrupt Function_Identifier(vect=**)                      */
/*     The number of vector is "(interrupt source, name)".                      */
/*     for example :                                                            */
/*       #pragma interrupt INT_IRQ0(vect=VECT(ICU,IRQ0))          expands to :  */
/*         #pragma interrupt INT_IRQ0(vect=64)                                  */
/*       #pragma interrupt INT_CMT0_CMI0(vect=VECT(CMT0,CMI0))    expands to :  */
/*         #pragma interrupt INT_CMT0_CMI0(vect=28)                             */
/*       #pragma interrupt INT_MTU0_TGIA0(vect=VECT(MTU0,TGIA0))  expands to :  */
/*         #pragma interrupt INT_MTU0_TGIA0(vect=114)                           */
/*                                                                              */
/*  Usage : MSTPCRA,MSTPCRB,MSTPCRC of SYSTEM Register                          */
/*     The bit access operation is "MSTP(name)".                                */
/*     The name that can be used is a macro name defined with "iodefine.h".     */
/*     for example :                                                            */
/*       MSTP(TMR2) = 0;       TMR2,TMR3,TMR23                    expands to :  */
/*         SYSTEM.MSTPCRA.BIT.MSTPA4  = 0;                                      */
/*       MSTP(MTU4) = 0;       MTU,MTU0,MTU1,MTU2,MTU3,MTU4,...   expands to :  */
/*         SYSTEM.MSTPCRA.BIT.MSTPA9  = 0;                                      */
/*       MSTP(CMT3) = 0;       CMT2,CMT3                          expands to :  */
/*         SYSTEM.MSTPCRA.BIT.MSTPA14 = 0;                                      */
/*                                                                              */
/*                                                                              */
/********************************************************************************/
#ifndef RX24TIODEFINE_HEADER__
#define RX24TIODEFINE_HEADER__

#ifdef __IAR_SYSTEMS_ICC__
#pragma language=save
#pragma language=extended
#ifndef _SYSTEM_BUILD
#pragma system_include
#endif
#endif

#ifdef __IAR_SYSTEMS_ICC__
#define __evenaccess
#else
#define __sfr
#endif



#define	IEN_BSC_BUSERR		IEN0
#define	IEN_FCU_FRDYI		IEN7
#define	IEN_ICU_SWINT		IEN3
#define	IEN_CMT0_CMI0		IEN4
#define	IEN_CMT1_CMI1		IEN5
#define	IEN_CMT2_CMI2		IEN6
#define	IEN_CMT3_CMI3		IEN7
#define	IEN_CAC_FERRF		IEN0
#define	IEN_CAC_MENDF		IEN1
#define	IEN_CAC_OVFF		IEN2
#define IEN_GPT_ETGIN           IEN0
#define IEN_GPT_ETGIP           IEN1
#define	IEN_RSPI0_SPEI0		IEN4
#define	IEN_RSPI0_SPRI0		IEN5
#define	IEN_RSPI0_SPTI0		IEN6
#define	IEN_RSPI0_SPII0		IEN7
#define IEN_GPT0_GTCIA0         IEN0
#define IEN_GPT0_GTCIB0         IEN1
#define IEN_GPT0_GTCIC0         IEN2
#define IEN_GPT0_GTCID0         IEN3
#define IEN_GPT0_GDTE0          IEN4
#define IEN_GPT0_GTCIE0         IEN5
#define IEN_GPT0_GTCIF0         IEN6
#define IEN_GPT0_GTCIV0         IEN7
#define IEN_GPT0_GTCIU0         IEN0
#define	IEN_DOC_DOPCF		IEN1
#define	IEN_RSCAN_COMFRXINT	IEN3
#define	IEN_RSCAN_RXFINT	IEN4
#define	IEN_RSCAN_TXINT		IEN5
#define	IEN_RSCAN_CHERRINT	IEN6
#define	IEN_RSCAN_GLERRINT	IEN7
#define	IEN_ICU_IRQ0		IEN0
#define	IEN_ICU_IRQ1		IEN1
#define	IEN_ICU_IRQ2		IEN2
#define	IEN_ICU_IRQ3		IEN3
#define	IEN_ICU_IRQ4		IEN4
#define	IEN_ICU_IRQ5		IEN5
#define	IEN_ICU_IRQ6		IEN6
#define	IEN_ICU_IRQ7		IEN7
#define	IEN_LVD_LVD1		IEN0
#define	IEN_LVD_LVD2		IEN1
#define IEN_GPT1_GTCIA1         IEN2
#define IEN_GPT1_GTCIB1         IEN3
#define IEN_GPT1_GTCIC1         IEN4
#define IEN_GPT1_GTCID1         IEN5
#define	IEN_S12AD_S12ADI	IEN6
#define	IEN_S12AD_GBADI		IEN7
#define	IEN_S12AD_GCADI		IEN0
#define	IEN_S12AD1_S12ADI1	IEN1
#define	IEN_S12AD1_GBADI1	IEN2
#define	IEN_S12AD1_GCADI1	IEN3
#define	IEN_CMPC0_CMPC0		IEN4
#define	IEN_CMPC1_CMPC1		IEN5
#define	IEN_CMPC2_CMPC2		IEN6
#define	IEN_S12AD2_S12ADI2	IEN7
#define	IEN_S12AD2_GBADI2	IEN0
#define	IEN_S12AD2_GCADI2	IEN1
#define	IEN_MTU0_TGIA0		IEN2
#define	IEN_MTU0_TGIB0		IEN3
#define	IEN_MTU0_TGIC0		IEN4
#define	IEN_MTU0_TGID0		IEN5
#define	IEN_MTU0_TCIV0		IEN6
#define	IEN_MTU0_TGIE0		IEN7
#define	IEN_MTU0_TGIF0		IEN0
#define	IEN_MTU1_TGIA1		IEN1
#define	IEN_MTU1_TGIB1		IEN2
#define	IEN_MTU1_TCIV1		IEN3
#define	IEN_MTU1_TCIU1		IEN4
#define	IEN_MTU2_TGIA2		IEN5
#define	IEN_MTU2_TGIB2		IEN6
#define	IEN_MTU2_TCIV2		IEN7
#define	IEN_MTU2_TCIU2		IEN0
#define	IEN_MTU3_TGIA3		IEN1
#define	IEN_MTU3_TGIB3		IEN2
#define	IEN_MTU3_TGIC3		IEN3
#define	IEN_MTU3_TGID3		IEN4
#define	IEN_MTU3_TCIV3		IEN5
#define	IEN_MTU4_TGIA4		IEN6
#define	IEN_MTU4_TGIB4		IEN7
#define	IEN_MTU4_TGIC4		IEN0
#define	IEN_MTU4_TGID4		IEN1
#define	IEN_MTU4_TCIV4		IEN2
#define	IEN_MTU5_TGIU5		IEN3
#define	IEN_MTU5_TGIV5		IEN4
#define	IEN_MTU5_TGIW5		IEN5
#define	IEN_MTU6_TGIA6		IEN6
#define	IEN_MTU6_TGIB6		IEN7
#define	IEN_MTU6_TGIC6		IEN0
#define	IEN_MTU6_TGID6		IEN1
#define	IEN_MTU6_TCIV6		IEN2
#define	IEN_MTU7_TGIA7		IEN5
#define	IEN_MTU7_TGIB7		IEN6
#define	IEN_MTU7_TGIC7		IEN7
#define	IEN_MTU7_TGID7		IEN0
#define	IEN_MTU7_TCIV7		IEN1
#define	IEN_MTU9_TGIA9		IEN7
#define	IEN_MTU9_TGIB9		IEN0
#define	IEN_MTU9_TGIC9		IEN1
#define	IEN_MTU9_TGID9		IEN2
#define	IEN_MTU9_TCIV9		IEN3
#define	IEN_MTU9_TGIE9		IEN4
#define	IEN_MTU9_TGIF9		IEN5
#define	IEN_POE_OEI1		IEN0
#define	IEN_POE_OEI2		IEN1
#define	IEN_POE_OEI3		IEN2
#define	IEN_POE_OEI4		IEN3
#define	IEN_POE_OEI5		IEN4
#define	IEN_CMPC3_CMPC3		IEN5
#define	IEN_TMR0_CMIA0		IEN6
#define	IEN_TMR0_CMIB0		IEN7
#define	IEN_TMR0_OVI0		IEN0
#define	IEN_TMR1_CMIA1		IEN1
#define	IEN_TMR1_CMIB1		IEN2
#define	IEN_TMR1_OVI1		IEN3
#define	IEN_TMR2_CMIA2		IEN4
#define	IEN_TMR2_CMIB2		IEN5
#define	IEN_TMR2_OVI2		IEN6
#define	IEN_TMR3_CMIA3		IEN7
#define	IEN_TMR3_CMIB3		IEN0
#define	IEN_TMR3_OVI3		IEN1
#define	IEN_TMR4_CMIA4		IEN2
#define	IEN_TMR4_CMIB4		IEN3
#define	IEN_TMR4_OVI4		IEN4
#define	IEN_TMR5_CMIA5		IEN5
#define	IEN_TMR5_CMIB5		IEN6
#define	IEN_TMR5_OVI5		IEN7
#define	IEN_TMR6_CMIA6		IEN0
#define	IEN_TMR6_CMIB6		IEN1
#define	IEN_TMR6_OVI6		IEN2
#define	IEN_TMR7_CMIA7		IEN3
#define	IEN_TMR7_CMIB7		IEN4
#define	IEN_TMR7_OVI7		IEN5
#define IEN_GPT1_GDTE1          IEN2
#define IEN_GPT1_GTCIE1         IEN3
#define IEN_GPT1_GTCIF1         IEN4
#define IEN_GPT1_GTCIV1         IEN5
#define IEN_GPT1_GTCIU1         IEN6
#define IEN_GPT2_GTCIA2         IEN7
#define IEN_GPT2_GTCIB2         IEN0
#define IEN_GPT2_GTCIC2         IEN1
#define IEN_GPT2_GTCID2         IEN2
#define IEN_GPT2_GDTE2          IEN3
#define IEN_GPT2_GTCIE2         IEN4
#define IEN_GPT2_GTCIF2         IEN5
#define IEN_GPT2_GTCIV2         IEN6
#define IEN_GPT2_GTCIU2         IEN7
#define IEN_GPT3_GTCIA3         IEN0
#define IEN_GPT3_GTCIB3         IEN1
#define	IEN_SCI1_ERI1		IEN2
#define	IEN_SCI1_RXI1		IEN3
#define	IEN_SCI1_TXI1		IEN4
#define	IEN_SCI1_TEI1		IEN5
#define	IEN_SCI5_ERI5		IEN6
#define	IEN_SCI5_RXI5		IEN7
#define	IEN_SCI5_TXI5		IEN0
#define	IEN_SCI5_TEI5		IEN1
#define	IEN_SCI6_ERI6		IEN2
#define	IEN_SCI6_RXI6		IEN3
#define	IEN_SCI6_TXI6		IEN4
#define	IEN_SCI6_TEI6		IEN5
#define IEN_SCI8_ERI8           IEN6
#define IEN_SCI8_RXI8           IEN7
#define IEN_SCI8_TXI8           IEN0
#define IEN_SCI8_TEI8           IEN1
#define IEN_SCI9_ERI9           IEN2
#define IEN_SCI9_RXI9           IEN3
#define IEN_SCI9_TXI9           IEN4
#define IEN_SCI9_TEI9           IEN5
#define IEN_GPT3_GTCIC3         IEN6
#define IEN_GPT3_GTCID3         IEN7
#define IEN_GPT3_GDTE3          IEN0
#define IEN_GPT3_GTCIE3         IEN1
#define IEN_GPT3_GTCIF3         IEN2
#define IEN_GPT3_GTCIV3         IEN3
#define IEN_GPT3_GTCIU3         IEN4
#define	IEN_RIIC0_EEI0		IEN6
#define	IEN_RIIC0_RXI0		IEN7
#define	IEN_RIIC0_TXI0		IEN0
#define	IEN_RIIC0_TEI0		IEN1
#define IEN_SCI11_ERI11         IEN2
#define IEN_SCI11_RXI11         IEN3
#define IEN_SCI11_TXI11         IEN4
#define IEN_SCI11_TEI11         IEN5

#define	VECT_BSC_BUSERR		16
#define	VECT_FCU_FRDYI		23
#define	VECT_ICU_SWINT		27
#define	VECT_CMT0_CMI0		28
#define	VECT_CMT1_CMI1		29
#define	VECT_CMT2_CMI2		30
#define	VECT_CMT3_CMI3		31
#define	VECT_CAC_FERRF		32
#define	VECT_CAC_MENDF		33
#define	VECT_CAC_OVFF		34
#define VECT_GPT_ETGIN          40
#define VECT_GPT_ETGIP          41
#define	VECT_RSPI0_SPEI0	44
#define	VECT_RSPI0_SPRI0	45
#define	VECT_RSPI0_SPTI0	46
#define	VECT_RSPI0_SPII0	47
#define VECT_GPT0_GTCIA0        48
#define VECT_GPT0_GTCIB0        49
#define VECT_GPT0_GTCIC0        50
#define VECT_GPT0_GTCID0        51
#define VECT_GPT0_GDTE0         52
#define VECT_GPT0_GTCIE0        53
#define VECT_GPT0_GTCIF0        54
#define VECT_GPT0_GTCIV0        55
#define VECT_GPT0_GTCIU0        56
#define	VECT_DOC_DOPCF		57
#define	VECT_RSCAN_COMFRXINT	59
#define	VECT_RSCAN_RXFINT	60
#define	VECT_RSCAN_TXINT	61
#define	VECT_RSCAN_CHERRINT	62
#define	VECT_RSCAN_GLERRINT	63
#define	VECT_ICU_IRQ0		64
#define	VECT_ICU_IRQ1		65
#define	VECT_ICU_IRQ2		66
#define	VECT_ICU_IRQ3		67
#define	VECT_ICU_IRQ4		68
#define	VECT_ICU_IRQ5		69
#define	VECT_ICU_IRQ6		70
#define	VECT_ICU_IRQ7		71
#define	VECT_LVD_LVD1		88
#define	VECT_LVD_LVD2		89
#define VECT_GPT1_GTCIA1        98
#define VECT_GPT1_GTCIB1        99
#define VECT_GPT1_GTCIC1        100
#define VECT_GPT1_GTCID1        101
#define	VECT_S12AD_S12ADI	102
#define	VECT_S12AD_GBADI	103
#define	VECT_S12AD_GCADI	104
#define	VECT_S12AD1_S12ADI1	105
#define	VECT_S12AD1_GBADI1	106
#define	VECT_S12AD1_GCADI1	107
#define	VECT_CMPC0_CMPC0	108
#define	VECT_CMPC1_CMPC1	109
#define	VECT_CMPC2_CMPC2	110
#define	VECT_S12AD2_S12ADI2	111
#define	VECT_S12AD2_GBADI2	112
#define	VECT_S12AD2_GCADI2	113
#define	VECT_MTU0_TGIA0		114
#define	VECT_MTU0_TGIB0		115
#define	VECT_MTU0_TGIC0		116
#define	VECT_MTU0_TGID0		117
#define	VECT_MTU0_TCIV0		118
#define	VECT_MTU0_TGIE0		119
#define	VECT_MTU0_TGIF0		120
#define	VECT_MTU1_TGIA1		121
#define	VECT_MTU1_TGIB1		122
#define	VECT_MTU1_TCIV1		123
#define	VECT_MTU1_TCIU1		124
#define	VECT_MTU2_TGIA2		125
#define	VECT_MTU2_TGIB2		126
#define	VECT_MTU2_TCIV2		127
#define	VECT_MTU2_TCIU2		128
#define	VECT_MTU3_TGIA3		129
#define	VECT_MTU3_TGIB3		130
#define	VECT_MTU3_TGIC3		131
#define	VECT_MTU3_TGID3		132
#define	VECT_MTU3_TCIV3		133
#define	VECT_MTU4_TGIA4		134
#define	VECT_MTU4_TGIB4		135
#define	VECT_MTU4_TGIC4		136
#define	VECT_MTU4_TGID4		137
#define	VECT_MTU4_TCIV4		138
#define	VECT_MTU5_TGIU5		139
#define	VECT_MTU5_TGIV5		140
#define	VECT_MTU5_TGIW5		141
#define	VECT_MTU6_TGIA6		142
#define	VECT_MTU6_TGIB6		143
#define	VECT_MTU6_TGIC6		144
#define	VECT_MTU6_TGID6		145
#define	VECT_MTU6_TCIV6		146
#define	VECT_MTU7_TGIA7		149
#define	VECT_MTU7_TGIB7		150
#define	VECT_MTU7_TGIC7		151
#define	VECT_MTU7_TGID7		152
#define	VECT_MTU7_TCIV7		153
#define	VECT_MTU9_TGIA9		159
#define	VECT_MTU9_TGIB9		160
#define	VECT_MTU9_TGIC9		161
#define	VECT_MTU9_TGID9		162
#define	VECT_MTU9_TCIV9		163
#define	VECT_MTU9_TGIE9		164
#define	VECT_MTU9_TGIF9		165
#define	VECT_POE_OEI1		168
#define	VECT_POE_OEI2		169
#define	VECT_POE_OEI3		170
#define	VECT_POE_OEI4		171
#define	VECT_POE_OEI5		172
#define	VECT_CMPC3_CMPC3	173
#define	VECT_TMR0_CMIA0		174
#define	VECT_TMR0_CMIB0		175
#define	VECT_TMR0_OVI0		176
#define	VECT_TMR1_CMIA1		177
#define	VECT_TMR1_CMIB1		178
#define	VECT_TMR1_OVI1		179
#define	VECT_TMR2_CMIA2		180
#define	VECT_TMR2_CMIB2		181
#define	VECT_TMR2_OVI2		182
#define	VECT_TMR3_CMIA3		183
#define	VECT_TMR3_CMIB3		184
#define	VECT_TMR3_OVI3		185
#define	VECT_TMR4_CMIA4		186
#define	VECT_TMR4_CMIB4		187
#define	VECT_TMR4_OVI4		188
#define	VECT_TMR5_CMIA5		189
#define	VECT_TMR5_CMIB5		190
#define	VECT_TMR5_OVI5		191
#define	VECT_TMR6_CMIA6		192
#define	VECT_TMR6_CMIB6		193
#define	VECT_TMR6_OVI6		194
#define	VECT_TMR7_CMIA7		195
#define	VECT_TMR7_CMIB7		196
#define	VECT_TMR7_OVI7		197
#define VECT_GPT1_GDTE1         202
#define VECT_GPT1_GTCIE1        203
#define VECT_GPT1_GTCIF1        204
#define VECT_GPT1_GTCIV1        205
#define VECT_GPT1_GTCIU1        206
#define VECT_GPT2_GTCIA2        207
#define VECT_GPT2_GTCIB2        208
#define VECT_GPT2_GTCIC2        209
#define VECT_GPT2_GTCID2        210
#define VECT_GPT2_GDTE2         211
#define VECT_GPT2_GTCIE2        212
#define VECT_GPT2_GTCIF2        213
#define VECT_GPT2_GTCIV2        214
#define VECT_GPT2_GTCIU2        215
#define VECT_GPT3_GTCIA3        216
#define VECT_GPT3_GTCIB3        217
#define	VECT_SCI1_ERI1		218
#define	VECT_SCI1_RXI1		219
#define	VECT_SCI1_TXI1		220
#define	VECT_SCI1_TEI1		221
#define	VECT_SCI5_ERI5		222
#define	VECT_SCI5_RXI5		223
#define	VECT_SCI5_TXI5		224
#define	VECT_SCI5_TEI5		225
#define	VECT_SCI6_ERI6		226
#define	VECT_SCI6_RXI6		227
#define	VECT_SCI6_TXI6		228
#define	VECT_SCI6_TEI6		229
#define VECT_SCI8_ERI8          230
#define VECT_SCI8_RXI8          231
#define VECT_SCI8_TXI8          232
#define VECT_SCI8_TEI8          233
#define VECT_SCI9_ERI9          234
#define VECT_SCI9_RXI9          235
#define VECT_SCI9_TXI9          236
#define VECT_SCI9_TEI9          237
#define VECT_GPT3_GTCIC3        238
#define VECT_GPT3_GTCID3        239
#define VECT_GPT3_GDTE3         240
#define VECT_GPT3_GTCIE3        241
#define VECT_GPT3_GTCIF3        242
#define VECT_GPT3_GTCIV3        243
#define VECT_GPT3_GTCIU3        244
#define	VECT_RIIC0_EEI0		246
#define	VECT_RIIC0_RXI0		247
#define	VECT_RIIC0_TXI0		248
#define	VECT_RIIC0_TEI0		249
#define VECT_SCI11_ERI11        250
#define VECT_SCI11_RXI11        251
#define VECT_SCI11_TXI11        252
#define VECT_SCI11_TEI11        253

#define	MSTP_DTC	SYSTEM.MSTPCRA.BIT.MSTPA28
#define	MSTP_S12AD2	SYSTEM.MSTPCRA.BIT.MSTPA23
#define	MSTP_DA		SYSTEM.MSTPCRA.BIT.MSTPA19
#define	MSTP_S12AD	SYSTEM.MSTPCRA.BIT.MSTPA17
#define	MSTP_S12AD1	SYSTEM.MSTPCRA.BIT.MSTPA16
#define	MSTP_CMT0	SYSTEM.MSTPCRA.BIT.MSTPA15
#define	MSTP_CMT1	SYSTEM.MSTPCRA.BIT.MSTPA15
#define	MSTP_CMT2	SYSTEM.MSTPCRA.BIT.MSTPA14
#define	MSTP_CMT3	SYSTEM.MSTPCRA.BIT.MSTPA14
#define	MSTP_MTU	SYSTEM.MSTPCRA.BIT.MSTPA9
#define	MSTP_MTU0	SYSTEM.MSTPCRA.BIT.MSTPA9
#define	MSTP_MTU1	SYSTEM.MSTPCRA.BIT.MSTPA9
#define	MSTP_MTU2	SYSTEM.MSTPCRA.BIT.MSTPA9
#define	MSTP_MTU3	SYSTEM.MSTPCRA.BIT.MSTPA9
#define	MSTP_MTU4	SYSTEM.MSTPCRA.BIT.MSTPA9
#define	MSTP_MTU5	SYSTEM.MSTPCRA.BIT.MSTPA9
#define	MSTP_MTU6	SYSTEM.MSTPCRA.BIT.MSTPA9
#define	MSTP_MTU7	SYSTEM.MSTPCRA.BIT.MSTPA9
#define	MSTP_MTU9	SYSTEM.MSTPCRA.BIT.MSTPA9
#define	MSTP_GPT	SYSTEM.MSTPCRA.BIT.MSTPA7
#define	MSTP_GPT0	SYSTEM.MSTPCRA.BIT.MSTPA7
#define	MSTP_GPT1	SYSTEM.MSTPCRA.BIT.MSTPA7
#define	MSTP_GPT2	SYSTEM.MSTPCRA.BIT.MSTPA7
#define	MSTP_GPT3	SYSTEM.MSTPCRA.BIT.MSTPA7
#define	MSTP_GPT01	SYSTEM.MSTPCRA.BIT.MSTPA7
#define	MSTP_GPT23	SYSTEM.MSTPCRA.BIT.MSTPA7
#define	MSTP_TMR0	SYSTEM.MSTPCRA.BIT.MSTPA5
#define	MSTP_TMR1	SYSTEM.MSTPCRA.BIT.MSTPA5
#define	MSTP_TMR01	SYSTEM.MSTPCRA.BIT.MSTPA5
#define	MSTP_TMR2	SYSTEM.MSTPCRA.BIT.MSTPA4
#define	MSTP_TMR3	SYSTEM.MSTPCRA.BIT.MSTPA4
#define	MSTP_TMR23	SYSTEM.MSTPCRA.BIT.MSTPA4
#define	MSTP_TMR4	SYSTEM.MSTPCRA.BIT.MSTPA3
#define	MSTP_TMR5	SYSTEM.MSTPCRA.BIT.MSTPA3
#define	MSTP_TMR45	SYSTEM.MSTPCRA.BIT.MSTPA3
#define	MSTP_TMR6	SYSTEM.MSTPCRA.BIT.MSTPA2
#define	MSTP_TMR7	SYSTEM.MSTPCRA.BIT.MSTPA2
#define	MSTP_TMR67	SYSTEM.MSTPCRA.BIT.MSTPA2
#define	MSTP_SCI1	SYSTEM.MSTPCRB.BIT.MSTPB30
#define	MSTP_SMCI1	SYSTEM.MSTPCRB.BIT.MSTPB30
#define	MSTP_SCI5	SYSTEM.MSTPCRB.BIT.MSTPB26
#define	MSTP_SMCI5	SYSTEM.MSTPCRB.BIT.MSTPB26
#define	MSTP_SCI6	SYSTEM.MSTPCRB.BIT.MSTPB25
#define	MSTP_SMCI6	SYSTEM.MSTPCRB.BIT.MSTPB25
#define	MSTP_CRC	SYSTEM.MSTPCRB.BIT.MSTPB23
#define	MSTP_RIIC0	SYSTEM.MSTPCRB.BIT.MSTPB21
#define	MSTP_RSPI0	SYSTEM.MSTPCRB.BIT.MSTPB17
#define	MSTP_CMPC0	SYSTEM.MSTPCRB.BIT.MSTPB10
#define	MSTP_CMPC1	SYSTEM.MSTPCRB.BIT.MSTPB10
#define	MSTP_CMPC2	SYSTEM.MSTPCRB.BIT.MSTPB10
#define	MSTP_CMPC3	SYSTEM.MSTPCRB.BIT.MSTPB10
#define	MSTP_DOC	SYSTEM.MSTPCRB.BIT.MSTPB6
#define	MSTP_RSCAN	SYSTEM.MSTPCRB.BIT.MSTPB0
#define	MSTP_RSCAN0	SYSTEM.MSTPCRB.BIT.MSTPB0
#define	MSTP_SCI8	SYSTEM.MSTPCRC.BIT.MSTPC27
#define	MSTP_SMCI8	SYSTEM.MSTPCRC.BIT.MSTPC27
#define	MSTP_SCI9	SYSTEM.MSTPCRC.BIT.MSTPC26
#define	MSTP_SMCI9	SYSTEM.MSTPCRC.BIT.MSTPC26
#define	MSTP_SCI11	SYSTEM.MSTPCRC.BIT.MSTPC24
#define	MSTP_SMCI11	SYSTEM.MSTPCRC.BIT.MSTPC24
#define	MSTP_CAC	SYSTEM.MSTPCRC.BIT.MSTPC19
#define	MSTP_RAM0	SYSTEM.MSTPCRC.BIT.MSTPC0

/*
    The following macros are provided by our vendor. Any changes that we make to comply with
    PC-lint note 9023 and/or MISRA Rule 1.3 may create defects. So, although this type of macro
    is not recommended for code designed by Whirlpool, it is allowed for the macros below.
*/
#define IR__( x )       ICU.IR[ IR ## x ].BIT.IR
#define IR_( x )        IR__( x )
#define IR( x , y )     IR_( _ ## x ## _ ## y )                 //lint !e9023
#define DTCE__( x )     ICU.DTCER[ DTCE ## x ].BIT.DTCE
#define DTCE_( x )      DTCE__( x )
#define DTCE( x , y )   DTCE_( _ ## x ## _ ## y )               //lint !e9023
#define IEN__( x )      ICU.IER[ IER ## x ].BIT.IEN ## x        //lint !e9023
#define IEN_( x )       IEN__( x )
#define IEN( x , y )    IEN_( _ ## x ## _ ## y )                //lint !e9023
#define IPR__( x )      ICU.IPR[ IPR ## x ].BIT.IPR
#define IPR_( x )       IPR__( x )
#define IPR( x , y )    IPR_( _ ## x ## _ ## y )                //lint !e9023
#define VECT__( x )     VECT ## x
#define VECT_( x )      VECT__( x )
#define VECT( x , y )   VECT_( _ ## x ## _ ## y )               //lint !e9023
#define MSTP__( x )     MSTP ## x
#define MSTP_( x )      MSTP__( x )
#define MSTP( x )       MSTP_( _ ## x )

#define	BSC		(*(volatile struct st_bsc        __sfr __evenaccess *)0x81300)
#define	CAC		(*(volatile struct st_cac        __sfr __evenaccess *)0x8B000)
#define	RSCAN	(*(volatile struct st_rscan        __sfr __evenaccess *)0xA8322)
#define	RSCAN0	(*(volatile struct st_rscan0       __sfr __evenaccess *)0xA8300)
#define	CMPC0	(*(volatile struct st_cmpc       __sfr __evenaccess *)0xA0C80)
#define	CMPC1	(*(volatile struct st_cmpc       __sfr __evenaccess *)0xA0CA0)
#define	CMPC2	(*(volatile struct st_cmpc       __sfr __evenaccess *)0xA0CC0)
#define	CMPC3	(*(volatile struct st_cmpc       __sfr __evenaccess *)0xA0CE0)
#define	CMT		(*(volatile struct st_cmt        __sfr __evenaccess *)0x88000)
#define	CMT0	(*(volatile struct st_cmt0       __sfr __evenaccess *)0x88002)
#define	CMT1	(*(volatile struct st_cmt0       __sfr __evenaccess *)0x88008)
#define	CMT2	(*(volatile struct st_cmt0       __sfr __evenaccess *)0x88012)
#define	CMT3	(*(volatile struct st_cmt0       __sfr __evenaccess *)0x88018)
#define	CRC		(*(volatile struct st_crc        __sfr __evenaccess *)0x88280)
#define	DA		(*(volatile struct st_da         __sfr __evenaccess *)0x880C0)
#define	DOC		(*(volatile struct st_doc        __sfr __evenaccess *)0x8B080)
#define	DTC		(*(volatile struct st_dtc        __sfr __evenaccess *)0x82400)
#define	FLASH	(*(volatile struct st_flash      __sfr __evenaccess *)0x81000)
#define	FLASHCONST		(*(volatile struct st_flashconst __sfr __evenaccess *)0x7FC350)
#define	GPT		(*(volatile struct st_gpt        __sfr __evenaccess *)0xC2000)
#define	GPT0	(*(volatile struct st_gpt0       __sfr __evenaccess *)0xC2100)
#define	GPT1	(*(volatile struct st_gpt0       __sfr __evenaccess *)0xC2180)
#define	GPT2	(*(volatile struct st_gpt0       __sfr __evenaccess *)0xC2200)
#define	GPT3	(*(volatile struct st_gpt0       __sfr __evenaccess *)0xC2280)
#define	GPT01	(*(volatile struct st_gpt01      __sfr __evenaccess *)0xC2300)
#define	GPT23	(*(volatile struct st_gpt01      __sfr __evenaccess *)0xC2380)
#define	ICU		(*(volatile struct st_icu        __sfr __evenaccess *)0x87000)
#define	IWDT	(*(volatile struct st_iwdt       __sfr __evenaccess *)0x88030)
#define	MPC		(*(volatile struct st_mpc        __sfr __evenaccess *)0x8C11F)
#define	MPU		(*(volatile struct st_mpu        __sfr __evenaccess *)0x86400)
#define	MTU		(*(volatile struct st_mtu        __sfr __evenaccess *)0xC120A)
#define	MTU0	(*(volatile struct st_mtu0       __sfr __evenaccess *)0xC1290)
#define	MTU1	(*(volatile struct st_mtu1       __sfr __evenaccess *)0xC1290)
#define	MTU2	(*(volatile struct st_mtu2       __sfr __evenaccess *)0xC1292)
#define	MTU3	(*(volatile struct st_mtu3       __sfr __evenaccess *)0xC1200)
#define	MTU4	(*(volatile struct st_mtu4       __sfr __evenaccess *)0xC1200)
#define	MTU5	(*(volatile struct st_mtu5       __sfr __evenaccess *)0xC1A94)
#define	MTU6	(*(volatile struct st_mtu6       __sfr __evenaccess *)0xC1A00)
#define	MTU7	(*(volatile struct st_mtu7       __sfr __evenaccess *)0xC1A00)
#define	MTU9	(*(volatile struct st_mtu9       __sfr __evenaccess *)0xC1296)
#define	POE		(*(volatile struct st_poe        __sfr __evenaccess *)0x8C4C0)

#define GPIO0   ((volatile GPIO_TYPE __sfr __evenaccess *)0x8C000)
#define GPIO1   ((volatile GPIO_TYPE __sfr __evenaccess *)0x8C001)
#define GPIO2   ((volatile GPIO_TYPE __sfr __evenaccess *)0x8C002)
#define GPIO3   ((volatile GPIO_TYPE __sfr __evenaccess *)0x8C003)
#define GPIO4   ((volatile GPIO_TYPE __sfr __evenaccess *)0x8C004)
#define GPIO5   ((volatile GPIO_TYPE __sfr __evenaccess *)0x8C005)
#define GPIO6   ((volatile GPIO_TYPE __sfr __evenaccess *)0x8C006)
#define GPIO7   ((volatile GPIO_TYPE __sfr __evenaccess *)0x8C007)
#define GPIO8   ((volatile GPIO_TYPE __sfr __evenaccess *)0x8C008)
#define GPIO9   ((volatile GPIO_TYPE __sfr __evenaccess *)0x8C009)
#define GPIOA   ((volatile GPIO_TYPE __sfr __evenaccess *)0x8C00A)
#define GPIOB   ((volatile GPIO_TYPE __sfr __evenaccess *)0x8C00B)
#define GPIOD   ((volatile GPIO_TYPE __sfr __evenaccess *)0x8C00D)
#define GPIOE   ((volatile GPIO_TYPE __sfr __evenaccess *)0x8C00E)

#define ODR_PORT0   ((volatile ODR_TYPE __sfr __evenaccess *)0x8C080)
#define ODR_PORT1   ((volatile ODR_TYPE __sfr __evenaccess *)0x8C082)
#define ODR_PORT2   ((volatile ODR_TYPE __sfr __evenaccess *)0x8C084)
#define ODR_PORT3   ((volatile ODR_TYPE __sfr __evenaccess *)0x8C086)
#define ODR_PORT7   ((volatile ODR_TYPE __sfr __evenaccess *)0x8C08E)
#define ODR_PORT8   ((volatile ODR_TYPE __sfr __evenaccess *)0x8C090)
#define ODR_PORT9   ((volatile ODR_TYPE __sfr __evenaccess *)0x8C092)
#define ODR_PORTA   ((volatile ODR_TYPE __sfr __evenaccess *)0x8C094)
#define ODR_PORTB   ((volatile ODR_TYPE __sfr __evenaccess *)0x8C096)
#define ODR_PORTD   ((volatile ODR_TYPE __sfr __evenaccess *)0x8C09A)
#define ODR_PORTE   ((volatile ODR_TYPE __sfr __evenaccess *)0x8C09C)

#define	RIIC0	(*(volatile struct st_riic       __sfr __evenaccess *)0x88300)
#define	RSPI0	(*(volatile struct st_rspi       __sfr __evenaccess *)0x88380)
#define	S12AD	(*(volatile struct st_s12ad      __sfr __evenaccess *)0x89000)
#define	S12AD1	(*(volatile struct st_s12ad1     __sfr __evenaccess *)0x89200)
#define	S12AD2	(*(volatile struct st_s12ad2     __sfr __evenaccess *)0x89400)
#define	SCI1	(*(volatile struct st_sci        __sfr __evenaccess *)0x8A020)
#define	SCI5	(*(volatile struct st_sci        __sfr __evenaccess *)0x8A0A0)
#define	SCI6	(*(volatile struct st_sci        __sfr __evenaccess *)0x8A0C0)
#define	SCI8	(*(volatile struct st_sci        __sfr __evenaccess *)0x8A100)
#define	SCI9	(*(volatile struct st_sci        __sfr __evenaccess *)0x8A120)
#define	SCI11	(*(volatile struct st_sci        __sfr __evenaccess *)0xD0000)
#define	SMCI1	(*(volatile struct st_smci       __sfr __evenaccess *)0x8A020)
#define	SMCI5	(*(volatile struct st_smci       __sfr __evenaccess *)0x8A0A0)
#define	SMCI6	(*(volatile struct st_smci       __sfr __evenaccess *)0x8A0C0)
#define	SMCI8	(*(volatile struct st_smci       __sfr __evenaccess *)0x8A100)
#define	SMCI9	(*(volatile struct st_smci       __sfr __evenaccess *)0x8A120)
#define	SMCI11	(*(volatile struct st_smci       __sfr __evenaccess *)0xD0000)
#define	SYSTEM	(*(volatile struct st_system     __sfr __evenaccess *)0x80000)
#define	TMR0	(*(volatile struct st_tmr0       __sfr __evenaccess *)0x88200)
#define	TMR1	(*(volatile struct st_tmr1       __sfr __evenaccess *)0x88201)
#define	TMR2	(*(volatile struct st_tmr0       __sfr __evenaccess *)0x88210)
#define	TMR3	(*(volatile struct st_tmr1       __sfr __evenaccess *)0x88211)
#define	TMR4	(*(volatile struct st_tmr0       __sfr __evenaccess *)0x88220)
#define	TMR5	(*(volatile struct st_tmr1       __sfr __evenaccess *)0x88221)
#define	TMR6	(*(volatile struct st_tmr0       __sfr __evenaccess *)0x88230)
#define	TMR7	(*(volatile struct st_tmr1       __sfr __evenaccess *)0x88231)
#define	TMR01	(*(volatile struct st_tmr01      __sfr __evenaccess *)0x88204)
#define	TMR23	(*(volatile struct st_tmr01      __sfr __evenaccess *)0x88214)
#define	TMR45	(*(volatile struct st_tmr01      __sfr __evenaccess *)0x88224)
#define	TMR67	(*(volatile struct st_tmr01      __sfr __evenaccess *)0x88234)

typedef enum enum_ir {
IR_BSC_BUSERR=16,IR_FCU_FRDYI=23,
IR_ICU_SWINT=27,
IR_CMT0_CMI0,
IR_CMT1_CMI1,
IR_CMT2_CMI2,
IR_CMT3_CMI3,
IR_CAC_FERRF,IR_CAC_MENDF,IR_CAC_OVFF,
IR_GPT_ETGIN=40,IR_GPT_ETGIP,
IR_RSPI0_SPEI0=44,IR_RSPI0_SPRI0,IR_RSPI0_SPTI0,IR_RSPI0_SPII0,
IR_GPT0_GTCIA0,IR_GPT0_GTCIB0,IR_GPT0_GTCIC0,IR_GPT0_GTCID0,IR_GPT0_GDTE0,
IR_GPT0_GTCIE0,IR_GPT0_GTCIF0,IR_GPT0_GTCIV0,IR_GPT0_GTCIU0,
IR_DOC_DOPCF=57,
IR_RSCAN_COMFRXINT=59,IR_RSCAN_RXFINT,IR_RSCAN_TXINT,IR_RSCAN_CHERRINT,IR_RSCAN_GLERRINT,
IR_ICU_IRQ0=64,IR_ICU_IRQ1,IR_ICU_IRQ2,IR_ICU_IRQ3,IR_ICU_IRQ4,IR_ICU_IRQ5,IR_ICU_IRQ6,IR_ICU_IRQ7,
IR_LVD_LVD1=88,IR_LVD_LVD2,
IR_GPT1_GTCIA1=98,IR_GPT1_GTCIB1,IR_GPT1_GTCIC1,IR_GPT1_GTCID1,
IR_S12AD_S12ADI=102,IR_S12AD_GBADI,IR_S12AD_GCADI,
IR_S12AD1_S12ADI1,IR_S12AD1_GBADI1,IR_S12AD1_GCADI1,
IR_CMPC0_CMPC0,
IR_CMPC1_CMPC1,
IR_CMPC2_CMPC2,
IR_S12AD2_S12ADI2,IR_S12AD2_GBADI2,IR_S12AD2_GCADI2,
IR_MTU0_TGIA0,IR_MTU0_TGIB0,IR_MTU0_TGIC0,IR_MTU0_TGID0,IR_MTU0_TCIV0,IR_MTU0_TGIE0,IR_MTU0_TGIF0,
IR_MTU1_TGIA1,IR_MTU1_TGIB1,IR_MTU1_TCIV1,IR_MTU1_TCIU1,
IR_MTU2_TGIA2,IR_MTU2_TGIB2,IR_MTU2_TCIV2,IR_MTU2_TCIU2,
IR_MTU3_TGIA3,IR_MTU3_TGIB3,IR_MTU3_TGIC3,IR_MTU3_TGID3,IR_MTU3_TCIV3,
IR_MTU4_TGIA4,IR_MTU4_TGIB4,IR_MTU4_TGIC4,IR_MTU4_TGID4,IR_MTU4_TCIV4,
IR_MTU5_TGIU5,IR_MTU5_TGIV5,IR_MTU5_TGIW5,
IR_MTU6_TGIA6,IR_MTU6_TGIB6,IR_MTU6_TGIC6,IR_MTU6_TGID6,IR_MTU6_TCIV6,
IR_MTU7_TGIA7=149,IR_MTU7_TGIB7,IR_MTU7_TGIC7,IR_MTU7_TGID7,IR_MTU7_TCIV7,
IR_MTU9_TGIA9=159,IR_MTU9_TGIB9,IR_MTU9_TGIC9,IR_MTU9_TGID9,IR_MTU9_TCIV9,IR_MTU9_TGIE9,IR_MTU9_TGIF9,
IR_POE_OEI1=168,IR_POE_OEI2,IR_POE_OEI3,IR_POE_OEI4,IR_POE_OEI5,
IR_CMPC3_CMPC3,
IR_TMR0_CMIA0,IR_TMR0_CMIB0,IR_TMR0_OVI0,
IR_TMR1_CMIA1,IR_TMR1_CMIB1,IR_TMR1_OVI1,
IR_TMR2_CMIA2,IR_TMR2_CMIB2,IR_TMR2_OVI2,
IR_TMR3_CMIA3,IR_TMR3_CMIB3,IR_TMR3_OVI3,
IR_TMR4_CMIA4,IR_TMR4_CMIB4,IR_TMR4_OVI4,
IR_TMR5_CMIA5,IR_TMR5_CMIB5,IR_TMR5_OVI5,
IR_TMR6_CMIA6,IR_TMR6_CMIB6,IR_TMR6_OVI6,
IR_TMR7_CMIA7,IR_TMR7_CMIB7,IR_TMR7_OVI7,
IR_GPT1_GDTE1=202,IR_GPT1_GTCIE1,IR_GPT1_GTCIF1,IR_GPT1_GTCIV1,IR_GPT1_GTCIU1,
IR_GPT2_GTCIA2,IR_GPT2_GTCIB2,IR_GPT2_GTCIC2,IR_GPT2_GTCID2,IR_GPT2_GDTE2,
IR_GPT2_GTCIE2,IR_GPT2_GTCIF2,IR_GPT2_GTCIV2,IR_GPT2_GTCIU2,
IR_GPT3_GTCIA3,IR_GPT3_GTCIB3,
IR_SCI1_ERI1,IR_SCI1_RXI1,IR_SCI1_TXI1,IR_SCI1_TEI1,
IR_SCI5_ERI5,IR_SCI5_RXI5,IR_SCI5_TXI5,IR_SCI5_TEI5,
IR_SCI6_ERI6,IR_SCI6_RXI6,IR_SCI6_TXI6,IR_SCI6_TEI6,
IR_SCI8_ERI8,IR_SCI8_RXI8,IR_SCI8_TXI8,IR_SCI8_TEI8,
IR_SCI9_ERI9,IR_SCI9_RXI9,IR_SCI9_TXI9,IR_SCI9_TEI9,
IR_GPT3_GTCIC3,IR_GPT3_GTCID3,IR_GPT3_GDTE3,
IR_GPT3_GTCIE3,IR_GPT3_GTCIF3,IR_GPT3_GTCIV3,IR_GPT3_GTCIU3,
IR_RIIC0_EEI0=246,IR_RIIC0_RXI0,IR_RIIC0_TXI0,IR_RIIC0_TEI0,
IR_SCI11_ERI11,IR_SCI11_RXI11,IR_SCI11_TXI11,IR_SCI11_TEI11
} enum_ir_t;

typedef enum enum_dtce {
DTCE_ICU_SWINT=27,
DTCE_CMT0_CMI0,
DTCE_CMT1_CMI1,
DTCE_CMT2_CMI2,
DTCE_CMT3_CMI3,
DTCE_RSPI0_SPRI0=45,DTCE_RSPI0_SPTI0,
DTCE_GPT0_GTCIA0=48,DTCE_GPT0_GTCIB0,DTCE_GPT0_GTCIC0,DTCE_GPT0_GTCID0,
DTCE_GPT0_GTCIE0=53,DTCE_GPT0_GTCIF0,DTCE_GPT0_GTCIV0,DTCE_GPT0_GTCIU0,
DTCE_RSCAN_COMFRXINT=59,
DTCE_ICU_IRQ0=64,DTCE_ICU_IRQ1,DTCE_ICU_IRQ2,DTCE_ICU_IRQ3,DTCE_ICU_IRQ4,DTCE_ICU_IRQ5,DTCE_ICU_IRQ6,DTCE_ICU_IRQ7,
DTCE_GPT1_GTCIA1=98,DTCE_GPT1_GTCIB1,DTCE_GPT1_GTCIC1,DTCE_GPT1_GTCID1,
DTCE_S12AD_S12ADI=102,DTCE_S12AD_GBADI,DTCE_S12AD_GCADI,
DTCE_S12AD1_S12ADI1,DTCE_S12AD1_GBADI1,DTCE_S12AD1_GCADI1,
DTCE_CMPC0_CMPC0,
DTCE_CMPC1_CMPC1,
DTCE_CMPC2_CMPC2,
DTCE_S12AD2_S12ADI2,DTCE_S12AD2_GBADI2,DTCE_S12AD2_GCADI2,
DTCE_MTU0_TGIA0,DTCE_MTU0_TGIB0,DTCE_MTU0_TGIC0,DTCE_MTU0_TGID0,
DTCE_MTU1_TGIA1=121,DTCE_MTU1_TGIB1,
DTCE_MTU2_TGIA2=125,DTCE_MTU2_TGIB2,
DTCE_MTU3_TGIA3=129,DTCE_MTU3_TGIB3,DTCE_MTU3_TGIC3,DTCE_MTU3_TGID3,
DTCE_MTU4_TGIA4=134,DTCE_MTU4_TGIB4,DTCE_MTU4_TGIC4,DTCE_MTU4_TGID4,DTCE_MTU4_TCIV4,
DTCE_MTU5_TGIU5,DTCE_MTU5_TGIV5,DTCE_MTU5_TGIW5,
DTCE_MTU6_TGIA6,DTCE_MTU6_TGIB6,DTCE_MTU6_TGIC6,DTCE_MTU6_TGID6,
DTCE_MTU7_TGIA7=149,DTCE_MTU7_TGIB7,DTCE_MTU7_TGIC7,DTCE_MTU7_TGID7,DTCE_MTU7_TCIV7,
DTCE_MTU9_TGIA9=159,DTCE_MTU9_TGIB9,DTCE_MTU9_TGIC9,DTCE_MTU9_TGID9,
DTCE_CMPC3_CMPC3=173,
DTCE_TMR0_CMIA0,DTCE_TMR0_CMIB0,
DTCE_TMR1_CMIA1=177,DTCE_TMR1_CMIB1,
DTCE_TMR2_CMIA2=180,DTCE_TMR2_CMIB2,
DTCE_TMR3_CMIA3=183,DTCE_TMR3_CMIB3,
DTCE_TMR4_CMIA4=186,DTCE_TMR4_CMIB4,
DTCE_TMR5_CMIA5=189,DTCE_TMR5_CMIB5,
DTCE_TMR6_CMIA6=192,DTCE_TMR6_CMIB6,
DTCE_TMR7_CMIA7=195,DTCE_TMR7_CMIB7,
DTCE_GPT1_GTCIE1=203,DTCE_GPT1_GTCIF1,DTCE_GPT1_GTCIV1,DTCE_GPT1_GTCIU1,
DTCE_GPT2_GTCIA2,DTCE_GPT2_GTCIB2,DTCE_GPT2_GTCIC2,DTCE_GPT2_GTCID2,
DTCE_GPT2_GTCIE2=212,DTCE_GPT2_GTCIF2,DTCE_GPT2_GTCIV2,DTCE_GPT2_GTCIU2,
DTCE_GPT3_GTCIA3,DTCE_GPT3_GTCIB3,
DTCE_SCI1_RXI1=219,DTCE_SCI1_TXI1,
DTCE_SCI5_RXI5=223,DTCE_SCI5_TXI5,
DTCE_SCI6_RXI6=227,DTCE_SCI6_TXI6,
DTCE_SCI8_RXI8=231,DTCE_SCI8_TXI8,
DTCE_SCI9_RXI9=235,DTCE_SCI9_TXI9,
DTCE_GPT3_GTCIC3=238,DTCE_GPT3_GTCID3,
DTCE_GPT3_GTCIE3=241,DTCE_GPT3_GTCIF3,DTCE_GPT3_GTCIV3,DTCE_GPT3_GTCIU3,
DTCE_RIIC0_RXI0=247,DTCE_RIIC0_TXI0,
DTCE_SCI11_RXI11=251,DTCE_SCI11_TXI11
} enum_dtce_t;

typedef enum enum_ier {
IER_BSC_BUSERR=0x02,
IER_FCU_FRDYI=0x02,
IER_ICU_SWINT=0x03,
IER_CMT0_CMI0=0x03,
IER_CMT1_CMI1=0x03,
IER_CMT2_CMI2=0x03,
IER_CMT3_CMI3=0x03,
IER_CAC_FERRF=0x04,IER_CAC_MENDF=0x04,IER_CAC_OVFF=0x04,
IER_GPT_ETGIN=0x05,IER_GPT_ETGIP=0x05,
IER_RSPI0_SPEI0=0x05,IER_RSPI0_SPRI0=0x05,IER_RSPI0_SPTI0=0x05,IER_RSPI0_SPII0=0x05,
IER_GPT0_GTCIA0=0x06,IER_GPT0_GTCIB0=0x06,IER_GPT0_GTCIC0=0x06,IER_GPT0_GTCID0=0x06,
IER_GPT0_GDTE0=0x06,IER_GPT0_GTCIE0=0x06,IER_GPT0_GTCIF0=0x06,IER_GPT0_GTCIV0=0x06,IER_GPT0_GTCIU0=0x07,
IER_DOC_DOPCF=0x07,
IER_RSCAN_COMFRXINT=0x07,IER_RSCAN_RXFINT=0x07,IER_RSCAN_TXINT=0x07,IER_RSCAN_CHERRINT=0x07,IER_RSCAN_GLERRINT=0x07,
IER_ICU_IRQ0=0x08,IER_ICU_IRQ1=0x08,IER_ICU_IRQ2=0x08,IER_ICU_IRQ3=0x08,IER_ICU_IRQ4=0x08,IER_ICU_IRQ5=0x08,IER_ICU_IRQ6=0x08,IER_ICU_IRQ7=0x08,
IER_LVD_LVD1=0x0B,IER_LVD_LVD2=0x0B,
IER_GPT1_GTCIA1=0x0C,IER_GPT1_GTCIB1=0x0C,IER_GPT1_GTCIC1=0x0C,IER_GPT1_GTCID1=0x0C,
IER_S12AD_S12ADI=0x0C,IER_S12AD_GBADI=0x0C,IER_S12AD_GCADI=0x0D,
IER_S12AD1_S12ADI1=0x0D,IER_S12AD1_GBADI1=0x0D,IER_S12AD1_GCADI1=0x0D,
IER_CMPC0_CMPC0=0x0D,
IER_CMPC1_CMPC1=0x0D,
IER_CMPC2_CMPC2=0x0D,
IER_S12AD2_S12ADI2=0x0D,IER_S12AD2_GBADI2=0x0E,IER_S12AD2_GCADI2=0x0E,
IER_MTU0_TGIA0=0x0E,IER_MTU0_TGIB0=0x0E,IER_MTU0_TGIC0=0x0E,IER_MTU0_TGID0=0x0E,IER_MTU0_TCIV0=0x0E,IER_MTU0_TGIE0=0x0E,IER_MTU0_TGIF0=0x0F,
IER_MTU1_TGIA1=0x0F,IER_MTU1_TGIB1=0x0F,IER_MTU1_TCIV1=0x0F,IER_MTU1_TCIU1=0x0F,
IER_MTU2_TGIA2=0x0F,IER_MTU2_TGIB2=0x0F,IER_MTU2_TCIV2=0x0F,IER_MTU2_TCIU2=0x10,
IER_MTU3_TGIA3=0x10,IER_MTU3_TGIB3=0x10,IER_MTU3_TGIC3=0x10,IER_MTU3_TGID3=0x10,IER_MTU3_TCIV3=0x10,
IER_MTU4_TGIA4=0x10,IER_MTU4_TGIB4=0x10,IER_MTU4_TGIC4=0x11,IER_MTU4_TGID4=0x11,IER_MTU4_TCIV4=0x11,
IER_MTU5_TGIU5=0x11,IER_MTU5_TGIV5=0x11,IER_MTU5_TGIW5=0x11,
IER_MTU6_TGIA6=0x11,IER_MTU6_TGIB6=0x11,IER_MTU6_TGIC6=0x12,IER_MTU6_TGID6=0x12,IER_MTU6_TCIV6=0x12,
IER_MTU7_TGIA7=0x12,IER_MTU7_TGIB7=0x12,IER_MTU7_TGIC7=0x12,IER_MTU7_TGID7=0x13,IER_MTU7_TCIV7=0x13,
IER_MTU9_TGIA9=0x13,IER_MTU9_TGIB9=0x14,IER_MTU9_TGIC9=0x14,IER_MTU9_TGID9=0x14,IER_MTU9_TCIV9=0x14,IER_MTU9_TGIE9=0x14,IER_MTU9_TGIF9=0x14,
IER_POE_OEI1=0x15,IER_POE_OEI2=0x15,IER_POE_OEI3=0x15,IER_POE_OEI4=0x15,IER_POE_OEI5=0x15,
IER_CMPC3_CMPC3=0x15,
IER_TMR0_CMIA0=0x15,IER_TMR0_CMIB0=0x15,IER_TMR0_OVI0=0x16,
IER_TMR1_CMIA1=0x16,IER_TMR1_CMIB1=0x16,IER_TMR1_OVI1=0x16,
IER_TMR2_CMIA2=0x16,IER_TMR2_CMIB2=0x16,IER_TMR2_OVI2=0x16,
IER_TMR3_CMIA3=0x16,IER_TMR3_CMIB3=0x17,IER_TMR3_OVI3=0x17,
IER_TMR4_CMIA4=0x17,IER_TMR4_CMIB4=0x17,IER_TMR4_OVI4=0x17,
IER_TMR5_CMIA5=0x17,IER_TMR5_CMIB5=0x17,IER_TMR5_OVI5=0x17,
IER_TMR6_CMIA6=0x18,IER_TMR6_CMIB6=0x18,IER_TMR6_OVI6=0x18,
IER_TMR7_CMIA7=0x18,IER_TMR7_CMIB7=0x18,IER_TMR7_OVI7=0x18,
IER_GPT1_GDTE1=0x19,IER_GPT1_GTCIE1=0x19,IER_GPT1_GTCIF1=0x19,IER_GPT1_GTCIV1=0x19,IER_GPT1_GTCIU1=0x19,
IER_GPT2_GTCIA2=0x19,IER_GPT2_GTCIB2=0x1A,IER_GPT2_GTCIC2=0x1A,IER_GPT2_GTCID2=0x1A,IER_GPT2_GDTE2=0x1A,
IER_GPT2_GTCIE2=0x1A,IER_GPT2_GTCIF2=0x1A,IER_GPT2_GTCIV2=0x1A,IER_GPT2_GTCIU2=0x1A,
IER_GPT3_GTCIA3=0x1B,IER_GPT3_GTCIB3=0x1B,
IER_SCI1_ERI1=0x1B,IER_SCI1_RXI1=0x1B,IER_SCI1_TXI1=0x1B,IER_SCI1_TEI1=0x1B,
IER_SCI5_ERI5=0x1B,IER_SCI5_RXI5=0x1B,IER_SCI5_TXI5=0x1C,IER_SCI5_TEI5=0x1C,
IER_SCI6_ERI6=0x1C,IER_SCI6_RXI6=0x1C,IER_SCI6_TXI6=0x1C,IER_SCI6_TEI6=0x1C,
IER_SCI8_ERI8=0x1C,IER_SCI8_RXI8=0x1C,IER_SCI8_TXI8=0x1D,IER_SCI8_TEI8=0x1D,
IER_SCI9_ERI9=0x1D,IER_SCI9_RXI9=0x1D,IER_SCI9_TXI9=0x1D,IER_SCI9_TEI9=0x1D,
IER_GPT3_GTCIC3=0x1D,IER_GPT3_GTCID3=0x1D,IER_GPT3_GDTE3=0x1E,
IER_GPT3_GTCIE3=0x1E,IER_GPT3_GTCIF3=0x1E,IER_GPT3_GTCIV3=0x1E,IER_GPT3_GTCIU3=0x1E,
IER_RIIC0_EEI0=0x1E,IER_RIIC0_RXI0=0x1E,IER_RIIC0_TXI0=0x1F,IER_RIIC0_TEI0=0x1F,
IER_SCI11_ERI11=0x1F,IER_SCI11_RXI11=0x1F,IER_SCI11_TXI11=0x1F,IER_SCI11_TEI11=0x1F
} enum_ier_t;

typedef enum enum_ipr {
IPR_BSC_BUSERR=0,
IPR_FCU_FRDYI=2,
IPR_ICU_SWINT=3,
IPR_CMT0_CMI0=4,
IPR_CMT1_CMI1=5,
IPR_CMT2_CMI2=6,
IPR_CMT3_CMI3=7,
IPR_CAC_FERRF=32,IPR_CAC_MENDF=33,IPR_CAC_OVFF=34,
IPR_GPT_ETGIN=40,IPR_GPT_ETGIP=41,
IPR_RSPI0_SPEI0=44,IPR_RSPI0_SPRI0=44,IPR_RSPI0_SPTI0=44,IPR_RSPI0_SPII0=44,
IPR_GPT0_GTCIA0=48,IPR_GPT0_GTCIB0=49,IPR_GPT0_GTCIC0=50,IPR_GPT0_GTCID0=51,IPR_GPT0_GDTE0=52,
IPR_GPT0_GTCIE0=53,IPR_GPT0_GTCIF0=54,IPR_GPT0_GTCIV0=55,IPR_GPT0_GTCIU0=56,
IPR_DOC_DOPCF=57,
IPR_RSCAN_COMFRXINT=59,IPR_RSCAN_RXFINT=60,IPR_RSCAN_TXINT=61,IPR_RSCAN_CHERRINT=62,IPR_RSCAN_GLERRINT=63,
IPR_ICU_IRQ0=64,IPR_ICU_IRQ1=65,IPR_ICU_IRQ2=66,IPR_ICU_IRQ3=67,IPR_ICU_IRQ4=68,IPR_ICU_IRQ5=69,IPR_ICU_IRQ6=70,IPR_ICU_IRQ7=71,
IPR_LVD_LVD1=88,IPR_LVD_LVD2=89,
IPR_GPT1_GTCIA1=98,IPR_GPT1_GTCIB1=99,IPR_GPT1_GTCIC1=100,IPR_GPT1_GTCID1=101,
IPR_S12AD_S12ADI=102,IPR_S12AD_GBADI=103,IPR_S12AD_GCADI=104,
IPR_S12AD1_S12ADI1=105,IPR_S12AD1_GBADI1=106,IPR_S12AD1_GCADI1=107,
IPR_CMPC0_CMPC0=108,
IPR_CMPC1_CMPC1=109,
IPR_CMPC2_CMPC2=110,
IPR_S12AD2_S12ADI2=111,IPR_S12AD2_GBADI2=112,IPR_S12AD2_GCADI2=113,
IPR_MTU0_TGIA0=114,IPR_MTU0_TGIB0=114,IPR_MTU0_TGIC0=114,IPR_MTU0_TGID0=114,IPR_MTU0_TCIV0=118,IPR_MTU0_TGIE0=118,IPR_MTU0_TGIF0=118,
IPR_MTU1_TGIA1=121,IPR_MTU1_TGIB1=121,IPR_MTU1_TCIV1=123,IPR_MTU1_TCIU1=123,
IPR_MTU2_TGIA2=125,IPR_MTU2_TGIB2=125,IPR_MTU2_TCIV2=127,IPR_MTU2_TCIU2=127,
IPR_MTU3_TGIA3=129,IPR_MTU3_TGIB3=129,IPR_MTU3_TGIC3=129,IPR_MTU3_TGID3=129,IPR_MTU3_TCIV3=133,
IPR_MTU4_TGIA4=134,IPR_MTU4_TGIB4=134,IPR_MTU4_TGIC4=134,IPR_MTU4_TGID4=134,IPR_MTU4_TCIV4=138,
IPR_MTU5_TGIU5=139,IPR_MTU5_TGIV5=139,IPR_MTU5_TGIW5=139,
IPR_MTU6_TGIA6=142,IPR_MTU6_TGIB6=142,IPR_MTU6_TGIC6=142,IPR_MTU6_TGID6=142,IPR_MTU6_TCIV6=146,
IPR_MTU7_TGIA7=149,IPR_MTU7_TGIB7=149,IPR_MTU7_TGIC7=151,IPR_MTU7_TGID7=151,IPR_MTU7_TCIV7=153,
IPR_MTU9_TGIA9=159,IPR_MTU9_TGIB9=159,IPR_MTU9_TGIC9=159,IPR_MTU9_TGID9=159,IPR_MTU9_TCIV9=163,IPR_MTU9_TGIE9=163,IPR_MTU9_TGIF9=163,
IPR_POE_OEI1=168,IPR_POE_OEI2=168,IPR_POE_OEI3=168,IPR_POE_OEI4=168,IPR_POE_OEI5=168,
IPR_CMPC3_CMPC3=173,
IPR_TMR0_CMIA0=174,IPR_TMR0_CMIB0=174,IPR_TMR0_OVI0=174,
IPR_TMR1_CMIA1=177,IPR_TMR1_CMIB1=177,IPR_TMR1_OVI1=177,
IPR_TMR2_CMIA2=180,IPR_TMR2_CMIB2=180,IPR_TMR2_OVI2=180,
IPR_TMR3_CMIA3=183,IPR_TMR3_CMIB3=183,IPR_TMR3_OVI3=183,
IPR_TMR4_CMIA4=186,IPR_TMR4_CMIB4=186,IPR_TMR4_OVI4=186,
IPR_TMR5_CMIA5=189,IPR_TMR5_CMIB5=189,IPR_TMR5_OVI5=189,
IPR_TMR6_CMIA6=192,IPR_TMR6_CMIB6=192,IPR_TMR6_OVI6=192,
IPR_TMR7_CMIA7=195,IPR_TMR7_CMIB7=195,IPR_TMR7_OVI7=195,
IPR_GPT1_GDTE1=202,IPR_GPT1_GTCIE1=203,IPR_GPT1_GTCIF1=204,IPR_GPT1_GTCIV1=205,IPR_GPT1_GTCIU1=206,
IPR_GPT2_GTCIA2=207,IPR_GPT2_GTCIB2=208,IPR_GPT2_GTCIC2=209,IPR_GPT2_GTCID2=210,IPR_GPT2_GDTE2=211,
IPR_GPT2_GTCIE2=212,IPR_GPT2_GTCIF2=213,IPR_GPT2_GTCIV2=214,IPR_GPT2_GTCIU2=215,
IPR_GPT3_GTCIA3=216,IPR_GPT3_GTCIB3=217,
IPR_SCI1_ERI1=218,IPR_SCI1_RXI1=218,IPR_SCI1_TXI1=218,IPR_SCI1_TEI1=218,
IPR_SCI5_ERI5=222,IPR_SCI5_RXI5=222,IPR_SCI5_TXI5=222,IPR_SCI5_TEI5=222,
IPR_SCI6_ERI6=226,IPR_SCI6_RXI6=226,IPR_SCI6_TXI6=226,IPR_SCI6_TEI6=226,
IPR_SCI8_ERI8=230,IPR_SCI8_RXI8=230,IPR_SCI8_TXI8=230,IPR_SCI8_TEI8=230,
IPR_SCI9_ERI9=234,IPR_SCI9_RXI9=234,IPR_SCI9_TXI9=234,IPR_SCI9_TEI9=234,
IPR_GPT3_GTCIC3=238,IPR_GPT3_GTCID3=239,IPR_GPT3_GDTE3=240,
IPR_GPT3_GTCIE3=241,IPR_GPT3_GTCIF3=242,IPR_GPT3_GTCIV3=243,IPR_GPT3_GTCIU3=244,
IPR_RIIC0_EEI0=246,IPR_RIIC0_RXI0=247,IPR_RIIC0_TXI0=248,IPR_RIIC0_TEI0=249,
IPR_SCI11_ERI11=250,IPR_SCI11_RXI11=250,IPR_SCI11_TXI11=250,IPR_SCI11_TEI11=250,
IPR_BSC_=0,
IPR_FCU_=2,
IPR_CMT0_=4,
IPR_CMT1_=5,
IPR_CMT2_=6,
IPR_CMT3_=7,
IPR_RSPI0_=44,
IPR_DOC_=57,
IPR_CMPC0_=108,
IPR_CMPC1_=109,
IPR_CMPC2_=110,
IPR_MTU1_TGI=121,
IPR_MTU1_TCI=123,
IPR_MTU2_TGI=125,
IPR_MTU2_TCI=127,
IPR_MTU3_TGI=129,
IPR_MTU4_TGI=134,
IPR_MTU5_=139,
IPR_MTU5_TGI=139,
IPR_MTU6_TGI=142,
IPR_POE_=168,
IPR_POE_OEI=168,
IPR_CMPC3_=173,
IPR_TMR0_=174,
IPR_TMR1_=177,
IPR_TMR2_=180,
IPR_TMR3_=183,
IPR_TMR4_=186,
IPR_TMR5_=189,
IPR_TMR6_=192,
IPR_TMR7_=195,
IPR_SCI1_=218,
IPR_SCI5_=222,
IPR_SCI6_=226
} enum_ipr_t;

#ifdef __IAR_SYSTEMS_ICC__
#pragma bitfields=reversed
#else
#pragma bit_order left
#endif

#ifndef __IAR_SYSTEMS_ICC__
#pragma unpack
#endif


typedef struct st_bsc {
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 STSCLR:1;
		} BIT;
	} BERCLR;
	char           wk0[3];
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 TOEN:1;
			uint8 IGAEN:1;
		} BIT;
	} BEREN;
	char           wk1[3];
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 MST:3;
			uint8 :2;
			uint8 TO:1;
			uint8 IA:1;
		} BIT;
	} BERSR1;
	char           wk2[1];
	union {
		uint16 WORD;
		struct {
			uint16 ADDR:13;
			uint16 :3;
		} BIT;
	} BERSR2;
	char           wk3[4];
	union {
		uint16 WORD;
		struct {
			uint16 :4;
			uint16 BPFB:2;
			uint16 BPHB:2;
			uint16 BPGB:2;
			uint16 BPIB:2;
			uint16 BPRO:2;
			uint16 BPRA:2;
		} BIT;
	} BUSPRI;
} st_bsc_t;

typedef struct st_cac {
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 CFME:1;
		} BIT;
	} CACR0;
	union {
		uint8 BYTE;
		struct {
			uint8 EDGES:2;
			uint8 TCSS:2;
			uint8 FMCS:3;
			uint8 CACREFE:1;
		} BIT;
	} CACR1;
	union {
		uint8 BYTE;
		struct {
			uint8 DFS:2;
			uint8 RCDS:2;
			uint8 RSCS:3;
			uint8 RPS:1;
		} BIT;
	} CACR2;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 OVFFCL:1;
			uint8 MENDFCL:1;
			uint8 FERRFCL:1;
			uint8 :1;
			uint8 OVFIE:1;
			uint8 MENDIE:1;
			uint8 FERRIE:1;
		} BIT;
	} CAICR;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 OVFF:1;
			uint8 MENDF:1;
			uint8 FERRF:1;
		} BIT;
	} CASTR;
	char           wk0[1];
	uint16 CAULVR;
	uint16 CALLVR;
	uint16 CACNTBR;
} st_cac_t;

typedef struct st_rscan {
	union {
		uint16 WORD;
		struct {
			uint16 :3;
			uint16 TSSS:1;
			uint16 TSP:4;
			uint16 :3;
			uint16 DCS:1;
			uint16 MME:1;
			uint16 DRE:1;
			uint16 DCE:1;
			uint16 TPRI:1;
		} BIT;
	} GCFGL;
	union {
		uint16 WORD;
		struct {
			uint16 ITRCP:16;
		} BIT;
	} GCFGH;
	union {
		uint16 WORD;
		struct {
			uint16 :5;
			uint16 THLEIE:1;
			uint16 MEIE:1;
			uint16 DEIE:1;
			uint16 :5;
			uint16 GSLPR:1;
			uint16 GMDC:2;
		} BIT;
	} GCTRL;
	union {
		uint16 WORD;
		struct {
			uint16 :15;
			uint16 TSRST:1;
		} BIT;
	} GCTRH;
	union {
		uint16 WORD;
		struct {
			uint16 :12;
			uint16 GRAMINIT:1;
			uint16 GSLPSTS:1;
			uint16 GHLTSTS:1;
			uint16 GRSTSTS:1;
		} BIT;
	} GSTS;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 THLES:1;
			uint8 MES:1;
			uint8 DEF:1;
		} BIT;
	} GERFLL;
	char           wk0[1];
	union {
		uint16 WORD;
		struct {
			uint16 TS:16;
		} BIT;
	} GTSC;
	union {
		uint16 WORD;
		struct {
			uint16 :11;
			uint16 RNC0:5;
		} BIT;
	} GAFLCFG;
	union {
		uint16 WORD;
		struct {
			uint16 :11;
			uint16 NRXMB:5;
		} BIT;
	} RMNB;
	union {
		uint16 WORD;
		struct {
			uint16 RMNS:16;
		} BIT;
	} RMND0;
	char           wk1[2];
	union {
		uint16 WORD;
		struct {
			uint16 RFIGCV:3;
			uint16 RFIM:1;
			uint16 :1;
			uint16 RFDC:3;
			uint16 :6;
			uint16 RFIE:1;
			uint16 RFE:1;
		} BIT;
	} RFCC0;
	union {
		uint16 WORD;
		struct {
			uint16 RFIGCV:3;
			uint16 RFIM:1;
			uint16 :1;
			uint16 RFDC:3;
			uint16 :6;
			uint16 RFIE:1;
			uint16 RFE:1;
		} BIT;
	} RFCC1;
	char           wk2[4];
	union {
		uint16 WORD;
		struct {
			uint16 :2;
			uint16 RFMC:6;
			uint16 :4;
			uint16 RFIF:1;
			uint16 RFMLT:1;
			uint16 RFFLL:1;
			uint16 RFEMP:1;
		} BIT;
	} RFSTS0;
	union {
		uint16 WORD;
		struct {
			uint16 :2;
			uint16 RFMC:6;
			uint16 :4;
			uint16 RFIF:1;
			uint16 RFMLT:1;
			uint16 RFFLL:1;
			uint16 RFEMP:1;
		} BIT;
	} RFSTS1;
	char           wk3[4];
	union {
		uint16 WORD;
		struct {
			uint16 :8;
			uint16 RFPC:8;
		} BIT;
	} RFPCTR0;
	union {
		uint16 WORD;
		struct {
			uint16 :8;
			uint16 RFPC:8;
		} BIT;
	} RFPCTR1;
	char           wk4[20];
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 RF1MLT:1;
			uint8 RF0MLT:1;
		} BIT;
	} RFMSTS;
	char           wk5[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 RF1IF:1;
			uint8 RF0IF:1;
		} BIT;
	} RFISTS;
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 CF0IF:1;
		} BIT;
	} CFISTS;
	char           wk6[36];
	union {
		uint16 WORD;
		struct {
			uint16 :12;
			uint16 THIF0:1;
			uint16 CFTIF0:1;
			uint16 TAIF0:1;
			uint16 TSIF0:1;
		} BIT;
	} GTINTSTS;
	union {
		uint16 WORD;
		struct {
			uint16 :15;
			uint16 RPAGE:1;
		} BIT;
	} GRWCR;
	union {
		uint16 WORD;
		struct {
			uint16 :5;
			uint16 RTMPS:3;
			uint16 :8;
		} BIT;
	} GTSTCFG;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 RTME:1;
			uint8 :2;
		} BIT;
	} GTSTCTRL;
	char           wk7[5];
	union {
		uint16 WORD;
		struct {
			uint16 LOCK:16;
		} BIT;
	} GLOCKK;
	char           wk8[10];
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLID:16;
			} BIT;
		} GAFLIDL0;
		union {
			uint16 WORD;
			struct {
				uint16 RMID:16;
			} BIT;
		} RMIDL0;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDE:1;
				uint16 GAFLRTR:1;
				uint16 GAFLLB:1;
				uint16 GAFLID:13;
			} BIT;
		} GAFLIDH0;
		union {
			uint16 WORD;
			struct {
				uint16 RMIDE:1;
				uint16 RMRTR:1;
				uint16 :1;
				uint16 RMID:13;
			} BIT;
		} RMIDH0;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDM:16;
			} BIT;
		} GAFLML0;
		union {
			uint16 WORD;
			struct {
				uint16 RMTS:16;
			} BIT;
		} RMTS0;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDEM:1;
				uint16 GAFLRTRM:1;
				uint16 :1;
				uint16 GAFLIDM:13;
			} BIT;
		} GAFLMH0;
		union {
			uint16 WORD;
			struct {
				uint16 RMDLC:4;
				uint16 RMPTR:12;
			} BIT;
		} RMPTR0;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLRMV:1;
				uint16 GAFLRMDP:7;
				uint16 :3;
				uint16 GAFLFDP4:1;
				uint16 :2;
				uint16 GAFLFDP1:1;
				uint16 GAFLFDP0:1;
			} BIT;
		} GAFLPL0;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB1:8;
				uint16 RMDB0:8;
			} BIT;
		} RMDF00;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLDLC:4;
				uint16 GAFLPTR:12;
			} BIT;
		} GAFLPH0;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB3:8;
				uint16 RMDB2:8;
			} BIT;
		} RMDF10;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLID:16;
			} BIT;
		} GAFLIDL1;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB5:8;
				uint16 RMDB4:8;
			} BIT;
		} RMDF20;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDE:1;
				uint16 GAFLRTR:1;
				uint16 GAFLLB:1;
				uint16 GAFLID:13;
			} BIT;
		} GAFLIDH1;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB7:8;
				uint16 RMDB6:8;
			} BIT;
		} RMDF30;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDM:16;
			} BIT;
		} GAFLML1;
		union {
			uint16 WORD;
			struct {
				uint16 RMID:16;
			} BIT;
		} RMIDL1;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDEM:1;
				uint16 GAFLRTRM:1;
				uint16 :1;
				uint16 GAFLIDM:13;
			} BIT;
		} GAFLMH1;
		union {
			uint16 WORD;
			struct {
				uint16 RMIDE:1;
				uint16 RMRTR:1;
				uint16 :1;
				uint16 RMID:13;
			} BIT;
		} RMIDH1;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLRMV:1;
				uint16 GAFLRMDP:7;
				uint16 :3;
				uint16 GAFLFDP4:1;
				uint16 :2;
				uint16 GAFLFDP1:1;
				uint16 GAFLFDP0:1;
			} BIT;
		} GAFLPL1;
		union {
			uint16 WORD;
			struct {
				uint16 RMTS:16;
			} BIT;
		} RMTS1;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLDLC:4;
				uint16 GAFLPTR:12;
			} BIT;
		} GAFLPH1;
		union {
			uint16 WORD;
			struct {
				uint16 RMDLC:4;
				uint16 RMPTR:12;
			} BIT;
		} RMPTR1;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLID:16;
			} BIT;
		} GAFLIDL2;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB1:8;
				uint16 RMDB0:8;
			} BIT;
		} RMDF01;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDE:1;
				uint16 GAFLRTR:1;
				uint16 GAFLLB:1;
				uint16 GAFLID:13;
			} BIT;
		} GAFLIDH2;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB3:8;
				uint16 RMDB2:8;
			} BIT;
		} RMDF11;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDM:16;
			} BIT;
		} GAFLML2;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB5:8;
				uint16 RMDB4:8;
			} BIT;
		} RMDF21;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDEM:1;
				uint16 GAFLRTRM:1;
				uint16 :1;
				uint16 GAFLIDM:13;
			} BIT;
		} GAFLMH2;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB7:8;
				uint16 RMDB6:8;
			} BIT;
		} RMDF31;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLRMV:1;
				uint16 GAFLRMDP:7;
				uint16 :3;
				uint16 GAFLFDP4:1;
				uint16 :2;
				uint16 GAFLFDP1:1;
				uint16 GAFLFDP0:1;
			} BIT;
		} GAFLPL2;
		union {
			uint16 WORD;
			struct {
				uint16 RMID:16;
			} BIT;
		} RMIDL2;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLDLC:4;
				uint16 GAFLPTR:12;
			} BIT;
		} GAFLPH2;
		union {
			uint16 WORD;
			struct {
				uint16 RMIDE:1;
				uint16 RMRTR:1;
				uint16 :1;
				uint16 RMID:13;
			} BIT;
		} RMIDH2;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLID:16;
			} BIT;
		} GAFLIDL3;
		union {
			uint16 WORD;
			struct {
				uint16 RMTS:16;
			} BIT;
		} RMTS2;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDE:1;
				uint16 GAFLRTR:1;
				uint16 GAFLLB:1;
				uint16 GAFLID:13;
			} BIT;
		} GAFLIDH3;
		union {
			uint16 WORD;
			struct {
				uint16 RMDLC:4;
				uint16 RMPTR:12;
			} BIT;
		} RMPTR2;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDM:16;
			} BIT;
		} GAFLML3;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB1:8;
				uint16 RMDB0:8;
			} BIT;
		} RMDF02;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDEM:1;
				uint16 GAFLRTRM:1;
				uint16 :1;
				uint16 GAFLIDM:13;
			} BIT;
		} GAFLMH3;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB3:8;
				uint16 RMDB2:8;
			} BIT;
		} RMDF12;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLRMV:1;
				uint16 GAFLRMDP:7;
				uint16 :3;
				uint16 GAFLFDP4:1;
				uint16 :2;
				uint16 GAFLFDP1:1;
				uint16 GAFLFDP0:1;
			} BIT;
		} GAFLPL3;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB5:8;
				uint16 RMDB4:8;
			} BIT;
		} RMDF22;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLDLC:4;
				uint16 GAFLPTR:12;
			} BIT;
		} GAFLPH3;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB7:8;
				uint16 RMDB6:8;
			} BIT;
		} RMDF32;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLID:16;
			} BIT;
		} GAFLIDL4;
		union {
			uint16 WORD;
			struct {
				uint16 RMID:16;
			} BIT;
		} RMIDL3;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDE:1;
				uint16 GAFLRTR:1;
				uint16 GAFLLB:1;
				uint16 GAFLID:13;
			} BIT;
		} GAFLIDH4;
		union {
			uint16 WORD;
			struct {
				uint16 RMIDE:1;
				uint16 RMRTR:1;
				uint16 :1;
				uint16 RMID:13;
			} BIT;
		} RMIDH3;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDM:16;
			} BIT;
		} GAFLML4;
		union {
			uint16 WORD;
			struct {
				uint16 RMTS:16;
			} BIT;
		} RMTS3;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDEM:1;
				uint16 GAFLRTRM:1;
				uint16 :1;
				uint16 GAFLIDM:13;
			} BIT;
		} GAFLMH4;
		union {
			uint16 WORD;
			struct {
				uint16 RMDLC:4;
				uint16 RMPTR:12;
			} BIT;
		} RMPTR3;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLRMV:1;
				uint16 GAFLRMDP:7;
				uint16 :3;
				uint16 GAFLFDP4:1;
				uint16 :2;
				uint16 GAFLFDP1:1;
				uint16 GAFLFDP0:1;
			} BIT;
		} GAFLPL4;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB1:8;
				uint16 RMDB0:8;
			} BIT;
		} RMDF03;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLDLC:4;
				uint16 GAFLPTR:12;
			} BIT;
		} GAFLPH4;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB3:8;
				uint16 RMDB2:8;
			} BIT;
		} RMDF13;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLID:16;
			} BIT;
		} GAFLIDL5;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB5:8;
				uint16 RMDB4:8;
			} BIT;
		} RMDF23;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDE:1;
				uint16 GAFLRTR:1;
				uint16 GAFLLB:1;
				uint16 GAFLID:13;
			} BIT;
		} GAFLIDH5;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB7:8;
				uint16 RMDB6:8;
			} BIT;
		} RMDF33;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDM:16;
			} BIT;
		} GAFLML5;
		union {
			uint16 WORD;
			struct {
				uint16 RMID:16;
			} BIT;
		} RMIDL4;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDEM:1;
				uint16 GAFLRTRM:1;
				uint16 :1;
				uint16 GAFLIDM:13;
			} BIT;
		} GAFLMH5;
		union {
			uint16 WORD;
			struct {
				uint16 RMIDE:1;
				uint16 RMRTR:1;
				uint16 :1;
				uint16 RMID:13;
			} BIT;
		} RMIDH4;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLRMV:1;
				uint16 GAFLRMDP:7;
				uint16 :3;
				uint16 GAFLFDP4:1;
				uint16 :2;
				uint16 GAFLFDP1:1;
				uint16 GAFLFDP0:1;
			} BIT;
		} GAFLPL5;
		union {
			uint16 WORD;
			struct {
				uint16 RMTS:16;
			} BIT;
		} RMTS4;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLDLC:4;
				uint16 GAFLPTR:12;
			} BIT;
		} GAFLPH5;
		union {
			uint16 WORD;
			struct {
				uint16 RMDLC:4;
				uint16 RMPTR:12;
			} BIT;
		} RMPTR4;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLID:16;
			} BIT;
		} GAFLIDL6;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB1:8;
				uint16 RMDB0:8;
			} BIT;
		} RMDF04;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDE:1;
				uint16 GAFLRTR:1;
				uint16 GAFLLB:1;
				uint16 GAFLID:13;
			} BIT;
		} GAFLIDH6;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB3:8;
				uint16 RMDB2:8;
			} BIT;
		} RMDF14;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDM:16;
			} BIT;
		} GAFLML6;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB5:8;
				uint16 RMDB4:8;
			} BIT;
		} RMDF24;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDEM:1;
				uint16 GAFLRTRM:1;
				uint16 :1;
				uint16 GAFLIDM:13;
			} BIT;
		} GAFLMH6;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB7:8;
				uint16 RMDB6:8;
			} BIT;
		} RMDF34;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLRMV:1;
				uint16 GAFLRMDP:7;
				uint16 :3;
				uint16 GAFLFDP4:1;
				uint16 :2;
				uint16 GAFLFDP1:1;
				uint16 GAFLFDP0:1;
			} BIT;
		} GAFLPL6;
		union {
			uint16 WORD;
			struct {
				uint16 RMID:16;
			} BIT;
		} RMIDL5;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLDLC:4;
				uint16 GAFLPTR:12;
			} BIT;
		} GAFLPH6;
		union {
			uint16 WORD;
			struct {
				uint16 RMIDE:1;
				uint16 RMRTR:1;
				uint16 :1;
				uint16 RMID:13;
			} BIT;
		} RMIDH5;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLID:16;
			} BIT;
		} GAFLIDL7;
		union {
			uint16 WORD;
			struct {
				uint16 RMTS:16;
			} BIT;
		} RMTS5;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDE:1;
				uint16 GAFLRTR:1;
				uint16 GAFLLB:1;
				uint16 GAFLID:13;
			} BIT;
		} GAFLIDH7;
		union {
			uint16 WORD;
			struct {
				uint16 RMDLC:4;
				uint16 RMPTR:12;
			} BIT;
		} RMPTR5;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDM:16;
			} BIT;
		} GAFLML7;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB1:8;
				uint16 RMDB0:8;
			} BIT;
		} RMDF05;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDEM:1;
				uint16 GAFLRTRM:1;
				uint16 :1;
				uint16 GAFLIDM:13;
			} BIT;
		} GAFLMH7;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB3:8;
				uint16 RMDB2:8;
			} BIT;
		} RMDF15;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLRMV:1;
				uint16 GAFLRMDP:7;
				uint16 :3;
				uint16 GAFLFDP4:1;
				uint16 :2;
				uint16 GAFLFDP1:1;
				uint16 GAFLFDP0:1;
			} BIT;
		} GAFLPL7;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB5:8;
				uint16 RMDB4:8;
			} BIT;
		} RMDF25;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLDLC:4;
				uint16 GAFLPTR:12;
			} BIT;
		} GAFLPH7;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB7:8;
				uint16 RMDB6:8;
			} BIT;
		} RMDF35;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLID:16;
			} BIT;
		} GAFLIDL8;
		union {
			uint16 WORD;
			struct {
				uint16 RMID:16;
			} BIT;
		} RMIDL6;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDE:1;
				uint16 GAFLRTR:1;
				uint16 GAFLLB:1;
				uint16 GAFLID:13;
			} BIT;
		} GAFLIDH8;
		union {
			uint16 WORD;
			struct {
				uint16 RMIDE:1;
				uint16 RMRTR:1;
				uint16 :1;
				uint16 RMID:13;
			} BIT;
		} RMIDH6;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDM:16;
			} BIT;
		} GAFLML8;
		union {
			uint16 WORD;
			struct {
				uint16 RMTS:16;
			} BIT;
		} RMTS6;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDEM:1;
				uint16 GAFLRTRM:1;
				uint16 :1;
				uint16 GAFLIDM:13;
			} BIT;
		} GAFLMH8;
		union {
			uint16 WORD;
			struct {
				uint16 RMDLC:4;
				uint16 RMPTR:12;
			} BIT;
		} RMPTR6;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLRMV:1;
				uint16 GAFLRMDP:7;
				uint16 :3;
				uint16 GAFLFDP4:1;
				uint16 :2;
				uint16 GAFLFDP1:1;
				uint16 GAFLFDP0:1;
			} BIT;
		} GAFLPL8;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB1:8;
				uint16 RMDB0:8;
			} BIT;
		} RMDF06;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLDLC:4;
				uint16 GAFLPTR:12;
			} BIT;
		} GAFLPH8;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB3:8;
				uint16 RMDB2:8;
			} BIT;
		} RMDF16;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLID:16;
			} BIT;
		} GAFLIDL9;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB5:8;
				uint16 RMDB4:8;
			} BIT;
		} RMDF26;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDE:1;
				uint16 GAFLRTR:1;
				uint16 GAFLLB:1;
				uint16 GAFLID:13;
			} BIT;
		} GAFLIDH9;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB7:8;
				uint16 RMDB6:8;
			} BIT;
		} RMDF36;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDM:16;
			} BIT;
		} GAFLML9;
		union {
			uint16 WORD;
			struct {
				uint16 RMID:16;
			} BIT;
		} RMIDL7;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDEM:1;
				uint16 GAFLRTRM:1;
				uint16 :1;
				uint16 GAFLIDM:13;
			} BIT;
		} GAFLMH9;
		union {
			uint16 WORD;
			struct {
				uint16 RMIDE:1;
				uint16 RMRTR:1;
				uint16 :1;
				uint16 RMID:13;
			} BIT;
		} RMIDH7;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLRMV:1;
				uint16 GAFLRMDP:7;
				uint16 :3;
				uint16 GAFLFDP4:1;
				uint16 :2;
				uint16 GAFLFDP1:1;
				uint16 GAFLFDP0:1;
			} BIT;
		} GAFLPL9;
		union {
			uint16 WORD;
			struct {
				uint16 RMTS:16;
			} BIT;
		} RMTS7;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLDLC:4;
				uint16 GAFLPTR:12;
			} BIT;
		} GAFLPH9;
		union {
			uint16 WORD;
			struct {
				uint16 RMDLC:4;
				uint16 RMPTR:12;
			} BIT;
		} RMPTR7;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLID:16;
			} BIT;
		} GAFLIDL10;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB1:8;
				uint16 RMDB0:8;
			} BIT;
		} RMDF07;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDE:1;
				uint16 GAFLRTR:1;
				uint16 GAFLLB:1;
				uint16 GAFLID:13;
			} BIT;
		} GAFLIDH10;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB3:8;
				uint16 RMDB2:8;
			} BIT;
		} RMDF17;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDM:16;
			} BIT;
		} GAFLML10;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB5:8;
				uint16 RMDB4:8;
			} BIT;
		} RMDF27;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDEM:1;
				uint16 GAFLRTRM:1;
				uint16 :1;
				uint16 GAFLIDM:13;
			} BIT;
		} GAFLMH10;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB7:8;
				uint16 RMDB6:8;
			} BIT;
		} RMDF37;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLRMV:1;
				uint16 GAFLRMDP:7;
				uint16 :3;
				uint16 GAFLFDP4:1;
				uint16 :2;
				uint16 GAFLFDP1:1;
				uint16 GAFLFDP0:1;
			} BIT;
		} GAFLPL10;
		union {
			uint16 WORD;
			struct {
				uint16 RMID:16;
			} BIT;
		} RMIDL8;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLDLC:4;
				uint16 GAFLPTR:12;
			} BIT;
		} GAFLPH10;
		union {
			uint16 WORD;
			struct {
				uint16 RMIDE:1;
				uint16 RMRTR:1;
				uint16 :1;
				uint16 RMID:13;
			} BIT;
		} RMIDH8;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLID:16;
			} BIT;
		} GAFLIDL11;
		union {
			uint16 WORD;
			struct {
				uint16 RMTS:16;
			} BIT;
		} RMTS8;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDE:1;
				uint16 GAFLRTR:1;
				uint16 GAFLLB:1;
				uint16 GAFLID:13;
			} BIT;
		} GAFLIDH11;
		union {
			uint16 WORD;
			struct {
				uint16 RMDLC:4;
				uint16 RMPTR:12;
			} BIT;
		} RMPTR8;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDM:16;
			} BIT;
		} GAFLML11;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB1:8;
				uint16 RMDB0:8;
			} BIT;
		} RMDF08;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDEM:1;
				uint16 GAFLRTRM:1;
				uint16 :1;
				uint16 GAFLIDM:13;
			} BIT;
		} GAFLMH11;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB3:8;
				uint16 RMDB2:8;
			} BIT;
		} RMDF18;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLRMV:1;
				uint16 GAFLRMDP:7;
				uint16 :3;
				uint16 GAFLFDP4:1;
				uint16 :2;
				uint16 GAFLFDP1:1;
				uint16 GAFLFDP0:1;
			} BIT;
		} GAFLPL11;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB5:8;
				uint16 RMDB4:8;
			} BIT;
		} RMDF28;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLDLC:4;
				uint16 GAFLPTR:12;
			} BIT;
		} GAFLPH11;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB7:8;
				uint16 RMDB6:8;
			} BIT;
		} RMDF38;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLID:16;
			} BIT;
		} GAFLIDL12;
		union {
			uint16 WORD;
			struct {
				uint16 RMID:16;
			} BIT;
		} RMIDL9;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDE:1;
				uint16 GAFLRTR:1;
				uint16 GAFLLB:1;
				uint16 GAFLID:13;
			} BIT;
		} GAFLIDH12;
		union {
			uint16 WORD;
			struct {
				uint16 RMIDE:1;
				uint16 RMRTR:1;
				uint16 :1;
				uint16 RMID:13;
			} BIT;
		} RMIDH9;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDM:16;
			} BIT;
		} GAFLML12;
		union {
			uint16 WORD;
			struct {
				uint16 RMTS:16;
			} BIT;
		} RMTS9;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDEM:1;
				uint16 GAFLRTRM:1;
				uint16 :1;
				uint16 GAFLIDM:13;
			} BIT;
		} GAFLMH12;
		union {
			uint16 WORD;
			struct {
				uint16 RMDLC:4;
				uint16 RMPTR:12;
			} BIT;
		} RMPTR9;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLRMV:1;
				uint16 GAFLRMDP:7;
				uint16 :3;
				uint16 GAFLFDP4:1;
				uint16 :2;
				uint16 GAFLFDP1:1;
				uint16 GAFLFDP0:1;
			} BIT;
		} GAFLPL12;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB1:8;
				uint16 RMDB0:8;
			} BIT;
		} RMDF09;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLDLC:4;
				uint16 GAFLPTR:12;
			} BIT;
		} GAFLPH12;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB3:8;
				uint16 RMDB2:8;
			} BIT;
		} RMDF19;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLID:16;
			} BIT;
		} GAFLIDL13;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB5:8;
				uint16 RMDB4:8;
			} BIT;
		} RMDF29;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDE:1;
				uint16 GAFLRTR:1;
				uint16 GAFLLB:1;
				uint16 GAFLID:13;
			} BIT;
		} GAFLIDH13;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB7:8;
				uint16 RMDB6:8;
			} BIT;
		} RMDF39;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDM:16;
			} BIT;
		} GAFLML13;
		union {
			uint16 WORD;
			struct {
				uint16 RMID:16;
			} BIT;
		} RMIDL10;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDEM:1;
				uint16 GAFLRTRM:1;
				uint16 :1;
				uint16 GAFLIDM:13;
			} BIT;
		} GAFLMH13;
		union {
			uint16 WORD;
			struct {
				uint16 RMIDE:1;
				uint16 RMRTR:1;
				uint16 :1;
				uint16 RMID:13;
			} BIT;
		} RMIDH10;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLRMV:1;
				uint16 GAFLRMDP:7;
				uint16 :3;
				uint16 GAFLFDP4:1;
				uint16 :2;
				uint16 GAFLFDP1:1;
				uint16 GAFLFDP0:1;
			} BIT;
		} GAFLPL13;
		union {
			uint16 WORD;
			struct {
				uint16 RMTS:16;
			} BIT;
		} RMTS10;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLDLC:4;
				uint16 GAFLPTR:12;
			} BIT;
		} GAFLPH13;
		union {
			uint16 WORD;
			struct {
				uint16 RMDLC:4;
				uint16 RMPTR:12;
			} BIT;
		} RMPTR10;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLID:16;
			} BIT;
		} GAFLIDL14;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB1:8;
				uint16 RMDB0:8;
			} BIT;
		} RMDF010;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDE:1;
				uint16 GAFLRTR:1;
				uint16 GAFLLB:1;
				uint16 GAFLID:13;
			} BIT;
		} GAFLIDH14;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB3:8;
				uint16 RMDB2:8;
			} BIT;
		} RMDF110;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDM:16;
			} BIT;
		} GAFLML14;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB5:8;
				uint16 RMDB4:8;
			} BIT;
		} RMDF210;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDEM:1;
				uint16 GAFLRTRM:1;
				uint16 :1;
				uint16 GAFLIDM:13;
			} BIT;
		} GAFLMH14;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB7:8;
				uint16 RMDB6:8;
			} BIT;
		} RMDF310;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLRMV:1;
				uint16 GAFLRMDP:7;
				uint16 :3;
				uint16 GAFLFDP4:1;
				uint16 :2;
				uint16 GAFLFDP1:1;
				uint16 GAFLFDP0:1;
			} BIT;
		} GAFLPL14;
		union {
			uint16 WORD;
			struct {
				uint16 RMID:16;
			} BIT;
		} RMIDL11;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLDLC:4;
				uint16 GAFLPTR:12;
			} BIT;
		} GAFLPH14;
		union {
			uint16 WORD;
			struct {
				uint16 RMIDE:1;
				uint16 RMRTR:1;
				uint16 :1;
				uint16 RMID:13;
			} BIT;
		} RMIDH11;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLID:16;
			} BIT;
		} GAFLIDL15;
		union {
			uint16 WORD;
			struct {
				uint16 RMTS:16;
			} BIT;
		} RMTS11;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDE:1;
				uint16 GAFLRTR:1;
				uint16 GAFLLB:1;
				uint16 GAFLID:13;
			} BIT;
		} GAFLIDH15;
		union {
			uint16 WORD;
			struct {
				uint16 RMDLC:4;
				uint16 RMPTR:12;
			} BIT;
		} RMPTR11;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDM:16;
			} BIT;
		} GAFLML15;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB1:8;
				uint16 RMDB0:8;
			} BIT;
		} RMDF011;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLIDEM:1;
				uint16 GAFLRTRM:1;
				uint16 :1;
				uint16 GAFLIDM:13;
			} BIT;
		} GAFLMH15;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB3:8;
				uint16 RMDB2:8;
			} BIT;
		} RMDF111;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLRMV:1;
				uint16 GAFLRMDP:7;
				uint16 :3;
				uint16 GAFLFDP4:1;
				uint16 :2;
				uint16 GAFLFDP1:1;
				uint16 GAFLFDP0:1;
			} BIT;
		} GAFLPL15;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB5:8;
				uint16 RMDB4:8;
			} BIT;
		} RMDF211;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 GAFLDLC:4;
				uint16 GAFLPTR:12;
			} BIT;
		} GAFLPH15;
		union {
			uint16 WORD;
			struct {
				uint16 RMDB7:8;
				uint16 RMDB6:8;
			} BIT;
		} RMDF311;
	};
	union {
		uint16 WORD;
		struct {
			uint16 RMID:16;
		} BIT;
	} RMIDL12;
	union {
		uint16 WORD;
		struct {
			uint16 RMIDE:1;
			uint16 RMRTR:1;
			uint16 :1;
			uint16 RMID:13;
		} BIT;
	} RMIDH12;
	union {
		uint16 WORD;
		struct {
			uint16 RMTS:16;
		} BIT;
	} RMTS12;
	union {
		uint16 WORD;
		struct {
			uint16 RMDLC:4;
			uint16 RMPTR:12;
		} BIT;
	} RMPTR12;
	union {
		uint16 WORD;
		struct {
			uint16 RMDB1:8;
			uint16 RMDB0:8;
		} BIT;
	} RMDF012;
	union {
		uint16 WORD;
		struct {
			uint16 RMDB3:8;
			uint16 RMDB2:8;
		} BIT;
	} RMDF112;
	union {
		uint16 WORD;
		struct {
			uint16 RMDB5:8;
			uint16 RMDB4:8;
		} BIT;
	} RMDF212;
	union {
		uint16 WORD;
		struct {
			uint16 RMDB7:8;
			uint16 RMDB6:8;
		} BIT;
	} RMDF312;
	union {
		uint16 WORD;
		struct {
			uint16 RMID:16;
		} BIT;
	} RMIDL13;
	union {
		uint16 WORD;
		struct {
			uint16 RMIDE:1;
			uint16 RMRTR:1;
			uint16 :1;
			uint16 RMID:13;
		} BIT;
	} RMIDH13;
	union {
		uint16 WORD;
		struct {
			uint16 RMTS:16;
		} BIT;
	} RMTS13;
	union {
		uint16 WORD;
		struct {
			uint16 RMDLC:4;
			uint16 RMPTR:12;
		} BIT;
	} RMPTR13;
	union {
		uint16 WORD;
		struct {
			uint16 RMDB1:8;
			uint16 RMDB0:8;
		} BIT;
	} RMDF013;
	union {
		uint16 WORD;
		struct {
			uint16 RMDB3:8;
			uint16 RMDB2:8;
		} BIT;
	} RMDF113;
	union {
		uint16 WORD;
		struct {
			uint16 RMDB5:8;
			uint16 RMDB4:8;
		} BIT;
	} RMDF213;
	union {
		uint16 WORD;
		struct {
			uint16 RMDB7:8;
			uint16 RMDB6:8;
		} BIT;
	} RMDF313;
	union {
		uint16 WORD;
		struct {
			uint16 RMID:16;
		} BIT;
	} RMIDL14;
	union {
		uint16 WORD;
		struct {
			uint16 RMIDE:1;
			uint16 RMRTR:1;
			uint16 :1;
			uint16 RMID:13;
		} BIT;
	} RMIDH14;
	union {
		uint16 WORD;
		struct {
			uint16 RMTS:16;
		} BIT;
	} RMTS14;
	union {
		uint16 WORD;
		struct {
			uint16 RMDLC:4;
			uint16 RMPTR:12;
		} BIT;
	} RMPTR14;
	union {
		uint16 WORD;
		struct {
			uint16 RMDB1:8;
			uint16 RMDB0:8;
		} BIT;
	} RMDF014;
	union {
		uint16 WORD;
		struct {
			uint16 RMDB3:8;
			uint16 RMDB2:8;
		} BIT;
	} RMDF114;
	union {
		uint16 WORD;
		struct {
			uint16 RMDB5:8;
			uint16 RMDB4:8;
		} BIT;
	} RMDF214;
	union {
		uint16 WORD;
		struct {
			uint16 RMDB7:8;
			uint16 RMDB6:8;
		} BIT;
	} RMDF314;
	union {
		uint16 WORD;
		struct {
			uint16 RMID:16;
		} BIT;
	} RMIDL15;
	union {
		uint16 WORD;
		struct {
			uint16 RMIDE:1;
			uint16 RMRTR:1;
			uint16 :1;
			uint16 RMID:13;
		} BIT;
	} RMIDH15;
	union {
		uint16 WORD;
		struct {
			uint16 RMTS:16;
		} BIT;
	} RMTS15;
	union {
		uint16 WORD;
		struct {
			uint16 RMDLC:4;
			uint16 RMPTR:12;
		} BIT;
	} RMPTR15;
	union {
		uint16 WORD;
		struct {
			uint16 RMDB1:8;
			uint16 RMDB0:8;
		} BIT;
	} RMDF015;
	union {
		uint16 WORD;
		struct {
			uint16 RMDB3:8;
			uint16 RMDB2:8;
		} BIT;
	} RMDF115;
	union {
		uint16 WORD;
		struct {
			uint16 RMDB5:8;
			uint16 RMDB4:8;
		} BIT;
	} RMDF215;
	union {
		uint16 WORD;
		struct {
			uint16 RMDB7:8;
			uint16 RMDB6:8;
		} BIT;
	} RMDF315;
	char           wk9[224];
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC0;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC1;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC2;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC3;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC4;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC5;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC6;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC7;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC8;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC9;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC10;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC11;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC12;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC13;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC14;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC15;
	union {
		union {
			uint16 WORD;
			struct {
				uint16 RFID:16;
			} BIT;
		} RFIDL0;
		union {
			uint16 WORD;
			struct {
				uint16 RDTA:16;
			} BIT;
		} RPGACC16;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 RFIDE:1;
				uint16 RFRTR:1;
				uint16 :1;
				uint16 RFID:13;
			} BIT;
		} RFIDH0;
		union {
			uint16 WORD;
			struct {
				uint16 RDTA:16;
			} BIT;
		} RPGACC17;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 RFTS:16;
			} BIT;
		} RFTS0;
		union {
			uint16 WORD;
			struct {
				uint16 RDTA:16;
			} BIT;
		} RPGACC18;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 RFDLC:4;
				uint16 RFPTR:12;
			} BIT;
		} RFPTR0;
		union {
			uint16 WORD;
			struct {
				uint16 RDTA:16;
			} BIT;
		} RPGACC19;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 RFDB1:8;
				uint16 RFDB0:8;
			} BIT;
		} RFDF00;
		union {
			uint16 WORD;
			struct {
				uint16 RDTA:16;
			} BIT;
		} RPGACC20;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 RFDB3:8;
				uint16 RFDB2:8;
			} BIT;
		} RFDF10;
		union {
			uint16 WORD;
			struct {
				uint16 RDTA:16;
			} BIT;
		} RPGACC21;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 RFDB5:8;
				uint16 RFDB4:8;
			} BIT;
		} RFDF20;
		union {
			uint16 WORD;
			struct {
				uint16 RDTA:16;
			} BIT;
		} RPGACC22;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 RFDB7:8;
				uint16 RFDB6:8;
			} BIT;
		} RFDF30;
		union {
			uint16 WORD;
			struct {
				uint16 RDTA:16;
			} BIT;
		} RPGACC23;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 RFID:16;
			} BIT;
		} RFIDL1;
		union {
			uint16 WORD;
			struct {
				uint16 RDTA:16;
			} BIT;
		} RPGACC24;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 RFIDE:1;
				uint16 RFRTR:1;
				uint16 :1;
				uint16 RFID:13;
			} BIT;
		} RFIDH1;
		union {
			uint16 WORD;
			struct {
				uint16 RDTA:16;
			} BIT;
		} RPGACC25;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 RFTS:16;
			} BIT;
		} RFTS1;
		union {
			uint16 WORD;
			struct {
				uint16 RDTA:16;
			} BIT;
		} RPGACC26;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 RFDLC:4;
				uint16 RFPTR:12;
			} BIT;
		} RFPTR1;
		union {
			uint16 WORD;
			struct {
				uint16 RDTA:16;
			} BIT;
		} RPGACC27;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 RFDB1:8;
				uint16 RFDB0:8;
			} BIT;
		} RFDF01;
		union {
			uint16 WORD;
			struct {
				uint16 RDTA:16;
			} BIT;
		} RPGACC28;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 RFDB3:8;
				uint16 RFDB2:8;
			} BIT;
		} RFDF11;
		union {
			uint16 WORD;
			struct {
				uint16 RDTA:16;
			} BIT;
		} RPGACC29;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 RFDB5:8;
				uint16 RFDB4:8;
			} BIT;
		} RFDF21;
		union {
			uint16 WORD;
			struct {
				uint16 RDTA:16;
			} BIT;
		} RPGACC30;
	};
	union {
		union {
			uint16 WORD;
			struct {
				uint16 RFDB7:8;
				uint16 RFDB6:8;
			} BIT;
		} RFDF31;
		union {
			uint16 WORD;
			struct {
				uint16 RDTA:16;
			} BIT;
		} RPGACC31;
	};
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC32;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC33;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC34;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC35;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC36;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC37;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC38;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC39;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC40;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC41;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC42;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC43;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC44;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC45;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC46;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC47;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC48;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC49;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC50;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC51;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC52;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC53;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC54;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC55;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC56;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC57;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC58;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC59;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC60;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC61;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC62;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC63;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC64;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC65;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC66;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC67;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC68;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC69;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC70;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC71;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC72;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC73;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC74;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC75;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC76;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC77;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC78;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC79;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC80;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC81;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC82;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC83;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC84;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC85;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC86;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC87;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC88;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC89;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC90;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC91;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC92;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC93;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC94;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC95;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC96;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC97;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC98;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC99;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC100;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC101;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC102;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC103;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC104;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC105;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC106;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC107;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC108;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC109;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC110;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC111;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC112;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC113;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC114;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC115;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC116;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC117;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC118;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC119;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC120;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC121;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC122;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC123;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC124;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC125;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC126;
	union {
		uint16 WORD;
		struct {
			uint16 RDTA:16;
		} BIT;
	} RPGACC127;
} st_rscan_t;

typedef struct st_rscan0 {
	union {
		uint16 WORD;
		struct {
			uint16 :6;
			uint16 BRP:10;
		} BIT;
	} CFGL;
	union {
		uint16 WORD;
		struct {
			uint16 :6;
			uint16 SJW:2;
			uint16 :1;
			uint16 TSEG2:3;
			uint16 TSEG1:4;
		} BIT;
	} CFGH;
	union {
		uint16 WORD;
		struct {
			uint16 ALIE:1;
			uint16 BLIE:1;
			uint16 OLIE:1;
			uint16 BORIE:1;
			uint16 BOEIE:1;
			uint16 EPIE:1;
			uint16 EWIE:1;
			uint16 BEIE:1;
			uint16 :4;
			uint16 RTBO:1;
			uint16 CSLPR:1;
			uint16 CHMDC:2;
		} BIT;
	} CTRL;
	union {
		uint16 WORD;
		struct {
			uint16 :5;
			uint16 CTMS:2;
			uint16 CTME:1;
			uint16 ERRD:1;
			uint16 BOM:2;
			uint16 :4;
			uint16 TAIE:1;
		} BIT;
	} CTRH;
	union {
		uint16 WORD;
		struct {
			uint16 :8;
			uint16 COMSTS:1;
			uint16 RECSTS:1;
			uint16 TRMSTS:1;
			uint16 BOSTS:1;
			uint16 EPSTS:1;
			uint16 CSLPSTS:1;
			uint16 CHLTSTS:1;
			uint16 CRSTSTS:1;
		} BIT;
	} STSL;
	union {
		uint16 WORD;
		struct {
			uint16 TEC:8;
			uint16 REC:8;
		} BIT;
	} STSH;
	union {
		uint16 WORD;
		struct {
			uint16 :1;
			uint16 ADERR:1;
			uint16 B0ERR:1;
			uint16 B1ERR:1;
			uint16 CERR:1;
			uint16 AERR:1;
			uint16 FERR:1;
			uint16 SERR:1;
			uint16 ALF:1;
			uint16 BLF:1;
			uint16 OVLF:1;
			uint16 BORF:1;
			uint16 BOEF:1;
			uint16 EPF:1;
			uint16 EWF:1;
			uint16 BEF:1;
		} BIT;
	} ERFLL;
	union {
		uint16 WORD;
		struct {
			uint16 :1;
			uint16 CRCREG:15;
		} BIT;
	} ERFLH;
	char           wk0[64];
	union {
		uint16 WORD;
		struct {
			uint16 CFIGCV:3;
			uint16 CFIM:1;
			uint16 :1;
			uint16 CFDC:3;
			uint16 :5;
			uint16 CFTXIE:1;
			uint16 CFRXIE:1;
			uint16 CFE:1;
		} BIT;
	} CFCCL0;
	union {
		uint16 WORD;
		struct {
			uint16 CFITT:8;
			uint16 :2;
			uint16 CFTML:2;
			uint16 CFITR:1;
			uint16 CFITSS:1;
			uint16 CFM:2;
		} BIT;
	} CFCCH0;
	char           wk1[4];
	union {
		uint16 WORD;
		struct {
			uint16 :2;
			uint16 CFMC:6;
			uint16 :3;
			uint16 CFTXIF:1;
			uint16 CFRXIF:1;
			uint16 CFMLT:1;
			uint16 CFFLL:1;
			uint16 CFEMP:1;
		} BIT;
	} CFSTS0;
	char           wk2[2];
	union {
		uint16 WORD;
		struct {
			uint16 :8;
			uint16 CFPC:8;
		} BIT;
	} CFPCTR0;
	char           wk3[3];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 CF0MLT:1;
		} BIT;
	} CFMSTS;
	char           wk4[2];
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 TMOM:1;
			uint8 TMTAR:1;
			uint8 TMTR:1;
		} BIT;
	} TMC0;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 TMOM:1;
			uint8 TMTAR:1;
			uint8 TMTR:1;
		} BIT;
	} TMC1;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 TMOM:1;
			uint8 TMTAR:1;
			uint8 TMTR:1;
		} BIT;
	} TMC2;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 TMOM:1;
			uint8 TMTAR:1;
			uint8 TMTR:1;
		} BIT;
	} TMC3;
	char           wk5[4];
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 TMTARM:1;
			uint8 TMTRM:1;
			uint8 TMTRF:2;
			uint8 TMTSTS:1;
		} BIT;
	} TMSTS0;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 TMTARM:1;
			uint8 TMTRM:1;
			uint8 TMTRF:2;
			uint8 TMTSTS:1;
		} BIT;
	} TMSTS1;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 TMTARM:1;
			uint8 TMTRM:1;
			uint8 TMTRF:2;
			uint8 TMTSTS:1;
		} BIT;
	} TMSTS2;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 TMTARM:1;
			uint8 TMTRM:1;
			uint8 TMTRF:2;
			uint8 TMTSTS:1;
		} BIT;
	} TMSTS3;
	char           wk6[4];
	union {
		uint16 WORD;
		struct {
			uint16 :12;
			uint16 TMTRSTS3:1;
			uint16 TMTRSTS2:1;
			uint16 TMTRSTS1:1;
			uint16 TMTRSTS0:1;
		} BIT;
	} TMTRSTS;
	union {
		uint16 WORD;
		struct {
			uint16 :12;
			uint16 TMTCSTS3:1;
			uint16 TMTCSTS2:1;
			uint16 TMTCSTS1:1;
			uint16 TMTCSTS0:1;
		} BIT;
	} TMTCSTS;
	union {
		uint16 WORD;
		struct {
			uint16 :12;
			uint16 TMTASTS3:1;
			uint16 TMTASTS2:1;
			uint16 TMTASTS1:1;
			uint16 TMTASTS0:1;
		} BIT;
	} TMTASTS;
	union {
		uint16 WORD;
		struct {
			uint16 :12;
			uint16 TMIE3:1;
			uint16 TMIE2:1;
			uint16 TMIE1:1;
			uint16 TMIE0:1;
		} BIT;
	} TMIEC;
	union {
		uint16 WORD;
		struct {
			uint16 :5;
			uint16 THLDTE:1;
			uint16 THLIM:1;
			uint16 THLIE:1;
			uint16 :7;
			uint16 THLE:1;
		} BIT;
	} THLCC0;
	char           wk7[2];
	union {
		uint16 WORD;
		struct {
			uint16 :4;
			uint16 THLMC:4;
			uint16 :4;
			uint16 THLIF:1;
			uint16 THLELT:1;
			uint16 THLFLL:1;
			uint16 THLEMP:1;
		} BIT;
	} THLSTS0;
	char           wk8[2];
	union {
		uint16 WORD;
		struct {
			uint16 :8;
			uint16 THLPC:8;
		} BIT;
	} THLPCTR0;
	char           wk9[602];
	union {
		uint16 WORD;
		struct {
			uint16 CFID:16;
		} BIT;
	} CFIDL0;
	union {
		uint16 WORD;
		struct {
			uint16 CFIDE:1;
			uint16 CFRTR:1;
			uint16 THLEN:1;
			uint16 CFID:13;
		} BIT;
	} CFIDH0;
	union {
		uint16 WORD;
		struct {
			uint16 CFTS:16;
		} BIT;
	} CFTS0;
	union {
		uint16 WORD;
		struct {
			uint16 CFDLC:4;
			uint16 CFPTR:12;
		} BIT;
	} CFPTR0;
	union {
		uint16 WORD;
		struct {
			uint16 CFDB1:8;
			uint16 CFDB0:8;
		} BIT;
	} CFDF00;
	union {
		uint16 WORD;
		struct {
			uint16 CFDB3:8;
			uint16 CFDB2:8;
		} BIT;
	} CFDF10;
	union {
		uint16 WORD;
		struct {
			uint16 CFDB5:8;
			uint16 CFDB4:8;
		} BIT;
	} CFDF20;
	union {
		uint16 WORD;
		struct {
			uint16 CFDB7:8;
			uint16 CFDB6:8;
		} BIT;
	} CFDF30;
	char           wk10[16];
	union {
		uint16 WORD;
		struct {
			uint16 TMID:16;
		} BIT;
	} TMIDL0;
	union {
		uint16 WORD;
		struct {
			uint16 TMIDE:1;
			uint16 TMRTR:1;
			uint16 THLEN:1;
			uint16 TMID:13;
		} BIT;
	} TMIDH0;
	char           wk11[2];
	union {
		uint16 WORD;
		struct {
			uint16 TMDLC:4;
			uint16 :4;
			uint16 TMPTR:8;
		} BIT;
	} TMPTR0;
	union {
		uint16 WORD;
		struct {
			uint16 TMDB1:8;
			uint16 TMDB0:8;
		} BIT;
	} TMDF00;
	union {
		uint16 WORD;
		struct {
			uint16 TMDB3:8;
			uint16 TMDB2:8;
		} BIT;
	} TMDF10;
	union {
		uint16 WORD;
		struct {
			uint16 TMDB5:8;
			uint16 TMDB4:8;
		} BIT;
	} TMDF20;
	union {
		uint16 WORD;
		struct {
			uint16 TMDB7:8;
			uint16 TMDB6:8;
		} BIT;
	} TMDF30;
	union {
		uint16 WORD;
		struct {
			uint16 TMID:16;
		} BIT;
	} TMIDL1;
	union {
		uint16 WORD;
		struct {
			uint16 TMIDE:1;
			uint16 TMRTR:1;
			uint16 THLEN:1;
			uint16 TMID:13;
		} BIT;
	} TMIDH1;
	char           wk12[2];
	union {
		uint16 WORD;
		struct {
			uint16 TMDLC:4;
			uint16 :4;
			uint16 TMPTR:8;
		} BIT;
	} TMPTR1;
	union {
		uint16 WORD;
		struct {
			uint16 TMDB1:8;
			uint16 TMDB0:8;
		} BIT;
	} TMDF01;
	union {
		uint16 WORD;
		struct {
			uint16 TMDB3:8;
			uint16 TMDB2:8;
		} BIT;
	} TMDF11;
	union {
		uint16 WORD;
		struct {
			uint16 TMDB5:8;
			uint16 TMDB4:8;
		} BIT;
	} TMDF21;
	union {
		uint16 WORD;
		struct {
			uint16 TMDB7:8;
			uint16 TMDB6:8;
		} BIT;
	} TMDF31;
	union {
		uint16 WORD;
		struct {
			uint16 TMID:16;
		} BIT;
	} TMIDL2;
	union {
		uint16 WORD;
		struct {
			uint16 TMIDE:1;
			uint16 TMRTR:1;
			uint16 THLEN:1;
			uint16 TMID:13;
		} BIT;
	} TMIDH2;
	char           wk13[2];
	union {
		uint16 WORD;
		struct {
			uint16 TMDLC:4;
			uint16 :4;
			uint16 TMPTR:8;
		} BIT;
	} TMPTR2;
	union {
		uint16 WORD;
		struct {
			uint16 TMDB1:8;
			uint16 TMDB0:8;
		} BIT;
	} TMDF02;
	union {
		uint16 WORD;
		struct {
			uint16 TMDB3:8;
			uint16 TMDB2:8;
		} BIT;
	} TMDF12;
	union {
		uint16 WORD;
		struct {
			uint16 TMDB5:8;
			uint16 TMDB4:8;
		} BIT;
	} TMDF22;
	union {
		uint16 WORD;
		struct {
			uint16 TMDB7:8;
			uint16 TMDB6:8;
		} BIT;
	} TMDF32;
	union {
		uint16 WORD;
		struct {
			uint16 TMID:16;
		} BIT;
	} TMIDL3;
	union {
		uint16 WORD;
		struct {
			uint16 TMIDE:1;
			uint16 TMRTR:1;
			uint16 THLEN:1;
			uint16 TMID:13;
		} BIT;
	} TMIDH3;
	char           wk14[2];
	union {
		uint16 WORD;
		struct {
			uint16 TMDLC:4;
			uint16 :4;
			uint16 TMPTR:8;
		} BIT;
	} TMPTR3;
	union {
		uint16 WORD;
		struct {
			uint16 TMDB1:8;
			uint16 TMDB0:8;
		} BIT;
	} TMDF03;
	union {
		uint16 WORD;
		struct {
			uint16 TMDB3:8;
			uint16 TMDB2:8;
		} BIT;
	} TMDF13;
	union {
		uint16 WORD;
		struct {
			uint16 TMDB5:8;
			uint16 TMDB4:8;
		} BIT;
	} TMDF23;
	union {
		uint16 WORD;
		struct {
			uint16 TMDB7:8;
			uint16 TMDB6:8;
		} BIT;
	} TMDF33;
	char           wk15[64];
	union {
		uint16 WORD;
		struct {
			uint16 TID:8;
			uint16 :3;
			uint16 BN:2;
			uint16 :1;
			uint16 BT:2;
		} BIT;
	} THLACC0;
} st_rscan0_t;

typedef struct st_cmpc {
	union {
		uint8 BYTE;
		struct {
			uint8 HCMPON:1;
			uint8 CDFS:2;
			uint8 CEG:2;
			uint8 :1;
			uint8 COE:1;
			uint8 CINV:1;
		} BIT;
	} CMPCTL;
	char           wk0[3];
	union {
		uint8 BYTE;
		struct {
			uint8 :4;
			uint8 CMPSEL:4;
		} BIT;
	} CMPSEL0;
	char           wk1[3];
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 CVRS:2;
		} BIT;
	} CMPSEL1;
	char           wk2[3];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 CMPMON0:1;
		} BIT;
	} CMPMON;
	char           wk3[3];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 CPOE:1;
		} BIT;
	} CMPIOC;
} st_cmpc_t;

typedef struct st_cmt {
	union {
		uint16 WORD;
		struct {
			uint16 :14;
			uint16 STR1:1;
			uint16 STR0:1;
		} BIT;
	} CMSTR0;
	char           wk0[14];
	union {
		uint16 WORD;
		struct {
			uint16 :14;
			uint16 STR3:1;
			uint16 STR2:1;
		} BIT;
	} CMSTR1;
} st_cmt_t;

typedef struct st_cmt0 {
	union {
		uint16 WORD;
		struct {
			uint16 :9;
			uint16 CMIE:1;
			uint16 :4;
			uint16 CKS:2;
		} BIT;
	} CMCR;
	uint16 CMCNT;
	uint16 CMCOR;
} st_cmt0_t;

typedef struct st_crc {
	union {
		uint8 BYTE;
		struct {
			uint8 DORCLR:1;
			uint8 :4;
			uint8 LMS:1;
			uint8 GPS:2;
		} BIT;
	} CRCCR;
	uint8  CRCDIR;
	uint16 CRCDOR;
} st_crc_t;

typedef struct st_da {
	uint16 DADR0;
	uint16 DADR1;
	union {
		uint8 BYTE;
		struct {
			uint8 DAOE1:1;
			uint8 DAOE0:1;
			uint8 :6;
		} BIT;
	} DACR;
	union {
		uint8 BYTE;
		struct {
			uint8 DPSEL:1;
			uint8 :7;
		} BIT;
	} DADPR;
	union {
		uint8 BYTE;
		struct {
			uint8 DAADST:1;
			uint8 :7;
		} BIT;
	} DAADSCR;
} st_da_t;

typedef struct st_doc {
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 DOPCFCL:1;
			uint8 DOPCF:1;
			uint8 DOPCIE:1;
			uint8 :1;
			uint8 DCSEL:1;
			uint8 OMS:2;
		} BIT;
	} DOCR;
	char           wk0[1];
	uint16 DODIR;
	uint16 DODSR;
} st_doc_t;

typedef struct st_dtc {
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 RRS:1;
			uint8 :4;
		} BIT;
	} DTCCR;
	char           wk0[3];
	void          *DTCVBR;
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 SHORT:1;
		} BIT;
	} DTCADMOD;
	char           wk1[3];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 DTCST:1;
		} BIT;
	} DTCST;
	char           wk2[1];
	union {
		uint16 WORD;
		struct {
			uint16 ACT:1;
			uint16 :7;
			uint16 VECN:8;
		} BIT;
	} DTCSTS;
} st_dtc_t;

typedef struct st_flash {
	union {
		uint16 WORD;
		struct {
			uint16 :15;
			uint16 ROMCEN:1;
		} BIT;
	} ROMCE;
	char           wk0[2];
	union {
		uint16 WORD;
		struct {
			uint16 :15;
			uint16 ROMCIV:1;
		} BIT;
	} ROMCIV;
	char           wk1[7843978];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 DFLEN:1;
		} BIT;
	} DFLCTL;
	char           wk2[111];
	union {
		uint8 BYTE;
		struct {
			uint8 FMS2:1;
			uint8 LVPE:1;
			uint8 :1;
			uint8 FMS1:1;
			uint8 RPDIS:1;
			uint8 :1;
			uint8 FMS0:1;
			uint8 :1;
		} BIT;
	} FPMCR;
	char           wk3[3];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 EXS:1;
		} BIT;
	} FASR;
	char           wk4[3];
	uint16 FSARL;
	char           wk5[6];
	uint16 FSARH;
	char           wk6[2];
	union {
		uint8 BYTE;
		struct {
			uint8 OPST:1;
			uint8 STOP:1;
			uint8 :2;
			uint8 CMD:4;
		} BIT;
	} FCR;
	char           wk7[3];
	uint16 FEARL;
	char           wk8[6];
	uint16 FEARH;
	char           wk9[2];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 FRESET:1;
		} BIT;
	} FRESETR;
	char           wk10[7];
	union {
		uint8 BYTE;
		struct {
			uint8 EXRDY:1;
			uint8 FRDY:1;
			uint8 :6;
		} BIT;
	} FSTATR1;
	char           wk11[3];
	uint16 FWB0;
	char           wk12[6];
	uint16 FWB1;
	char           wk13[6];
	uint16 FWB2;
	char           wk14[2];
	uint16 FWB3;
	char           wk15[58];
	uint8  FPR;
	char           wk16[3];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 PERR:1;
		} BIT;
	} FPSR;
	char           wk17[59];
	union {
		uint16 WORD;
		struct {
			uint16 :7;
			uint16 SASMF:1;
			uint16 :8;
		} BIT;
	} FSCMR;
	char           wk18[6];
	uint16 FAWSMR;
	char           wk19[6];
	uint16 FAWEMR;
	char           wk20[6];
	union {
		uint8 BYTE;
		struct {
			uint8 SAS:2;
			uint8 :1;
			uint8 PCKA:5;
		} BIT;
	} FISR;
	char           wk21[3];
	union {
		uint8 BYTE;
		struct {
			uint8 OPST:1;
			uint8 :4;
			uint8 CMD:3;
		} BIT;
	} FEXCR;
	char           wk22[3];
	uint16 FEAML;
	char           wk23[6];
	uint16 FEAMH;
	char           wk24[6];
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 EILGLERR:1;
			uint8 ILGLERR:1;
			uint8 BCERR:1;
			uint8 :1;
			uint8 PRGERR:1;
			uint8 ERERR:1;
		} BIT;
	} FSTATR0;
	char           wk25[15809];
	union {
		uint16 WORD;
		struct {
			uint16 FEKEY:8;
			uint16 FENTRYD:1;
			uint16 :6;
			uint16 FENTRY0:1;
		} BIT;
	} FENTRYR;
} st_flash_t;

typedef struct st_flashconst {
	uint32  UIDR0;
	uint32  UIDR1;
	uint32  UIDR2;
	uint32  UIDR3;
} st_flashconst_t;

typedef struct st_gpt {
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :8;
			uint8 :4;
			uint8 CST3:1;
			uint8 CST2:1;
			uint8 CST1:1;
			uint8 CST0:1;
		} BIT;
	} GTSTR;
	union {
		uint16 WORD;
		struct {
			uint16 NFCS3:2;
			uint16 NFCS2:2;
			uint16 NFCS1:2;
			uint16 NFCS0:2;
			uint16 NFB3EN:1;
			uint16 NFA3EN:1;
			uint16 NFB2EN:1;
			uint16 NFA2EN:1;
			uint16 NFB1EN:1;
			uint16 NFA1EN:1;
			uint16 NFB0EN:1;
			uint16 NFA0EN:1;
		} BIT;
	} NFCR;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 CPHW3:2;
			uint8 CPHW2:2;
			uint8 CPHW1:2;
			uint8 CPHW0:2;
			uint8 CSHW3:2;
			uint8 CSHW2:2;
			uint8 CSHW1:2;
			uint8 CSHW0:2;
		} BIT;
	} GTHSCR;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :4;
			uint8 CCSW3:1;
			uint8 CCSW2:1;
			uint8 CCSW1:1;
			uint8 CCSW0:1;
			uint8 CCHW3:2;
			uint8 CCHW2:2;
			uint8 CCHW1:2;
			uint8 CCHW0:2;
		} BIT;
	} GTHCCR;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 CSHSL3:4;
			uint8 CSHSL2:4;
			uint8 CSHSL1:4;
			uint8 CSHSL0:4;
		} BIT;
	} GTHSSR;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 CSHPL3:4;
			uint8 CSHPL2:4;
			uint8 CSHPL1:4;
			uint8 CSHPL0:4;
		} BIT;
	} GTHPSR;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :8;
			uint8 :4;
			uint8 WP3:1;
			uint8 WP2:1;
			uint8 WP1:1;
			uint8 WP0:1;
		} BIT;
	} GTWP;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :2;
			uint8 SYNC3:2;
			uint8 :2;
			uint8 SYNC2:2;
			uint8 :2;
			uint8 SYNC1:2;
			uint8 :2;
			uint8 SYNC0:2;
		} BIT;
	} GTSYNC;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 GTETRGEN:1;
			uint8 GTENFCS:2;
#ifdef IODEFINE_H_HISTORY
			uint8 :8;
			uint8 :3;
#endif
			uint8 :5;
			uint8 :6;
			uint8 ETINEN:1;
			uint8 ETIPEN:1;
		} BIT;
	} GTETINT;
	char           wk0[2];
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 BD33:1;
			uint8 BD32:1;
			uint8 BD31:1;
			uint8 BD30:1;
			uint8 BD23:1;
			uint8 BD22:1;
			uint8 BD21:1;
			uint8 BD20:1;
			uint8 BD13:1;
			uint8 BD12:1;
			uint8 BD11:1;
			uint8 BD10:1;
			uint8 BD03:1;
			uint8 BD02:1;
			uint8 BD01:1;
			uint8 BD00:1;
		} BIT;
	} GTBDR;
	char           wk1[2];
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :8;
			uint8 :4;
			uint8 SWP3:1;
			uint8 SWP2:1;
			uint8 SWP1:1;
			uint8 SWP0:1;
		} BIT;
	} GTSWP;
	char           wk2[2];
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :8;
			uint8 :4;
			uint8 CWP3:1;
			uint8 CWP2:1;
			uint8 CWP1:1;
			uint8 CWP0:1;
		} BIT;
	} GTCWP;
	char           wk3[2];
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :8;
			uint8 :7;
			uint8 CMNWP:1;
		} BIT;
	} GTCMNWP;
	char           wk4[2];
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :8;
			uint8 :6;
			uint8 LWA23:1;
			uint8 LWA01:1;
		} BIT;
	} GTMDR;
	char           wk5[2];
	union {
		uint32 LONG;
		struct {
			uint8 HH;
			uint8 HL;
			uint8 LH;
			uint8 LL;
		} BYTE;
		struct {
			uint8 :8;
			uint8 NFCSECD:2;
			uint8 NFCSECC:2;
			uint8 NFCSECB:2;
			uint8 NFCSECA:2;
			uint8 :4;
			uint8 INVECD:1;
			uint8 INVECC:1;
			uint8 INVECB:1;
			uint8 INVECA:1;
			uint8 :4;
			uint8 NFENECD:1;
			uint8 NFENECC:1;
			uint8 NFENECB:1;
			uint8 NFENECA:1;
		} BIT;
	} GTECNFCR;
	union {
		uint32 LONG;
		struct {
			uint8 HH;
			uint8 HL;
			uint8 LH;
			uint8 LL;
		} BYTE;
		struct {
			uint8 :7;
			uint8 ADSMEN1:1;
			uint8 :4;
			uint8 ADSMS1:4;
			uint8 :7;
			uint8 ADSMEN0:1;
			uint8 :4;
			uint8 ADSMS0:4;
		} BIT;
	} GTADSMR;
} st_gpt_t;

typedef struct st_gpt0 {
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 OBHLD:1;
			uint8 OBDFLT:1;
			uint8 GTIOB:6;
			uint8 OAHLD:1;
			uint8 OADFLT:1;
			uint8 GTIOA:6;
		} BIT;
	} GTIOR;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 ADTRBDEN:1;
			uint8 ADTRBUEN:1;
			uint8 ADTRADEN:1;
			uint8 ADTRAUEN:1;
			uint8 EINT:1;
			uint8 :3;
			uint8 GTINTPR:2;
			uint8 GTINTF:1;
			uint8 GTINTE:1;
			uint8 GTINTD:1;
			uint8 GTINTC:1;
			uint8 GTINTB:1;
			uint8 GTINTA:1;
		} BIT;
	} GTINTAD;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :2;
			uint8 CCLR:2;
			uint8 TPCS:4;
			uint8 :5;
			uint8 MD:3;
		} BIT;
	} GTCR;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :1;
			uint8 ADTDB:1;
			uint8 ADTTB:2;
			uint8 :1;
			uint8 ADTDA:1;
			uint8 ADTTA:2;
			uint8 :1;
			uint8 CCRSWT:1;
			uint8 PR:2;
			uint8 CCRB:2;
			uint8 CCRA:2;
		} BIT;
	} GTBER;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 OBDTYR:1;
			uint8 OBDTYF:1;
			uint8 OBDTY:2;
			uint8 OADTYR:1;
			uint8 OADTYF:1;
			uint8 OADTY:2;
			uint8 :6;
			uint8 UDF:1;
			uint8 UD:1;
		} BIT;
	} GTUDC;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :1;
			uint8 ADTBL:1;
			uint8 :1;
			uint8 ADTAL:1;
			uint8 :1;
			uint8 IVTT:3;
			uint8 IVTC:2;
			uint8 ITLF:1;
			uint8 ITLE:1;
			uint8 ITLD:1;
			uint8 ITLC:1;
			uint8 ITLB:1;
			uint8 ITLA:1;
		} BIT;
	} GTITC;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 TUCF:1;
			uint8 :3;
			uint8 DTEF:1;
			uint8 ITCNT:3;
			uint8 :8;
		} BIT;
	} GTST;
	uint16 GTCNT;
	uint16 GTCCRA;
	uint16 GTCCRB;
	uint16 GTCCRC;
	uint16 GTCCRD;
	uint16 GTCCRE;
	uint16 GTCCRF;
	uint16 GTPR;
	uint16 GTPBR;
	uint16 GTPDBR;
	char           wk0[2];
	uint16 GTADTRA;
	uint16 GTADTBRA;
	uint16 GTADTDBRA;
	char           wk1[2];
	uint16 GTADTRB;
	uint16 GTADTBRB;
	uint16 GTADTDBRB;
	char           wk2[2];
	union {
		uint16 WORD;
		struct {
			uint16 OBE:1;
			uint16 OAE:1;
			uint16 :1;
			uint16 SWN:1;
			uint16 :3;
			uint16 NFV:1;
			uint16 NFS:4;
			uint16 NVB:1;
			uint16 NVA:1;
			uint16 NEB:1;
			uint16 NEA:1;
		} BIT;
	} GTONCR;
	union {
		uint16 WORD;
		struct {
			uint16 :7;
			uint16 TDFER:1;
			uint16 :2;
			uint16 TDBDE:1;
			uint16 TDBUE:1;
			uint16 :3;
			uint16 TDE:1;
		} BIT;
	} GTDTCR;
	uint16 GTDVU;
	uint16 GTDVD;
	uint16 GTDBU;
	uint16 GTDBD;
	union {
		uint16 WORD;
		struct {
			uint16 :14;
			uint16 SOS:2;
		} BIT;
	} GTSOS;
	union {
		uint16 WORD;
		struct {
			uint16 :15;
			uint16 SOTR:1;
		} BIT;
	} GTSOTR;
} st_gpt0_t;

typedef struct st_gpt01 {
	uint32  GTCNTLW;
	uint32  GTCCRALW;
	uint32  GTCCRBLW;
	uint32  GTCCRCLW;
	uint32  GTCCRDLW;
	uint32  GTCCRELW;
	uint32  GTCCRFLW;
	uint32  GTPRLW;
	uint32  GTPBRLW;
	uint32  GTPDBRLW;
	uint32  GTADTRALW;
	uint32  GTADTBRALW;
	uint32  GTADTDBRALW;
	uint32  GTADTRBLW;
	uint32  GTADTBRBLW;
	uint32  GTADTDBRBLW;
	uint32  GTDVULW;
	uint32  GTDVDLW;
	uint32  GTDBULW;
	uint32  GTDBDLW;
} st_gpt01_t;

typedef struct st_icu {
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 IR:1;
		} BIT;
	} IR[256];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 DTCE:1;
		} BIT;
	} DTCER[256];
	union {
		uint8 BYTE;
		struct {
			uint8 IEN7:1;
			uint8 IEN6:1;
			uint8 IEN5:1;
			uint8 IEN4:1;
			uint8 IEN3:1;
			uint8 IEN2:1;
			uint8 IEN1:1;
			uint8 IEN0:1;
		} BIT;
	} IER[32];
	char           wk0[192];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 SWINT:1;
		} BIT;
	} SWINTR;
	char           wk1[15];
	union {
		uint16 WORD;
		struct {
			uint16 FIEN:1;
			uint16 :7;
			uint16 FVCT:8;
		} BIT;
	} FIR;
	char           wk2[14];
	union {
		uint8 BYTE;
		struct {
			uint8 :4;
			uint8 IPR:4;
		} BIT;
	} IPR[256];
	char           wk3[256];
	union {
		uint8 BYTE;
		struct {
			uint8 :4;
			uint8 IRQMD:2;
			uint8 :2;
		} BIT;
	} IRQCR[8];
	char           wk4[8];
	union {
		uint8 BYTE;
		struct {
			uint8 FLTEN7:1;
			uint8 FLTEN6:1;
			uint8 FLTEN5:1;
			uint8 FLTEN4:1;
			uint8 FLTEN3:1;
			uint8 FLTEN2:1;
			uint8 FLTEN1:1;
			uint8 FLTEN0:1;
		} BIT;
	} IRQFLTE0;
	char           wk5[3];
	union {
		uint16 WORD;
		struct {
			uint16 FCLKSEL7:2;
			uint16 FCLKSEL6:2;
			uint16 FCLKSEL5:2;
			uint16 FCLKSEL4:2;
			uint16 FCLKSEL3:2;
			uint16 FCLKSEL2:2;
			uint16 FCLKSEL1:2;
			uint16 FCLKSEL0:2;
		} BIT;
	} IRQFLTC0;
	char           wk6[106];
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 LVD2ST:1;
			uint8 LVD1ST:1;
			uint8 IWDTST:1;
			uint8 :1;
			uint8 OSTST:1;
			uint8 NMIST:1;
		} BIT;
	} NMISR;
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 LVD2EN:1;
			uint8 LVD1EN:1;
			uint8 IWDTEN:1;
			uint8 :1;
			uint8 OSTEN:1;
			uint8 NMIEN:1;
		} BIT;
	} NMIER;
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 LVD2CLR:1;
			uint8 LVD1CLR:1;
			uint8 IWDTCLR:1;
			uint8 :1;
			uint8 OSTCLR:1;
			uint8 NMICLR:1;
		} BIT;
	} NMICLR;
	union {
		uint8 BYTE;
		struct {
			uint8 :4;
			uint8 NMIMD:1;
			uint8 :3;
		} BIT;
	} NMICR;
	char           wk7[12];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 NFLTEN:1;
		} BIT;
	} NMIFLTE;
	char           wk8[3];
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 NFCLKSEL:2;
		} BIT;
	} NMIFLTC;
} st_icu_t;

typedef struct st_iwdt {
	uint8  IWDTRR;
	char           wk0[1];
	union {
		uint16 WORD;
		struct {
			uint16 :2;
			uint16 RPSS:2;
			uint16 :2;
			uint16 RPES:2;
			uint16 CKS:4;
			uint16 :2;
			uint16 TOPS:2;
		} BIT;
	} IWDTCR;
	union {
		uint16 WORD;
		struct {
			uint16 REFEF:1;
			uint16 UNDFF:1;
			uint16 CNTVAL:14;
		} BIT;
	} IWDTSR;
	union {
		uint8 BYTE;
		struct {
			uint8 RSTIRQS:1;
			uint8 :7;
		} BIT;
	} IWDTRCR;
	char           wk1[1];
	union {
		uint8 BYTE;
		struct {
			uint8 SLCSTP:1;
			uint8 :7;
		} BIT;
	} IWDTCSTPR;
} st_iwdt_t;

typedef struct st_mpc {
	union {
		uint8 BYTE;
		struct {
			uint8 B0WI:1;
			uint8 PFSWE:1;
			uint8 :6;
		} BIT;
	} PWPR;
	char           wk0[32];
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} P00PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} P01PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} P02PFS;
	char           wk1[5];
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} P10PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} P11PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P12PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P13PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P14PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P15PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P16PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P17PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} P20PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} P21PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P22PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 :2;
			uint8 PSEL:5;
		} BIT;
	} P23PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 :2;
			uint8 PSEL:5;
		} BIT;
	} P24PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P25PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P26PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P27PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} P30PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} P31PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P32PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P33PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P34PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P35PFS;
	char           wk2[2];
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 :7;
		} BIT;
	} P40PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 :7;
		} BIT;
	} P41PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 :7;
		} BIT;
	} P42PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 :7;
		} BIT;
	} P43PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 :7;
		} BIT;
	} P44PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 :7;
		} BIT;
	} P45PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 :7;
		} BIT;
	} P46PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 :7;
		} BIT;
	} P47PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 :7;
		} BIT;
	} P50PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 :7;
		} BIT;
	} P51PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 ISEL:1;
			uint8 :6;
		} BIT;
	} P52PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 ISEL:1;
			uint8 :6;
		} BIT;
	} P53PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 ISEL:1;
			uint8 :6;
		} BIT;
	} P54PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 ISEL:1;
			uint8 :6;
		} BIT;
	} P55PFS;
	char           wk3[2];
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 ISEL:1;
			uint8 :6;
		} BIT;
	} P60PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 ISEL:1;
			uint8 :6;
		} BIT;
	} P61PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 ISEL:1;
			uint8 :6;
		} BIT;
	} P62PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 ISEL:1;
			uint8 :6;
		} BIT;
	} P63PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 :7;
		} BIT;
	} P64PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 :7;
		} BIT;
	} P65PFS;
	char           wk4[2];
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} P70PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P71PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P72PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P73PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P74PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P75PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P76PFS;
	char           wk5[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P80PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P81PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P82PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P83PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P84PFS;
	char           wk6[3];
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P90PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P91PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P92PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P93PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P94PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} P95PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} P96PFS;
	char           wk7[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PA0PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PA1PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PA2PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PA3PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PA4PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} PA5PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PA6PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PA7PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PB0PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PB1PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PB2PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PB3PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} PB4PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PB5PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} PB6PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PB7PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PC0PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PC1PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PC2PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PC3PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PC4PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PC5PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PC6PFS;
	char           wk8[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PD0PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PD1PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PD2PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PD3PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} PD4PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} PD5PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} PD6PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PD7PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PE0PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PE1PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 ASEL:1;
			uint8 :2;
			uint8 PSEL:5;
		} BIT;
	} PE2PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} PE3PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} PE4PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} PE5PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 ISEL:1;
			uint8 :1;
			uint8 PSEL:5;
		} BIT;
	} PE6PFS;
	char           wk9[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PF0PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PF1PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PF2PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PF3PFS;
	char           wk10[4];
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PG0PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PG1PFS;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PSEL:5;
		} BIT;
	} PG2PFS;
} st_mpc_t;

typedef struct st_mpu {
	union {
		uint32 LONG;
		struct {
			uint32 RSPN:28;
			uint32 :4;
		} BIT;
	} RSPAGE0;
	union {
		uint32 LONG;
		struct {
			uint32 REPN:28;
			uint32 UAC:3;
			uint32 V:1;
		} BIT;
	} REPAGE0;
	union {
		uint32 LONG;
		struct {
			uint32 RSPN:28;
			uint32 :4;
		} BIT;
	} RSPAGE1;
	union {
		uint32 LONG;
		struct {
			uint32 REPN:28;
			uint32 UAC:3;
			uint32 V:1;
		} BIT;
	} REPAGE1;
	union {
		uint32 LONG;
		struct {
			uint32 RSPN:28;
			uint32 :4;
		} BIT;
	} RSPAGE2;
	union {
		uint32 LONG;
		struct {
			uint32 REPN:28;
			uint32 UAC:3;
			uint32 V:1;
		} BIT;
	} REPAGE2;
	union {
		uint32 LONG;
		struct {
			uint32 RSPN:28;
			uint32 :4;
		} BIT;
	} RSPAGE3;
	union {
		uint32 LONG;
		struct {
			uint32 REPN:28;
			uint32 UAC:3;
			uint32 V:1;
		} BIT;
	} REPAGE3;
	union {
		uint32 LONG;
		struct {
			uint32 RSPN:28;
			uint32 :4;
		} BIT;
	} RSPAGE4;
	union {
		uint32 LONG;
		struct {
			uint32 REPN:28;
			uint32 UAC:3;
			uint32 V:1;
		} BIT;
	} REPAGE4;
	union {
		uint32 LONG;
		struct {
			uint32 RSPN:28;
			uint32 :4;
		} BIT;
	} RSPAGE5;
	union {
		uint32 LONG;
		struct {
			uint32 REPN:28;
			uint32 UAC:3;
			uint32 V:1;
		} BIT;
	} REPAGE5;
	union {
		uint32 LONG;
		struct {
			uint32 RSPN:28;
			uint32 :4;
		} BIT;
	} RSPAGE6;
	union {
		uint32 LONG;
		struct {
			uint32 REPN:28;
			uint32 UAC:3;
			uint32 V:1;
		} BIT;
	} REPAGE6;
	union {
		uint32 LONG;
		struct {
			uint32 RSPN:28;
			uint32 :4;
		} BIT;
	} RSPAGE7;
	union {
		uint32 LONG;
		struct {
			uint32 REPN:28;
			uint32 UAC:3;
			uint32 V:1;
		} BIT;
	} REPAGE7;
	char           wk0[192];
	union {
		uint32 LONG;
		struct {
			uint32 :31;
			uint32 MPEN:1;
		} BIT;
	} MPEN;
	union {
		uint32 LONG;
		struct {
			uint32 :28;
			uint32 UBAC:3;
			uint32 :1;
		} BIT;
	} MPBAC;
	union {
		uint32 LONG;
		struct {
			uint32 :31;
			uint32 CLR:1;
		} BIT;
	} MPECLR;
	union {
		uint32 LONG;
		struct {
			uint32 :29;
			uint32 DRW:1;
			uint32 DMPER:1;
			uint32 IMPER:1;
		} BIT;
	} MPESTS;
	char           wk1[4];
	union {
		uint32 LONG;
		struct {
			uint32 DEA:32;
		} BIT;
	} MPDEA;
	char           wk2[8];
	union {
		uint32 LONG;
		struct {
			uint32 SA:32;
		} BIT;
	} MPSA;
	union {
		uint16 WORD;
		struct {
			uint16 :15;
			uint16 S:1;
		} BIT;
	} MPOPS;
	union {
		uint16 WORD;
		struct {
			uint16 :15;
			uint16 INV:1;
		} BIT;
	} MPOPI;
	union {
		uint32 LONG;
		struct {
			uint32 :8;
			uint32 HITI:8;
			uint32 :12;
			uint32 UHACI:3;
			uint32 :1;
		} BIT;
	} MHITI;
	union {
		uint32 LONG;
		struct {
			uint32 :8;
			uint32 HITD:8;
			uint32 :12;
			uint32 UHACD:3;
			uint32 :1;
		} BIT;
	} MHITD;
} st_mpu_t;

typedef struct st_mtu {
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 OE4D:1;
			uint8 OE4C:1;
			uint8 OE3D:1;
			uint8 OE4B:1;
			uint8 OE4A:1;
			uint8 OE3B:1;
		} BIT;
	} TOERA;
	char           wk0[2];
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 BDC:1;
			uint8 N:1;
			uint8 P:1;
			uint8 FB:1;
			uint8 WF:1;
			uint8 VF:1;
			uint8 UF:1;
		} BIT;
	} TGCRA;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 PSYE:1;
			uint8 :2;
			uint8 TOCL:1;
			uint8 TOCS:1;
			uint8 OLSN:1;
			uint8 OLSP:1;
		} BIT;
	} TOCR1A;
	union {
		uint8 BYTE;
		struct {
			uint8 BF:2;
			uint8 OLS3N:1;
			uint8 OLS3P:1;
			uint8 OLS2N:1;
			uint8 OLS2P:1;
			uint8 OLS1N:1;
			uint8 OLS1P:1;
		} BIT;
	} TOCR2A;
	char           wk1[4];
	uint16 TCDRA;
	uint16 TDDRA;
	char           wk2[8];
	uint16 TCNTSA;
	uint16 TCBRA;
	char           wk3[12];
	union {
		uint8 BYTE;
		struct {
			uint8 T3AEN:1;
			uint8 T3ACOR:3;
			uint8 T4VEN:1;
			uint8 T4VCOR:3;
		} BIT;
	} TITCR1A;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 T3ACNT:3;
			uint8 :1;
			uint8 T4VCNT:3;
		} BIT;
	} TITCNT1A;
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 BTE:2;
		} BIT;
	} TBTERA;
	char           wk4[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 TDER:1;
		} BIT;
	} TDERA;
	char           wk5[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 OLS3N:1;
			uint8 OLS3P:1;
			uint8 OLS2N:1;
			uint8 OLS2P:1;
			uint8 OLS1N:1;
			uint8 OLS1P:1;
		} BIT;
	} TOLBRA;
	char           wk6[3];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 TITM:1;
		} BIT;
	} TITMRA;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 TRG4COR:3;
		} BIT;
	} TITCR2A;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 TRG4CNT:3;
		} BIT;
	} TITCNT2A;
	char           wk7[35];
	union {
		uint8 BYTE;
		struct {
			uint8 CCE:1;
			uint8 :6;
			uint8 WRE:1;
		} BIT;
	} TWCRA;
	char           wk8[15];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 DRS:1;
		} BIT;
	} TMDR2A;
	char           wk9[15];
	union {
		uint8 BYTE;
		struct {
			uint8 CST4:1;
			uint8 CST3:1;
			uint8 :1;
			uint8 CST9:1;
			uint8 :1;
			uint8 CST2:1;
			uint8 CST1:1;
			uint8 CST0:1;
		} BIT;
	} TSTRA;
	union {
		uint8 BYTE;
		struct {
			uint8 SYNC4:1;
			uint8 SYNC3:1;
			uint8 :2;
			uint8 SYNC9:1;
			uint8 SYNC2:1;
			uint8 SYNC1:1;
			uint8 SYNC0:1;
		} BIT;
	} TSYRA;
	union {
		uint8 BYTE;
		struct {
			uint8 SCH0:1;
			uint8 SCH1:1;
			uint8 SCH2:1;
			uint8 SCH3:1;
			uint8 SCH4:1;
			uint8 SCH9:1;
			uint8 SCH6:1;
			uint8 SCH7:1;
		} BIT;
	} TCSYSTR;
	char           wk10[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 RWE:1;
		} BIT;
	} TRWERA;
	char           wk11[1925];
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 OE7D:1;
			uint8 OE7C:1;
			uint8 OE6D:1;
			uint8 OE7B:1;
			uint8 OE7A:1;
			uint8 OE6B:1;
		} BIT;
	} TOERB;
	char           wk12[2];
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 BDC:1;
			uint8 N:1;
			uint8 P:1;
			uint8 FB:1;
			uint8 WF:1;
			uint8 VF:1;
			uint8 UF:1;
		} BIT;
	} TGCRB;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 PSYE:1;
			uint8 :2;
			uint8 TOCL:1;
			uint8 TOCS:1;
			uint8 OLSN:1;
			uint8 OLSP:1;
		} BIT;
	} TOCR1B;
	union {
		uint8 BYTE;
		struct {
			uint8 BF:2;
			uint8 OLS3N:1;
			uint8 OLS3P:1;
			uint8 OLS2N:1;
			uint8 OLS2P:1;
			uint8 OLS1N:1;
			uint8 OLS1P:1;
		} BIT;
	} TOCR2B;
	char           wk13[4];
	uint16 TCDRB;
	uint16 TDDRB;
	char           wk14[8];
	uint16 TCNTSB;
	uint16 TCBRB;
	char           wk15[12];
	union {
		uint8 BYTE;
		struct {
			uint8 T6AEN:1;
			uint8 T6ACOR:3;
			uint8 T7VEN:1;
			uint8 T7VCOR:3;
		} BIT;
	} TITCR1B;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 T6ACNT:3;
			uint8 :1;
			uint8 T7VCNT:3;
		} BIT;
	} TITCNT1B;
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 BTE:2;
		} BIT;
	} TBTERB;
	char           wk16[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 TDER:1;
		} BIT;
	} TDERB;
	char           wk17[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 OLS3N:1;
			uint8 OLS3P:1;
			uint8 OLS2N:1;
			uint8 OLS2P:1;
			uint8 OLS1N:1;
			uint8 OLS1P:1;
		} BIT;
	} TOLBRB;
	char           wk18[3];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 TITM:1;
		} BIT;
	} TITMRB;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 TRG7COR:3;
		} BIT;
	} TITCR2B;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 TRG7CNT:3;
		} BIT;
	} TITCNT2B;
	char           wk19[35];
	union {
		uint8 BYTE;
		struct {
			uint8 CCE:1;
			uint8 :5;
			uint8 SCC:1;
			uint8 WRE:1;
		} BIT;
	} TWCRB;
	char           wk20[15];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 DRS:1;
		} BIT;
	} TMDR2B;
	char           wk21[15];
	union {
		uint8 BYTE;
		struct {
			uint8 CST7:1;
			uint8 CST6:1;
			uint8 :6;
		} BIT;
	} TSTRB;
	union {
		uint8 BYTE;
		struct {
			uint8 SYNC7:1;
			uint8 SYNC6:1;
			uint8 :6;
		} BIT;
	} TSYRB;
	char           wk22[2];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 RWE:1;
		} BIT;
	} TRWERB;
	char           wk23[683];
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 TADSTRS0:5;
		} BIT;
	} TADSTRGR0;
	char           wk24[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 TADSTRS1:5;
		} BIT;
	} TADSTRGR1;
} st_mtu_t;

typedef struct st_mtu0 {
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 NFCS:2;
			uint8 NFDEN:1;
			uint8 NFCEN:1;
			uint8 NFBEN:1;
			uint8 NFAEN:1;
		} BIT;
	} NFCR0;
	char           wk0[8];
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 NFCS:2;
			uint8 NFDEN:1;
			uint8 NFCEN:1;
			uint8 NFBEN:1;
			uint8 NFAEN:1;
		} BIT;
	} NFCRC;
	char           wk1[102];
	union {
		uint8 BYTE;
		struct {
			uint8 CCLR:3;
			uint8 CKEG:2;
			uint8 TPSC:3;
		} BIT;
	} TCR;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 BFE:1;
			uint8 BFB:1;
			uint8 BFA:1;
			uint8 MD:4;
		} BIT;
	} TMDR1;
	uint8 TIOR[2];
	union {
		uint8 BYTE;
		struct {
			uint8 TTGE:1;
			uint8 :2;
			uint8 TCIEV:1;
			uint8 TGIED:1;
			uint8 TGIEC:1;
			uint8 TGIEB:1;
			uint8 TGIEA:1;
		} BIT;
	} TIER;
	char           wk2[1];
	uint16 TCNT;
	uint16 TGRA;
	uint16 TGRB;
	uint16 TGRC;
	uint16 TGRD;
	char           wk3[16];
	uint16 TGRE;
	uint16 TGRF;
	union {
		uint8 BYTE;
		struct {
			uint8 TTGE2:1;
			uint8 :5;
			uint8 TGIEF:1;
			uint8 TGIEE:1;
		} BIT;
	} TIER2;
	char           wk4[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 TTSE:1;
			uint8 TTSB:1;
			uint8 TTSA:1;
		} BIT;
	} TBTM;
	char           wk5[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 TPSC2:3;
		} BIT;
	} TCR2;
} st_mtu0_t;

typedef struct st_mtu1 {
	char           wk0[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 NFCS:2;
			uint8 :2;
			uint8 NFBEN:1;
			uint8 NFAEN:1;
		} BIT;
	} NFCR1;
	char           wk1[238];
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 CCLR:2;
			uint8 CKEG:2;
			uint8 TPSC:3;
		} BIT;
	} TCR;
	union {
		uint8 BYTE;
		struct {
			uint8 :4;
			uint8 MD:4;
		} BIT;
	} TMDR1;
	uint8 TIOR[2];
	union {
		uint8 BYTE;
		struct {
			uint8 TTGE:1;
			uint8 :1;
			uint8 TCIEU:1;
			uint8 TCIEV:1;
			uint8 :2;
			uint8 TGIEB:1;
			uint8 TGIEA:1;
		} BIT;
	} TIER;
	union {
		uint8 BYTE;
		struct {
			uint8 TCFD:1;
			uint8 :7;
		} BIT;
	} TSR;
	uint16 TCNT;
	uint16 TGRA;
	uint16 TGRB;
	char           wk3[4];
	union {
		uint8 BYTE;
		struct {
			uint8 :4;
			uint8 I2BE:1;
			uint8 I2AE:1;
			uint8 I1BE:1;
			uint8 I1AE:1;
		} BIT;
	} TICCR;
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 PHCKSEL:1;
			uint8 LWA:1;
		} BIT;
	} TMDR3;
	char           wk4[2];
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PCB:2;
			uint8 TPSC2:3;
		} BIT;
	} TCR2;
	char           wk5[11];
	uint32  TCNTLW;
	uint32  TGRALW;
	uint32  TGRBLW;
} st_mtu1_t;

typedef struct st_mtu2 {
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 NFCS:2;
			uint8 :2;
			uint8 NFBEN:1;
			uint8 NFAEN:1;
		} BIT;
	} NFCR2;
	char           wk0[365];
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 CCLR:2;
			uint8 CKEG:2;
			uint8 TPSC:3;
		} BIT;
	} TCR;
	union {
		uint8 BYTE;
		struct {
			uint8 :4;
			uint8 MD:4;
		} BIT;
	} TMDR1;
	uint8 TIOR[2];
	union {
		uint8 BYTE;
		struct {
			uint8 TTGE:1;
			uint8 :1;
			uint8 TCIEU:1;
			uint8 TCIEV:1;
			uint8 :2;
			uint8 TGIEB:1;
			uint8 TGIEA:1;
		} BIT;
	} TIER;
	union {
		uint8 BYTE;
		struct {
			uint8 TCFD:1;
			uint8 :7;
		} BIT;
	} TSR;
	uint16 TCNT;
	uint16 TGRA;
	uint16 TGRB;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 PCB:2;
			uint8 TPSC2:3;
		} BIT;
	} TCR2;
} st_mtu2_t;

typedef struct st_mtu3 {
	union {
		uint8 BYTE;
		struct {
			uint8 CCLR:3;
			uint8 CKEG:2;
			uint8 TPSC:3;
		} BIT;
	} TCR;
	char           wk0[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 BFB:1;
			uint8 BFA:1;
			uint8 MD:4;
		} BIT;
	} TMDR1;
	char           wk1[1];
	uint8 TIOR[2];
	char           wk2[2];
	union {
		uint8 BYTE;
		struct {
			uint8 TTGE:1;
			uint8 :2;
			uint8 TCIEV:1;
			uint8 TGIED:1;
			uint8 TGIEC:1;
			uint8 TGIEB:1;
			uint8 TGIEA:1;
		} BIT;
	} TIER;
	char           wk3[7];
	uint16 TCNT;
	char           wk4[6];
	uint16 TGRA;
	uint16 TGRB;
	char           wk5[8];
	uint16 TGRC;
	uint16 TGRD;
	char           wk6[4];
	union {
		uint8 BYTE;
		struct {
			uint8 TCFD:1;
			uint8 :7;
		} BIT;
	} TSR;
	char           wk7[11];
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 TTSB:1;
			uint8 TTSA:1;
		} BIT;
	} TBTM;
	char           wk8[19];
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 TPSC2:3;
		} BIT;
	} TCR2;
	char           wk9[37];
	uint16 TGRE;
	char           wk10[31];
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 NFCS:2;
			uint8 NFDEN:1;
			uint8 NFCEN:1;
			uint8 NFBEN:1;
			uint8 NFAEN:1;
		} BIT;
	} NFCR3;
} st_mtu3_t;

typedef struct st_mtu4 {
	char           wk0[1];
	union {
		uint8 BYTE;
		struct {
			uint8 CCLR:3;
			uint8 CKEG:2;
			uint8 TPSC:3;
		} BIT;
	} TCR;
	char           wk1[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 BFB:1;
			uint8 BFA:1;
			uint8 MD:4;
		} BIT;
	} TMDR1;
	char           wk2[2];
	uint8 TIOR[2];
	char           wk3[1];
	union {
		uint8 BYTE;
		struct {
			uint8 TTGE:1;
			uint8 TTGE2:1;
			uint8 :1;
			uint8 TCIEV:1;
			uint8 TGIED:1;
			uint8 TGIEC:1;
			uint8 TGIEB:1;
			uint8 TGIEA:1;
		} BIT;
	} TIER;
	char           wk4[8];
	uint16 TCNT;
	char           wk5[8];
	uint16 TGRA;
	uint16 TGRB;
	char           wk6[8];
	uint16 TGRC;
	uint16 TGRD;
	char           wk7[1];
	union {
		uint8 BYTE;
		struct {
			uint8 TCFD:1;
			uint8 :7;
		} BIT;
	} TSR;
	char           wk8[11];
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 TTSB:1;
			uint8 TTSA:1;
		} BIT;
	} TBTM;
	char           wk9[6];
	union {
		uint16 WORD;
		struct {
			uint16 BF:2;
			uint16 :6;
			uint16 UT4AE:1;
			uint16 DT4AE:1;
			uint16 UT4BE:1;
			uint16 DT4BE:1;
			uint16 ITA3AE:1;
			uint16 ITA4VE:1;
			uint16 ITB3AE:1;
			uint16 ITB4VE:1;
		} BIT;
	} TADCR;
	char           wk10[2];
	uint16 TADCORA;
	uint16 TADCORB;
	uint16 TADCOBRA;
	uint16 TADCOBRB;
	char           wk11[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 TPSC2:3;
		} BIT;
	} TCR2;
	char           wk12[38];
	uint16 TGRE;
	uint16 TGRF;
	char           wk13[28];
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 NFCS:2;
			uint8 NFDEN:1;
			uint8 NFCEN:1;
			uint8 NFBEN:1;
			uint8 NFAEN:1;
		} BIT;
	} NFCR4;
} st_mtu4_t;

typedef struct st_mtu5 {
	char           wk0[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 NFCS:2;
			uint8 :1;
			uint8 NFWEN:1;
			uint8 NFVEN:1;
			uint8 NFUEN:1;
		} BIT;
	} NFCR5;
	char           wk1[490];
	uint16 TCNTU;
	uint16 TGRU;
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 TPSC:2;
		} BIT;
	} TCRU;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 CKEG:2;
			uint8 TPSC2:3;
		} BIT;
	} TCR2U;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 IOC:5;
		} BIT;
	} TIORU;
	char           wk2[9];
	uint16 TCNTV;
	uint16 TGRV;
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 TPSC:2;
		} BIT;
	} TCRV;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 CKEG:2;
			uint8 TPSC2:3;
		} BIT;
	} TCR2V;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 IOC:5;
		} BIT;
	} TIORV;
	char           wk3[9];
	uint16 TCNTW;
	uint16 TGRW;
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 TPSC:2;
		} BIT;
	} TCRW;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 CKEG:2;
			uint8 TPSC2:3;
		} BIT;
	} TCR2W;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 IOC:5;
		} BIT;
	} TIORW;
	char           wk4[11];
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 TGIE5U:1;
			uint8 TGIE5V:1;
			uint8 TGIE5W:1;
		} BIT;
	} TIER;
	char           wk5[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 CSTU5:1;
			uint8 CSTV5:1;
			uint8 CSTW5:1;
		} BIT;
	} TSTR;
	char           wk6[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 CMPCLR5U:1;
			uint8 CMPCLR5V:1;
			uint8 CMPCLR5W:1;
		} BIT;
	} TCNTCMPCLR;
} st_mtu5_t;

typedef struct st_mtu6 {
	union {
		uint8 BYTE;
		struct {
			uint8 CCLR:3;
			uint8 CKEG:2;
			uint8 TPSC:3;
		} BIT;
	} TCR;
	char           wk0[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 BFB:1;
			uint8 BFA:1;
			uint8 MD:4;
		} BIT;
	} TMDR1;
	char           wk1[1];
	uint8 TIOR[2];
	char           wk2[2];
	union {
		uint8 BYTE;
		struct {
			uint8 TTGE:1;
			uint8 :2;
			uint8 TCIEV:1;
			uint8 TGIED:1;
			uint8 TGIEC:1;
			uint8 TGIEB:1;
			uint8 TGIEA:1;
		} BIT;
	} TIER;
	char           wk3[7];
	uint16 TCNT;
	char           wk4[6];
	uint16 TGRA;
	uint16 TGRB;
	char           wk5[8];
	uint16 TGRC;
	uint16 TGRD;
	char           wk6[4];
	union {
		uint8 BYTE;
		struct {
			uint8 TCFD:1;
			uint8 :7;
		} BIT;
	} TSR;
	char           wk7[11];
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 TTSB:1;
			uint8 TTSA:1;
		} BIT;
	} TBTM;
	char           wk8[19];
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 TPSC2:3;
		} BIT;
	} TCR2;
	char           wk9[3];
	union {
		uint8 BYTE;
		struct {
			uint8 CE0A:1;
			uint8 CE0B:1;
			uint8 CE0C:1;
			uint8 CE0D:1;
			uint8 CE1A:1;
			uint8 CE1B:1;
			uint8 CE2A:1;
			uint8 CE2B:1;
		} BIT;
	} TSYCR;
	char           wk10[33];
	uint16 TGRE;
	char           wk11[31];
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 NFCS:2;
			uint8 NFDEN:1;
			uint8 NFCEN:1;
			uint8 NFBEN:1;
			uint8 NFAEN:1;
		} BIT;
	} NFCR6;
} st_mtu6_t;

typedef struct st_mtu7 {
	char           wk0[1];
	union {
		uint8 BYTE;
		struct {
			uint8 CCLR:3;
			uint8 CKEG:2;
			uint8 TPSC:3;
		} BIT;
	} TCR;
	char           wk1[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 BFB:1;
			uint8 BFA:1;
			uint8 MD:4;
		} BIT;
	} TMDR1;
	char           wk2[2];
	uint8 TIOR[2];
	char           wk3[1];
	union {
		uint8 BYTE;
		struct {
			uint8 TTGE:1;
			uint8 TTGE2:1;
			uint8 :1;
			uint8 TCIEV:1;
			uint8 TGIED:1;
			uint8 TGIEC:1;
			uint8 TGIEB:1;
			uint8 TGIEA:1;
		} BIT;
	} TIER;
	char           wk4[8];
	uint16 TCNT;
	char           wk5[8];
	uint16 TGRA;
	uint16 TGRB;
	char           wk6[8];
	uint16 TGRC;
	uint16 TGRD;
	char           wk7[1];
	union {
		uint8 BYTE;
		struct {
			uint8 TCFD:1;
			uint8 :7;
		} BIT;
	} TSR;
	char           wk8[11];
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 TTSB:1;
			uint8 TTSA:1;
		} BIT;
	} TBTM;
	char           wk9[6];
	union {
		uint16 WORD;
		struct {
			uint16 BF:2;
			uint16 :6;
			uint16 UT7AE:1;
			uint16 DT7AE:1;
			uint16 UT7BE:1;
			uint16 DT7BE:1;
			uint16 ITA6AE:1;
			uint16 ITA7VE:1;
			uint16 ITB6AE:1;
			uint16 ITB7VE:1;
		} BIT;
	} TADCR;
	char           wk10[2];
	uint16 TADCORA;
	uint16 TADCORB;
	uint16 TADCOBRA;
	uint16 TADCOBRB;
	char           wk11[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 TPSC2:3;
		} BIT;
	} TCR2;
	char           wk12[38];
	uint16 TGRE;
	uint16 TGRF;
	char           wk13[28];
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 NFCS:2;
			uint8 NFDEN:1;
			uint8 NFCEN:1;
			uint8 NFBEN:1;
			uint8 NFAEN:1;
		} BIT;
	} NFCR7;
} st_mtu7_t;

typedef struct st_mtu9 {
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 NFCS:2;
			uint8 NFDEN:1;
			uint8 NFCEN:1;
			uint8 NFBEN:1;
			uint8 NFAEN:1;
		} BIT;
	} NFCR9;
	char           wk0[745];
	union {
		uint8 BYTE;
		struct {
			uint8 CCLR:3;
			uint8 CKEG:2;
			uint8 TPSC:3;
		} BIT;
	} TCR;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 BFE:1;
			uint8 BFB:1;
			uint8 BFA:1;
			uint8 MD:4;
		} BIT;
	} TMDR1;
	uint8 TIOR[2];
	union {
		uint8 BYTE;
		struct {
			uint8 TTGE:1;
			uint8 :2;
			uint8 TCIEV:1;
			uint8 TGIED:1;
			uint8 TGIEC:1;
			uint8 TGIEB:1;
			uint8 TGIEA:1;
		} BIT;
	} TIER;
	char           wk1[1];
	uint16 TCNT;
	uint16 TGRA;
	uint16 TGRB;
	uint16 TGRC;
	uint16 TGRD;
	char           wk2[16];
	uint16 TGRE;
	uint16 TGRF;
	union {
		uint8 BYTE;
		struct {
			uint8 TTGE2:1;
			uint8 :5;
			uint8 TGIEF:1;
			uint8 TGIEE:1;
		} BIT;
	} TIER2;
	char           wk3[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 TTSE:1;
			uint8 TTSB:1;
			uint8 TTSA:1;
		} BIT;
	} TBTM;
	char           wk4[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 TPSC2:3;
		} BIT;
	} TCR2;
} st_mtu9_t;

typedef struct st_poe {
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :3;
			uint8 POE0F:1;
			uint8 :3;
			uint8 PIE1:1;
			uint8 :6;
			uint8 POE0M:2;
		} BIT;
	} ICSR1;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 OSF1:1;
			uint8 :5;
			uint8 OCE1:1;
			uint8 OIE1:1;
			uint8 :8;
		} BIT;
	} OCSR1;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :3;
			uint8 POE4F:1;
			uint8 :3;
			uint8 PIE2:1;
			uint8 :6;
			uint8 POE4M:2;
		} BIT;
	} ICSR2;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 OSF2:1;
			uint8 :5;
			uint8 OCE2:1;
			uint8 OIE2:1;
			uint8 :8;
		} BIT;
	} OCSR2;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :3;
			uint8 POE8F:1;
			uint8 :2;
			uint8 POE8E:1;
			uint8 PIE3:1;
			uint8 :6;
			uint8 POE8M:2;
		} BIT;
	} ICSR3;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 MTUCH9HIZ:1;
			uint8 :1;
			uint8 GPT03HIZ:1;
			uint8 GPT02HIZ:1;
			uint8 MTUCH0HIZ:1;
			uint8 MTUCH67HIZ:1;
			uint8 MTUCH34HIZ:1;
		} BIT;
	} SPOER;
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 MTU0B1ZE:1;
			uint8 MTU0A1ZE:1;
			uint8 MTU0DZE:1;
			uint8 MTU0CZE:1;
			uint8 MTU0BZE:1;
			uint8 MTU0AZE:1;
		} BIT;
	} POECR1;
	union {
		uint16 WORD;
		struct {
			uint16 :5;
			uint16 MTU3BDZE:1;
			uint16 MTU4ACZE:1;
			uint16 MTU4BDZE:1;
			uint16 :5;
			uint16 MTU6BDZE:1;
			uint16 MTU7ACZE:1;
			uint16 MTU7BDZE:1;
		} BIT;
	} POECR2;
	union {
		uint16 WORD;
		struct {
			uint16 GPT3B1ZE:1;
			uint16 GPT3A1ZE:1;
			uint16 GPT2B1ZE:1;
			uint16 GPT2A1ZE:1;
			uint16 GPT1B1ZE:1;
			uint16 GPT1A1ZE:1;
			uint16 GPT0B1ZE:1;
			uint16 GPT0A1ZE:1;
			uint16 :2;
			uint16 GPT2BZE:1;
			uint16 GPT2AZE:1;
			uint16 GPT1BZE:1;
			uint16 GPT1AZE:1;
			uint16 GPT0BZE:1;
			uint16 GPT0AZE:1;
		} BIT;
	} POECR3;
	union {
		uint16 WORD;
		struct {
			uint16 :1;
			uint16 IC6ADDMT67ZE:1;
			uint16 IC5ADDMT67ZE:1;
			uint16 IC4ADDMT67ZE:1;
			uint16 IC3ADDMT67ZE:1;
			uint16 :1;
			uint16 IC1ADDMT67ZE:1;
			uint16 CMADDMT67ZE:1;
			uint16 :1;
			uint16 IC6ADDMT34ZE:1;
			uint16 IC5ADDMT34ZE:1;
			uint16 IC4ADDMT34ZE:1;
			uint16 IC3ADDMT34ZE:1;
			uint16 IC2ADDMT34ZE:1;
			uint16 :1;
			uint16 CMADDMT34ZE:1;
		} BIT;
	} POECR4;
	union {
		uint16 WORD;
		struct {
			uint16 :9;
			uint16 IC6ADDMT0ZE:1;
			uint16 IC5ADDMT0ZE:1;
			uint16 IC4ADDMT0ZE:1;
			uint16 :1;
			uint16 IC2ADDMT0ZE:1;
			uint16 IC1ADDMT0ZE:1;
			uint16 CMADDMT0ZE:1;
		} BIT;
	} POECR5;
	union {
		uint16 WORD;
		struct {
			uint16 :1;
			uint16 IC6ADDGPT03ZE:1;
			uint16 :1;
			uint16 IC4ADDGPT03ZE:1;
			uint16 IC3ADDGPT03ZE:1;
			uint16 IC2ADDGPT03ZE:1;
			uint16 IC1ADDGPT03ZE:1;
			uint16 CMADDGPT03ZE:1;
			uint16 :1;
			uint16 IC6ADDGPT02ZE:1;
			uint16 IC5ADDGPT02ZE:1;
			uint16 :1;
			uint16 IC3ADDGPT02ZE:1;
			uint16 IC2ADDGPT02ZE:1;
			uint16 IC1ADDGPT02ZE:1;
			uint16 CMADDGPT02ZE:1;
		} BIT;
	} POECR6;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :3;
			uint8 POE10F:1;
			uint8 :2;
			uint8 POE10E:1;
			uint8 PIE4:1;
			uint8 :6;
			uint8 POE10M:2;
		} BIT;
	} ICSR4;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :3;
			uint8 POE11F:1;
			uint8 :2;
			uint8 POE11E:1;
			uint8 PIE5:1;
			uint8 :6;
			uint8 POE11M:2;
		} BIT;
	} ICSR5;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :8;
			uint8 OLSEN:1;
			uint8 :1;
			uint8 OLSG2B:1;
			uint8 OLSG2A:1;
			uint8 OLSG1B:1;
			uint8 OLSG1A:1;
			uint8 OLSG0B:1;
			uint8 OLSG0A:1;
		} BIT;
	} ALR1;
	union {
		uint16 WORD;
		struct {
			uint16 :3;
			uint16 OSTSTF:1;
			uint16 :2;
			uint16 OSTSTE:1;
			uint16 :9;
		} BIT;
	} ICSR6;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :8;
			uint8 OLSEN:1;
			uint8 :1;
			uint8 OLSG6B:1;
			uint8 OLSG6A:1;
			uint8 OLSG5B:1;
			uint8 OLSG5A:1;
			uint8 OLSG4B:1;
			uint8 OLSG4A:1;
		} BIT;
	} ALR2;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :3;
			uint8 POE12F:1;
			uint8 :2;
			uint8 POE12E:1;
			uint8 PIE7:1;
			uint8 :6;
			uint8 POE12M:2;
		} BIT;
	} ICSR7;
	union {
		uint16 WORD;
		struct {
			uint16 :5;
			uint16 MTU9C2ZE:1;
			uint16 :1;
			uint16 MTU9A2ZE:1;
			uint16 MTU9D1ZE:1;
			uint16 MTU9C1ZE:1;
			uint16 MTU9B1ZE:1;
			uint16 MTU9A1ZE:1;
			uint16 MTU9DZE:1;
			uint16 MTU9CZE:1;
			uint16 MTU9BZE:1;
			uint16 MTU9AZE:1;
		} BIT;
	} POECR7;
	union {
		uint16 WORD;
		struct {
			uint16 :10;
			uint16 IC5ADDMT9ZE:1;
			uint16 IC4ADDMT9ZE:1;
			uint16 IC3ADDMT9ZE:1;
			uint16 IC2ADDMT9ZE:1;
			uint16 IC1ADDMT9ZE:1;
			uint16 CMADDMT9ZE:1;
		} BIT;
	} POECR8;
	union {
		uint16 WORD;
		struct {
			uint16 :12;
			uint16 C3FLAG:1;
			uint16 C2FLAG:1;
			uint16 C1FLAG:1;
			uint16 C0FLAG:1;
		} BIT;
	} POECMPFR;
	union {
		uint16 WORD;
		struct {
			uint16 :12;
			uint16 POEREQ3:1;
			uint16 POEREQ2:1;
			uint16 POEREQ1:1;
			uint16 POEREQ0:1;
		} BIT;
	} POECMPSEL;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 OSF3:1;
			uint8 :5;
			uint8 OCE3:1;
			uint8 OIE3:1;
			uint8 :8;
		} BIT;
	} OCSR3;
	union {
		uint16 WORD;
		struct {
			uint8 H;
			uint8 L;
		} BYTE;
		struct {
			uint8 :8;
			uint8 OLSEN:1;
			uint8 :1;
			uint8 OLSG2B:1;
			uint8 OLSG2A:1;
			uint8 OLSG1B:1;
			uint8 OLSG1A:1;
			uint8 OLSG0B:1;
			uint8 OLSG0A:1;
		} BIT;
	} ALR3;
	char           wk0[2];
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 MTU0B1ME:1;
			uint8 MTU0A1ME:1;
			uint8 MTU0DME:1;
			uint8 MTU0CME:1;
			uint8 MTU0BME:1;
			uint8 MTU0AME:1;
		} BIT;
	} PMMCR0;
	char           wk1[1];
	union {
		uint16 WORD;
		struct {
			uint16 :2;
			uint16 MTU3DME:1;
			uint16 MTU4CME:1;
			uint16 MTU4DME:1;
			uint16 MTU3BME:1;
			uint16 MTU4AME:1;
			uint16 MTU4BME:1;
			uint16 :2;
			uint16 MTU6DME:1;
			uint16 MTU7CME:1;
			uint16 MTU7DME:1;
			uint16 MTU6BME:1;
			uint16 MTU7AME:1;
			uint16 MTU7BME:1;
		} BIT;
	} PMMCR1;
	union {
		uint16 WORD;
		struct {
			uint16 GPT3B1ME:1;
			uint16 GPT3A1ME:1;
			uint16 GPT2B1ME:1;
			uint16 GPT2A1ME:1;
			uint16 GPT1B1ME:1;
			uint16 GPT1A1ME:1;
			uint16 GPT0B1ME:1;
			uint16 GPT0A1ME:1;
			uint16 :2;
			uint16 GPT2BME:1;
			uint16 GPT2AME:1;
			uint16 GPT1BME:1;
			uint16 GPT1AME:1;
			uint16 GPT0BME:1;
			uint16 GPT0AME:1;
		} BIT;
	} PMMCR2;
	union {
		uint16 WORD;
		struct {
			uint16 :5;
			uint16 MTU9C2ME:1;
			uint16 :1;
			uint16 MTU9A2ME:1;
			uint16 MTU9D1ME:1;
			uint16 MTU9C1ME:1;
			uint16 MTU9B1ME:1;
			uint16 MTU9A1ME:1;
			uint16 MTU9DME:1;
			uint16 MTU9CME:1;
			uint16 MTU9BME:1;
			uint16 MTU9AME:1;
		} BIT;
	} PMMCR3;
	union {
		uint8 BYTE;
		struct {
			uint8 :4;
			uint8 POEREQ3:1;
			uint8 POEREQ2:1;
			uint8 POEREQ1:1;
			uint8 POEREQ0:1;
		} BIT;
	} POECMPEX0;
	union {
		uint8 BYTE;
		struct {
			uint8 :4;
			uint8 POEREQ3:1;
			uint8 POEREQ2:1;
			uint8 POEREQ1:1;
			uint8 POEREQ0:1;
		} BIT;
	} POECMPEX1;
	union {
		uint8 BYTE;
		struct {
			uint8 :4;
			uint8 POEREQ3:1;
			uint8 POEREQ2:1;
			uint8 POEREQ1:1;
			uint8 POEREQ0:1;
		} BIT;
	} POECMPEX2;
	union {
		uint8 BYTE;
		struct {
			uint8 :4;
			uint8 POEREQ3:1;
			uint8 POEREQ2:1;
			uint8 POEREQ1:1;
			uint8 POEREQ0:1;
		} BIT;
	} POECMPEX3;
	union {
		uint8 BYTE;
		struct {
			uint8 :4;
			uint8 POEREQ3:1;
			uint8 POEREQ2:1;
			uint8 POEREQ1:1;
			uint8 POEREQ0:1;
		} BIT;
	} POECMPEX4;
	union {
		uint8 BYTE;
		struct {
			uint8 :4;
			uint8 POEREQ3:1;
			uint8 POEREQ2:1;
			uint8 POEREQ1:1;
			uint8 POEREQ0:1;
		} BIT;
	} POECMPEX5;
} st_poe_t;


// ------------------------- GPIO  -----------------------------
typedef struct
{
    union
    {
        uint8 BYTE;
        struct
        {
            uint8 B7 :1;
            uint8 B6 :1;
            uint8 B5 :1;
            uint8 B4 :1;
            uint8 B3 :1;
            uint8 B2 :1;
            uint8 B1 :1;
            uint8 B0 :1;
        } BIT;
    } PDR;
    uint8 wk0[31];
    union
    {
        uint8 BYTE;
        struct
        {
            uint8 B7 :1;
            uint8 B6 :1;
            uint8 B5 :1;
            uint8 B4 :1;
            uint8 B3 :1;
            uint8 B2 :1;
            uint8 B1 :1;
            uint8 B0 :1;
        } BIT;
    } PODR;
    uint8 wk1[31];
    union
    {
        uint8 BYTE;
        struct
        {
            uint8 B7 :1;
            uint8 B6 :1;
            uint8 B5 :1;
            uint8 B4 :1;
            uint8 B3 :1;
            uint8 B2 :1;
            uint8 B1 :1;
            uint8 B0 :1;
        } BIT;
    } PIDR;
    uint8 wk2[31];
    union
    {
        uint8 BYTE;
        struct
        {
            uint8 B7 :1;
            uint8 B6 :1;
            uint8 B5 :1;
            uint8 B4 :1;
            uint8 B3 :1;
            uint8 B2 :1;
            uint8 B1 :1;
            uint8 B0 :1;
        } BIT;
    } PMR;
    uint8 wk3[95];
    union
    {
        uint8 BYTE;
        struct
        {
            uint8 B7 :1;
            uint8 B6 :1;
            uint8 B5 :1;
            uint8 B4 :1;
            uint8 B3 :1;
            uint8 B2 :1;
            uint8 B1 :1;
            uint8 B0 :1;
        } BIT;
    } PCR;
    uint8 wk4[31];
    union
    {
        uint8 BYTE;
        struct
        {
            uint8 B7 :1;
            uint8 B6 :1;
            uint8 B5 :1;
            uint8 B4 :1;
            uint8 B3 :1;
            uint8 B2 :1;
            uint8 B1 :1;
            uint8 B0 :1;
        } BIT;
    } DSCR;
} GPIO_TYPE;

typedef struct
{
    union
    {
        uint8 BYTE;
        struct
        {
            uint8 B7 :1;
            uint8 B6 :1;
            uint8 B5 :1;
            uint8 B4 :1;
            uint8 B3 :1;
            uint8 B2 :1;
            uint8 B1 :1;
            uint8 B0 :1;
        } BIT;
    } ODR0;
    union
    {
        uint8 BYTE;
        struct
        {
            uint8 B7 :1;
            uint8 B6 :1;
            uint8 B5 :1;
            uint8 B4 :1;
            uint8 B3 :1;
            uint8 B2 :1;
            uint8 B1 :1;
            uint8 B0 :1;
        } BIT;
    } ODR1;
} ODR_TYPE;




typedef struct st_riic {
	union {
		uint8 BYTE;
		struct {
			uint8 ICE:1;
			uint8 IICRST:1;
			uint8 CLO:1;
			uint8 SOWP:1;
			uint8 SCLO:1;
			uint8 SDAO:1;
			uint8 SCLI:1;
			uint8 SDAI:1;
		} BIT;
	} ICCR1;
	union {
		uint8 BYTE;
		struct {
			uint8 BBSY:1;
			uint8 MST:1;
			uint8 TRS:1;
			uint8 :1;
			uint8 SP:1;
			uint8 RS:1;
			uint8 ST:1;
			uint8 :1;
		} BIT;
	} ICCR2;
	union {
		uint8 BYTE;
		struct {
			uint8 MTWP:1;
			uint8 CKS:3;
			uint8 BCWP:1;
			uint8 BC:3;
		} BIT;
	} ICMR1;
	union {
		uint8 BYTE;
		struct {
			uint8 DLCS:1;
			uint8 SDDL:3;
			uint8 :1;
			uint8 TMOH:1;
			uint8 TMOL:1;
			uint8 TMOS:1;
		} BIT;
	} ICMR2;
	union {
		uint8 BYTE;
		struct {
			uint8 SMBS:1;
			uint8 WAIT:1;
			uint8 RDRFS:1;
			uint8 ACKWP:1;
			uint8 ACKBT:1;
			uint8 ACKBR:1;
			uint8 NF:2;
		} BIT;
	} ICMR3;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 SCLE:1;
			uint8 NFE:1;
			uint8 NACKE:1;
			uint8 SALE:1;
			uint8 NALE:1;
			uint8 MALE:1;
			uint8 TMOE:1;
		} BIT;
	} ICFER;
	union {
		uint8 BYTE;
		struct {
			uint8 HOAE:1;
			uint8 :1;
			uint8 DIDE:1;
			uint8 :1;
			uint8 GCAE:1;
			uint8 SAR2E:1;
			uint8 SAR1E:1;
			uint8 SAR0E:1;
		} BIT;
	} ICSER;
	union {
		uint8 BYTE;
		struct {
			uint8 TIE:1;
			uint8 TEIE:1;
			uint8 RIE:1;
			uint8 NAKIE:1;
			uint8 SPIE:1;
			uint8 STIE:1;
			uint8 ALIE:1;
			uint8 TMOIE:1;
		} BIT;
	} ICIER;
	union {
		uint8 BYTE;
		struct {
			uint8 HOA:1;
			uint8 :1;
			uint8 DID:1;
			uint8 :1;
			uint8 GCA:1;
			uint8 AAS2:1;
			uint8 AAS1:1;
			uint8 AAS0:1;
		} BIT;
	} ICSR1;
	union {
		uint8 BYTE;
		struct {
			uint8 TDRE:1;
			uint8 TEND:1;
			uint8 RDRF:1;
			uint8 NACKF:1;
			uint8 STOP:1;
			uint8 START:1;
			uint8 AL:1;
			uint8 TMOF:1;
		} BIT;
	} ICSR2;
	union {
		uint8 BYTE;
		struct {
			uint8 SVA:7;
			uint8 SVA0:1;
		} BIT;
	} SARL0;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 SVA:2;
			uint8 FS:1;
		} BIT;
	} SARU0;
	union {
		uint8 BYTE;
		struct {
			uint8 SVA:7;
			uint8 SVA0:1;
		} BIT;
	} SARL1;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 SVA:2;
			uint8 FS:1;
		} BIT;
	} SARU1;
	union {
		uint8 BYTE;
		struct {
			uint8 SVA:7;
			uint8 SVA0:1;
		} BIT;
	} SARL2;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 SVA:2;
			uint8 FS:1;
		} BIT;
	} SARU2;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 BRL:5;
		} BIT;
	} ICBRL;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 BRH:5;
		} BIT;
	} ICBRH;
	uint8  ICDRT;
	uint8  ICDRR;
} st_riic_t;

typedef struct st_rspi {
	union {
		uint8 BYTE;
		struct {
			uint8 SPRIE:1;
			uint8 SPE:1;
			uint8 SPTIE:1;
			uint8 SPEIE:1;
			uint8 MSTR:1;
			uint8 MODFEN:1;
			uint8 TXMD:1;
			uint8 SPMS:1;
		} BIT;
	} SPCR;
	union {
		uint8 BYTE;
		struct {
			uint8 :4;
			uint8 SSL3P:1;
			uint8 SSL2P:1;
			uint8 SSL1P:1;
			uint8 SSL0P:1;
		} BIT;
	} SSLP;
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 MOIFE:1;
			uint8 MOIFV:1;
			uint8 :2;
			uint8 SPLP2:1;
			uint8 SPLP:1;
		} BIT;
	} SPPCR;
	union {
		uint8 BYTE;
		struct {
			uint8 SPRF:1;
			uint8 :1;
			uint8 SPTEF:1;
			uint8 UDRF:1;
			uint8 PERF:1;
			uint8 MODF:1;
			uint8 IDLNF:1;
			uint8 OVRF:1;
		} BIT;
	} SPSR;
	union {
		uint32 LONG;
		struct {
			uint16 H;
		} WORD;
	} SPDR;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 SPSLN:3;
		} BIT;
	} SPSCR;
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 SPECM:3;
			uint8 :1;
			uint8 SPCP:3;
		} BIT;
	} SPSSR;
	uint8  SPBR;
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 SPLW:1;
			uint8 SPRDTD:1;
			uint8 :2;
			uint8 SPFC:2;
		} BIT;
	} SPDCR;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 SCKDL:3;
		} BIT;
	} SPCKD;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 SLNDL:3;
		} BIT;
	} SSLND;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 SPNDL:3;
		} BIT;
	} SPND;
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 SCKASE:1;
			uint8 PTE:1;
			uint8 SPIIE:1;
			uint8 SPOE:1;
			uint8 SPPE:1;
		} BIT;
	} SPCR2;
	union {
		uint16 WORD;
		struct {
			uint16 SCKDEN:1;
			uint16 SLNDEN:1;
			uint16 SPNDEN:1;
			uint16 LSBF:1;
			uint16 SPB:4;
			uint16 SSLKP:1;
			uint16 SSLA:3;
			uint16 BRDV:2;
			uint16 CPOL:1;
			uint16 CPHA:1;
		} BIT;
	} SPCMD0;
	union {
		uint16 WORD;
		struct {
			uint16 SCKDEN:1;
			uint16 SLNDEN:1;
			uint16 SPNDEN:1;
			uint16 LSBF:1;
			uint16 SPB:4;
			uint16 SSLKP:1;
			uint16 SSLA:3;
			uint16 BRDV:2;
			uint16 CPOL:1;
			uint16 CPHA:1;
		} BIT;
	} SPCMD1;
	union {
		uint16 WORD;
		struct {
			uint16 SCKDEN:1;
			uint16 SLNDEN:1;
			uint16 SPNDEN:1;
			uint16 LSBF:1;
			uint16 SPB:4;
			uint16 SSLKP:1;
			uint16 SSLA:3;
			uint16 BRDV:2;
			uint16 CPOL:1;
			uint16 CPHA:1;
		} BIT;
	} SPCMD2;
	union {
		uint16 WORD;
		struct {
			uint16 SCKDEN:1;
			uint16 SLNDEN:1;
			uint16 SPNDEN:1;
			uint16 LSBF:1;
			uint16 SPB:4;
			uint16 SSLKP:1;
			uint16 SSLA:3;
			uint16 BRDV:2;
			uint16 CPOL:1;
			uint16 CPHA:1;
		} BIT;
	} SPCMD3;
	union {
		uint16 WORD;
		struct {
			uint16 SCKDEN:1;
			uint16 SLNDEN:1;
			uint16 SPNDEN:1;
			uint16 LSBF:1;
			uint16 SPB:4;
			uint16 SSLKP:1;
			uint16 SSLA:3;
			uint16 BRDV:2;
			uint16 CPOL:1;
			uint16 CPHA:1;
		} BIT;
	} SPCMD4;
	union {
		uint16 WORD;
		struct {
			uint16 SCKDEN:1;
			uint16 SLNDEN:1;
			uint16 SPNDEN:1;
			uint16 LSBF:1;
			uint16 SPB:4;
			uint16 SSLKP:1;
			uint16 SSLA:3;
			uint16 BRDV:2;
			uint16 CPOL:1;
			uint16 CPHA:1;
		} BIT;
	} SPCMD5;
	union {
		uint16 WORD;
		struct {
			uint16 SCKDEN:1;
			uint16 SLNDEN:1;
			uint16 SPNDEN:1;
			uint16 LSBF:1;
			uint16 SPB:4;
			uint16 SSLKP:1;
			uint16 SSLA:3;
			uint16 BRDV:2;
			uint16 CPOL:1;
			uint16 CPHA:1;
		} BIT;
	} SPCMD6;
	union {
		uint16 WORD;
		struct {
			uint16 SCKDEN:1;
			uint16 SLNDEN:1;
			uint16 SPNDEN:1;
			uint16 LSBF:1;
			uint16 SPB:4;
			uint16 SSLKP:1;
			uint16 SSLA:3;
			uint16 BRDV:2;
			uint16 CPOL:1;
			uint16 CPHA:1;
		} BIT;
	} SPCMD7;
} st_rspi_t;

typedef struct st_s12ad {
	union {
		uint16 WORD;
		struct {
			uint16 ADST:1;
			uint16 ADCS:2;
			uint16 ADIE:1;
			uint16 :2;
			uint16 TRGE:1;
			uint16 EXTRG:1;
			uint16 DBLE:1;
			uint16 GBADIE:1;
			uint16 :1;
			uint16 DBLANS:5;
		} BIT;
	} ADCSR;
	char           wk0[2];
	union {
		uint16 WORD;
		struct {
			uint16 :12;
			uint16 ANSA003:1;
			uint16 ANSA002:1;
			uint16 ANSA001:1;
			uint16 ANSA000:1;
		} BIT;
	} ADANSA0;
	union {
		uint16 WORD;
		struct {
			uint16 :15;
			uint16 ANSA100:1;
		} BIT;
	} ADANSA1;
	union {
		uint16 WORD;
		struct {
			uint16 :12;
			uint16 ADS003:1;
			uint16 ADS002:1;
			uint16 ADS001:1;
			uint16 ADS000:1;
		} BIT;
	} ADADS0;
	union {
		uint16 WORD;
		struct {
			uint16 :15;
			uint16 ADS100:1;
		} BIT;
	} ADADS1;
	union {
		uint8 BYTE;
		struct {
			uint8 AVEE:1;
			uint8 :4;
			uint8 ADC:3;
		} BIT;
	} ADADC;
	char           wk1[1];
	union {
		uint16 WORD;
		struct {
			uint16 ADRFMT:1;
			uint16 :3;
			uint16 DIAGM:1;
			uint16 DIAGLD:1;
			uint16 DIAGVAL:2;
			uint16 :2;
			uint16 ACE:1;
			uint16 :5;
		} BIT;
	} ADCER;
	union {
		uint16 WORD;
		struct {
			uint16 :2;
			uint16 TRSA:6;
			uint16 :2;
			uint16 TRSB:6;
		} BIT;
	} ADSTRGR;
	char           wk2[2];
	union {
		uint16 WORD;
		struct {
			uint16 :12;
			uint16 ANSB003:1;
			uint16 ANSB002:1;
			uint16 ANSB001:1;
			uint16 ANSB000:1;
		} BIT;
	} ADANSB0;
	union {
		uint16 WORD;
		struct {
			uint16 :15;
			uint16 ANSB100:1;
		} BIT;
	} ADANSB1;
	uint16 ADDBLDR;
	char           wk3[4];
	uint16 ADRD;
	uint16 ADDR0;
	uint16 ADDR1;
	uint16 ADDR2;
	uint16 ADDR3;
	char           wk4[24];
	uint16 ADDR16;
	char           wk5[56];
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 ADNDIS:5;
		} BIT;
	} ADDISCR;
	char           wk6[5];
	union {
		uint16 WORD;
		struct {
			uint16 GBRP:1;
			uint16 LGRRS:1;
			uint16 :12;
			uint16 GBRSCN:1;
			uint16 PGS:1;
		} BIT;
	} ADGSPCR;
	char           wk7[2];
	uint16 ADDBLDRA;
	uint16 ADDBLDRB;
	char           wk8[76];
	union {
		uint16 WORD;
		struct {
			uint16 :12;
			uint16 ANSC003:1;
			uint16 ANSC002:1;
			uint16 ANSC001:1;
			uint16 ANSC000:1;
		} BIT;
	} ADANSC0;
	union {
		uint16 WORD;
		struct {
			uint16 :15;
			uint16 ANSC100:1;
		} BIT;
	} ADANSC1;
	char           wk9[1];
	union {
		uint8 BYTE;
		struct {
			uint8 GRCE:1;
			uint8 GCADIE:1;
			uint8 TRSC:6;
		} BIT;
	} ADGCTRGR;
	char           wk10[3];
	uint8  ADSSTRL;
	char           wk11[2];
	uint8  ADSSTR0;
	uint8  ADSSTR1;
	uint8  ADSSTR2;
	uint8  ADSSTR3;
	char           wk12[188];
	union {
		uint16 WORD;
		struct {
			uint16 :13;
			uint16 P000ENAMP:1;
			uint16 P000SEL1:1;
			uint16 :1;
		} BIT;
	} ADPGACR;
	union {
		uint16 WORD;
		struct {
			uint16 :12;
			uint16 P000GAIN:4;
		} BIT;
	} ADPGAGS0;
} st_s12ad_t;

typedef struct st_s12ad1 {
	union {
		uint16 WORD;
		struct {
			uint16 ADST:1;
			uint16 ADCS:2;
			uint16 ADIE:1;
			uint16 :2;
			uint16 TRGE:1;
			uint16 EXTRG:1;
			uint16 DBLE:1;
			uint16 GBADIE:1;
			uint16 :1;
			uint16 DBLANS:5;
		} BIT;
	} ADCSR;
	char           wk0[2];
	union {
		uint16 WORD;
		struct {
			uint16 :12;
			uint16 ANSA003:1;
			uint16 ANSA002:1;
			uint16 ANSA001:1;
			uint16 ANSA000:1;
		} BIT;
	} ADANSA0;
	union {
		uint16 WORD;
		struct {
			uint16 :15;
			uint16 ANSA100:1;
		} BIT;
	} ADANSA1;
	union {
		uint16 WORD;
		struct {
			uint16 :12;
			uint16 ADS003:1;
			uint16 ADS002:1;
			uint16 ADS001:1;
			uint16 ADS000:1;
		} BIT;
	} ADADS0;
	union {
		uint16 WORD;
		struct {
			uint16 :15;
			uint16 ADS100:1;
		} BIT;
	} ADADS1;
	union {
		uint8 BYTE;
		struct {
			uint8 AVEE:1;
			uint8 :4;
			uint8 ADC:3;
		} BIT;
	} ADADC;
	char           wk1[1];
	union {
		uint16 WORD;
		struct {
			uint16 ADRFMT:1;
			uint16 :3;
			uint16 DIAGM:1;
			uint16 DIAGLD:1;
			uint16 DIAGVAL:2;
			uint16 :2;
			uint16 ACE:1;
			uint16 :5;
		} BIT;
	} ADCER;
	union {
		uint16 WORD;
		struct {
			uint16 :2;
			uint16 TRSA:6;
			uint16 :2;
			uint16 TRSB:6;
		} BIT;
	} ADSTRGR;
	char           wk2[2];
	union {
		uint16 WORD;
		struct {
			uint16 :12;
			uint16 ANSB003:1;
			uint16 ANSB002:1;
			uint16 ANSB001:1;
			uint16 ANSB000:1;
		} BIT;
	} ADANSB0;
	union {
		uint16 WORD;
		struct {
			uint16 :15;
			uint16 ANSB100:1;
		} BIT;
	} ADANSB1;
	uint16 ADDBLDR;
	char           wk3[4];
	uint16 ADRD;
	uint16 ADDR0;
	uint16 ADDR1;
	uint16 ADDR2;
	uint16 ADDR3;
	char           wk4[24];
	uint16 ADDR16;
	char           wk5[36];
	union {
		uint16 WORD;
		struct {
			uint16 :5;
			uint16 SHANS:3;
			uint16 SSTSH:8;
		} BIT;
	} ADSHCR;
	char           wk6[18];
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 ADNDIS:5;
		} BIT;
	} ADDISCR;
	char           wk7[5];
	union {
		uint16 WORD;
		struct {
			uint16 GBRP:1;
			uint16 LGRRS:1;
			uint16 :12;
			uint16 GBRSCN:1;
			uint16 PGS:1;
		} BIT;
	} ADGSPCR;
	char           wk8[2];
	uint16 ADDBLDRA;
	uint16 ADDBLDRB;
	char           wk9[76];
	union {
		uint16 WORD;
		struct {
			uint16 :12;
			uint16 ANSC003:1;
			uint16 ANSC002:1;
			uint16 ANSC001:1;
			uint16 ANSC000:1;
		} BIT;
	} ADANSC0;
	union {
		uint16 WORD;
		struct {
			uint16 :15;
			uint16 ANSC100:1;
		} BIT;
	} ADANSC1;
	char           wk10[1];
	union {
		uint8 BYTE;
		struct {
			uint8 GRCE:1;
			uint8 GCADIE:1;
			uint8 TRSC:6;
		} BIT;
	} ADGCTRGR;
	char           wk11[3];
	uint8  ADSSTRL;
	char           wk12[2];
	uint8  ADSSTR0;
	uint8  ADSSTR1;
	uint8  ADSSTR2;
	uint8  ADSSTR3;
	char           wk13[188];
	union {
		uint16 WORD;
		struct {
			uint16 :5;
			uint16 P102ENAMP:1;
			uint16 P102SEL1:1;
			uint16 :2;
			uint16 P101ENAMP:1;
			uint16 P101SEL1:1;
			uint16 :2;
			uint16 P100ENAMP:1;
			uint16 P100SEL1:1;
			uint16 :1;
		} BIT;
	} ADPGACR;
	union {
		uint16 WORD;
		struct {
			uint16 :4;
			uint16 P102GAIN:4;
			uint16 P101GAIN:4;
			uint16 P100GAIN:4;
		} BIT;
	} ADPGAGS0;
} st_s12ad1_t;

typedef struct st_s12ad2 {
	union {
		uint16 WORD;
		struct {
			uint16 ADST:1;
			uint16 ADCS:2;
			uint16 ADIE:1;
			uint16 :2;
			uint16 TRGE:1;
			uint16 EXTRG:1;
			uint16 DBLE:1;
			uint16 GBADIE:1;
			uint16 :1;
			uint16 DBLANS:5;
		} BIT;
	} ADCSR;
	char           wk0[2];
	union {
		uint16 WORD;
		struct {
			uint16 :4;
			uint16 ANSA011:1;
			uint16 ANSA010:1;
			uint16 ANSA009:1;
			uint16 ANSA008:1;
			uint16 ANSA007:1;
			uint16 ANSA006:1;
			uint16 ANSA005:1;
			uint16 ANSA004:1;
			uint16 ANSA003:1;
			uint16 ANSA002:1;
			uint16 ANSA001:1;
			uint16 ANSA000:1;
		} BIT;
	} ADANSA0;
	char           wk1[2];
	union {
		uint16 WORD;
		struct {
			uint16 :4;
			uint16 ADS011:1;
			uint16 ADS010:1;
			uint16 ADS009:1;
			uint16 ADS008:1;
			uint16 ADS007:1;
			uint16 ADS006:1;
			uint16 ADS005:1;
			uint16 ADS004:1;
			uint16 ADS003:1;
			uint16 ADS002:1;
			uint16 ADS001:1;
			uint16 ADS000:1;
		} BIT;
	} ADADS0;
	char           wk2[2];
	union {
		uint8 BYTE;
		struct {
			uint8 AVEE:1;
			uint8 :4;
			uint8 ADC:3;
		} BIT;
	} ADADC;
	char           wk3[1];
	union {
		uint16 WORD;
		struct {
			uint16 ADRFMT:1;
			uint16 :3;
			uint16 DIAGM:1;
			uint16 DIAGLD:1;
			uint16 DIAGVAL:2;
			uint16 :2;
			uint16 ACE:1;
			uint16 :5;
		} BIT;
	} ADCER;
	union {
		uint16 WORD;
		struct {
			uint16 :2;
			uint16 TRSA:6;
			uint16 :2;
			uint16 TRSB:6;
		} BIT;
	} ADSTRGR;
	union {
		uint16 WORD;
		struct {
			uint16 :6;
			uint16 OCSA:1;
			uint16 :7;
			uint16 OCSAD:1;
			uint16 :1;
		} BIT;
	} ADEXICR;
	union {
		uint16 WORD;
		struct {
			uint16 :4;
			uint16 ANSB011:1;
			uint16 ANSB010:1;
			uint16 ANSB009:1;
			uint16 ANSB008:1;
			uint16 ANSB007:1;
			uint16 ANSB006:1;
			uint16 ANSB005:1;
			uint16 ANSB004:1;
			uint16 ANSB003:1;
			uint16 ANSB002:1;
			uint16 ANSB001:1;
			uint16 ANSB000:1;
		} BIT;
	} ADANSB0;
	char           wk4[2];
	uint16 ADDBLDR;
	char           wk5[2];
	uint16 ADOCDR;
	uint16 ADRD;
	uint16 ADDR0;
	uint16 ADDR1;
	uint16 ADDR2;
	uint16 ADDR3;
	uint16 ADDR4;
	uint16 ADDR5;
	uint16 ADDR6;
	uint16 ADDR7;
	uint16 ADDR8;
	uint16 ADDR9;
	uint16 ADDR10;
	uint16 ADDR11;
	char           wk6[66];
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 ADNDIS:5;
		} BIT;
	} ADDISCR;
	char           wk7[5];
	union {
		uint16 WORD;
		struct {
			uint16 GBRP:1;
			uint16 LGRRS:1;
			uint16 :12;
			uint16 GBRSCN:1;
			uint16 PGS:1;
		} BIT;
	} ADGSPCR;
	char           wk8[2];
	uint16 ADDBLDRA;
	uint16 ADDBLDRB;
	char           wk9[76];
	union {
		uint16 WORD;
		struct {
			uint16 :4;
			uint16 ANSC011:1;
			uint16 ANSC010:1;
			uint16 ANSC009:1;
			uint16 ANSC008:1;
			uint16 ANSC007:1;
			uint16 ANSC006:1;
			uint16 ANSC005:1;
			uint16 ANSC004:1;
			uint16 ANSC003:1;
			uint16 ANSC002:1;
			uint16 ANSC001:1;
			uint16 ANSC000:1;
		} BIT;
	} ADANSC0;
	char           wk10[3];
	union {
		uint8 BYTE;
		struct {
			uint8 GRCE:1;
			uint8 GCADIE:1;
			uint8 TRSC:6;
		} BIT;
	} ADGCTRGR;
	char           wk11[5];
	uint8  ADSSTRO;
	uint8  ADSSTR0;
	uint8  ADSSTR1;
	uint8  ADSSTR2;
	uint8  ADSSTR3;
	uint8  ADSSTR4;
	uint8  ADSSTR5;
	uint8  ADSSTR6;
	uint8  ADSSTR7;
	uint8  ADSSTR8;
	uint8  ADSSTR9;
	uint8  ADSSTR10;
	uint8  ADSSTR11;
} st_s12ad2_t;

typedef struct st_sci {
	union {
		uint8 BYTE;
		struct {
			uint8 CM:1;
			uint8 CHR:1;
			uint8 PE:1;
			uint8 PM:1;
			uint8 STOP:1;
			uint8 MP:1;
			uint8 CKS:2;
		} BIT;
	} SMR;
	uint8  BRR;
	union {
		uint8 BYTE;
		struct {
			uint8 TIE:1;
			uint8 RIE:1;
			uint8 TE:1;
			uint8 RE:1;
			uint8 MPIE:1;
			uint8 TEIE:1;
			uint8 CKE:2;
		} BIT;
	} SCR;
	uint8  TDR;
	union {
		uint8 BYTE;
		struct {
			uint8 TDRE:1;
			uint8 RDRF:1;
			uint8 ORER:1;
			uint8 FER:1;
			uint8 PER:1;
			uint8 TEND:1;
			uint8 MPB:1;
			uint8 MPBT:1;
		} BIT;
	} SSR;
	uint8  RDR;
	union {
		uint8 BYTE;
		struct {
			uint8 BCP2:1;
			uint8 :2;
			uint8 CHR1:1;
			uint8 SDIR:1;
			uint8 SINV:1;
			uint8 :1;
			uint8 SMIF:1;
		} BIT;
	} SCMR;
	union {
		uint8 BYTE;
		struct {
			uint8 RXDESEL:1;
			uint8 BGDM:1;
			uint8 NFEN:1;
			uint8 ABCS:1;
			uint8 :1;
			uint8 BRME:1;
			uint8 :1;
			uint8 ACS0:1;
		} BIT;
	} SEMR;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 NFCS:3;
		} BIT;
	} SNFR;
	union {
		uint8 BYTE;
		struct {
			uint8 IICDL:5;
			uint8 :2;
			uint8 IICM:1;
		} BIT;
	} SIMR1;
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 IICACKT:1;
			uint8 :3;
			uint8 IICCSC:1;
			uint8 IICINTM:1;
		} BIT;
	} SIMR2;
	union {
		uint8 BYTE;
		struct {
			uint8 IICSCLS:2;
			uint8 IICSDAS:2;
			uint8 IICSTIF:1;
			uint8 IICSTPREQ:1;
			uint8 IICRSTAREQ:1;
			uint8 IICSTAREQ:1;
		} BIT;
	} SIMR3;
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 IICACKR:1;
		} BIT;
	} SISR;
	union {
		uint8 BYTE;
		struct {
			uint8 CKPH:1;
			uint8 CKPOL:1;
			uint8 :1;
			uint8 MFF:1;
			uint8 :1;
			uint8 MSS:1;
			uint8 CTSE:1;
			uint8 SSE:1;
		} BIT;
	} SPMR;
	union {
		uint16 WORD;
		struct {
			uint8 TDRH;
			uint8 TDRL;
		} BYTE;
	} TDRHL;
	union {
		uint16 WORD;
		struct {
			uint8 RDRH;
			uint8 RDRL;
		} BYTE;
	} RDRHL;
	uint8  MDDR;
} st_sci_t;

typedef struct st_smci {
	union {
		uint8 BYTE;
		struct {
			uint8 GM:1;
			uint8 BLK:1;
			uint8 PE:1;
			uint8 PM:1;
			uint8 BCP:2;
			uint8 CKS:2;
		} BIT;
	} SMR;
	uint8  BRR;
	union {
		uint8 BYTE;
		struct {
			uint8 TIE:1;
			uint8 RIE:1;
			uint8 TE:1;
			uint8 RE:1;
			uint8 MPIE:1;
			uint8 TEIE:1;
			uint8 CKE:2;
		} BIT;
	} SCR;
	uint8  TDR;
	union {
		uint8 BYTE;
		struct {
			uint8 TDRE:1;
			uint8 RDRF:1;
			uint8 ORER:1;
			uint8 ERS:1;
			uint8 PER:1;
			uint8 TEND:1;
			uint8 MPB:1;
			uint8 MPBT:1;
		} BIT;
	} SSR;
	uint8  RDR;
	union {
		uint8 BYTE;
		struct {
			uint8 BCP2:1;
			uint8 :2;
			uint8 CHR1:1;
			uint8 SDIR:1;
			uint8 SINV:1;
			uint8 :1;
			uint8 SMIF:1;
		} BIT;
	} SCMR;
	char           wk0[7];
	union {
		uint16 WORD;
		struct {
			uint8 TDRH;
			uint8 TDRL;
		} BYTE;
	} TDRHL;
	union {
		uint16 WORD;
		struct {
			uint8 RDRH;
			uint8 RDRL;
		} BYTE;
	} RDRHL;
	uint8  MDDR;
} st_smci_t;

typedef struct st_system {
	union {
		uint16 WORD;
		struct {
			uint16 :15;
			uint16 MD:1;
		} BIT;
	} MDMONR;
	char           wk0[6];
	union {
		uint16 WORD;
		struct {
			uint16 :15;
			uint16 RAME:1;
		} BIT;
	} SYSCR1;
	char           wk1[2];
	union {
		uint16 WORD;
		struct {
			uint16 SSBY:1;
			uint16 :15;
		} BIT;
	} SBYCR;
	char           wk2[2];
	union {
		uint32 LONG;
		struct {
			uint32 :3;
			uint32 MSTPA28:1;
			uint32 :4;
			uint32 MSTPA23:1;
			uint32 :3;
			uint32 MSTPA19:1;
			uint32 :1;
			uint32 MSTPA17:1;
			uint32 MSTPA16:1;
			uint32 MSTPA15:1;
			uint32 MSTPA14:1;
			uint32 :4;
			uint32 MSTPA9:1;
			uint32 :1;
			uint32 MSTPA7:1;
			uint32 :1;
			uint32 MSTPA5:1;
			uint32 MSTPA4:1;
			uint32 MSTPA3:1;
			uint32 MSTPA2:1;
			uint32 :2;
		} BIT;
	} MSTPCRA;
	union {
		uint32 LONG;
		struct {
			uint32 :1;
			uint32 MSTPB30:1;
			uint32 :3;
			uint32 MSTPB26:1;
			uint32 MSTPB25:1;
			uint32 :1;
			uint32 MSTPB23:1;
			uint32 :1;
			uint32 MSTPB21:1;
			uint32 :3;
			uint32 MSTPB17:1;
			uint32 :6;
			uint32 MSTPB10:1;
			uint32 :3;
			uint32 MSTPB6:1;
			uint32 :5;
			uint32 MSTPB0:1;
		} BIT;
	} MSTPCRB;
	union {
		uint32 LONG;
		struct {
			uint32 DSLPE:1;
			uint32 :3;
			uint32 MSTPC27:1;
			uint32 MSTPC26:1;
			uint32 :1;
			uint32 MSTPC24:1;
			uint32 :4;
			uint32 MSTPC19:1;
			uint32 :18;
			uint32 MSTPC0:1;
		} BIT;
	} MSTPCRC;
	char           wk3[4];
	union {
		uint32 LONG;
		struct {
			uint32 FCK:4;
			uint32 ICK:4;
			uint32 :8;
			uint32 PCKA:4;
			uint32 PCKB:4;
			uint32 :4;
			uint32 PCKD:4;
		} BIT;
	} SCKCR;
	char           wk4[2];
	union {
		uint16 WORD;
		struct {
			uint16 :5;
			uint16 CKSEL:3;
			uint16 :8;
		} BIT;
	} SCKCR3;
	union {
		uint16 WORD;
		struct {
			uint16 :2;
			uint16 STC:6;
			uint16 :5;
			uint16 PLLSRCSEL:1;
			uint16 PLIDIV:2;
		} BIT;
	} PLLCR;
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 PLLEN:1;
		} BIT;
	} PLLCR2;
	char           wk5[6];
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 MEMWAIT:2;
		} BIT;
	} MEMWAIT;
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 MOSTP:1;
		} BIT;
	} MOSCCR;
	char           wk6[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 LCSTP:1;
		} BIT;
	} LOCOCR;
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 ILCSTP:1;
		} BIT;
	} ILOCOCR;
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 HCSTP:1;
		} BIT;
	} HOCOCR;
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 HCFRQ:2;
		} BIT;
	} HOCOCR2;
	char           wk7[4];
	union {
		uint8 BYTE;
		struct {
			uint8 :4;
			uint8 HCOVF:1;
			uint8 PLOVF:1;
			uint8 :1;
			uint8 MOOVF:1;
		} BIT;
	} OSCOVFSR;
	char           wk8[3];
	union {
		uint8 BYTE;
		struct {
			uint8 OSTDE:1;
			uint8 :6;
			uint8 OSTDIE:1;
		} BIT;
	} OSTDCR;
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 OSTDF:1;
		} BIT;
	} OSTDSR;
	char           wk9[94];
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 OPCMTSF:1;
			uint8 :1;
			uint8 OPCM:3;
		} BIT;
	} OPCCR;
	char           wk10[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 MSTS:5;
		} BIT;
	} MOSCWTCR;
	char           wk11[2];
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 HSTS:3;
		} BIT;
	} HOCOWTCR;
	char           wk12[26];
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 SWRF:1;
			uint8 :1;
			uint8 IWDTRF:1;
		} BIT;
	} RSTSR2;
	char           wk13[1];
	uint16 SWRR;
	char           wk14[28];
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 LVD1IRQSEL:1;
			uint8 LVD1IDTSEL:2;
		} BIT;
	} LVD1CR1;
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 LVD1MON:1;
			uint8 LVD1DET:1;
		} BIT;
	} LVD1SR;
	union {
		uint8 BYTE;
		struct {
			uint8 :5;
			uint8 LVD2IRQSEL:1;
			uint8 LVD2IDTSEL:2;
		} BIT;
	} LVD2CR1;
	union {
		uint8 BYTE;
		struct {
			uint8 :6;
			uint8 LVD2MON:1;
			uint8 LVD2DET:1;
		} BIT;
	} LVD2SR;
	char           wk15[794];
	union {
		uint16 WORD;
		struct {
			uint16 PRKEY:8;
			uint16 :4;
			uint16 PRC3:1;
			uint16 PRC2:1;
			uint16 PRC1:1;
			uint16 PRC0:1;
		} BIT;
	} PRCR;
	char           wk16[48784];
	union {
		uint8 BYTE;
		struct {
			uint8 :4;
			uint8 LVD2RF:1;
			uint8 LVD1RF:1;
			uint8 LVD0RF:1;
			uint8 PORF:1;
		} BIT;
	} RSTSR0;
	union {
		uint8 BYTE;
		struct {
			uint8 :7;
			uint8 CWSF:1;
		} BIT;
	} RSTSR1;
	char           wk17[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 MOSEL:1;
			uint8 MODRV21:1;
			uint8 :5;
		} BIT;
	} MOFCR;
	char           wk18[3];
	union {
		uint8 BYTE;
		struct {
			uint8 :1;
			uint8 LVD2E:1;
			uint8 LVD1E:1;
			uint8 :5;
		} BIT;
	} LVCMPCR;
	union {
		uint8 BYTE;
		struct {
			uint8 :2;
			uint8 LVD2LVL:2;
			uint8 LVD1LVL:4;
		} BIT;
	} LVDLVLR;
	char           wk19[1];
	union {
		uint8 BYTE;
		struct {
			uint8 LVD1RN:1;
			uint8 LVD1RI:1;
			uint8 :3;
			uint8 LVD1CMPE:1;
			uint8 :1;
			uint8 LVD1RIE:1;
		} BIT;
	} LVD1CR0;
	union {
		uint8 BYTE;
		struct {
			uint8 LVD2RN:1;
			uint8 LVD2RI:1;
			uint8 :3;
			uint8 LVD2CMPE:1;
			uint8 :1;
			uint8 LVD2RIE:1;
		} BIT;
	} LVD2CR0;
} st_system_t;

typedef struct st_tmr0 {
	union {
		uint8 BYTE;
		struct {
			uint8 CMIEB:1;
			uint8 CMIEA:1;
			uint8 OVIE:1;
			uint8 CCLR:2;
			uint8 :3;
		} BIT;
	} TCR;
	char           wk0[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :3;
			uint8 ADTE:1;
			uint8 OSB:2;
			uint8 OSA:2;
		} BIT;
	} TCSR;
	char           wk1[1];
	uint8  TCORA;
	char           wk2[1];
	uint8  TCORB;
	char           wk3[1];
	uint8  TCNT;
	char           wk4[1];
	union {
		uint8 BYTE;
		struct {
			uint8 TMRIS:1;
			uint8 :2;
			uint8 CSS:2;
			uint8 CKS:3;
		} BIT;
	} TCCR;
} st_tmr0_t;

typedef struct st_tmr1 {
	union {
		uint8 BYTE;
		struct {
			uint8 CMIEB:1;
			uint8 CMIEA:1;
			uint8 OVIE:1;
			uint8 CCLR:2;
			uint8 :3;
		} BIT;
	} TCR;
	char           wk0[1];
	union {
		uint8 BYTE;
		struct {
			uint8 :4;
			uint8 OSB:2;
			uint8 OSA:2;
		} BIT;
	} TCSR;
	char           wk1[1];
	uint8  TCORA;
	char           wk2[1];
	uint8  TCORB;
	char           wk3[1];
	uint8  TCNT;
	char           wk4[1];
	union {
		uint8 BYTE;
		struct {
			uint8 TMRIS:1;
			uint8 :2;
			uint8 CSS:2;
			uint8 CKS:3;
		} BIT;
	} TCCR;
} st_tmr1_t;

typedef struct st_tmr01 {
	uint16 TCORA;
	uint16 TCORB;
	uint16 TCNT;
	uint16 TCCR;
} st_tmr01_t;

#ifdef __IAR_SYSTEMS_ICC__
#pragma bitfields=default
#pragma language=restore
#else
#pragma bit_order
#endif

#ifndef __IAR_SYSTEMS_ICC__
#pragma packoption
#endif


#endif

#endif  // UC_RX62X_H
