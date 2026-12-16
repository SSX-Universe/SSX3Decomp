#include "common.h"
#include "bx/math3d.h"
#include "eamath.h"
#include "animation/animmodel.h"

// bx/math3d.cpp (the July 17 prototype asserts name it): 3D math helpers and, on the PS2, the out-of-line
// EA::Math functions (fSinCos, fSin, fCos, fASin, fATan).

// The arcsine/arctangent polynomial shared by fASin and fATan (descriptive name): one 16-byte table in small
// data, as retail reads it gp-relative. Reading its elements at an offset is what puts coefficient 1 in the
// first bc1f delay slot of fASin and fATan: gcc counts a symbol+offset load as two insns, so the delay-slot
// filler skips coefficients 4, 3 and 2 (docs/gcc_internals.md section 7).
float kASinCoeff[4] __attribute__((section(".sdata"))) = {
    0.167702273f, 0.0676585063f, 0.0520050302f, 0.0549847297f,
};

INCLUDE_ASM("bx/math3d", det2x2__Fffff);
#ifdef SKIP_ASM
// The 2x2 determinant, row by row.
float det2x2(float a, float b, float c, float d)
{
    return a * d - b * c;
}
#endif

INCLUDE_ASM("bx/math3d", det3x3__Ffffffffff);
#ifdef SKIP_ASM
// The 3x3 determinant, row by row, expanded along the first column.
float det3x3(float m00, float m01, float m02, float m10, float m11, float m12, float m20, float m21, float m22)
{
    return m00 * det2x2(m11, m12, m21, m22) - m10 * det2x2(m01, m02, m21, m22) + m20 * det2x2(m01, m02, m11, m12);
}
#endif

INCLUDE_ASM("bx/math3d", det4x4__FP5t4mat);
#ifdef SKIP_ASM
// The 4x4 determinant, expanded along the first row. The minors are passed to det3x3 column by column.
float det4x4(t4mat* mat)
{
    // Declared column by column, loaded row by row.
    float m00, m10, m20, m30;
    float m01, m11, m21, m31;
    float m02, m12, m22, m32;
    float m03, m13, m23, m33;

    m00 = mat->Rows[0][0];
    m01 = mat->Rows[0][1];
    m02 = mat->Rows[0][2];
    m03 = mat->Rows[0][3];
    m10 = mat->Rows[1][0];
    m11 = mat->Rows[1][1];
    m12 = mat->Rows[1][2];
    m13 = mat->Rows[1][3];
    m20 = mat->Rows[2][0];
    m21 = mat->Rows[2][1];
    m22 = mat->Rows[2][2];
    m23 = mat->Rows[2][3];
    m30 = mat->Rows[3][0];
    m31 = mat->Rows[3][1];
    m32 = mat->Rows[3][2];
    m33 = mat->Rows[3][3];

    return m00 * det3x3(m11, m21, m31, m12, m22, m32, m13, m23, m33)
        - m01 * det3x3(m10, m20, m30, m12, m22, m32, m13, m23, m33)
        + m02 * det3x3(m10, m20, m30, m11, m21, m31, m13, m23, m33)
        - m03 * det3x3(m10, m20, m30, m11, m21, m31, m12, m22, m32);
}
#endif

