/* time32.h standard header for time 32-bit implementation */
/* Copyright 2003-2017 IAR Systems AB. */
#ifndef _TIME32
#define _TIME32

#ifndef _SYSTEM_BUILD
  #pragma system_include
#endif

#include <ycheck.h>
#include <yvals.h>
#include <ysizet.h>

#if __RXABI_PORTABILITY_INTERNAL_LEVEL
  #ifndef __RXABI_PORTABLE
    #define __RXABI_PORTABLE
  #endif

  _EXTERN_C
    _DLIB_CONST_ATTR extern int const __rxabi_CLOCKS_PER_SEC;
  _EXTERN_C_END
  #define CLOCKS_PER_SEC  (_GLB __rxabi_CLOCKS_PER_SEC)
#else
  #define CLOCKS_PER_SEC  1
#endif

#if  _DLIB_SUPPORT_FOR_RXABI
  #if _DLIB_TIME_USES_LONG
    typedef signed long  __time32_t;
    typedef signed long  clock_t;
  #else
    typedef unsigned int __time32_t;
    typedef unsigned int clock_t;
  #endif
#else
  typedef signed long    __time32_t;
  typedef signed long    clock_t;
#endif

typedef __time32_t       time_t;

#define TIME_UTC 1

struct tm
{       /* date and time components */
  int tm_sec;
  int tm_min;
  int tm_hour;
  int tm_mday;
  int tm_mon;
  int tm_year;
  int tm_wday;
  int tm_yday;
  int tm_isdst;
  #if  _DLIB_SUPPORT_FOR_RXABI
    int __BSD_bug_filler1;
    int __BSD_bug_filler2;
  #endif
};

struct __timespec32
{
  __time32_t tv_sec;
  long tv_nsec;
};

struct timespec
{
  time_t tv_sec;
  long tv_nsec;
};

#ifndef NULL
  #define NULL   _NULL
#endif

#if __STDC_WANT_LIB_EXT1__ == 1
  #if !defined(_ERRNO_T)
    #define _ERRNO_T
    typedef int errno_t;
  #endif

  #if !defined(_RSIZE_T)
    #define _RSIZE_T
    typedef size_t rsize_t;
  #endif
#endif

_EXTERN_C
  /* low-level functions */
  __ATTRIBUTES time_t time(time_t *);

  /* declarations */
  __DEPREC_ATTRS char *          asctime(const struct tm *);
  __ATTRIBUTES   clock_t         clock(void);
  __DEPREC_ATTRS char *          ctime(const time_t *);
  __EFF_NE __ATTRIBUTES double   difftime(time_t, time_t);
  __DEPREC_ATTRS struct tm *     gmtime(const time_t *);
  __DEPREC_ATTRS struct tm *     localtime(const time_t *);
  __ATTRIBUTES   time_t          mktime(struct tm *);
  __ATTRIBUTES   int             timespec_get(struct timespec *, int);

  #if !__RXABI_PORTABILITY_INTERNAL_LEVEL
    __ATTRIBUTES __time32_t      __time32(__time32_t *);
    __ATTRIBUTES char *          __ctime32(const __time32_t *);
    __EFF_NE __ATTRIBUTES double __difftime32(__time32_t, __time32_t);
    __ATTRIBUTES struct tm *     __gmtime32(const __time32_t *);
    __ATTRIBUTES struct tm *     __localtime32(const __time32_t *);
    __ATTRIBUTES __time32_t      __mktime32(struct tm *);
    __ATTRIBUTES int             __timespec_get32(struct __timespec32 *, int);
  #endif
  __ATTRIBUTES size_t              strftime(char *_Restrict, size_t,
                                            const char *_Restrict,
                                            const struct tm *_Restrict);
_EXTERN_C_END

#if _DLIB_TIME_USES_64_DEFAULT
  #if __RXABI_PORTABILITY_INTERNAL_LEVEL
    #error "Faulty configuration of time.h"
  #endif

  /* C inline definitions */
  #define time(p)                __time32(p)
  #define ctime(p)               __ctime32(p)
  #define difftime(t1, t2)       __difftime32(t1, t2)
  #define gmtime(p)              __gmtime32(p)
  #define localtime(p)           __localtime32(p)
  #define mktime(p)              __mktime32(p)
  #define timespec_get(ts, base) __timespec_get32(ts, base)
#endif

#if __STDC_WANT_LIB_EXT1__ == 1
  _EXTERN_C
    __ATTRIBUTES errno_t        asctime_s(char *, rsize_t, const struct tm *);
    __ATTRIBUTES errno_t        ctime_s(char *, rsize_t, const time_t *);
    __ATTRIBUTES struct tm *    gmtime_s(const time_t *_Restrict,
                                         struct tm *_Restrict);
    __ATTRIBUTES struct tm *    localtime_s(const time_t *_Restrict,
                                            struct tm *_Restrict);
    #if !__RXABI_PORTABILITY_INTERNAL_LEVEL
      __ATTRIBUTES errno_t      __ctime_s32(char *, rsize_t,
                                            const __time32_t *);
      __ATTRIBUTES struct tm *  __gmtime_s32(const __time32_t *_Restrict,
                                             struct tm *_Restrict);
      __ATTRIBUTES struct tm *  __localtime_s32(const __time32_t *_Restrict,
                                                struct tm *_Restrict);
    #endif
  _EXTERN_C_END

  #if _DLIB_TIME_USES_64_DEFAULT
    #define ctime_s(p, rs, tp)   __ctime_s32(p, rs, tp)
    #define gmtime_s(tp, tmp)    __gmtime_s32(tp, tmp)
    #define localtime_s(tp, tmp) __localtime_s32(tp, tmp)
  #endif
#endif /* __STDC_WANT_LIB_EXT1__ == 1 */

#endif /* _TIME32 */

/*
 * Copyright (c) by P.J. Plauger. All rights reserved.
 * Consult your license regarding permissions and restrictions.
V6.50:0576 */
