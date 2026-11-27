#include "common.h"
#include "eamath.h"

INCLUDE_ASM("scripter/nismenu", fSin__Q22EA4Mathf);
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

INCLUDE_ASM("scripter/nismenu", fCos__Q22EA4Mathf);

INCLUDE_ASM("scripter/nismenu", func_0031C128);

INCLUDE_ASM("scripter/nismenu", fATan__Q22EA4Mathf);