INCLUDE_ASM("bx/math3d", adjoint__FP5t4mat);
#ifdef SKIP_ASM
// Replaces mat with its adjugate (the transposed cofactors), column by column.
void adjoint(t4mat* mat)
{
    // Declared column by column, loaded row by row.
    float m00, m10, m20, m30;
    float m01, m11, m21, m31;
    float m02, m12, m22, m32;
    float m03, m13, m23, m33;

    m00 = mat->Rows[0][0];
    m01 = mat->Rows[0][1];
    m02 = mat->Rows[0][2];
    m03 = mat->Rows[0][3];
    m10 = mat->Rows[1][0];
    m11 = mat->Rows[1][1];
    m12 = mat->Rows[1][2];
    m13 = mat->Rows[1][3];
    m20 = mat->Rows[2][0];
    m21 = mat->Rows[2][1];
    m22 = mat->Rows[2][2];
    m23 = mat->Rows[2][3];
    m30 = mat->Rows[3][0];
    m31 = mat->Rows[3][1];
    m32 = mat->Rows[3][2];
    m33 = mat->Rows[3][3];

    mat->Rows[0][0] = det3x3(m11, m21, m31, m12, m22, m32, m13, m23, m33);
    mat->Rows[1][0] = -det3x3(m10, m20, m30, m12, m22, m32, m13, m23, m33);
    mat->Rows[2][0] = det3x3(m10, m20, m30, m11, m21, m31, m13, m23, m33);
    mat->Rows[3][0] = -det3x3(m10, m20, m30, m11, m21, m31, m12, m22, m32);
    mat->Rows[0][1] = -det3x3(m01, m21, m31, m02, m22, m32, m03, m23, m33);
    mat->Rows[1][1] = det3x3(m00, m20, m30, m02, m22, m32, m03, m23, m33);
    mat->Rows[2][1] = -det3x3(m00, m20, m30, m01, m21, m31, m03, m23, m33);
    mat->Rows[3][1] = det3x3(m00, m20, m30, m01, m21, m31, m02, m22, m32);
    mat->Rows[0][2] = det3x3(m01, m11, m31, m02, m12, m32, m03, m13, m33);
    mat->Rows[1][2] = -det3x3(m00, m10, m30, m02, m12, m32, m03, m13, m33);
    mat->Rows[2][2] = det3x3(m00, m10, m30, m01, m11, m31, m03, m13, m33);
    mat->Rows[3][2] = -det3x3(m00, m10, m30, m01, m11, m31, m02, m12, m32);
    mat->Rows[0][3] = -det3x3(m01, m11, m21, m02, m12, m22, m03, m13, m23);
    mat->Rows[1][3] = det3x3(m00, m10, m20, m02, m12, m22, m03, m13, m23);
    mat->Rows[2][3] = -det3x3(m00, m10, m20, m01, m11, m21, m03, m13, m23);
    mat->Rows[3][3] = det3x3(m00, m10, m20, m01, m11, m21, m02, m12, m22);
}
#endif

INCLUDE_ASM("bx/math3d", invert__5t4mat);
#ifdef SKIP_ASM
void t4mat::invert()
{
    float det = det4x4(this);
    adjoint(this);
    // The VU0 row scale is t4Matrix's (on the PSP t4Matrix derives from t4mat; the layouts are the same).
    *reinterpret_cast<t4Matrix*>(this) *= 1.0f / det;
}
#endif

INCLUDE_ASM("bx/math3d", __5tPoseRC8t4Matrix);
#ifdef SKIP_ASM
tPose::tPose(const t4Matrix& m)
{
    P = t4Vector(m.Unknown00[3][0], m.Unknown00[3][1], m.Unknown00[3][2], m.Unknown00[3][3]);
    Q = matrixToQuat(m);
}
#endif

