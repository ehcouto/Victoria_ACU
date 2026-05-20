/**
 *  @file       
 *
 *  @brief      Public configurable parameters of the Dtoa module.
 *
 *  @section    Applicable_Documents
 *					List here all the applicable documents if needed. <tr>	
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef DTOA_PRM_H_
#define DTOA_PRM_H_
#include "C_Extensions.h"

//---------------------------------------------------------------------------------------------------------------------
/**
 *    @brief  - This macro Enables or Disables the Dtoa Channels
 *
 *    @param  - ENABLED(1)  - Which Enables the Specified Dtoa Channel
 *              DISABLED(0) – Which Disables the Specified Dtoa Channel
 *
 *              DtoA channels are available in the below port-pins of RX24T Rev.B .
 *               <pre>
 *               --------------------------------------
 *              | DTOA Channel   |  Port    |   Pin    |
 *              |----------------|----------|----------|
 *              |    DTOA_CH0    |   PORT2  |    4     |
 *              |----------------|----------|----------|
 *              |    DTOA_CH1    |   PORT2  |    3     |
 *               -------------------------------------- </pre>
 *              Rev. A don't have output pins, DTOA_CH0 is reserved for Comparator.
 *
 *    @note   - Following are the Examples\n
 *              "#define DTOA_CH0_FEATURE        ENABLED"       This Enables the DTOA_CH0 Feature\n
 *              "#define DTOA_CH1_FEATURE        DISABLED"      This Disables the DTOA_CH1 Feature\n
 */
#define DTOA_CH0_FEATURE                      DISABLED
#define DTOA_CH1_FEATURE                      DISABLED

#endif // DTOA_PRM_H_
