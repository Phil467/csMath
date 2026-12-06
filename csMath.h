#pragma once

/**
 * @brief Elementary functions on csReal and csComplex.
 * The bodies live in this header and are forced inline.
 * The calculations are in CSMATH. The utilities are in CSMATH::CSMUTILS.
 * Real roots use Newton iteration. The complex square root is built on those roots.
 * The complex n-th root also uses Newton iteration, on the principal branch.
 * Precision is the real precision, realPrecision(), plus any extra digits carried by the argument.
 * Each thread has its own precision. Division by zero and a real outside its domain raise CSARITHMETIC::csError.
 * The same number, read as a complex, follows the principal branch.
 */

#if defined(CSMATH_STATIC)
  #define CSMATH_API
#elif defined _WIN32 || defined __CYGWIN__
  #ifdef BUILDING_CSMATH_DLL
    #define CSMATH_API __declspec(dllexport)
  #else
    #define CSMATH_API __declspec(dllimport)
  #endif
#else
  #ifdef BUILDING_CSMATH_DLL
    #define CSMATH_API __attribute__ ((visibility ("default")))
  #else
    #define CSMATH_API
  #endif
#endif

#include "csArithmetic.h"

#include <cmath>
#include <complex>
#include <cstdint>
#include <cstdio>
#include <limits>

