#ifndef EAMATH_H
#define EAMATH_H

#include <math.h>

// EA's shared float math helpers. fATan, fSin and fCos are real functions; the rest are inline
// (on PS2 they compile to expf/logf calls or to inline instructions).
namespace EA {
namespace Math {

float fATan(float x);
float fSin(float x);
float fCos(float x);

inline float fExp(float x) { return expf(x); }
inline float fLog(float x) { return logf(x); }
inline float fAbs(float x)
{
    float r;
    asm("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}
inline float fSqrt(float x)
{
    float r;
    asm("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

// Truncates towards zero without leaving the FPU.
inline float fTrunc(float x)
{
    float r;
    asm("cvt.w.s %0, %1\n\tcvt.s.w %0, %0" : "=f"(r) : "f"(x));
    return r;
}

inline float fFloor(float x)
{
    float f = fTrunc(x);
    if (x < f) {
        f -= 1.0f;
    }
    return f;
}

inline float fCeil(float x)
{
    float f = fTrunc(x);
    if (f < x) {
        f += 1.0f;
    }
    return f;
}

inline float fPow(float x, float y) { return fExp(fLog(x) * y); }

inline float fMin(float a, float b)
{
    float r;
    asm("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

inline float fMax(float a, float b)
{
    float r;
    asm("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

inline float fATan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) {
            return y;
        }
        if (y >= 0.0f) {
            return 1.5707964f;
        }
        return -1.5707964f;
    }

    float angle = fATan(y / x);
    if (x < 0.0f) {
        if (y > 0.0f) {
            angle += 3.1415927f;
        } else {
            angle -= 3.1415927f;
        }
    }
    return angle;
}

} // namespace Math
} // namespace EA

// Wraps an angle in radians into [-pi, pi).
inline float minradian(float angle)
{
    return angle - EA::Math::fFloor(angle * 0.15915494f + 0.5f) * 6.2831855f;
}

// Clamps x to [lo, hi] (a global helper in the PSP build). The upper clamp is the g++ minimum operator, which
// compiles to min.s.
inline float bracket(float lo, float x, float hi)
{
    if (lo <= x) {
        return x <? hi;
    }
    return lo;
}

#endif /* EAMATH_H */
