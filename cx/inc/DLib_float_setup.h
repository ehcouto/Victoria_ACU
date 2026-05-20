/* DLib float setup header for math functionality
   Copyright 2015-2018 IAR Systems AB. 
*/
#ifndef _DLIB_FLOAT_SETUP_H
#define _DLIB_FLOAT_SETUP_H

#ifndef _SYSTEM_BUILD
  #pragma system_include
#endif

/* Low-level math types 
   (Used to contain flag-bits or small numbers.)
*/
typedef unsigned long __iar_FlagUType;
typedef signed   long __iar_FlagSType;

/* Exponent type.
 */
typedef signed   long __iar_ExpType;

/* Low-level math functions 
*/

#if _DLIB_ONLY_C89
#error C89!
#endif

#pragma inline=forced
__EFF_NE __intrinsic unsigned long __iar_get32(float f)
{
  return *(unsigned long *)&f;
}

#pragma inline=forced
__EFF_NE __intrinsic float __iar_set32(unsigned long l)
{
  return *(float *)&l;
}

#define _FLT_MAX_EXP 0xFF
#define _FLT_BIAS    0x7E
#define _FLT_MANT    23

#if __DOUBLE_SIZE__ == 8
#pragma inline=forced
__EFF_NE __intrinsic unsigned long long __iar_get64(double d)
{
  return *(unsigned long long *)&d;
}

#pragma inline=forced
__EFF_NE __intrinsic unsigned long __iar_geth64(double d)
{
#if __BIG_ENDIAN__
  return ((unsigned long *)&d)[0];
#else
  return ((unsigned long *)&d)[1];
#endif
}

#pragma inline=forced
__EFF_NE __intrinsic double __iar_set64(unsigned long long ll)
{
  return *(double *)&ll;
}

#define _DBL_MAX_EXP 0x7FF
#define _DBL_BIAS    0x3FE
#define _DBL_MANT    52
#endif


/*
   Return the signbit (without NaN-check).
 */
__EFF_NE __intrinsic unsigned long __iar_signbit32(float _x);

__EFF_NE __intrinsic float __iar_copysign32(float _x, float _y);

/*
Return 0 if x is INF or NaN, !0 if subnormal, normal, or 0.
It may return any integer type.
*/
#pragma inline=forced
static __intrinsic unsigned long __iar_isfinite32(float _x)
{
  unsigned long e = __iar_get32(_x);
  return ((e >> 23) & 0xFF) != _FLT_MAX_EXP;
}

/*
Return !0 if NaN, else 0.
It may return any integer type.
*/
#pragma inline=forced
static  __intrinsic unsigned long __iar_isnan32(float _x)
{
  unsigned long n = __iar_get32(_x);
  /* Extract exponent and mantissa-part */
  unsigned long e = (n >> 23) & 0xFF;
  unsigned long m = n & 0x7FFFFFUL;
  return e == _FLT_MAX_EXP && m;
}

/*
Return !0 if INF, else 0. Do not need to check for NaN.
It may return any integer type.
*/
#pragma inline=forced
static  __intrinsic unsigned long __iar_isinf32(float _x)
{
  unsigned long n = __iar_get32(_x);
  /* Extract exponent and mantissa-part */
  unsigned long e = (n >> 23) & 0xFF;
  unsigned long m = n & 0x7FFFFFUL;
  return e == _FLT_MAX_EXP && !m;
}

/*
Return !0 if +/-0, else 0. Do not need to check for NaN.
It may return any integer type.
*/
#pragma inline=forced
static  __intrinsic unsigned long __iar_iszero32(float _x)
{
  unsigned long n = __iar_get32(_x);
  /* Extract exponent and mantissa-part */
  unsigned long e = (n >> 23) & 0xFF;
  unsigned long m = n & 0x7FFFFFUL;
  return !e && !m;
}

/*
Return !0 if normal, else 0. Do not need to check for NaN.
It may return any integer type.
*/
#pragma inline=forced
static  __intrinsic unsigned long __iar_isnormal32(float _x)
{
  unsigned long n = __iar_get32(_x);
  /* Extract exponent */
  unsigned long e = (n >> 23) & 0xFF;
  return  e != _FLT_MAX_EXP && e;
}

