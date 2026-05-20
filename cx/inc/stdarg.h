/* Copyright 2018 IAR Systems AB. */

#ifndef _STDARG
#define _STDARG

#ifndef _SYSTEM_BUILD
  #pragma system_include
#endif

typedef __builtin_va_list   va_list;
#define va_start(ap, param) __builtin_va_start(ap, param)
#define va_end(ap)          __builtin_va_end(ap)
#define va_arg(ap, type)    __builtin_va_arg(ap, type)
#define va_copy(dest, src)  __builtin_va_copy(dest, src)

#endif /* _STDARG */
