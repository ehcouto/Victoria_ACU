/* DLib internal float setup header for math functionality
   Copyright 2015-2018 IAR Systems AB. 
*/
#ifndef _DLIB_FLOAT_SETUP_INTERNAL_H
#define _DLIB_FLOAT_SETUP_INTERNAL_H

/*
  Possible Overrides
  (All in a packet must be overrided or not.)
*/

/* Overrides on the trigonometrics (sin, cos, and tan) defaults */
/* Default */
   #define _DLIB_trigonometric_IS_DEFAULT
/* or accurate
   #define _DLIB_trigonometric_accurate_IS_DEFAULT
   or small
   #define _DLIB_trigonometric_small_IS_DEFAULT
*/

/* Overrides on the exp-pow defaults */
/* Default */
   #define _DLIB_exp_pow_IS_DEFAULT
/* or accurate
   #define _DLIB_exp_pow_accurate_IS_DEFAULT
   or small
   #define _DLIB_exp_pow_small_IS_DEFAULT
*/

/* Overrides on the logx defaults */
/* Default */
   #define _DLIB_log_IS_DEFAULT
/* or small
   #define _DLIB_log_small_IS_DEFAULT
*/

#include <DLib_float_setup.h>

/* Low-level math functions 
*/

#pragma inline=forced
__EFF_NE __intrinsic unsigned long __iar_isnotfinite_or_zero32(float _x)
{
  return !__iar_isfinite32(_x) || __iar_iszero32(_x);
}

/*
Scale and trunc. Must not be called with NaN or INF.
It may return any integer type.

The function removes fraction bits from the mantissa of the
input float and then returns it. The exp parameter adds a scale
for the fraction removal.
*/
#pragma inline=forced
__EFF_NE __intrinsic float __iar_trunc32(float _x, long exp)
{
  unsigned long n = __iar_get32(_x);
  /* Extract exponent and mantissa-part */
  long e = (n >> 23) & 0xFF;
  unsigned long m = n & 0x7FFFFFUL;

#if __SUBNORMAL_FLOATING_POINTS__
  if (!e && !m)
#else
  if (!e)
#endif
  {
    return _x;
  }

  /* Calculate number of fraction bits in the mantissa, by
  taking mantissa-size + 1 - (true-exponent + input-scale).
  */
  e = _FLT_BIAS + 1 + _FLT_MANT - e - exp;
  if (e <= 0)
  {
    /* The exponent is large enough for the mantissa to not have
    any fraction bits. Return input-value.
    */
    return _x;
  }

  if ((_FLT_MANT + 1) <= e)
  {
    /* The exponent is small enough for the mantissa to contain
    only fraction bits. Return 0 * input-value.
    */
    return __iar_set32(n & 0x80000000UL);
  }
  /* Strip out fraction bits from the mantissa (e is [1, 23]) */
  n ^= n & ((1UL << e) - 1);
  return __iar_set32(n);
}
#pragma inline=forced
__EFF_NE __intrinsic float __iar_trunc_0_32(float _x)
{
  return __iar_trunc32(_x, 0);
}

