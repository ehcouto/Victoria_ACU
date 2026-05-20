/**************************************************
 *
 * Intrinsic functions for the RX IAR Systems C/EC++ Compiler.
 *
 * Copyright 2009-2018 IAR Systems AB.
 *
 * $Revision: 10075 $
 *
 **************************************************/

#ifndef __INTRINSICS_H
#define __INTRINSICS_H

#ifndef _SYSTEM_BUILD
#pragma system_include
#endif

#include <ycheck.h>

#pragma language=save
#pragma language=extended

/*
 * The return value of "__get_interrupt_state".
 */

typedef unsigned long __istate_t;
typedef unsigned char __ilevel_t;
typedef struct { long long lo; long hi; } rmpa_t;
typedef __interrupt void (*__fast_int_f)(void);

#ifdef __cplusplus
extern "C"
{
#endif

  /* Interrupt controlling intrinsics */
  __intrinsic void __enable_interrupt(void);
  __intrinsic void __disable_interrupt(void);

  __intrinsic __istate_t __get_interrupt_state(void);
  __intrinsic void     __set_interrupt_state(__istate_t);

  __intrinsic __ilevel_t __get_interrupt_level(void);
  __intrinsic void     __set_interrupt_level(__ilevel_t);

  __intrinsic void   __wait_for_interrupt(void);
  __intrinsic void   __software_interrupt(unsigned char);

  __intrinsic void __set_FINTV_register(__fast_int_f);
  __intrinsic void __set_interrupt_table(unsigned long); /* INTB */
  __intrinsic void __set_ISP_register(unsigned long);
  __intrinsic void __set_USP_register(unsigned long);
  __intrinsic void __set_FPSW_register(unsigned long);
  __intrinsic void __set_PSW_register(unsigned long);
  __intrinsic __fast_int_f __get_FINTV_register(void);
  __intrinsic unsigned long __get_interrupt_table(void); /* INTB */
  __intrinsic unsigned long __get_ISP_register(void);
  __intrinsic unsigned long __get_USP_register(void);
  __intrinsic unsigned long __get_FPSW_register(void);
  __intrinsic unsigned long __get_PSW_register(void);

  /* Definition of __low_level_init */
  __intrinsic int  __low_level_init(void);

  /* Special instruction intrinsics */
  __intrinsic void __no_operation(void);
  __intrinsic void __illegal_opcode(void);
  __intrinsic void __break(void);
  __intrinsic void __RMPA_B(signed char * v1, signed char * v2, unsigned long n, rmpa_t * acc);
  __intrinsic void __RMPA_W(signed short * v1, signed short * v2, unsigned long n, rmpa_t * acc);
  __intrinsic void __RMPA_L(signed long * v1, signed long * v2, unsigned long n, rmpa_t * acc);

  __intrinsic signed long   __MAX(signed long, signed long);
  __intrinsic signed long   __MIN(signed long, signed long);
  __intrinsic unsigned long __REVW(unsigned long);
  __intrinsic unsigned long __REVL(unsigned long);
  __intrinsic unsigned long __ROLC(unsigned long);
  __intrinsic unsigned long __RORC(unsigned long);
  __intrinsic unsigned long __ROTL(unsigned long, unsigned long);
  __intrinsic unsigned long __ROTR(unsigned long, unsigned long);
  __intrinsic signed long   __ROUND(float);

  /* Multiply-Accumulate intrinsics */
  __intrinsic short __macw1(short * data1, short * data2, unsigned long count);
  __intrinsic short __macw2(short * data1, short * data2, unsigned long count);
  __intrinsic long  __macl(short * data1, short * data2, unsigned long count);

  /* Exchange source and destination, return the new source value */
  __intrinsic unsigned long  __exchange(unsigned long  src, unsigned long  * dst);

  /* insert a delay */
  __intrinsic void __delay_cycles(unsigned long cycles);

#if __CORE__ == __CORE_V2__

  __intrinsic float __FSQRT(float);

  /* linked move support */
  __intrinsic long __MOVLI(long *);
  __intrinsic long __MOVCO(long, long *);

#endif

  __intrinsic unsigned long __s_base(void);
  __intrinsic unsigned long __c_base(void);
  __intrinsic unsigned long __get_return_address(void);

#ifdef __cplusplus
}
#endif


#pragma language=restore

#endif /* __INTRINSICS_H */