INCLUDE_ASM("bx/math3d", matrixToQuat__FRC8t4Matrix);
#ifdef SKIP_ASM
// Rotation matrix to quaternion (Shoemake): from the trace when positive, otherwise from the largest diagonal
// term. Returns the quaternion through the caller's result slot (named return value).
tquat matrixToQuat(const t4Matrix& m) return q
{
    float tr = m.Unknown00[0][0] + m.Unknown00[1][1] + m.Unknown00[2][2];
    if (0.0f < tr) {
        float scale = EA::Math::fSqrt(tr + 1.0f);
        q.w = scale * 0.5f;
        scale = 0.5f / scale;
        q.x = (m.Unknown00[1][2] - m.Unknown00[2][1]) * scale;
        q.y = (m.Unknown00[2][0] - m.Unknown00[0][2]) * scale;
        q.z = (m.Unknown00[0][1] - m.Unknown00[1][0]) * scale;
    } else {
        float quat[4];
        int i = 0;
        if (m.Unknown00[0][0] < m.Unknown00[1][1]) {
            i = 1;
        }
        if (m.Unknown00[i][i] < m.Unknown00[2][2]) {
            i = 2;
        }
        int j = (i + 1) % 3;
        int k = (j + 1) % 3;
        float scale = EA::Math::fSqrt(m.Unknown00[i][i] - m.Unknown00[j][j] - m.Unknown00[k][k] + 1.0f);
        quat[i] = scale * 0.5f;
        if (scale != 0.0f) {
            scale = 0.5f / scale;
        }
        quat[3] = (m.Unknown00[j][k] - m.Unknown00[k][j]) * scale;
        quat[j] = (m.Unknown00[i][j] + m.Unknown00[j][i]) * scale;
        quat[k] = (m.Unknown00[i][k] + m.Unknown00[k][i]) * scale;
        q.x = quat[0];
        q.y = quat[1];
        q.z = quat[2];
        q.w = quat[3];
    }
}
#endif

INCLUDE_ASM("bx/math3d", rotateto__5tquatRC8t4VectorT1);
#ifdef SKIP_ASM
// Turns this by the shortest rotation taking the direction from to the direction to (PSP tquat::rotateto, with rotate inlined).
void tquat::rotateto(const t4Vector& from, const t4Vector& to)
{
    t4Vector axis = from % to;
    float len = ~axis;
    if (len != 0.0f) {
        float limit = 0.99999f;
        axis /= len;
        if (limit < len) {
            len = limit;
        }
        float angle;
        if (from * to < 0.0f) {
            angle = EA::Math::kPi - EA::Math::fASin(len);
        } else {
            angle = EA::Math::fASin(len);
        }
        rotate(axis, angle);
    }
}
#endif

INCLUDE_ASM("bx/math3d", prerotateto__5tquatRC8t4VectorT1);
#ifdef SKIP_ASM
// The same turn applied on the left (PSP tquat::prerotateto, prerotate inlined).
void tquat::prerotateto(const t4Vector& from, const t4Vector& to)
{
    t4Vector axis = from % to;
    float len = ~axis;
    if (len != 0.0f) {
        float limit = 0.99999f;
        axis /= len;
        if (limit < len) {
            len = limit;
        }
        float angle;
        if (from * to < 0.0f) {
            angle = EA::Math::kPi - EA::Math::fASin(len);
        } else {
            angle = EA::Math::fASin(len);
        }
        prerotate(axis, angle);
    }
}
#endif

INCLUDE_ASM("bx/math3d", slerp__C5tquatfRC5tquat);
#ifdef SKIP_ASM
// Spherical interpolation from this (t = 0) to other (t = 1) along the shorter arc (PSP tquat::slerp, minus its
// range assert). Nearly parallel quaternions fall back to a linear blend.
tquat tquat::slerp(float t, const tquat& other) const
{
    float dot = x * other.x + y * other.y + z * other.z + w * other.w;
    tquat target;
    if (dot < 0.0f) {
        target.x = -other.x;
        target.y = -other.y;
        target.z = -other.z;
        target.w = -other.w;
        dot = -dot;
    } else {
        target.x = other.x;
        target.y = other.y;
        target.z = other.z;
        target.w = other.w;
    }
    float a;
    float b;
    if (1.0f - dot > 0.001f) {
        float angle = EA::Math::kPi / 2.0f - EA::Math::fASin(dot);
        float sine = EA::Math::fSin(angle);
        a = EA::Math::fSin((1.0f - t) * angle) / sine;
        b = EA::Math::fSin(t * angle) / sine;
    } else {
        a = 1.0f - t;
        b = t;
    }
    tquat result;
    result.x = a * x + b * target.x;
    result.y = a * y + b * target.y;
    result.z = a * z + b * target.z;
    result.w = a * w + b * target.w;
    return result;
}
#endif

