/********************************************************************************/
/* RX FAMILY C/C++ Compiler                                                     */
/* Copyright (C) 2007 Renesas Technology Corp. and Renesas Solutions Corp.      */
/* All Rights Reserved.                                                         */
/********************************************************************************/

#ifndef _MACHINE
#define _MACHINE

#ifndef _SYSTEM_BUILD
#pragma system_include
#endif

#include <intrinsics.h>

__intrinsic unsigned long  _builtin_max(unsigned long data1, unsigned long data2);
__intrinsic unsigned long  _builtin_min(unsigned long data1, unsigned long data2);
__intrinsic void           _builtin_set_isp(unsigned long data);
__intrinsic unsigned long  _builtin_get_isp();
__intrinsic void           _builtin_set_usp(unsigned long data);
__intrinsic unsigned long  _builtin_get_usp();
__intrinsic void           _builtin_set_bpc(unsigned long data);
__intrinsic unsigned long  _builtin_get_bpc();
__intrinsic void           _builtin_set_bpsw(unsigned long data);
__intrinsic unsigned long  _builtin_get_bpsw();
__intrinsic void           _builtin_set_fpsw(unsigned long data);
__intrinsic unsigned long  _builtin_get_fpsw();
__intrinsic void           _builtin_set_psw(unsigned long data);
__intrinsic unsigned long  _builtin_get_psw();
__intrinsic unsigned long  _builtin_revl(unsigned long);
__intrinsic unsigned long  _builtin_revw(unsigned long);
__intrinsic unsigned long  _builtin_rolc(unsigned long);
__intrinsic unsigned long  _builtin_rorc(unsigned long);
__intrinsic unsigned long  _builtin_rotl(unsigned long, unsigned long);
__intrinsic unsigned long  _builtin_rotr(unsigned long, unsigned long);
__intrinsic void           _builtin_xchg(signed long *, signed long *);
__intrinsic long long      _builtin_rmpab(long long, unsigned long, signed char *, signed char *);
__intrinsic long long      _builtin_rmpaw(long long, unsigned long, short *, short *);
__intrinsic long long      _builtin_rmpal(long long, unsigned long, long *, long *);

#define max(data1, data2)                _builtin_max(data1, data2)
#define min(data1, data2)                _builtin_min(data1, data2)
#define revl(data)                       _builtin_revl(data)
#define revw(data)                       _builtin_revw(data)
#define xchg(data1, data2)               _builtin_xchg(data1, data2)
#define rmpab(init, count, addr1, addr2) _builtin_rmpab(init, count, addr1, addr2)
#define rmpaw(init, count, addr1, addr2) _builtin_rmpaw(init, count, addr1, addr2)
#define rmpal(init, count, addr1, addr2) _builtin_rmpal(init, count, addr1, addr2)
#define rolc(data)                       _builtin_rolc(data)
#define rorc(data)                       _builtin_rorc(data)
#define rotl(data, num)                  _builtin_rotl(data, num)
#define rotr(data, num)                  _builtin_rotr(data, num)
#define brk()                            __break()
#define int_exception(num)               __software_interrupt(num)
#define wait()                           __wait_for_interrupt()
#define nop()                            __no_operation()
#define set_ipl(level)                   __set_interrupt_level(level)
#define get_ipl()                        __get_interrupt_level()
#define set_psw(data)                    _builtin_set_psw(data)
#define get_psw()                        _builtin_get_psw()
#define set_fpsw(data)                   _builtin_set_fpsw(data)
#define get_fpsw()                       _builtin_get_fpsw()
#define set_usp(data)                    _builtin_set_usp(data)
#define get_usp()                        _builtin_get_usp()
#define set_isp(data)                    _builtin_set_isp(data)
#define get_isp()                        _builtin_get_isp()
#define set_intb(data)                   __set_interrupt_table(data)
#define get_intb()                       __get_interrupt_table()
#define set_bpsw(data)                   _builtin_set_bpsw(data)
#define get_bpsw()                       _builtin_get_bpsw()
#define set_bpc(data)                    _builtin_set_bpc(data)
#define get_bpc()                        _builtin_get_bpc()
#define set_fintv(data)                  __set_FINTV_register(data)
#define get_fintv()                      __get_FINTV_register()

#endif