/*
Scale. Must not be called with NaN or INF.

Add the exponent parameter to the floating point parameter
and return it.
*/
#pragma inline=forced
__EFF_NE __intrinsic float  __iar_scale32(float  _x, long lexp)
{
  unsigned long n = __iar_get32(_x);
  /* Extract exponent and mantissa-part */
  long e = (long)(n >> 23) & 0xFF;
  unsigned long m = n & 0x007FFFFFUL;

  n &= 0x80000000UL;

  if (!e)
  {
#if !__SUBNORMAL_FLOATING_POINTS__
    /* zero */
    return _x;
#else /* !__SUBNORMAL_FLOATING_POINTS__ */
    if (!m)
    {
      /* zero */
      return _x;
    }

    /* Normalize subnormal */
    e = 1;
    do
    {
      /* Shift mantissa left one step. */
      m <<= 1;
      --e;
    } while (!(m & 0x00800000UL));
    m &= 0xFF7FFFFFUL;  // utilize BCLR instruction
#endif /* __SUBNORMAL_FLOATING_POINTS__ */
  }

  if (0 < lexp && _FLT_MAX_EXP - e <= lexp)
  { /* overflow, return +/-INF */
    return __iar_set32(n | 0x7F800000UL);
  }

  if (0 < lexp + e)
  { /* finite result, repack */
    return __iar_set32(n | m | (lexp + e) << 23);
  }

  /* denormalized, scale */
#if !__SUBNORMAL_FLOATING_POINTS__
  return __iar_set32(n);
#else
  lexp += e - 1;
  if (lexp < -(1 + _FLT_MANT) || 0 <= lexp)
  { /* underflow, return +/-0 */
    return __iar_set32(n);
  }

  /* nonzero, align fraction */
  m |= 1UL << 23; /* Add implicit 1 */
  unsigned long psx = 0;
  if (-lexp)
  { /* scale by bits */
    psx = m << (32 + lexp);
    m >>= -lexp;
  }
  if (0x80000000UL < psx || 0x80000000UL == psx && (m & 0x1UL))
  { /* round up */
    ++m;
  }
  else if (!m)
  { /* zero */
  }
  return __iar_set32(n | m);
#endif /* __SUBNORMAL_FLOATING_POINTS__ */
}

/*
Unscale. Must not be called with NaN or INF.

Split the floating point parameter into a float in the range
[1/2, 1[ and return it. Return the resulting exponent in the
second paraameter.
*/
#pragma inline=forced
__EFF_NE __intrinsic float  __iar_unscale32(float  _x, long *exp)
{
  unsigned long n = __iar_get32(_x);
  /* Extract exponent and mantissa-part */
  long e = (long)(n >> 23) & 0xFF;
  unsigned long m = n & 0x007FFFFFUL;

  if (!e)
  {
#if !__SUBNORMAL_FLOATING_POINTS__
    *exp = 0;
    return _x;
#else /*  !__SUBNORMAL_FLOATING_POINTS__ */
    if (!m)
    {
      *exp = 0;
      return _x;
    }

    /* Normalize */
    e = 1;
    do
    {
      /* Shift mantissa left one step. */
      m <<= 1;
      --e;
    } while (!(m & 0x00800000UL));
    m &= 0x007FFFFFUL;
#endif /* !__SUBNORMAL_FLOATING_POINTS__*/
  }

  /* Finite, reduce to [1/2, 1) */
  m |= ((unsigned long)_FLT_BIAS << 23);
  *exp = e - _FLT_BIAS;
  return __iar_set32(n & 0x80000000UL | m);
}

/*
Set LSB (least significant bit). Must not be called with NaN or INF.
*/
#pragma inline=forced
__EFF_NE __intrinsic float  __iar_setlsb32(float _x)
{
  return __iar_set32(__iar_get32(_x) | 1ULL);
}

/*
Return _x with inverted signbit (without NaN-check) if _b is != 0.
_b may be any unsigned integer type.
*/
#pragma inline=forced
__EFF_NE __intrinsic float __iar_invertsign32(float _x, __iar_FlagUType _b)
{
  if (!_b)
  {
    return _x;
  }
  unsigned long n = __iar_get32(_x);
  return __iar_set32(n ^ 0x80000000UL);
}

/*
Return _x with cleared signbit (without NaN-check).
*/
#pragma inline=forced
__EFF_NE __intrinsic float __iar_clearsign32(float _x)
{
  return __iar_set32(__iar_get32(_x) & 0x7FFFFFFFUL);
}

