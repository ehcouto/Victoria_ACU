/**
 *  @file       
 *
 *  @brief      Basic description of file contents
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>	
 *
 *  Port-bit for External Interrupts channels
 *
 *
 *  EXTINTERRUPT_CH0 (IRQ0) : P10, P52, PE5
 *  EXTINTERRUPT_CH1 (IRQ1) : P11, P53, PA5, PE4
 *  EXTINTERRUPT_CH2 (IRQ2) : P00, P54, PD4, PE3
 *  EXTINTERRUPT_CH3 (IRQ3) : P55, PB4, PD5
 *  EXTINTERRUPT_CH4 (IRQ4) : P01, P60, P96
 *  EXTINTERRUPT_CH5 (IRQ5) : P02, P61, P70, PB6, PD6
 *  EXTINTERRUPT_CH6 (IRQ6) : P21, P31, P62
 *  EXTINTERRUPT_CH7 (IRQ7) : P20, P30, P63
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2015-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef EXTINTERRUPT_PRM_H_
#define EXTINTERRUPT_PRM_H_

//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================

/**
 *    @brief  - This macro Enables or Disables the single ExternalInput IRQ modules (IRQ0-IRQ7).
 *    @details- The macro must be Enabled to use that resource in the application.
 *
 *    @param  - ENABLED(1)  - Which Enables the Specified Timer
 *              DISABLED(0) – Which Disables the Specified Timer
 *
 *    @note   - Following are the Examples\n
 *              "#define EXTINTERRUPT_CH0_FEATURE        ENABLED"
 *              "#define EXTINTERRUPT_CH0_FEATURE        DISABLED"
 *              "#define EXTINTERRUPT_CH1_FEATURE        ENABLED"
 *              "#define EXTINTERRUPT_CH1_FEATURE        DISABLED"
 */
#define                     EXTINTERRUPT_CH0_FEATURE        DISABLED
#define                     EXTINTERRUPT_CH1_FEATURE        ENABLED
#define                     EXTINTERRUPT_CH2_FEATURE        DISABLED
#define                     EXTINTERRUPT_CH3_FEATURE        DISABLED
#define                     EXTINTERRUPT_CH4_FEATURE        DISABLED
#define                     EXTINTERRUPT_CH5_FEATURE        DISABLED
#define                     EXTINTERRUPT_CH6_FEATURE        DISABLED
#define                     EXTINTERRUPT_CH7_FEATURE        DISABLED


#endif // EXTINTERRUPT_PRM_H_
