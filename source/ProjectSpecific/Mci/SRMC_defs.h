/**
 *  @file       SRMC_defs.h
 *  @defgroup   CLASS_B
 *  @brief      Class B relevant defines for SR Motor Control
 *
 *---------------------------------------------------------------------------------------------------------------------
 *------------------- Copyright 2019.  Whirlpool Corporation.  All rights reserved - CONFIDENTIAL ---------------------
 *---------------------------------------------------------------------------------------------------------------------
 */

#ifndef SRMC_DEFS_H_
#define SRMC_DEFS_H_



// MANDATORY SECTION - begin //
// ARYA V0

#define BASE_VOLTAGE                        255.796825f            //!< [V] base of voltage
#define BASE_VOLTAGE_BUS                    (BASE_VOLTAGE*1.7320508075688772935274463415059f)

#define BASE_CURRENT                        2.498f              //!< [A] Base current

// duplicated class A macros to manipulate class B stuff
#define SRMC__REAL2IQ(value, base, format)    (((value) * (1 << (format)))/(base))
#define SRMC__IQ2REALF(value, base, format)   (((value) * (float)(base)) / (float)(1<<(format)))
#define SRMC__FILTER_CALC(new_input, sum, shift) (sum += (-sum>>shift) + new_input)
#define SRMC__FILTER_GET_FILTERED_VAR(sum, shift) (sum>>shift)


// MANDATORY SECTION - end //
// Current reading strategy  -- Third Current reconstruction strategy
//#define SR_THIRD_CURRENT_RECONSTRUCTION // comment this line to disable it (standard 3 currents reading)

// Debug macros
//#define DISABLE_INVERTER_CHECK
//#define SKIP_MOTOR_MOVING_CHECK

#endif /* SRMC_DEFS_H_ */