/*
Return nexttoward (See C standard). No errno setting to be done.
Must not be called with _x or _y NaN.
*/
#pragma inline=forced
__EFF_NE __intrinsic float  __iar_nexttoward32(float _x, double _y)
{
  unsigned long m = __iar_get32(_x);
  if (__iar_isinf32(_x))
  { /* Replace Inf with largest magnitude. */
    return __iar_set32(--m);
  }

  if (__iar_iszero32(_x))
  { /* Change zero to tiny. */
#if __SUBNORMAL_FLOATING_POINTS__
    return __iar_set32(__iar_get32(_y) & 0x80000000UL | 1);
#else
    return __iar_set32(__iar_get32(_y) & 0x80000000UL | 0x00800000UL);
#endif
  }

  if (_x < _y && !__iar_signbit32(_x) || _y < _x && __iar_signbit32(_x))
  { /* Increment magnitude. */
    return __iar_set32(++m);
  }

  /* Decrement magnitude. */
  --m;
#if !__SUBNORMAL_FLOATING_POINTS__
  if (!(m & 0x7F800000UL))
  {
    return __iar_set32(m & 0x80000000UL | 0x00800000UL);
  }
#endif
  return __iar_set32(m);
}

#if __DOUBLE_SIZE__ == 8
#pragma inline=forced
__EFF_NE __intrinsic unsigned long __iar_isnotfinite_or_zero64(double _x)
{
  return !__iar_isfinite64(_x) || __iar_iszero64(_x);
}

#pragma inline=forced
__EFF_NE __intrinsic double __iar_trunc64(double _x, long exp)
{
  unsigned long long n = __iar_get64(_x);
  /* Extract exponent and mantissa-part */
  long e = (long)(n >> 52) & 0x7FF;
  unsigned long long m = n & 0x000FFFFFFFFFFFFFULL;

#if __SUBNORMAL_FLOATING_POINTS__
  if (!e && !m)
#else
  if (!e)
#endif
  {
    return _x;
  }

  /* Calculate number of fraction bits in the mantissa, by
  taking mantissa-size + 1 - (true-exponent + input-scale).
  */
  e = _DBL_BIAS + 1 + _DBL_MANT - e - exp;
  if (e <= 0)
  {
    /* The exponent is large enough for the mantissa to not have
    any fraction bits. Return input-value.
    */
    return _x;
  }

  if ((_DBL_MANT + 1) <= e)
  {
    /* The exponent is small enough for the mantissa to contain
    only fraction bits. Return 0 * input-value.
    */
    return __iar_set64(n & 0x8000000000000000ULL);
  }
  /* Strip out fraction bits from the mantissa (e is [1, 23]) */
  n ^= n & ((1ULL << e) - 1);
  return __iar_set64(n);
  }
#pragma inline=forced
__EFF_NE __intrinsic double __iar_trunc_0_64(double _x)
{
  return __iar_trunc64(_x, 0);
}

#pragma inline=forced
__EFF_NE __intrinsic double __iar_scale64(double _x, long lexp)
{
  unsigned long long n = __iar_get64(_x);
  /* Extract exponent and mantissa-part */
  long e = (long)(n >> 52) & 0x7FF;
  unsigned long long m = n & 0x000FFFFFFFFFFFFFULL;

  n &= 0x8000000000000000ULL;

  if (!e)
  {
#if !__SUBNORMAL_FLOATING_POINTS__
    /* zero */
    return _x;
#else /* !__SUBNORMAL_FLOATING_POINTS__ */
    if (!m)
    {
      /* zero */
      return _x;
    }

    /* Normalize subnormal */
    e = 1;
    do
    {
      /* Shift mantissa left one step. */
      m <<= 1;
      --e;
    } while (!(m & 0x0010000000000000ULL));
    m &= 0x000FFFFFFFFFFFFFULL;
#endif /* __SUBNORMAL_FLOATING_POINTS__ */
  }

  if (0 < lexp && _DBL_MAX_EXP - e <= lexp)
  { /* overflow, return +/-INF */
    return __iar_set64(n | 0x7FF0000000000000ULL);
  }

  if (-e < lexp)
  { /* finite result, repack */
    return __iar_set64(n | m | (unsigned long long)(lexp + e) << 52);
  }

  /* denormalized, scale */
#if !__SUBNORMAL_FLOATING_POINTS__
  return __iar_set64(n);
#else
  lexp += e - 1;
  if (lexp < -(1 + _DBL_MANT) || 0 <= lexp)
  { /* underflow, return +/-0 */
    return __iar_set64(n);
  }

  /* nonzero, align fraction */
  m |= 1ULL << 52; /* Add implicit 1 */
  unsigned long long psx = 0;
  if (-lexp)
  { /* scale by bits */
    psx = m << (64 + lexp);
    m >>= -lexp;
  }
  if (0x8000000000000000ULL < psx
    || 0x8000000000000000ULL == psx && (m & 0x1ULL))
  { /* round up */
    ++m;
  }
  else if (!m)
  { /* zero */
  }
  return __iar_set64(n | m);
#endif /* __SUBNORMAL_FLOATING_POINTS__ */
}

