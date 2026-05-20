/**
 *  @file
 *  @defgroup   CLASS_B
 *  @brief      All the possible configurations are defined within this file
 *
*  ----------12 BIT ADC CHANNEL----------
 * | ATOD Channel   |   Port   |   Pin    |
 * |----------------|----------|----------|
 * |    ATOD_CH0    |   PORT4  |    0     |  AN000
 * |----------------|----------|----------|
 * |    ATOD_CH1    |   PORT4  |    1     |  AN001
 * |----------------|----------|----------|
 * |    ATOD_CH2    |   PORT4  |    2     |  AN002
 * | ---------------|----------|----------|
 * |    ATOD_CH3    |   PORT4  |    3     |  AN003
 * |----------------|----------|----------|
 * |    ATOD_CH4    |   PORT4  |    4     |  AN100
 * |----------------|----------|----------|
 * |    ATOD_CH5    |   PORT4  |    5     |  AN101
 * |----------------|----------|----------|
 * |    ATOD_CH6    |   PORT4  |    6     |  AN102
 * |----------------|----------|----------|
 * |    ATOD_CH7    |   PORT4  |    7     |  AN103
 * |----------------|----------|----------|
 * |    ATOD_CH8    |   PORT6  |    0     |  AN200
 * |----------------|----------|----------|
 * |    ATOD_CH9    |   PORT6  |    1     |  AN201
 * |----------------|----------|----------|
 * |    ATOD_CH10   |   PORT6  |    2     |  AN202
 * |----------------|----------|----------|
 * |    ATOD_CH11   |   PORT6  |    3     |  AN203
 * |----------------|----------|----------|
 * |    ATOD_CH12   |   PORT6  |    4     |  AN204
 * | -------------------------------------|
 * |    ATOD_CH13   |   PORT6  |    5     |  AN205
 * |----------------|----------|----------|
 * |    ATOD_CH14   |   PORT5  |    0     |  AN206
 * |----------------|----------|----------|
 * |    ATOD_CH15   |   PORT5  |    1     |  AN207
 * |----------------|----------|----------|
 * |    ATOD_CH16   |   PORT5  |    2     |  AN208
 * | -------------------------------------|
 * |    ATOD_CH17   |   PORT5  |    3     |  AN209
 * | -------------------------------------|
 * |    ATOD_CH18   |   PORT5  |    4     |  AN210
 * |----------------|----------|----------|
 * |    ATOD_CH19   |   PORT5  |    5     |  AN211
 * |--------------------------------------|
 * |    ATOD_CH20   |   PORT2  |    0     |  AN016
 * |----------------|----------|--------- |
 * |    ATOD_CH21   |   PORT2  |    1     |  AN116
 * |----------------|----------|--------- |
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
#ifndef ATOD_PRM_H
    #define ATOD_PRM_H

//=====================================================================================================================
/**
 *    @brief  - Defines Number of ADC conversions the ATOD__Handler() method will perform each time its called.
 *    @details- When channels are configured to ATOD_CONTINUOUS mode they are handled by the method ATOD__Handler().
 *              This method reads some channels each time it's called.
 *              The parameter ADC_MAX_READINGS_PER_HANDLER_CALL defines how many channels will be read each time
 *              the ATOD__Handler() method is called.
 *
 *    @param   - 0/1/2/3...
 *               Value 0 disables the ATOD_CONTINUOUS mode
 *
 *    @note    -"#define ADC_MAX_READINGS_PER_HANDLER_CALL 1"       The Max reading is 1
 *              "#define ADC_MAX_READINGS_PER_HANDLER_CALL 3"       The Max reading is 3
 *              "#define ADC_MAX_READINGS_PER_HANDLER_CALL 0"       Disables the Continuous mode
 */
//=====================================================================================================================
#define ADC_MAX_READINGS_PER_HANDLER_CALL           2

//=====================================================================================================================
/**
 *    @brief    Defines where the ADC related variables has to defined
 *    @details  NEAR - Variables will defined in NEAR memory segment
 *              FAR  - Variables will defined in FAR memory segment
 */
//=====================================================================================================================
#define ATOD_MEM_SEGMENT                            NEAR

//=====================================================================================================================
/**
 *    @brief    Defines where the ADC sampling rate  has to defined
 *    @param   - 12/13/14/15...255
 *    @note    - #define ATOD_SAMPLING_RATE	 12         This is Min value should be  select for sampling rate
 *				/#define ATOD_SAMPLING_RATE	 255        This is Max value should be  select for sampling rate
 */
//=====================================================================================================================
#define ATOD_SAMPLING_RATE						12

//=====================================================================================================================

#endif