namespace CSMATH {

/**
 * @brief Computes the square root.
 * Zero yields zero. A negative value raises CSARITHMETIC::csError.
 * @param a Real.
 * @return Square root.
 */
CS_FORCE_INLINE csReal sqrt(const csReal& a);
/**
 * @brief Computes the square root on the principal branch.
 * A non-negative real uses the real square root. A negative real yields a positive imaginary number.
 * @param a Complex.
 * @return Square root.
 */
CS_FORCE_INLINE csComplex sqrt(const csComplex& a);
/**
 * @brief Computes the cube root.
 * The sign of the real is preserved.
 * @param a Real.
 * @return Cube root.
 */
CS_FORCE_INLINE csReal cbrt(const csReal& a);
/**
 * @brief Computes the cube root.
 * A pure real uses the real cube root, including a negative value.
 * @param a Complex.
 * @return Cube root.
 */
CS_FORCE_INLINE csComplex cbrt(const csComplex& a);
/**
 * @brief Computes the n-th root.
 * A zero order or an even root of a negative raises CSARITHMETIC::csError. A negative order inverts the result.
 * @param a Real.
 * @param n Order of the root.
 * @return n-th root.
 */
CS_FORCE_INLINE csReal root(const csReal& a, long n);
/**
 * @brief Computes the n-th root on the principal branch.
 * A non-negative pure real, or an odd order, uses the real root. A negative order inverts the result.
 * @param a Complex.
 * @param n Order of the root.
 * @return n-th root.
 */
CS_FORCE_INLINE csComplex root(const csComplex& a, long n);
/**
 * @brief Computes the sine.
 * @param a Argument, in radians.
 * @return Sine.
 */
CS_FORCE_INLINE csReal sin(const csReal& a);
/**
 * @brief Computes the sine.
 * @param a Argument, in radians.
 * @return Sine.
 */
CS_FORCE_INLINE csComplex sin(const csComplex& a);
/**
 * @brief Computes the cosine.
 * @param a Argument, in radians.
 * @return Cosine.
 */
CS_FORCE_INLINE csReal cos(const csReal& a);
/**
 * @brief Computes the cosine.
 * @param a Argument, in radians.
 * @return Cosine.
 */
CS_FORCE_INLINE csComplex cos(const csComplex& a);
/**
 * @brief Computes the tangent.
 * A zero cosine raises CSARITHMETIC::csError.
 * @param a Argument, in radians.
 * @return Tangent.
 */
CS_FORCE_INLINE csReal tan(const csReal& a);
/**
 * @brief Computes the tangent.
 * A zero cosine raises CSARITHMETIC::csError.
 * @param a Argument, in radians.
 * @return Tangent.
 */
CS_FORCE_INLINE csComplex tan(const csComplex& a);
/**
 * @brief Computes the arcsine.
 * An argument outside [-1, 1] raises CSARITHMETIC::csError.
 * @param a Real.
 * @return Arcsine, in radians.
 */
CS_FORCE_INLINE csReal asin(const csReal& a);
/**
 * @brief Computes the arcsine on the principal branch.
 * A real whose absolute value is at most 1 uses the real arcsine.
 * @param a Complex.
 * @return Arcsine.
 */
CS_FORCE_INLINE csComplex asin(const csComplex& a);
/**
 * @brief Computes the arccosine.
 * An argument outside [-1, 1] raises CSARITHMETIC::csError.
 * @param a Real.
 * @return Arccosine, in radians.
 */
CS_FORCE_INLINE csReal acos(const csReal& a);
/**
 * @brief Computes the arccosine on the principal branch.
 * @param a Complex.
 * @return Arccosine.
 */
CS_FORCE_INLINE csComplex acos(const csComplex& a);
/**
 * @brief Computes the arctangent.
 * @param a Real.
 * @return Arctangent, in radians.
 */
CS_FORCE_INLINE csReal atan(const csReal& a);
/**
 * @brief Computes the arctangent on the principal branch.
 * A pure real uses the real arctangent.
 * @param a Complex.
 * @return Arctangent.
 */
CS_FORCE_INLINE csComplex atan(const csComplex& a);
/**
 * @brief Computes the angle of the vector (x, y), in (-pi, pi].
 * Two zero arguments yield zero.
 * @param y Ordinate.
 * @param x Abscissa.
 * @return Angle, in radians.
 */
CS_FORCE_INLINE csReal atan2(const csReal& y, const csReal& x);
/**
 * @brief Computes the two-argument arctangent on the principal branch.
 * Two zero arguments yield zero.
 * @param y Ordinate.
 * @param x Abscissa.
 * @return Angle.
 */
CS_FORCE_INLINE csComplex atan2(const csComplex& y, const csComplex& x);
/**
 * @brief Computes the exponential.
 * @param a Real.
 * @return Exponential.
 */
CS_FORCE_INLINE csReal exp(const csReal& a);
/**
 * @brief Computes the exponential.
 * A zero imaginary part uses the real exponential.
 * @param a Complex.
 * @return Exponential.
 */
CS_FORCE_INLINE csComplex exp(const csComplex& a);
/**
 * @brief Computes the natural logarithm.
 * A negative or zero value raises CSARITHMETIC::csError.
 * @param a Real.
 * @return Natural logarithm.
 */
CS_FORCE_INLINE csReal ln(const csReal& a);
/**
 * @brief Computes the natural logarithm on the principal branch.
 * A strictly positive real uses the real logarithm. Zero raises CSARITHMETIC::csError.
 * @param a Complex.
 * @return Natural logarithm.
 */
CS_FORCE_INLINE csComplex ln(const csComplex& a);
/**
 * @brief Computes the natural logarithm.
 * Same result as ln().
 * @param a Real.
 * @return Natural logarithm.
 */
CS_FORCE_INLINE csReal log(const csReal& a);
/**
 * @brief Computes the natural logarithm.
 * Same result as ln().
 * @param a Complex.
 * @return Natural logarithm.
 */
CS_FORCE_INLINE csComplex log(const csComplex& a);
/**
 * @brief Computes the common logarithm.
 * A negative or zero value raises CSARITHMETIC::csError.
 * @param a Real.
 * @return Common logarithm.
 */
CS_FORCE_INLINE csReal log10(const csReal& a);
/**
 * @brief Computes the common logarithm on the principal branch.
 * Zero raises CSARITHMETIC::csError.
 * @param a Complex.
 * @return Common logarithm.
 */
CS_FORCE_INLINE csComplex log10(const csComplex& a);
/**
 * @brief Computes the base-2 logarithm.
 * A negative or zero value raises CSARITHMETIC::csError.
 * @param a Real.
 * @return Base-2 logarithm.
 */
CS_FORCE_INLINE csReal log2(const csReal& a);
/**
 * @brief Computes the base-2 logarithm on the principal branch.
 * Zero raises CSARITHMETIC::csError.
 * @param a Complex.
 * @return Base-2 logarithm.
 */
CS_FORCE_INLINE csComplex log2(const csComplex& a);
/**
 * @brief Raises a real to a real power.
 * Zero to the power zero is one. A negative base with a non-integer exponent raises CSARITHMETIC::csError.
 * @param a Base.
 * @param b Exponent.
 * @return Power.
 */
CS_FORCE_INLINE csReal pow(const csReal& a, const csReal& b);
/**
 * @brief Raises a complex to a complex power.
 * Zero to the power zero is one. An integer exponent uses an integer power. Two positive reals use the real power.
 * @param a Base.
 * @param b Exponent.
 * @return Power.
 */
CS_FORCE_INLINE csComplex pow(const csComplex& a, const csComplex& b);
/**
 * @brief Computes the hyperbolic sine.
 * @param a Real.
 * @return Hyperbolic sine.
 */
CS_FORCE_INLINE csReal sinh(const csReal& a);
/**
 * @brief Computes the hyperbolic sine.
 * A zero imaginary part uses the real hyperbolic sine.
 * @param a Complex.
 * @return Hyperbolic sine.
 */
CS_FORCE_INLINE csComplex sinh(const csComplex& a);
/**
 * @brief Computes the hyperbolic cosine.
 * @param a Real.
 * @return Hyperbolic cosine.
 */
CS_FORCE_INLINE csReal cosh(const csReal& a);
/**
 * @brief Computes the hyperbolic cosine.
 * A zero imaginary part uses the real hyperbolic cosine.
 * @param a Complex.
 * @return Hyperbolic cosine.
 */
CS_FORCE_INLINE csComplex cosh(const csComplex& a);
/**
 * @brief Computes the hyperbolic tangent.
 * @param a Real.
 * @return Hyperbolic tangent.
 */
CS_FORCE_INLINE csReal tanh(const csReal& a);
/**
 * @brief Computes the hyperbolic tangent.
 * A zero hyperbolic cosine raises CSARITHMETIC::csError.
 * @param a Complex.
 * @return Hyperbolic tangent.
 */
CS_FORCE_INLINE csComplex tanh(const csComplex& a);
/**
 * @brief Computes the square root of x^2 + y^2.
 * @param x First real.
 * @param y Second real.
 * @return Hypotenuse.
 */
CS_FORCE_INLINE csReal hypot(const csReal& x, const csReal& y);
/**
 * @brief Computes the square root of the sum of the squared moduli.
 * @param x First complex.
 * @param y Second complex.
 * @return Real hypotenuse.
 */
CS_FORCE_INLINE csReal hypot(const csComplex& x, const csComplex& y);
/**
 * @brief Returns the greatest integer less than or equal to the real.
 * @param a Real.
 * @return Integer part toward negative infinity.
 */
CS_FORCE_INLINE csReal floor(const csReal& a);
/**
 * @brief Applies floor to each part.
 * @param a Complex.
 * @return Complex of the integer parts toward negative infinity.
 */
CS_FORCE_INLINE csComplex floor(const csComplex& a);
/**
 * @brief Returns the smallest integer greater than or equal to the real.
 * @param a Real.
 * @return Integer part toward positive infinity.
 */
CS_FORCE_INLINE csReal ceil(const csReal& a);
/**
 * @brief Applies ceil to each part.
 * @param a Complex.
 * @return Complex of the integer parts toward positive infinity.
 */
CS_FORCE_INLINE csComplex ceil(const csComplex& a);
/**
 * @brief Returns pi at the current real precision.
 * @return pi.
 */
CS_FORCE_INLINE csReal pi();
/**
 * @brief Returns e at the current real precision.
 * @return e.
 */
CS_FORCE_INLINE csReal e();

/**
 * @brief Internal calculation utilities. They are not part of the interface.
 */
namespace CSMUTILS {

/**
 * @brief Restores the global real precision on destruction.
 */
struct PrecRestore {
  int saved;
  PrecRestore() : saved(CSARITHMETIC::realPrecision()) {}
  ~PrecRestore() { CSARITHMETIC::setRealPrecision(saved); }
};

/**
 * @brief Holds a constant and how many decimal places are already computed.
 */
struct ConstCache {
  csReal value;
  int places;
  ConstCache() : value(0L), places(-1) {}
};

/**
 * @brief Returns the number of decimal places requested for a real.
 * @param a Real.
 * @return Number of decimal places, at least 1.
 */
CS_FORCE_INLINE int placesOf(const csReal& a)
{
  int base = CSARITHMETIC::realPrecision();
  if (base < 1)
    base = 1;
  if (a.precision > 0) {
    long long sum = (long long)base + a.precision;
    if (sum > 1000000000LL)
      sum = 1000000000LL;
    return (int)sum;
  }
  return base;
}

/**
 * @brief Returns the number of decimal places requested for two reals.
 * @param a First real.
 * @param b Second real.
 * @return Number of decimal places, at least 1.
 */
CS_FORCE_INLINE int placesOf2(const csReal& a, const csReal& b)
{
  long extra = a.precision > b.precision ? a.precision : b.precision;
  csReal probe(0L);
  probe.precision = extra > 0 ? extra : 0;
  return placesOf(probe);
}

/**
 * @brief Returns the larger precision supplement of the two reals.
 * @param a First real.
 * @param b Second real.
 * @return Supplement, or zero.
 */
CS_FORCE_INLINE long precField2(const csReal& a, const csReal& b)
{
  long extra = a.precision > b.precision ? a.precision : b.precision;
  return extra > 0 ? extra : 0;
}

/**
 * @brief Rounds to the requested number of decimal places and restores the precision field.
 * @param x Real to round.
 * @param places Number of decimal places.
 * @param precField Precision supplement to copy back.
 * @return Rounded real.
 */
CS_FORCE_INLINE csReal finish(csReal x, int places, long precField)
{
  if (places < 1)
    places = 1;
  x.precision = 0;
  CSARITHMETIC::csRoundDecimal(x, places);
  x.precision = precField > 0 ? precField : 0;
  return x;
}

/**
 * @brief Builds a real from a 64-bit integer.
 * @param v Integer.
 * @return Real equal to @p v.
 */
CS_FORCE_INLINE csReal realFromInt(long long v)
{
  if (v >= (long long)std::numeric_limits<long>::min() && v <= (long long)std::numeric_limits<long>::max())
    return csReal((long)v);
  char buf[32];
  std::snprintf(buf, sizeof(buf), "%lld", v);
  return csReal(true, buf);
}

/**
 * @brief Computes the scientific exponent, the integer part of log10 of the absolute value.
 * @param a Real.
 * @param exp10 Exponent written on output.
 * @return False when @p a is zero or has no mantissa.
 */
CS_FORCE_INLINE bool sciExpOf(const csReal& a, long long& exp10)
{
  const uint32_t* p = (const uint32_t*)a.mantissa;
  size_t n = a.mantSize;
  if (!p || n == 0)
    return false;
  while (n > 1 && p[n - 1] == 0)
    --n;
  if (n == 1 && p[0] == 0)
    return false;
  double hi;
  size_t below;
  if (n >= 2) {
    hi = (double)p[n - 1] * 4294967296.0 + (double)p[n - 2];
    below = n - 2;
  } else {
    hi = (double)p[0];
    below = 0;
  }
  double lg = std::log10(hi) + (double)below * (32.0 * std::log10(2.0));
  exp10 = (long long)std::floor(lg + 1e-12) + (long long)a.exponent;
  return true;
}

/**
 * @brief Reports whether the value is zero or smaller than 10^(-places).
 * @param t Real.
 * @param places Number of decimal places.
 * @return True when the term can be neglected.
 */
CS_FORCE_INLINE bool negligible(const csReal& t, int places)
{
  csReal u = t;
  if (u.isZero())
    return true;
  long long E = 0;
  if (!sciExpOf(u, E))
    return true;
  return E < -(long long)places - 1;
}

/**
 * @brief Drops digits past the requested decimal places.
 * @param v Real that is modified.
 * @param places Number of decimal places kept.
 */
CS_FORCE_INLINE void trimAbsolute(csReal& v, int places)
{
  if (places < 0)
    places = 0;
  if ((long long)v.exponent >= -(long long)places)
    return;
  long long drop = -(long long)v.exponent - (long long)places;
  if (drop > 0)
    v.shortenMantissa((size_t)drop);
  v.precision = 0;
}

/**
 * @brief Returns a double approximation of the leading digits.
 * @param v Real.
 * @return Approximation, or zero when @p v is zero.
 */
CS_FORCE_INLINE double leadingDouble(const csReal& v)
{
  csReal t = v;
  t.precision = 0;
  long long E = 0;
  if (!sciExpOf(t, E))
    return 0.0;
  long long digits = E - (long long)t.exponent + 1;
  if (digits > 24) {
    long long drop = digits - 20;
    if (drop > 0)
      t.shortenMantissa((size_t)drop);
  }
  if (t.isZero())
    return 0.0;
  return t.toDouble();
}

/**
 * @brief Returns the integer quotient rounded toward negative infinity.
 * @param a Dividend.
 * @param b Divisor.
 * @return Quotient.
 */
CS_FORCE_INLINE long long floorDiv(long long a, long long b)
{
  long long q = a / b;
  if (a % b != 0 && ((a < 0) != (b < 0)))
    --q;
  return q;
}

/**
 * @brief Raises a real to a non-negative integer power.
 * @param base Base.
 * @param exp Non-negative exponent.
 * @return Power.
 */
CS_FORCE_INLINE csReal ipowPos(csReal base, long long exp)
{
  csReal result(1L);
  base.precision = 0;
  while (exp > 0) {
    if (exp & 1)
      result = result * base;
    exp >>= 1;
    if (exp > 0)
      base = base * base;
    result.precision = 0;
    base.precision = 0;
  }
  return result;
}

/**
 * @brief Raises a real to an integer power carried by a real.
 * @param base Base.
 * @param exp Integer exponent.
 * @return Power.
 */
CS_FORCE_INLINE csReal ipowReal(csReal base, csReal exp)
{
  base.precision = 0;
  exp.precision = 0;
  long long E = 0;
  if (!sciExpOf(exp, E) || E < 18)
    return ipowPos(base, exp.isZero() ? 0 : exp.toLongLong());
  csReal result(1L);
  while (!exp.isZero()) {
    csReal q = exp.integerQuotient(2);
    q.precision = 0;
    if (exp != q * 2)
      result = result * base;
    exp = q;
    if (!exp.isZero())
      base = base * base;
    result.precision = 0;
    base.precision = 0;
    exp.precision = 0;
  }
  return result;
}

/**
 * @brief Computes the positive n-th root by Newton iteration.
 * @param mag Positive value.
 * @param n Order, at least 2.
 * @param places Target number of decimal places.
 * @return Positive root, or zero when it is negligible.
 */
CS_FORCE_INLINE csReal newtonRoot(csReal mag, long n, int places)
{
  mag.precision = 0;
  if (n < 2 || mag.isZero())
    return csReal(0L);
  if (mag.negativeSign())
    CSARITHMETIC::csRaiseDomainError();
  if (places < 1)
    places = 1;
  return CSARITHMETIC::csRealRoot(mag, n, places);
}

/**
 * @brief Returns the cache of ln(2).
 * @return The single cache of the program.
 */
CS_FORCE_INLINE ConstCache& ln2Cache()
{
  static ConstCache c;
  return c;
}

/**
 * @brief Returns the cache of pi.
 * @return The single cache of the program.
 */
CS_FORCE_INLINE ConstCache& piCache()
{
  static ConstCache c;
  return c;
}

/**
 * @brief Computes ln(2) to the requested number of decimal places.
 * @param places Number of decimal places.
 * @return ln(2).
 */
CS_FORCE_INLINE CSARITHMETIC::csInteger divRound(CSARITHMETIC::csInteger a, const CSARITHMETIC::csInteger& b)
{
  if (b.isZero())
    return CSARITHMETIC::csInteger(0LL);
  bool neg = a.isNegative() != b.isNegative() && !a.isZero();
  if (a.isNegative())
    a = -a;
  CSARITHMETIC::csInteger div = b.isNegative() ? -b : b;
  CSARITHMETIC::csInteger rem;
  CSARITHMETIC::csInteger q = a.quotientAndRemainder(div, rem);
  if (!rem.isZero() && (rem * CSARITHMETIC::csInteger(2LL) >= div))
    q = q + CSARITHMETIC::csInteger(1LL);
  if (neg)
    q = -q;
  return q;
}

CS_FORCE_INLINE CSARITHMETIC::csInteger scaleReal(const csReal& value, int scale)
{
  CSARITHMETIC::csInteger mag = CSARITHMETIC::csMantissaInteger(value);
  if (mag.isZero())
    return mag;
  long long shift = (long long)value.exponent + (long long)scale;
  if (shift > 0)
    mag = mag * CSARITHMETIC::csPow10((size_t)shift);
  else if (shift < 0) {
    CSARITHMETIC::csInteger div = CSARITHMETIC::csPow10((size_t)(-shift));
    mag = divRound(mag, div);
  }
  if (value.negativeSign())
    mag = -mag;
  return mag;
}

CS_FORCE_INLINE csReal unscaleInteger(CSARITHMETIC::csInteger number, int scale)
{
  bool neg = number.isNegative();
  if (neg)
    number = -number;
  csReal out = CSARITHMETIC::csRealFromInteger(number, -scale);
  if (neg && !out.isZero())
    out.sign = CS_NEGATIVE_NUMBER;
  out.precision = 0;
  return out;
}

CS_FORCE_INLINE csReal ln2At(int places)
{
  if (places < 1)
    places = 1;
  ConstCache& c = ln2Cache();
  if (c.places >= places) {
    csReal v = c.value;
    CSARITHMETIC::csRoundDecimal(v, places);
    v.precision = 0;
    return v;
  }
  int guard = places + 8;
  int scale = guard + 4;
  CSARITHMETIC::csInteger one = CSARITHMETIC::csPow10((size_t)scale);
  CSARITHMETIC::csInteger z = divRound(one, CSARITHMETIC::csInteger(3LL));
  CSARITHMETIC::csInteger z2 = divRound(one, CSARITHMETIC::csInteger(9LL));
  CSARITHMETIC::csInteger p = z;
  CSARITHMETIC::csInteger sum = z;
  long long den = 1;
  long long cap = (long long)guard * 3 + 64;
  while (den < cap) {
    p = divRound(p * z2, one);
    den += 2;
    if (p.isZero())
      break;
    CSARITHMETIC::csInteger term = divRound(p, CSARITHMETIC::csInteger(den));
    if (term.isZero())
      break;
    sum = sum + term;
  }
  sum = sum * CSARITHMETIC::csInteger(2LL);
  csReal result = unscaleInteger(sum, scale);
  CSARITHMETIC::csRoundDecimal(result, guard);
  result.precision = 0;
  c.value = result;
  c.places = guard;
  csReal v = result;
  CSARITHMETIC::csRoundDecimal(v, places);
  v.precision = 0;
  return v;
}

/**
 * @brief Computes arctan by series, for an argument of absolute value at most 1.
 * @param x Argument.
 * @param places Number of decimal places.
 * @return Arctangent.
 */
CS_FORCE_INLINE csReal atanSeries(csReal x, int places)
{
  x.precision = 0;
  int guard = places < 1 ? 8 : places + 4;
  int scale = guard + 4;
  CSARITHMETIC::csInteger one = CSARITHMETIC::csPow10((size_t)scale);
  CSARITHMETIC::csInteger xx = scaleReal(x, scale);
  CSARITHMETIC::csInteger y = divRound(xx * xx, one);
  CSARITHMETIC::csInteger p = xx;
  CSARITHMETIC::csInteger sum = xx;
  long long den = 1;
  long long cap = (long long)guard * 4 + 64;
  int sign = -1;
  while (den < cap) {
    p = divRound(p * y, one);
    den += 2;
    if (p.isZero())
      break;
    CSARITHMETIC::csInteger term = divRound(p, CSARITHMETIC::csInteger(den));
    if (term.isZero())
      break;
    if (sign < 0)
      sum = sum - term;
    else
      sum = sum + term;
    sign = -sign;
  }
  return unscaleInteger(sum, scale);
}

/**
 * @brief Computes pi to the requested number of decimal places.
 * @param places Number of decimal places.
 * @return pi.
 */
CS_FORCE_INLINE csReal piAt(int places)
{
  if (places < 1)
    places = 1;
  ConstCache& c = piCache();
  if (c.places >= places) {
    csReal v = c.value;
    CSARITHMETIC::csRoundDecimal(v, places);
    v.precision = 0;
    return v;
  }
  int guard = places + 6;
  PrecRestore restore;
  CSARITHMETIC::setRealPrecision(guard);
  csReal a5 = atanSeries(csReal(1L) / 5, guard);
  csReal a239 = atanSeries(csReal(1L) / 239, guard);
  CSARITHMETIC::setRealPrecision(guard);
  csReal pi = a5 * 16 - a239 * 4;
  pi.precision = 0;
  CSARITHMETIC::csRoundDecimal(pi, guard);
  pi.precision = 0;
  c.value = pi;
  c.places = guard;
  csReal v = pi;
  CSARITHMETIC::csRoundDecimal(v, places);
  v.precision = 0;
  return v;
}

/**
 * @brief Computes the exponential to the requested number of decimal places.
 * @param x Argument.
 * @param places Number of decimal places.
 * @return Exponential.
 */
CS_FORCE_INLINE csReal expAt(csReal x, int places)
{
  PrecRestore restore;
  x.precision = 0;
  if (x.isZero())
    return csReal(1L);
  long long E = 0;
  long long extra = 0;
  if (sciExpOf(x, E) && E > 0)
    extra = E;
  long long guard64 = (long long)places + extra + 6;
  if (guard64 < 8)
    guard64 = 8;
  if (guard64 > 1000000000LL)
    guard64 = 1000000000LL;
  int guard = (int)guard64;
  CSARITHMETIC::setRealPrecision(guard);
  csReal l2 = ln2At(guard);
  CSARITHMETIC::setRealPrecision(guard);
  csReal q = x / l2;
  csReal half = csReal(1L) / 2;
  csReal nreal = q.negativeSign() ? (q - half).integer() : (q + half).integer();
  nreal.precision = 0;
  csReal r = x - nreal * l2;
  r.precision = 0;
  int scale = guard + 6;
  CSARITHMETIC::csInteger one = CSARITHMETIC::csPow10((size_t)scale);
  CSARITHMETIC::csInteger rr = scaleReal(r, scale);
  CSARITHMETIC::csInteger sum = one;
  CSARITHMETIC::csInteger term = one;
  long long k = 1;
  long long cap = (long long)guard * 3 + 64;
  while (k < cap) {
    term = divRound(term * rr, one);
    term = divRound(term, CSARITHMETIC::csInteger(k));
    if (term.isZero())
      break;
    sum = sum + term;
    ++k;
  }
  bool negN = nreal.negativeSign();
  csReal nabs = negN ? -nreal : nreal;
  nabs.precision = 0;
  csReal series = unscaleInteger(sum, scale);
  series.precision = 0;
  if (nabs.isZero())
    return series;
  long long nE = 0;
  csReal factor(1L);
  if (sciExpOf(nabs, nE) && nE < 9) {
    long long nv = nabs.toLongLong();
    if (nv > 0)
      factor = CSARITHMETIC::csRealFromInteger(CSARITHMETIC::csShlBits(CSARITHMETIC::csInteger(1LL), (size_t)nv), 0);
  } else if (sciExpOf(nabs, nE) && nE >= 18)
    factor = ipowReal(csReal(2L), nabs);
  else if (!nabs.isZero())
    factor = ipowPos(csReal(2L), nabs.toLongLong());
  factor.precision = 0;
  if (negN)
    series = series / factor;
  else
    series = series * factor;
  series.precision = 0;
  return series;
}

/**
 * @brief Computes the natural logarithm of a strictly positive real.
 * @param x Strictly positive real.
 * @param places Number of decimal places.
 * @return Logarithm. A value that is not strictly positive raises CSARITHMETIC::csError.
 */
CS_FORCE_INLINE csReal lnAt(csReal x, int places)
{
  PrecRestore restore;
  x.precision = 0;
  if (x.isZero() || x.negativeSign())
    CSARITHMETIC::csRaiseDomainError();
  if (x == csReal(1L))
    return csReal(0L);
  double lead = leadingDouble(x);
  csReal y;
  if (lead > 0.0 && std::isfinite(lead))
    y = csReal(std::log(lead));
  else {
    long long E = 0;
    sciExpOf(x, E);
    y = realFromInt(E) * csReal(std::log(10.0));
  }
  y.precision = 0;
  long long E = 0;
  sciExpOf(x, E);
  long long mag = E >= 0 ? E : -E;
  int mdigits = 1;
  while (mag > 9 && mdigits < 12) {
    mag /= 10;
    ++mdigits;
  }
  int sig = places + mdigits + 8;
  if (sig < 16)
    sig = 16;
  int step = 16;
  if (step > sig)
    step = sig;
  while (true) {
    CSARITHMETIC::setRealPrecision(step + 2);
    csReal e = expAt(-y, step + 2);
    CSARITHMETIC::setRealPrecision(step + 2);
    csReal next = y + x * e - csReal(1L);
    next.precision = 0;
    y = next;
    if (step >= sig)
      break;
    int nxt = step * 2;
    if (nxt > sig || nxt < step)
      nxt = sig;
    step = nxt;
  }
  y.precision = 0;
  return y;
}

/**
 * @brief Computes the arctangent to the requested number of decimal places.
 * @param x Argument.
 * @param places Number of decimal places.
 * @return Arctangent.
 */
CS_FORCE_INLINE csReal atanRaw(csReal x, int places)
{
  PrecRestore restore;
  x.precision = 0;
  bool neg = x.negativeSign() && !x.isZero();
  if (neg)
    x = -x;
  int guard = places + 4;
  if (guard < 8)
    guard = 8;
  CSARITHMETIC::setRealPrecision(guard);
  bool sub = false;
  if (x > csReal(1L)) {
    x = csReal(1L) / x;
    x.precision = 0;
    sub = true;
  }
  csReal rad = csReal(1L) + x * x;
  rad.precision = 0;
  csReal s = newtonRoot(rad, 2, guard);
  CSARITHMETIC::setRealPrecision(guard);
  csReal y = x / (csReal(1L) + s);
  y.precision = 0;
  csReal a = atanSeries(y, guard);
  CSARITHMETIC::setRealPrecision(guard);
  a = a + a;
  if (sub)
    a = piAt(guard) / 2 - a;
  if (neg)
    a = -a;
  a.precision = 0;
  return a;
}

/**
 * @brief Sine and cosine of one argument.
 */
struct SinCos {
  csReal s;
  csReal c;
};

/**
 * @brief Computes sine and cosine of an already reduced argument.
 * @param r Reduced argument.
 * @param places Number of decimal places.
 * @return Sine and cosine.
 */
CS_FORCE_INLINE SinCos sinCosSmall(csReal r, int places)
{
  r.precision = 0;
  int guard = places + 6;
  if (guard < 8)
    guard = 8;
  int scale = guard + 4;
  CSARITHMETIC::csInteger one = CSARITHMETIC::csPow10((size_t)scale);
  CSARITHMETIC::csInteger rr = scaleReal(r, scale);
  CSARITHMETIC::csInteger r2 = divRound(rr * rr, one);
  CSARITHMETIC::csInteger sTerm = rr;
  CSARITHMETIC::csInteger sSum = rr;
  CSARITHMETIC::csInteger cTerm = one;
  CSARITHMETIC::csInteger cSum = one;
  long long k = 1;
  long long cap = (long long)guard * 3 + 64;
  while (k < cap) {
    sTerm = divRound(sTerm * r2, one);
    sTerm = -divRound(divRound(sTerm, CSARITHMETIC::csInteger(k + 1)), CSARITHMETIC::csInteger(k + 2));
    cTerm = divRound(cTerm * r2, one);
    cTerm = -divRound(divRound(cTerm, CSARITHMETIC::csInteger(k)), CSARITHMETIC::csInteger(k + 1));
    if (sTerm.isZero() && cTerm.isZero())
      break;
    sSum = sSum + sTerm;
    cSum = cSum + cTerm;
    k += 2;
  }
  SinCos out;
  out.s = unscaleInteger(sSum, scale);
  out.c = unscaleInteger(cSum, scale);
  return out;
}

/**
 * @brief Computes sine and cosine after reduction modulo pi/2.
 * @param a Argument.
 * @param places Number of decimal places.
 * @param s Sine written on output.
 * @param c Cosine written on output.
 */
CS_FORCE_INLINE void sinCosAt(const csReal& a, int places, csReal& s, csReal& c)
{
  PrecRestore restore;
  csReal x = a;
  x.precision = 0;
  if (x.isZero()) {
    s = csReal(0L);
    c = csReal(1L);
    return;
  }
  long long E = 0;
  long long extra = 0;
  if (sciExpOf(x, E) && E > 0)
    extra = E;
  long long guard64 = (long long)places + extra + 8;
  if (guard64 < 8)
    guard64 = 8;
  if (guard64 > 1000000000LL)
    guard64 = 1000000000LL;
  int guard = (int)guard64;
  CSARITHMETIC::setRealPrecision(guard);
  csReal halfPi = piAt(guard) / 2;
  CSARITHMETIC::setRealPrecision(guard);
  csReal q = x / halfPi;
  csReal half = csReal(1L) / 2;
  csReal nreal = q.negativeSign() ? (q - half).integer() : (q + half).integer();
  nreal.precision = 0;
  csReal mod = nreal - nreal.integerQuotient(4) * 4;
  if (mod.negativeSign())
    mod = mod + 4;
  long quad = mod.toLong() & 3;
  if (quad < 0)
    quad += 4;
  csReal r = x - nreal * halfPi;
  r.precision = 0;
  SinCos sc = sinCosSmall(r, places);
  if (quad == 0) {
    s = sc.s;
    c = sc.c;
  } else if (quad == 1) {
    s = sc.c;
    c = -sc.s;
  } else if (quad == 2) {
    s = -sc.s;
    c = -sc.c;
  } else {
    s = -sc.c;
    c = sc.s;
  }
  s.precision = 0;
  c.precision = 0;
}


/**
 * @brief Adds an offset to the decimal exponent.
 * @param v Real that is modified.
 * @param delta Offset, in powers of ten.
 */
CS_FORCE_INLINE void addExponent(csReal& v, long long delta)
{
  long long ne = (long long)v.exponent + delta;
  if (ne > (long long)std::numeric_limits<int>::max())
    ne = std::numeric_limits<int>::max();
  if (ne < (long long)std::numeric_limits<int>::min())
    ne = std::numeric_limits<int>::min();
  v.exponent = (int)ne;
}

/**
 * @brief Rounds both parts of a complex.
 * @param re Real part.
 * @param im Imaginary part.
 * @param places Number of decimal places.
 * @param prec Precision supplement copied back.
 * @return Rounded complex.
 */
CS_FORCE_INLINE csComplex finished(csReal re, csReal im, int places, long prec)
{
  return csComplex(finish(re, places, prec), finish(im, places, prec));
}

/**
 * @brief Chooses a principal-branch seed for the Newton root.
 * @param value Complex already scaled to a moderate magnitude.
 * @param n Order of the root.
 * @param outRe Real part of the seed.
 * @param outIm Imaginary part of the seed.
 */
CS_FORCE_INLINE void principalSeed(const csComplex& value, long n, double& outRe, double& outIm)
{
  long long er = 0;
  long long ei = 0;
  bool hasRe = sciExpOf(value.real, er);
  bool hasIm = sciExpOf(value.imag, ei);
  long long scale = 0;
  if (hasRe)
    scale = er;
  if (hasIm && (!hasRe || ei > scale))
    scale = ei;
  csReal re = value.real;
  csReal im = value.imag;
  addExponent(re, -scale);
  addExponent(im, -scale);
  double rd = leadingDouble(re);
  double id = leadingDouble(im);
  double mag = std::hypot(rd, id);
  if (!(mag > 0.0) || !std::isfinite(mag)) {
    outRe = 1.0;
    outIm = 0.0;
    return;
  }
  double arg = std::atan2(id, rd);
  double log10mag = std::log10(mag) + (double)scale;
  double rootMag = std::pow(10.0, log10mag / (double)n);
  double rootArg = arg / (double)n;
  outRe = rootMag * std::cos(rootArg);
  outIm = rootMag * std::sin(rootArg);
  if (!std::isfinite(outRe) || !std::isfinite(outIm) || (outRe == 0.0 && outIm == 0.0)) {
    outRe = 1.0;
    outIm = 0.0;
  }
}

/**
 * @brief Computes the complex n-th root by Newton iteration, on the principal branch.
 * @param value Complex.
 * @param n Order, at least 2.
 * @param places Target number of decimal places.
 * @return Root, or zero when it is negligible.
 */
CS_FORCE_INLINE csComplex newtonRoot(csComplex value, long n, int places)
{
  if (n < 2 || value.isZero())
    return csComplex(0L);
  if (places < 1)
    places = 1;
  int guard = places + 8;
  PrecRestore restore;
  CSARITHMETIC::setRealPrecision(guard);
  csReal xx = value.real;
  csReal yy = value.imag;
  xx.precision = 0;
  yy.precision = 0;
  csReal modulus = hypot(xx, yy);
  if (modulus.isZero())
    return csComplex(0L);
  csReal theta = atan2(yy, xx);
  csReal radius = root(modulus, n);
  csReal angle = theta / csReal((long)n);
  csReal sine;
  csReal cosine;
  sinCosAt(angle, guard, sine, cosine);
  CSARITHMETIC::setRealPrecision(guard);
  return csComplex(radius * cosine, radius * sine);
}

} // CSMUTILS

CS_FORCE_INLINE csReal sqrt(const csReal& a)
{
  int places = CSMUTILS::placesOf(a);
  csReal m = a;
  m.precision = 0;
  if (m.isZero())
    return csReal(0L);
  if (m.negativeSign())
    CSARITHMETIC::csRaiseDomainError();
  return CSMUTILS::finish(CSMUTILS::newtonRoot(m, 2, places), places, a.precision);
}

CS_FORCE_INLINE csReal cbrt(const csReal& a)
{
  int places = CSMUTILS::placesOf(a);
  csReal m = a;
  m.precision = 0;
  if (m.isZero())
    return CSMUTILS::finish(csReal(0L), places, a.precision);
  bool neg = m.negativeSign();
  if (neg)
    m = -m;
  csReal r = CSMUTILS::newtonRoot(m, 3, places);
  if (neg)
    r = -r;
  return CSMUTILS::finish(r, places, a.precision);
}

CS_FORCE_INLINE csReal root(const csReal& a, long n)
{
  int places = CSMUTILS::placesOf(a);
  if (n == 0)
    CSARITHMETIC::csRaiseDomainError();
  bool invert = false;
  if (n < 0) {
    invert = true;
    n = -n;
  }
  if (n == 1) {
    csReal r = CSMUTILS::finish(csReal(a), places, a.precision);
    if (!invert)
      return r;
    if (r.isZero())
      CSARITHMETIC::csRaiseDivisionByZero();
    CSMUTILS::PrecRestore restore;
    CSARITHMETIC::setRealPrecision(places + 4);
    return CSMUTILS::finish(csReal(1L) / r, places, a.precision);
  }
  csReal m = a;
  m.precision = 0;
  if (m.isZero())
    return CSMUTILS::finish(csReal(0L), places, a.precision);
  bool neg = m.negativeSign();
  if (neg) {
    if ((n & 1) == 0)
      CSARITHMETIC::csRaiseDomainError();
    m = -m;
  }
  csReal r = CSMUTILS::newtonRoot(m, n, places);
  if (neg)
    r = -r;
  r = CSMUTILS::finish(r, places, a.precision);
  if (!invert)
    return r;
  if (r.isZero())
    CSARITHMETIC::csRaiseDivisionByZero();
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  return CSMUTILS::finish(csReal(1L) / r, places, a.precision);
}

CS_FORCE_INLINE csReal sin(const csReal& a)
{
  int places = CSMUTILS::placesOf(a);
  csReal s, c;
  CSMUTILS::sinCosAt(a, places, s, c);
  return CSMUTILS::finish(s, places, a.precision);
}

CS_FORCE_INLINE csReal cos(const csReal& a)
{
  int places = CSMUTILS::placesOf(a);
  csReal s, c;
  CSMUTILS::sinCosAt(a, places, s, c);
  return CSMUTILS::finish(c, places, a.precision);
}

CS_FORCE_INLINE csReal tan(const csReal& a)
{
  int places = CSMUTILS::placesOf(a);
  csReal s, c;
  CSMUTILS::sinCosAt(a, places, s, c);
  if (c.isZero())
    CSARITHMETIC::csRaiseDivisionByZero();
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  return CSMUTILS::finish(s / c, places, a.precision);
}

CS_FORCE_INLINE csReal asin(const csReal& a)
{
  int places = CSMUTILS::placesOf(a);
  csReal x = a;
  x.precision = 0;
  bool neg = x.negativeSign() && !x.isZero();
  if (neg)
    x = -x;
  if (x.isZero())
    return CSMUTILS::finish(csReal(0L), places, a.precision);
  if (x > csReal(1L))
    CSARITHMETIC::csRaiseDomainError();
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  csReal under = csReal(1L) - x * x;
  under.precision = 0;
  if (under.isZero() || under.negativeSign()) {
    csReal h = CSMUTILS::piAt(places) / 2;
    if (neg)
      h = -h;
    return CSMUTILS::finish(h, places, a.precision);
  }
  csReal den = CSMUTILS::newtonRoot(under, 2, places + 4);
  CSARITHMETIC::setRealPrecision(places + 4);
  csReal v = CSMUTILS::atanRaw(x / den, places);
  if (neg)
    v = -v;
  return CSMUTILS::finish(v, places, a.precision);
}

CS_FORCE_INLINE csReal acos(const csReal& a)
{
  int places = CSMUTILS::placesOf(a);
  csReal x = a;
  x.precision = 0;
  if (x.negativeSign() ? (csReal(0L) - x) > csReal(1L) : x > csReal(1L))
    CSARITHMETIC::csRaiseDomainError();
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  csReal v = CSMUTILS::piAt(places) / 2 - asin(a);
  return CSMUTILS::finish(v, places, a.precision);
}

CS_FORCE_INLINE csReal atan(const csReal& a)
{
  int places = CSMUTILS::placesOf(a);
  return CSMUTILS::finish(CSMUTILS::atanRaw(a, places), places, a.precision);
}

CS_FORCE_INLINE csReal atan2(const csReal& y, const csReal& x)
{
  int places = CSMUTILS::placesOf2(y, x);
  long prec = CSMUTILS::precField2(y, x);
  csReal yy = y;
  csReal xx = x;
  yy.precision = 0;
  xx.precision = 0;
  if (yy.isZero() && xx.isZero())
    return CSMUTILS::finish(csReal(0L), places, prec);
  if (xx.isZero()) {
    csReal h = CSMUTILS::piAt(places) / 2;
    if (yy.negativeSign())
      h = -h;
    return CSMUTILS::finish(h, places, prec);
  }
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  csReal a = CSMUTILS::atanRaw(yy / xx, places);
  if (xx.negativeSign()) {
    csReal p = CSMUTILS::piAt(places + 2);
    if (yy.negativeSign())
      a = a - p;
    else
      a = a + p;
  }
  return CSMUTILS::finish(a, places, prec);
}

CS_FORCE_INLINE csReal exp(const csReal& a)
{
  int places = CSMUTILS::placesOf(a);
  return CSMUTILS::finish(CSMUTILS::expAt(a, places), places, a.precision);
}

CS_FORCE_INLINE csReal ln(const csReal& a)
{
  int places = CSMUTILS::placesOf(a);
  csReal x = a;
  x.precision = 0;
  if (x.isZero() || x.negativeSign())
    CSARITHMETIC::csRaiseDomainError();
  return CSMUTILS::finish(CSMUTILS::lnAt(x, places), places, a.precision);
}

CS_FORCE_INLINE csReal log(const csReal& a)
{
  return ln(a);
}

CS_FORCE_INLINE csReal log10(const csReal& a)
{
  int places = CSMUTILS::placesOf(a);
  csReal x = a;
  x.precision = 0;
  if (x.isZero() || x.negativeSign())
    CSARITHMETIC::csRaiseDomainError();
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  csReal v = CSMUTILS::lnAt(x, places + 2) / CSMUTILS::lnAt(csReal(10L), places + 2);
  return CSMUTILS::finish(v, places, a.precision);
}

CS_FORCE_INLINE csReal log2(const csReal& a)
{
  int places = CSMUTILS::placesOf(a);
  csReal x = a;
  x.precision = 0;
  if (x.isZero() || x.negativeSign())
    CSARITHMETIC::csRaiseDomainError();
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  csReal v = CSMUTILS::lnAt(x, places + 2) / CSMUTILS::ln2At(places + 2);
  return CSMUTILS::finish(v, places, a.precision);
}

CS_FORCE_INLINE csReal pow(const csReal& a, const csReal& b)
{
  int places = CSMUTILS::placesOf2(a, b);
  long prec = CSMUTILS::precField2(a, b);
  csReal base = a;
  csReal expv = b;
  base.precision = 0;
  expv.precision = 0;
  csReal ip = expv.integer();
  bool whole = (expv == ip);
  if (base.isZero()) {
    if (whole && ip.isZero())
      return CSMUTILS::finish(csReal(1L), places, prec);
    if (whole && !ip.negativeSign())
      return CSMUTILS::finish(csReal(0L), places, prec);
    if (whole)
      CSARITHMETIC::csRaiseDivisionByZero();
    CSARITHMETIC::csRaiseDomainError();
  }
  if (whole) {
    CSMUTILS::PrecRestore restore;
    CSARITHMETIC::setRealPrecision(places + 4);
    bool expNeg = ip.negativeSign();
    csReal expAbs = expNeg ? -ip : ip;
    expAbs.precision = 0;
    csReal q = expAbs.integerQuotient(2);
    bool odd = expAbs != q * 2;
    bool neg = base.negativeSign() && odd;
    csReal mag = base.negativeSign() ? -base : base;
    mag.precision = 0;
    csReal r = CSMUTILS::ipowReal(mag, expAbs);
    if (neg)
      r = -r;
    if (expNeg) {
      if (r.isZero())
        CSARITHMETIC::csRaiseDivisionByZero();
      r = csReal(1L) / r;
    }
    return CSMUTILS::finish(r, places, prec);
  }
  if (base.negativeSign())
    CSARITHMETIC::csRaiseDomainError();
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  csReal w = expv * CSMUTILS::lnAt(base, places + 2);
  w.precision = 0;
  return CSMUTILS::finish(CSMUTILS::expAt(w, places), places, prec);
}

CS_FORCE_INLINE csReal sinh(const csReal& a)
{
  int places = CSMUTILS::placesOf(a);
  csReal ep = CSMUTILS::expAt(a, places + 2);
  csReal en = CSMUTILS::expAt(-a, places + 2);
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  csReal r = (ep - en) / 2;
  return CSMUTILS::finish(r, places, a.precision);
}

CS_FORCE_INLINE csReal cosh(const csReal& a)
{
  int places = CSMUTILS::placesOf(a);
  csReal ep = CSMUTILS::expAt(a, places + 2);
  csReal en = CSMUTILS::expAt(-a, places + 2);
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  csReal r = (ep + en) / 2;
  return CSMUTILS::finish(r, places, a.precision);
}

CS_FORCE_INLINE csReal tanh(const csReal& a)
{
  int places = CSMUTILS::placesOf(a);
  csReal x = a;
  csReal e = CSMUTILS::expAt(x + x, places + 2);
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  csReal r = (e - csReal(1L)) / (e + csReal(1L));
  return CSMUTILS::finish(r, places, a.precision);
}

CS_FORCE_INLINE csReal hypot(const csReal& x, const csReal& y)
{
  int places = CSMUTILS::placesOf2(x, y);
  long prec = CSMUTILS::precField2(x, y);
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  csReal xx = x;
  csReal yy = y;
  xx.precision = 0;
  yy.precision = 0;
  csReal s = xx * xx + yy * yy;
  s.precision = 0;
  return CSMUTILS::finish(CSMUTILS::newtonRoot(s, 2, places), places, prec);
}

CS_FORCE_INLINE csReal floor(const csReal& a)
{
  csReal t = a;
  csReal ip = t.integer();
  if (t.negativeSign() && !(t == ip))
    ip = ip - 1;
  ip.precision = a.precision > 0 ? a.precision : 0;
  return ip;
}

CS_FORCE_INLINE csReal ceil(const csReal& a)
{
  csReal t = a;
  csReal ip = t.integer();
  if (!t.negativeSign() && !t.isZero() && !(t == ip))
    ip = ip + 1;
  ip.precision = a.precision > 0 ? a.precision : 0;
  return ip;
}

CS_FORCE_INLINE csReal pi()
{
  int p = CSARITHMETIC::realPrecision();
  if (p < 1)
    p = 1;
  return CSMUTILS::piAt(p);
}

CS_FORCE_INLINE csReal e()
{
  int p = CSARITHMETIC::realPrecision();
  if (p < 1)
    p = 1;
  return CSMUTILS::finish(CSMUTILS::expAt(csReal(1L), p), p, 0);
}

CS_FORCE_INLINE csComplex sqrt(const csComplex& a)
{
  csComplex z = a;
  if (z.isReal()) {
    if (!z.real.negativeSign() || z.real.isZero())
      return csComplex(sqrt(z.real));
    return csComplex(csReal(0L), sqrt(-z.real));
  }
  int places = CSMUTILS::placesOf2(z.real, z.imag);
  long prec = CSMUTILS::precField2(z.real, z.imag);
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  csReal mod = hypot(z.real, z.imag);
  csReal sum = mod + z.real;
  csReal diff = mod - z.real;
  if (sum.negativeSign())
    sum = csReal(0L);
  if (diff.negativeSign())
    diff = csReal(0L);
  csReal re = sqrt(sum / 2);
  csReal im = sqrt(diff / 2);
  if (z.imag.negativeSign())
    im = -im;
  return CSMUTILS::finished(re, im, places, prec);
}

CS_FORCE_INLINE csComplex root(const csComplex& a, long n)
{
  int places = CSMUTILS::placesOf2(a.real, a.imag);
  long prec = CSMUTILS::precField2(a.real, a.imag);
  if (n == 0)
    CSARITHMETIC::csRaiseDomainError();
  bool invert = false;
  long order = n;
  if (order < 0) {
    invert = true;
    order = -order;
  }
  csComplex z = a;
  if (z.isReal()) {
    bool neg = z.real.negativeSign() && !z.real.isZero();
    if (!neg || (order & 1))
      return csComplex(root(z.real, invert ? -order : order));
  }
  if (z.isZero())
    return csComplex(0L);
  if (order == 1) {
    csComplex r = CSMUTILS::finished(z.real, z.imag, places, prec);
    if (!invert)
      return r;
    if (r.isZero())
      CSARITHMETIC::csRaiseDivisionByZero();
    CSMUTILS::PrecRestore restore;
    CSARITHMETIC::setRealPrecision(places + 4);
    r = csComplex(1L) / r;
    return CSMUTILS::finished(r.real, r.imag, places, prec);
  }
  csComplex r = CSMUTILS::newtonRoot(z, order, places);
  r = CSMUTILS::finished(r.real, r.imag, places, prec);
  if (!invert)
    return r;
  if (r.isZero())
    CSARITHMETIC::csRaiseDivisionByZero();
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  r = csComplex(1L) / r;
  return CSMUTILS::finished(r.real, r.imag, places, prec);
}

CS_FORCE_INLINE csComplex cbrt(const csComplex& a)
{
  return root(a, 3L);
}

CS_FORCE_INLINE csComplex exp(const csComplex& a)
{
  csComplex z = a;
  if (z.imag.isZero())
    return csComplex(exp(z.real));
  int places = CSMUTILS::placesOf2(z.real, z.imag);
  long prec = CSMUTILS::precField2(z.real, z.imag);
  csReal mag = exp(z.real);
  csReal s;
  csReal c;
  CSMUTILS::sinCosAt(z.imag, places, s, c);
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  return CSMUTILS::finished(mag * c, mag * s, places, prec);
}

CS_FORCE_INLINE csComplex ln(const csComplex& a)
{
  csComplex z = a;
  if (z.isZero())
    CSARITHMETIC::csRaiseDomainError();
  if (z.isReal() && !z.real.negativeSign())
    return csComplex(ln(z.real));
  int places = CSMUTILS::placesOf2(z.real, z.imag);
  long prec = CSMUTILS::precField2(z.real, z.imag);
  csReal mod = hypot(z.real, z.imag);
  return CSMUTILS::finished(ln(mod), atan2(z.imag, z.real), places, prec);
}

CS_FORCE_INLINE csComplex log(const csComplex& a)
{
  return ln(a);
}

CS_FORCE_INLINE csComplex log10(const csComplex& a)
{
  csComplex z = a;
  if (z.isZero())
    CSARITHMETIC::csRaiseDomainError();
  int places = CSMUTILS::placesOf2(z.real, z.imag);
  long prec = CSMUTILS::precField2(z.real, z.imag);
  csComplex w = ln(z);
  csReal base = ln(csReal(10L));
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  return CSMUTILS::finished(w.real / base, w.imag / base, places, prec);
}

CS_FORCE_INLINE csComplex log2(const csComplex& a)
{
  csComplex z = a;
  if (z.isZero())
    CSARITHMETIC::csRaiseDomainError();
  int places = CSMUTILS::placesOf2(z.real, z.imag);
  long prec = CSMUTILS::precField2(z.real, z.imag);
  csComplex w = ln(z);
  csReal base = CSMUTILS::ln2At(places + 2);
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  return CSMUTILS::finished(w.real / base, w.imag / base, places, prec);
}

CS_FORCE_INLINE csComplex pow(const csComplex& a, const csComplex& b)
{
  csComplex base = a;
  csComplex expv = b;
  if (base.isZero()) {
    if (expv.isZero())
      return csComplex(1L);
    if (expv.isReal() && !expv.real.negativeSign())
      return csComplex(0L);
    if (expv.isReal())
      CSARITHMETIC::csRaiseDivisionByZero();
    CSARITHMETIC::csRaiseDomainError();
  }
  if (expv.isReal()) {
    csReal ip = expv.real.integer();
    if (expv.real == ip) {
      long long width = 0;
      if (ip.isZero() || !CSMUTILS::sciExpOf(ip, width) || width < 9)
        return base.power(ip.isZero() ? 0 : ip.toLong());
    }
    if (base.isReal() && !base.real.negativeSign())
      return csComplex(pow(base.real, expv.real));
  }
  return exp(expv * ln(base));
}

CS_FORCE_INLINE csComplex sin(const csComplex& a)
{
  csComplex z = a;
  if (z.imag.isZero())
    return csComplex(sin(z.real));
  int places = CSMUTILS::placesOf2(z.real, z.imag);
  long prec = CSMUTILS::precField2(z.real, z.imag);
  csReal s;
  csReal c;
  CSMUTILS::sinCosAt(z.real, places, s, c);
  csReal sh = sinh(z.imag);
  csReal ch = cosh(z.imag);
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  return CSMUTILS::finished(s * ch, c * sh, places, prec);
}

CS_FORCE_INLINE csComplex cos(const csComplex& a)
{
  csComplex z = a;
  if (z.imag.isZero())
    return csComplex(cos(z.real));
  int places = CSMUTILS::placesOf2(z.real, z.imag);
  long prec = CSMUTILS::precField2(z.real, z.imag);
  csReal s;
  csReal c;
  CSMUTILS::sinCosAt(z.real, places, s, c);
  csReal sh = sinh(z.imag);
  csReal ch = cosh(z.imag);
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  return CSMUTILS::finished(c * ch, -(s * sh), places, prec);
}

CS_FORCE_INLINE csComplex tan(const csComplex& a)
{
  int places = CSMUTILS::placesOf2(a.real, a.imag);
  long prec = CSMUTILS::precField2(a.real, a.imag);
  csComplex s = sin(a);
  csComplex c = cos(a);
  if (c.isZero())
    CSARITHMETIC::csRaiseDivisionByZero();
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  csComplex q = s / c;
  return CSMUTILS::finished(q.real, q.imag, places, prec);
}

CS_FORCE_INLINE csComplex asin(const csComplex& a)
{
  int places = CSMUTILS::placesOf2(a.real, a.imag);
  long prec = CSMUTILS::precField2(a.real, a.imag);
  csComplex z = a;
  if (z.isReal()) {
    csReal x = z.real;
    csReal ax = x.negativeSign() ? -x : x;
    if (ax.isZero() || !(ax > csReal(1L)))
      return csComplex(asin(x));
  }
  csComplex under = csComplex(1L) - (z * z);
  csComplex s = sqrt(under);
  csComplex iz(-z.imag, z.real);
  csComplex w = ln(iz + s);
  return CSMUTILS::finished(w.imag, -w.real, places, prec);
}

CS_FORCE_INLINE csComplex acos(const csComplex& a)
{
  int places = CSMUTILS::placesOf2(a.real, a.imag);
  long prec = CSMUTILS::precField2(a.real, a.imag);
  csComplex v = asin(a);
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  csReal half = pi() / 2;
  return CSMUTILS::finished(half - v.real, -v.imag, places, prec);
}

CS_FORCE_INLINE csComplex atan(const csComplex& a)
{
  int places = CSMUTILS::placesOf2(a.real, a.imag);
  long prec = CSMUTILS::precField2(a.real, a.imag);
  csComplex z = a;
  if (z.isReal())
    return csComplex(atan(z.real));
  csComplex unit = csComplex::imaginaryUnit();
  csComplex den = unit - z;
  if (den.isZero())
    CSARITHMETIC::csRaiseDivisionByZero();
  csComplex w = ln((unit + z) / den);
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  return CSMUTILS::finished(-w.imag / 2, w.real / 2, places, prec);
}

CS_FORCE_INLINE csComplex atan2(const csComplex& y, const csComplex& x)
{
  int places = CSMUTILS::placesOf2(y.real, x.real);
  long extra = CSMUTILS::precField2(y.real, x.real);
  long ey = CSMUTILS::precField2(y.imag, x.imag);
  if (ey > extra)
    extra = ey;
  csComplex unit = csComplex::imaginaryUnit();
  csComplex left = x;
  csComplex xy = left + (unit * y);
  if (xy.isZero())
    return csComplex(0L);
  csReal mod = hypot(xy.real, xy.imag);
  csComplex w = ln(xy / mod);
  return CSMUTILS::finished(w.imag, -w.real, places, extra);
}

CS_FORCE_INLINE csComplex sinh(const csComplex& a)
{
  csComplex z = a;
  if (z.imag.isZero())
    return csComplex(sinh(z.real));
  int places = CSMUTILS::placesOf2(z.real, z.imag);
  long prec = CSMUTILS::precField2(z.real, z.imag);
  csReal sh = sinh(z.real);
  csReal ch = cosh(z.real);
  csReal s;
  csReal c;
  CSMUTILS::sinCosAt(z.imag, places, s, c);
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  return CSMUTILS::finished(sh * c, ch * s, places, prec);
}

CS_FORCE_INLINE csComplex cosh(const csComplex& a)
{
  csComplex z = a;
  if (z.imag.isZero())
    return csComplex(cosh(z.real));
  int places = CSMUTILS::placesOf2(z.real, z.imag);
  long prec = CSMUTILS::precField2(z.real, z.imag);
  csReal sh = sinh(z.real);
  csReal ch = cosh(z.real);
  csReal s;
  csReal c;
  CSMUTILS::sinCosAt(z.imag, places, s, c);
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  return CSMUTILS::finished(ch * c, sh * s, places, prec);
}

CS_FORCE_INLINE csComplex tanh(const csComplex& a)
{
  int places = CSMUTILS::placesOf2(a.real, a.imag);
  long prec = CSMUTILS::precField2(a.real, a.imag);
  csComplex sh = sinh(a);
  csComplex ch = cosh(a);
  if (ch.isZero())
    CSARITHMETIC::csRaiseDivisionByZero();
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  csComplex q = sh / ch;
  return CSMUTILS::finished(q.real, q.imag, places, prec);
}

CS_FORCE_INLINE csReal hypot(const csComplex& x, const csComplex& y)
{
  int places = CSMUTILS::placesOf2(x.real, y.real);
  long prec = CSMUTILS::precField2(x.real, y.real);
  CSMUTILS::PrecRestore restore;
  CSARITHMETIC::setRealPrecision(places + 4);
  csComplex xx = x;
  csComplex yy = y;
  csReal n = xx.norm() + yy.norm();
  return CSMUTILS::finish(CSMUTILS::newtonRoot(n, 2, places), places, prec);
}

CS_FORCE_INLINE csComplex floor(const csComplex& a)
{
  return csComplex(floor(a.real), floor(a.imag));
}

CS_FORCE_INLINE csComplex ceil(const csComplex& a)
{
  return csComplex(ceil(a.real), ceil(a.imag));
}

namespace CSMUTILS
{
CS_FORCE_INLINE bool csExponentFits(const csInteger& exponent, size_t& out)
{
  if (exponent.bitCount() > 63)
    return false;
  out = (size_t)exponent.toLongLong();
  return true;
}

CS_FORCE_INLINE csRational csPowRational(csRational base, size_t exponent)
{
  csRational result((long)1);
  while (exponent)
  {
    if (exponent & 1u)
      result = result * base;
    exponent >>= 1;
    if (exponent)
      base = base * base;
  }
  return result;
}
}

#define CS_MATH_THROUGH_REAL(fn) \
  CS_FORCE_INLINE csReal fn(const csInteger& a) { return fn(csReal(a)); } \
  CS_FORCE_INLINE csReal fn(const csRational& a) { return fn((csReal)a); } \
  CS_FORCE_INLINE csComplex fn(const csComplex_q& a) { return fn(csComplex(a)); }

CS_MATH_THROUGH_REAL(sin)
CS_MATH_THROUGH_REAL(cos)
CS_MATH_THROUGH_REAL(tan)
CS_MATH_THROUGH_REAL(asin)
CS_MATH_THROUGH_REAL(acos)
CS_MATH_THROUGH_REAL(atan)
CS_MATH_THROUGH_REAL(exp)
CS_MATH_THROUGH_REAL(ln)
CS_MATH_THROUGH_REAL(log)
CS_MATH_THROUGH_REAL(log10)
CS_MATH_THROUGH_REAL(log2)
CS_MATH_THROUGH_REAL(sinh)
CS_MATH_THROUGH_REAL(cosh)
CS_MATH_THROUGH_REAL(tanh)

#undef CS_MATH_THROUGH_REAL

CS_FORCE_INLINE csInteger sqrt(const csInteger& a)
{
  return csIntegerSquareRoot(a);
}

CS_FORCE_INLINE csReal sqrt(const csRational& a)
{
  return sqrt((csReal)a);
}

CS_FORCE_INLINE csComplex sqrt(const csComplex_q& a)
{
  return sqrt(csComplex(a));
}

CS_FORCE_INLINE csInteger cbrt(const csInteger& a)
{
  if (a.isNegative())
    return -csIntegerNthRoot(a.absolute(), 3);
  return csIntegerNthRoot(a, 3);
}

CS_FORCE_INLINE csReal cbrt(const csRational& a)
{
  return cbrt((csReal)a);
}

CS_FORCE_INLINE csComplex cbrt(const csComplex_q& a)
{
  return cbrt(csComplex(a));
}

CS_FORCE_INLINE csInteger root(const csInteger& a, long n)
{
  if (n == 0 || n < 0)
    CSARITHMETIC::csRaiseDomainError();
  if (n == 1)
    return a;
  if (a.isNegative())
  {
    if ((n & 1) == 0)
      CSARITHMETIC::csRaiseDomainError();
    return -csIntegerNthRoot(a.absolute(), n);
  }
  if (n == 2)
    return csIntegerSquareRoot(a);
  return csIntegerNthRoot(a, n);
}

CS_FORCE_INLINE csReal root(const csRational& a, long n)
{
  return root((csReal)a, n);
}

CS_FORCE_INLINE csComplex root(const csComplex_q& a, long n)
{
  return root(csComplex(a), n);
}

CS_FORCE_INLINE csRational pow(const csInteger& a, const csInteger& b)
{
  bool neg = b.isNegative();
  size_t exponent = 0;
  if (!CSMUTILS::csExponentFits(neg ? b.absolute() : b, exponent))
    return (csRational)pow(csReal(a), csReal(b));
  csRational result = a.power(exponent).toRational();
  if (!neg)
    return result;
  if (result.isZero())
    CSARITHMETIC::csRaiseDivisionByZero();
  return csRational((long)1) / result;
}

CS_FORCE_INLINE csRational pow(const csRational& a, const csInteger& b)
{
  bool neg = b.isNegative();
  size_t exponent = 0;
  if (!CSMUTILS::csExponentFits(neg ? b.absolute() : b, exponent))
    return (csRational)pow((csReal)a, csReal(b));
  csRational result = CSMUTILS::csPowRational(a, exponent);
  if (!neg)
    return result;
  if (result.isZero())
    CSARITHMETIC::csRaiseDivisionByZero();
  return csRational((long)1) / result;
}

CS_FORCE_INLINE csReal pow(const csInteger& a, const csRational& b)
{
  csInteger exponent(b);
  csRational back = exponent.toRational();
  csRational copy = b;
  if (copy == back)
    return csReal(pow(a, exponent));
  return pow(csReal(a), (csReal)b);
}

CS_FORCE_INLINE csReal pow(const csRational& a, const csRational& b)
{
  return pow((csReal)a, (csReal)b);
}

CS_FORCE_INLINE csComplex pow(const csComplex_q& a, const csComplex_q& b)
{
  return pow(csComplex(a), csComplex(b));
}

CS_FORCE_INLINE csComplex pow(const csInteger& a, const csComplex& b)
{
  return pow(csComplex(a), b);
}

CS_FORCE_INLINE csComplex pow(const csRational& a, const csComplex& b)
{
  return pow(csComplex(a), b);
}

CS_FORCE_INLINE csComplex pow(const csComplex& a, const csInteger& b)
{
  return pow(a, csComplex(b));
}

CS_FORCE_INLINE csComplex pow(const csComplex& a, const csRational& b)
{
  return pow(a, csComplex(b));
}

CS_FORCE_INLINE csReal atan2(const csInteger& y, const csInteger& x)
{
  return atan2(csReal(y), csReal(x));
}

CS_FORCE_INLINE csReal atan2(const csRational& y, const csRational& x)
{
  return atan2((csReal)y, (csReal)x);
}

CS_FORCE_INLINE csComplex atan2(const csComplex_q& y, const csComplex_q& x)
{
  return atan2(csComplex(y), csComplex(x));
}

CS_FORCE_INLINE csReal hypot(const csInteger& x, const csInteger& y)
{
  return sqrt(csReal(x * x + y * y));
}

CS_FORCE_INLINE csReal hypot(const csRational& x, const csRational& y)
{
  return hypot((csReal)x, (csReal)y);
}

CS_FORCE_INLINE csReal hypot(const csComplex_q& x, const csComplex_q& y)
{
  return hypot(csComplex(x), csComplex(y));
}

CS_FORCE_INLINE csInteger floor(const csInteger& a)
{
  return a;
}

CS_FORCE_INLINE csInteger ceil(const csInteger& a)
{
  return a;
}

CS_FORCE_INLINE csInteger floor(const csRational& a)
{
  csInteger q(a);
  csRational copy = a;
  if (!copy.negativeSign())
    return q;
  if (!(copy == q.toRational()))
    return q - csInteger(1LL);
  return q;
}

CS_FORCE_INLINE csInteger ceil(const csRational& a)
{
  csInteger q(a);
  csRational copy = a;
  if (copy.negativeSign() || copy.isZero())
    return q;
  if (!(copy == q.toRational()))
    return q + csInteger(1LL);
  return q;
}

CS_FORCE_INLINE csComplex_q floor(const csComplex_q& a)
{
  return csComplex_q(floor(a.real), floor(a.imag));
}

CS_FORCE_INLINE csComplex_q ceil(const csComplex_q& a)
{
  return csComplex_q(ceil(a.real), ceil(a.imag));
}

}