#pragma inline=forced
__EFF_NE __intrinsic double __iar_unscale64(double _x, long *exp)
{
  unsigned long long n = __iar_get64(_x);
  /* Extract exponent and mantissa-part */
  long e = (long)(n >> 52) & 0x7FF;
  unsigned long long m = n & 0x000FFFFFFFFFFFFFULL;

  if (!e)
  {
#if !__SUBNORMAL_FLOATING_POINTS__
    *exp = 0;
    return _x;
#else /*  !__SUBNORMAL_FLOATING_POINTS__ */
    if (!m)
    {
      *exp = 0;
      return _x;
    }

    /* Normalize */
    e = 1;
    do
    {
      /* Shift mantissa left one step. */
      m <<= 1;
      --e;
    } while (!(m & 0x0010000000000000ULL));
    m &= 0x000FFFFFFFFFFFFFULL;
#endif /* !__SUBNORMAL_FLOATING_POINTS__*/
  }

  /* finite, reduce to [1/2, 1) */
  m |= ((unsigned long long)_DBL_BIAS << 52);
  *exp = e - _DBL_BIAS;
  return __iar_set64(n & 0x8000000000000000ULL | m);
}

#pragma inline=forced
__EFF_NE __intrinsic double __iar_setlsb64(double _x)
{
  return __iar_set64(__iar_get64(_x) | 1ULL);
}

#pragma inline=forced
__EFF_NE __intrinsic double __iar_invertsign64(double _x, __iar_FlagUType _b)
{
  if (!_b)
  {
    return _x;
  }
  unsigned long long n = __iar_get64(_x);
  return __iar_set64(n ^ 0x8000000000000000ULL);
}

#pragma inline=forced
__EFF_NE __intrinsic double __iar_clearsign64(double _x)
{
  return __iar_set64(__iar_get64(_x) & 0x7FFFFFFFFFFFFFFFULL);
}

#pragma inline=forced
__EFF_NE __intrinsic double __iar_nexttoward64(double _x, double _y)
{
  unsigned long long m = __iar_get64(_x);
  if (__iar_isinf64(_x))
  { /* Replace Inf with largest magnitude. */
    return __iar_set64(--m);
  }

  if (__iar_iszero64(_x))
  { /* Change zero to tiny. */
#if __SUBNORMAL_FLOATING_POINTS__
    return __iar_set64(__iar_get64(_y) & 0x8000000000000000ULL | 1);
#else
    return __iar_set64(__iar_get64(_y) & 0x8000000000000000ULL
      | 0x0010000000000000ULL);
#endif
  }

  if (_x < _y && !__iar_signbit64(_x) || _y < _x && __iar_signbit64(_x))
  { /* Increment magnitude. */
    return __iar_set64(++m);
  }

  /* Decrement magnitude. */
  --m;
#if !__SUBNORMAL_FLOATING_POINTS__
  if (!(m & 0x7FF0000000000000ULL))
  {
    return __iar_set64(m & 0x8000000000000000ULL | 0x0008000000000000ULL);
  }
#endif
  return __iar_set64(m);
}
#endif