INCLUDE_ASM("bx/math3d", fSinCos__Q22EA4MathfRfT2);
#ifdef SKIP_ASM
// The quarter-turn reduction of fSin, then the sine polynomial once; the cosine is sqrt(1 - sine^2), and the
// quadrant picks which is which and their signs.
void EA::Math::fSinCos(float angle, float& sine, float& cosine)
{
    float turns = angle * (2.0f / kPi);
    if (angle < 0.0f) {
        turns -= 0.5f;
    } else {
        turns += 0.5f;
    }
    int quadrant;
    asm("cvt.w.s %0, %0\n\t"
        "mfc1 %1, %0\n\t"
        "cvt.s.w %0, %0"
        : "+f"(turns), "=r"(quadrant));
    angle -= turns * (kPi / 2.0f);
    float x2 = angle * angle;
    float s = x2 * 2.7557323e-06f;
    s = (s + -0.00019841273f) * x2;
    s = (s + 1.0f / 120.0f) * x2;
    s = (s + -1.0f / 6.0f) * x2;
    s = (s + 1.0f) * angle;
    float c = fSqrt(1.0f - s * s);
    switch (quadrant & 3) {
    case 0:
        sine = s;
        cosine = c;
        break;
    case 1:
        sine = c;
        cosine = -s;
        break;
    case 2:
        sine = -s;
        cosine = -c;
        break;
    case 3:
        sine = -c;
        cosine = s;
        break;
    }
}
#endif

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
#ifdef SKIP_ASM
// The arcsine by polynomial (the same coefficients as fATan). Beyond 1/sqrt(2) in magnitude it works from
// sqrt(1 - x*x) and measures from a quarter turn.
float EA::Math::fASin(float x)
{
    if (x < -0.70710677f) {
        float c0 = kASinCoeff[0];
        float c1 = kASinCoeff[1];
        float c2 = kASinCoeff[2];
        float c3 = kASinCoeff[3];
        float t = 1.0f - x * x;
        x = fSqrt(t);
        return x * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f) + -kPi / 2.0f;
    }
    if (x > 0.70710677f) {
        float c0 = kASinCoeff[0];
        float c1 = kASinCoeff[1];
        float c2 = kASinCoeff[2];
        float c3 = kASinCoeff[3];
        float t = 1.0f - x * x;
        x = fSqrt(t);
        return kPi / 2.0f - x * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f);
    }
    float c0 = kASinCoeff[0];
    float c1 = kASinCoeff[1];
    float c2 = kASinCoeff[2];
    float c3 = kASinCoeff[3];
    float t = x * x;
    return t * (c0 + t * (c1 + t * (c2 + t * c3))) * x + x;
}
#endif

INCLUDE_ASM("bx/math3d", fATan__Q22EA4Mathf);
#ifdef SKIP_ASM

// The arctangent as the arcsine of x / sqrt(1 + x*x), by polynomial. Beyond 1 in magnitude it works from the
// complement, 1 / sqrt(1 + x*x), and measures from a quarter turn.
// The coefficients are loaded into locals first, as retail does.
float EA::Math::fATan(float x)
{
    if (x < -1.0f) {
        float c0 = kASinCoeff[0];
        float c1 = kASinCoeff[1];
        float c2 = kASinCoeff[2];
        float c3 = kASinCoeff[3];
        float t = 1.0f / (x * x + 1.0f);
        x = fSqrt(t);
        return x * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f) + -kPi / 2.0f;
    }
    if (x > 1.0f) {
        float c0 = kASinCoeff[0];
        float c1 = kASinCoeff[1];
        float c2 = kASinCoeff[2];
        float c3 = kASinCoeff[3];
        float t = 1.0f / (x * x + 1.0f);
        x = fSqrt(t);
        return kPi / 2.0f - x * (t * (c0 + t * (c1 + t * (c2 + t * c3))) + 1.0f);
    }
    float c0 = kASinCoeff[0];
    float c1 = kASinCoeff[1];
    float c2 = kASinCoeff[2];
    float c3 = kASinCoeff[3];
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