/*
Return !0 if subnormal, else 0. Do not need to check for NaN.
It may return any integer type.
*/
#pragma inline=forced
static  __intrinsic unsigned long __iar_issubnormal32(float _x)
{
  unsigned long n = __iar_get32(_x);
  /* Extract exponent and mantissa-part */
  unsigned long e = (n >> 23) & 0xFF;
  unsigned long m = n & 0x7FFFFFUL;
  return !e && m;
}

__EFF_NE __intrinsic unsigned long __iar_fmagn32(float);

/*
Macro definitions of the above to improve speed. 
__iar_fmagn32 is implemented with a left shift, so the constants are shifted too.
*/
#define __iar_isfinite32(X) (__iar_fmagn32(X) < 0xFF000000UL)
#define __iar_isnan32(X) (__iar_fmagn32(X) > 0xFF000000UL)
#define __iar_isinf32(X) (__iar_fmagn32(X) == 0xFF000000UL)
#define __iar_iszero32(X) (__iar_fmagn32(X) == 0UL)
#define __iar_isnormal32(X) (__iar_isfinite32(X) && __iar_fmagn32(X) >= 0x1000000UL)
#define __iar_issubnormal32(X) (__iar_fmagn32(X) < 0x1000000UL && !__iar_iszero32(X))


#if __DOUBLE_SIZE__ == 8

  __EFF_NE __intrinsic unsigned long __iar_signbit64(double _x);
  __EFF_NE __intrinsic double __iar_copysign64(double _x, double _y);

  #pragma inline=forced
  static __intrinsic unsigned long __iar_isfinite64(double _x)
  {
    unsigned long e = __iar_geth64(_x);
    return ((e >> 20) & 0x7FF) != _DBL_MAX_EXP;
  }

  #pragma inline=forced
  static __intrinsic unsigned long __iar_isnan64(double _x)
  {
    unsigned long long n = __iar_get64(_x);
    /* Extract exponent and mantissa-part */
    unsigned long      e = (unsigned long)(n >> 52) & 0x7FF;
    unsigned long long m = n & 0x000FFFFFFFFFFFFFULL;
    return e == _DBL_MAX_EXP && m;
  }

  #pragma inline=forced
  static __intrinsic unsigned long __iar_isinf64(double _x)
  {
    unsigned long long n = __iar_get64(_x);
    /* Extract exponent and mantissa-part */
    unsigned long e = (unsigned long)(n >> 52) & 0x7FF;
    unsigned long m = n & 0x000FFFFFFFFFFFFFULL;
    return e == _DBL_MAX_EXP && !m;
  }

  #pragma inline=forced
  static __intrinsic unsigned long __iar_iszero64(double _x)
  {
    unsigned long long n = __iar_get64(_x);
    /* Extract exponent and mantissa-part */
    unsigned long e = (unsigned long)(n >> 52) & 0x7FF;
    unsigned long long m = n & 0x000FFFFFFFFFFFFFULL;
    return !e && !m;
  }

  #pragma inline=forced
  static __intrinsic unsigned long __iar_isnormal64(double _x)
  {
    unsigned long n = __iar_geth64(_x);
    /* Extract exponent */
    unsigned long e = (n >> 20) & 0x7FF;
    return  e != _DBL_MAX_EXP && e;
  }

  #pragma inline=forced
  static __intrinsic unsigned long __iar_issubnormal64(double _x)
  {
    unsigned long long n = __iar_get64(_x);
    /* Extract exponent and mantissa-part */
    unsigned long e = (unsigned long)(n >> 52) & 0x7FF;
    unsigned long long m = n & 0x000FFFFFFFFFFFFFULL;
    return !e && m;
  }

  /*
  __iar_fmagn64 is implemented with a left shift, so the constants are shifted too.
  */
  __EFF_NE __intrinsic unsigned long long __iar_fmagn64(double);

  #define __iar_isfinite64(X) (__iar_fmagn64(X) < 0xFFE0000000000000ULL)
  #define __iar_isnan64(X) (__iar_fmagn64(X) > 0xFFE0000000000000ULL)
  #define __iar_isinf64(X) (__iar_fmagn64(X) == 0xFFE0000000000000ULL)
  #define __iar_iszero64(X) (__iar_fmagn64(X) == 0ULL)
  #define __iar_isnormal64(X) (__iar_isfinite64(X) && __iar_fmagn64(X) >= 0x0020000000000000ULL)
  #define __iar_issubnormal64(X) (__iar_fmagn64(X) < 0x0020000000000000ULL && !__iar_iszero64(X))

#endif


#endif /* _DLIB_FLOAT_SETUP_H */