/*
  Make a comparison without checking for NaNs. Parameters may not be Nan.
*/
#pragma inline=forced
__EFF_NE __intrinsic unsigned long __iar_eq32(float _x, float _y)
{
  return _x == _y;
}
#pragma inline=forced
__EFF_NE __intrinsic unsigned long __iar_lt32(float _x, float _y)
{
  return _x < _y;
}
#pragma inline=forced
__EFF_NE __intrinsic unsigned long __iar_le32(float _x, float _y)
{
  return _x <= _y;
}
#pragma inline=forced
__EFF_NE __intrinsic unsigned long __iar_neq32(float _x, float _y)
{
  return !__iar_eq32(_x, _y);
}
#pragma inline=forced
__EFF_NE __intrinsic unsigned long __iar_gt32(float _x, float _y)
{
  return !__iar_le32(_x, _y);
}
#pragma inline=forced
__EFF_NE __intrinsic unsigned long __iar_ge32(float _x, float _y)
{
  return !__iar_lt32(_x, _y);
}

#if __DOUBLE_SIZE__ == 8
  #pragma inline=forced
  __EFF_NE __intrinsic unsigned long __iar_eq64(double _x, double _y)
  {
    return _x == _y;
  }
  #pragma inline=forced
  __EFF_NE __intrinsic unsigned long __iar_lt64(double _x, double _y)
  {
    return _x < _y;
  }
  #pragma inline=forced
  __EFF_NE __intrinsic unsigned long __iar_le64(double _x, double _y)
  {
    return _x <= _y;
  }
  #pragma inline=forced
  __EFF_NE __intrinsic unsigned long __iar_neq64(double _x, double _y)
  {
    return !__iar_eq64(_x, _y);
  }
  #pragma inline=forced
  __EFF_NE __intrinsic unsigned long __iar_gt64(double _x, double _y)
  {
    return !__iar_le64(_x, _y);
  }
  #pragma inline=forced
  __EFF_NE __intrinsic unsigned long __iar_ge64(double _x, double _y)
  {
    return !__iar_lt64(_x, _y);
  }
#endif

/*
     Multiply with various constants. Argument can't be NaN or INF.
 */
#pragma inline=forced
__EFF_NE __intrinsic float __iar_mul0_25_32(float _x)
{
#if 1
  return __iar_scale32(_x, -2);
#else
  return _x * 0.25f;
#endif
}
#pragma inline=forced
__EFF_NE __intrinsic float __iar_mul0_5_32(float _x)
{
#if 1
  return __iar_scale32(_x, -1);
#else
  return _x * 0.5f;
#endif
}
#pragma inline=forced
__EFF_NE __intrinsic float __iar_mul2_32(float _x)
{
#if 1
  return __iar_scale32(_x, 1);
#else
  return _x * 2.0f;
#endif
}
#pragma inline=forced
__EFF_NE __intrinsic float __iar_mul4_32(float _x)
{
#if 1
  return __iar_scale32(_x, 2);
#else
  return _x * 4.0f;
#endif
}

#if __DOUBLE_SIZE__ == 8
  #pragma inline=forced
  __EFF_NE __intrinsic double __iar_mul0_25_64(double _x)
  {
  #if 1
    return __iar_scale64(_x, -2);
  #else
    return _x * 0.25;
  #endif
  }
  #pragma inline=forced
  __EFF_NE __intrinsic double __iar_mul0_5_64(double _x)
  {
  #if 1
    return __iar_scale64(_x, -1);
  #else
    return _x * 0.5;
  #endif
  }
  #pragma inline=forced
  __EFF_NE __intrinsic double __iar_mul2_64(double _x)
  {
  #if 1
    return __iar_scale64(_x, 1);
  #else
    return _x * 2.0;
  #endif
  }
  #pragma inline=forced
  __EFF_NE __intrinsic double __iar_mul4_64(double _x)
  {
  #if 1
    return __iar_scale64(_x, 2);
  #else
    return _x * 4.0;
  #endif
  }
#endif

#endif /* _DLIB_FLOAT_SETUP_INTERNAL_H */
