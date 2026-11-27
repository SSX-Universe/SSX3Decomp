#include "common.h"
#include "eamath.h"

// bx/math3d.cpp (the July 17 prototype asserts name it): 3D math helpers and, on the PS2, the out-of-line
// EA::Math functions (fSinCos, fSin, fCos, fASin, fATan).

INCLUDE_ASM("bx/math3d", det2x2__Fffff);

INCLUDE_ASM("bx/math3d", det3x3__Ffffffffff);

INCLUDE_ASM("bx/math3d", det4x4__FP5t4mat);

INCLUDE_ASM("bx/math3d", adjoint__FP5t4mat);

INCLUDE_ASM("bx/math3d", func_0031B6C8);

INCLUDE_ASM("bx/math3d", func_0031B748);

INCLUDE_ASM("bx/math3d", func_0031B7A8);

INCLUDE_ASM("bx/math3d", func_0031B9B0);

INCLUDE_ASM("bx/math3d", func_0031BB30);

INCLUDE_ASM("bx/math3d", func_0031BCB0);

INCLUDE_ASM("bx/math3d", fSinCos__Q22EA4MathfRfT2);

INCLUDE_ASM("bx/math3d", fSin__Q22EA4Mathf);
#ifdef SKIP_ASM
// Reduces to the nearest quarter turn, then uses a Taylor polynomial: cosine for odd quadrants, sine for
// even ones.
float EA::Math::fSin(float x)
{
    float turns = x * (2.0f / kPi);
    if (x < 0.0f) {
        turns -= 0.5f;
    } else {
        turns += 0.5f;
    }
    // Truncates in the FPU, keeping both the integer and its float (inline asm in the original: the three
    // instructions are contiguous and reuse the register).
    int quadrant;
    asm("cvt.w.s %0, %0\n\t"
        "mfc1 %1, %0\n\t"
        "cvt.s.w %0, %0"
        : "+f"(turns), "=r"(quadrant));
    x -= turns * (kPi / 2.0f);
    float x2 = x * x;
    float result;
    if (quadrant & 1) {
        result = x2 * 2.4801591e-05f;
        result = (result + -0.001388889f) * x2;
        result = (result + 1.0f / 24.0f) * x2;
        result = (result + -0.5f) * x2;
        result += 1.0f;
    } else {
        result = x2 * 2.7557323e-06f;
        result = (result + -0.00019841273f) * x2;
        result = (result + 1.0f / 120.0f) * x2;
        result = (result + -1.0f / 6.0f) * x2;
        result = result * x + x;
    }
    if (quadrant & 2) {
        result = -result;
    }
    return result;
}
#endif

INCLUDE_ASM("bx/math3d", fCos__Q22EA4Mathf);
#ifdef SKIP_ASM
// The same quarter-turn reduction as fSin, one quadrant on: sine polynomial for odd quadrants, cosine for
// even ones.
float EA::Math::fCos(float x)
{
    float turns = x * (2.0f / kPi);
    if (x < 0.0f) {
        turns -= 0.5f;
    } else {
        turns += 0.5f;
    }
    int quadrant;
    asm("cvt.w.s %0, %0\n\t"
        "mfc1 %1, %0\n\t"
        "cvt.s.w %0, %0"
        : "+f"(turns), "=r"(quadrant));
    x -= turns * (kPi / 2.0f);
    float x2 = x * x;
    float result;
    if (quadrant & 1) {
        result = x2 * 2.7557323e-06f;
        result = (result + -0.00019841273f) * x2;
        result = (result + 1.0f / 120.0f) * x2;
        result = (result + -1.0f / 6.0f) * x2;
        result = result * x + x;
    } else {
        result = x2 * 2.4801591e-05f;
        result = (result + -0.001388889f) * x2;
        result = (result + 1.0f / 24.0f) * x2;
        result = (result + -0.5f) * x2;
        result += 1.0f;
    }
    if ((quadrant + 1) & 2) {
        result = -result;
    }
    return result;
}
#endif

INCLUDE_ASM("bx/math3d", fASin__Q22EA4Mathf);

INCLUDE_ASM("bx/math3d", fATan__Q22EA4Mathf);
#ifdef SKIP_ASM
// The polynomial of fATan, in small data (unnamed; see docs/unnamed_symbols.md).
extern float D_004A3EE0;
extern float D_004A3EE4;
extern float D_004A3EE8;
extern float D_004A3EEC;

// The arctangent as the arcsine of x / sqrt(1 + x*x), by polynomial. Beyond 1 in magnitude it works from the
// complement, 1 / sqrt(1 + x*x), and measures from a quarter turn.
// 96.84%: only the load order in the first branch differs (see docs/problematic_functions.md). The
// coefficients are loaded into locals first, as retail does.
float EA::Math::fATan(float x)
{
    if (x < -1.0f) {
        float c0 = D_004A3EE0;
        float c1 = D_004A3EE4;
        float c2 = D_004A3EE8;
        float c3 = D_004A3EEC;
        float t = 1.0f / (x * x + 1.0f);
        x = fSqrt(t);
        return x * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f) + -kPi / 2.0f;
    }
    if (x > 1.0f) {
        float c0 = D_004A3EE0;
        float c1 = D_004A3EE4;
        float c2 = D_004A3EE8;
        float c3 = D_004A3EEC;
        float t = 1.0f / (x * x + 1.0f);
        x = fSqrt(t);
        return kPi / 2.0f - x * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f);
    }
    float c0 = D_004A3EE0;
    float c1 = D_004A3EE4;
    float c2 = D_004A3EE8;
    float c3 = D_004A3EEC;
    float x2 = x * x;
    float t = x2 / (x2 + 1.0f);
    float root = fSqrt(t);
    float result = root * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f);
    if (x < 0.0f) {
        result = -result;
    }
    return result;
}
#endif

