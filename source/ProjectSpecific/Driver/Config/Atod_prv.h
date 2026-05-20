/**
 *  @file
 *  @defgroup   CLASS_B
 *  @brief      Contains Class B related configuration parameters for the RX24T Atod GDM
 *
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2015-$Date$. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
//-----------------------------------------------------------------------------------------------------------------------
#ifndef ATOD_PRV_H_
	#define ATOD_PRV_H_

//=====================================================================================================================
//-------------------------------------- CLASS B Configuration Parameter-----------------------------------------------
//=====================================================================================================================
/**
 *    @brief  - Defines the reference voltage supplied for the ADC_TEST_PORT for testing the ADC Channel.
 *    @details- Define the exact voltage (in terms of millivolts) provided for the Microcontroller.
 *
 *    @param  - 0000L to 5000L
 *
 *    @note -   //If the reference voltage supplied for the ADC Engine is 5.0v then-
 *              "#define ATOD_VREF_IN_MILLIVOLTS          5000L"
 *
 *              //If the reference voltage supplied for the ADC Engine is 2.0v then-
 *              "#define ATOD_VREF_IN_MILLIVOLTS          2000L"
 *
 *              //If the reference voltage supplied for the ADC Engine is 3.6v then-
 *              "#define ATOD_VREF_IN_MILLIVOLTS          3600L"
 */
//=====================================================================================================================
#define ATOD_VREF_IN_MILLIVOLTS                        5000L

//=====================================================================================================================
/**
 *    @brief  - Defines the output voltage range of the “Internal on-chip reference voltage” in terms of mile volt.
 *    @details- Atod module reads the “Internal on-chip reference voltage” outputs periodically to make sure the functionality
 *              of the ADC and ADC engine  are working fine.
 *              The Internal on-chip reference voltage output is connected to the ADC_VREF_CHANNEL(user can define the any available channel).
 *              It uses the 12-bit resolution.
 *				For RX24T series On-chip voltage reference is in the range of 0v to 1.65v
 *				A/D internal reference voltage
 *				Min 1.35v
 *				Typical: 1.43v
 *				Max:1.50 V
 *
 *    @param  - For ATOD_MIN_TEST_REF_IN_MILLIVOLTS - 0   to 1540
 *              For ATOD_MAX_TEST_REF_IN_MILLIVOLTS - 1100   to 2500
 *
 *              The Internal Power block requires constant voltage supply.
 *              If the supply voltage fluctuates then user has to take care of the ranges by adjusting
 *              the above macro reference value. For better understanding please refer the below examples
 *
 *    @note -   For (RX24T)the constant On-chip voltage reference 1.43v so the macro value should be
 *              "#define ATOD_VREF_IN_MILLIVOLTS                              5000L"
 *              "#define ATOD_MAX_TEST_MIN_REF_IN_MILLIVOLTS                  1350"   (1.35v)
 *              "#define ATOD_MAX_TEST_MAX_REF_IN_MILLIVOLTS                  1500"   (1.5v)
 *              "#define ATOD_MIN_TEST_MIN_REF_IN_MILLIVOLTS                     0"
 *              "#define ATOD_MIN_TEST_MAX_REF_IN_MILLIVOLTS                   500"
 *
 *
 */
//=====================================================================================================================
#define ATOD_MAX_TEST_MIN_REF_IN_MILLIVOLTS               1350
#define ATOD_MAX_TEST_MAX_REF_IN_MILLIVOLTS               1500

#define ATOD_MIN_TEST_MIN_REF_IN_MILLIVOLTS               0
#define ATOD_MIN_TEST_MAX_REF_IN_MILLIVOLTS               500

//=====================================================================================================================
/**
 *    @brief  - Maximum de-bounce counter value for invalid reference voltage detection.
 *    @details- When the ADC get stuck then the de-bounce counter starts incrementing and
 *              whenever the counter reaches to the above macro value it throws an ATOD_STUCK_EXCEPTION.
 *
 *    @param  - 1/2/3/4
 *
 *    @note -   "#define MAX_INTERNAL_REF_DEBOUNCE          5"
 *              "#define MAX_INTERNAL_REF_DEBOUNCE          10"
 */
//=====================================================================================================================
#define MAX_INTERNAL_REF_DEBOUNCE                       5

//=====================================================================================================================
/**
 *    @brief  - Atod Channel check max ADC delta threshold
 *    @details- When the ADC mux channel test enabled for Class-B it performs two Atod reading on that channel,
 *    			one with Precharge enable, the other with Discharge enabled.
 *    			The difference between these two readings shall be less than ATOD_CHANNEL_CHECK_MAX_DELTA_ADC
 *    			(it refer to peripheral 12-bit ADC) to pass the test.
 *    			Theoretically these two readings should be identical, but a delta is acceptable due to capacitive
 *    			effect of the circuit board.
 *
 *    @param  - 0-4095
 *
 */
//=====================================================================================================================
#define ATOD_CHANNEL_CHECK_MAX_DELTA_ADC          	400

//=====================================================================================================================
/**
 *    @brief  - Maximum de-bounce counter value for Class-b ADC test reference voltage detection.
 *    @details- When the ADC mux channel test enabled for Class-B then the de-bounce counter starts incrementing and
 *              whenever the counter reaches to the above macro value it calls Atod__BlockingStartRead(ADC_VREF_CHANNEL).
 *              to reduce the ADC bus traffic
 *
 *    @param  - 1/2/3/4
 *
 *    @note -   "#define MAX_ADCMUX_CHECK_DEBOUNCE          5"
 *              "#define MAX_ADCMUX_CHECK_DEBOUNCE          10"
 */
//=====================================================================================================================
#define MAX_ADCMUX_CHECK_DEBOUNCE                       10



//=====================================================================================================================
/**
 *    @brief  - Enable S12AD and S12AD1 peripheral
 *    @details- RX24T has three ADC units, two of them (S12AD and S12AD1) more suitable for Motor application
 *    			so they are optional, while S12AD2 is always enabled.
 *    			If the board shall use AD channels associated to S12AD or S12AD1, those peripheral shall be enabled.
 *
 *    @param  - ENABLED / DISABLED
 *
 *    @note -   "#define ATOD_ENABLE_AD									DISABLED"
 *              "#define ATOD_ENABLE_AD1								DISABLED"
 */
//=====================================================================================================================
#define		ATOD_ENABLE_AD								ENABLED
#define		ATOD_ENABLE_AD1								DISABLED

#endif // SRGPIO_PRV_H_
