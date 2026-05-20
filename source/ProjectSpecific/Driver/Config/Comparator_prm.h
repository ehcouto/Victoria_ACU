/**
 *  @file
 *
 *  @brief      Basic description of file contents
 *  @details    Detailed description of the file contents
 *
 *  Port-bit for Comparator channels
 *  The CMPC0,CMPC1,CMPC2,CMPC3 are available in the below port pins in RX24T Controllers.
 *  For CMPCx Channel Assignment
 *
 */
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
#ifndef CMP_PRM_H_
#define CMP_PRM_H_
//=====================================================================================================================
//-------------------------------------- PUBLIC (Extern Variables, Constants & Defines) -------------------------------
//=====================================================================================================================

//=====================================================================================================================

/**
 * @brief  - This macro Defines Filter sampling time
 *
 * @details-
 *
 * @param  -  00    Noise filter not used
 *            01    Sampling frequency is PCLK/8.
 *            10    Sampling frequency is PCLK/16
 *            11    Sampling frequency is PCLK/32
 *
 * @note   -
 */
//=====================================================================================================================
#define COMPARATOR0_FILTER_CNT		0
#define COMPARATOR1_FILTER_CNT		0
#define COMPARATOR1_FILTER_CNT      0
#define COMPARATOR1_FILTER_CNT      0



#endif // CMP_PRM_H_
