#ifndef EAMATH_H
#define EAMATH_H

#include <math.h>
#include "vector.h"

// EA's shared float math helpers. fSin, fCos, fSinCos, fASin and fATan are real functions; the rest are inline
// (on PS2 they compile to expf/logf calls or to inline instructions).
namespace EA {
namespace Math {

// From the PSP debug map (EA::Math::kPi, file-local in every object that includes this header). It must stay
// visible in the translation unit: `180.0f / kPi` then folds to retail's 0x42652EE0 at compile time.
static const float kPi = 3.1415927f;

float fATan(float x);
float fASin(float x);
float fSin(float x);
float fCos(float x);
void fSinCos(float angle, float& sine, float& cosine);

inline float fExp(float x) { return expf(x); }
inline float fLog(float x) { return logf(x); }
// The arc cosine, as pi/2 less the arc sine (EA::Math::fACos in the PSP build is a real function; the PS2 inlines it).
inline float fACos(float x) { return kPi / 2.0f - fASin(x); }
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

// The next VU0 R-register random number after seeding R with `seed` (result in [1, 2)).
inline float fVURandom(float seed)
{
    float r;
    asm volatile("qmtc2.ni %1, $vf3
"
                 "vrinit R, $vf3x
"
                 "vrnext.x $vf3, R
"
                 "qmfc2.ni %0, $vf3"
                 : "=r"(r)
                 : "r"(seed));
    return r;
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
            angle += kPi;
        } else {
            angle -= kPi;
        }
    }
    return angle;
}

} // namespace Math
} // namespace EA

// floor(log2(x)) for x > 0. PSP name (INLINE_intlog2(int), which takes the float exponent); on the PS2 retail has the
// MMI plzcw (count leading sign bits) sequence inlined, with the xori and the -1 kept apart from the caller's
// arithmetic (texture memory size classes in render/bxps2tex).
inline int INLINE_intlog2(int val)
{
    long r;
    asm volatile("plzcw %0, %1\n\txori %0, %0, 0x1f\n\taddiu %0, %0, -1" : "=r"(r) : "r"(static_cast<long>(val)));
    return r;
}

// The same for an unsigned argument, which retail zero-extends (cPS2TexMan::AddTexture).
inline int INLINE_intlog2(unsigned int val)
{
    long r;
    asm volatile("plzcw %0, %1\n\txori %0, %0, 0x1f\n\taddiu %0, %0, -1"
                 : "=r"(r)
                 : "r"(static_cast<unsigned long>(val)));
    return r;
}

// The rotation as an angle about a unit axis (tquat::getAngleAxis in the PSP build). Below 1e-5 radians the axis is
// the x axis. Retail clamps w with min.s/max.s, so the g++ operators.
inline void tquat::getAngleAxis(float& angle, t4Vector& axis) const
{
    if (Vector.W > 0.0f) {
        angle = 2.0f * EA::Math::fACos(Vector.W <? 1.0f);
        if (angle >= 1e-5f) {
            axis = t4Vector(Vector.X, Vector.Y, Vector.Z, 0.0f) / EA::Math::fSin(angle * 0.5f);
        } else {
            axis = t4Vector::XAxis;
        }
    } else {
        angle = 2.0f * EA::Math::fACos(-(Vector.W >? -1.0f));
        if (angle >= 1e-5f) {
            axis = t4Vector(Vector.X, Vector.Y, Vector.Z, 0.0f) / EA::Math::fSin(angle * -0.5f);
        } else {
            axis = t4Vector::XAxis;
        }
    }
}

// t2vect::operator~ in the PSP build: the vector's length.
inline float t2Vector::operator~() const { return EA::Math::fSqrt(Vector.X * Vector.X + Vector.Y * Vector.Y); }

// The unit vector, or the vector itself when its length is 0 (t2vect::operator! in the PSP build). Returning
// constructed vectors keeps x in a register and reloads y for the zero case, as retail does.
inline t2Vector t2Vector::operator!() const
{
    float length = ~*this;
    if (length != 0.0f) {
        float inv = 1.0f / length;
        return t2Vector(Vector.X * inv, Vector.Y * inv);
    }
    return t2Vector(Vector.X, Vector.Y);
}

// t3Vector operators that need the math helpers (t3vect in the PSP build).
inline float t3Vector::operator~() const
{
    return EA::Math::fSqrt(Vector.X * Vector.X + Vector.Y * Vector.Y + Vector.Z * Vector.Z);
}

// The unit vector, or the vector itself when its length is 0. Retail keeps the components in registers for the
// length and the scaling (hence the locals) but reloads them for the zero case.
inline t3Vector t3Vector::operator!() const return result
{
    float vx = Vector.X;
    float vy = Vector.Y;
    float vz = Vector.Z;
    float length = EA::Math::fSqrt(vx * vx + vy * vy + vz * vz);
    if (length != 0.0f) {
        float inv = 1.0f / length;
        result.Vector.X = vx * inv;
        result.Vector.Y = vy * inv;
        result.Vector.Z = vz * inv;
    } else {
        result.Vector.X = Vector.X;
        result.Vector.Y = Vector.Y;
        result.Vector.Z = Vector.Z;
    }
}

// Degrees to radians (a global helper in the PSP build). Its pi has six digits, not kPi: retail's factor is
// 0x3C8EFA36 (36 copies in .lit4) and deg2rad(180) is 0x40490FDC, one ulp above kPi.
inline float deg2rad(float deg) { return deg * (3.141593f / 180.0f); }

// Table sine and cosine (PSP name; the PSP build's sincos is out of line, the PS2's is inline).
// Fills a table of 640 sine values, 512 steps to a turn, and returns it (unnamed; render/vifpacket).
float* buildSinTable(float* table);

class cSinCosTable {
public:
    // The sine table: 512 steps per turn, the cosine 128 entries on (PSP name).
    static float gSinCosTable[640];

    static void sincos(float angle, float& s, float& c)
    {
        int index = static_cast<int>(angle * (256.0f / EA::Math::kPi)) & 0x1FF;
        s = gSinCosTable[index];
        c = gSinCosTable[index + 0x80];
    }
    // The sine from the table (PSP name).
    static float use_fsin(float angle) { return gSinCosTable[static_cast<int>(angle * (256.0f / EA::Math::kPi)) & 0x1FF]; }
};

// The grow of a confirm pulse: a sine wobble of the given amplitude that settles as t reaches 1 (a global helper in
// the PSP build).
inline float getConfirmScaleMult(float frameVar, float scaleMultChangeMax)
{
    return cSinCosTable::use_fsin(frameVar * 12.566371f) * scaleMultChangeMax * (1.0f - frameVar * frameVar) + 1.0f;
}

// Wraps an angle in radians into [-pi, pi).
inline float minradian(float a)
{
    return a - EA::Math::fFloor(a * 0.15915494f + 0.5f) * 6.2831855f;
}

// Moves cur towards target by at most rate (a global helper in the PSP build).
inline float rateslide(float val, float des, float step)
{
    float result;
    if (des + step < val) {
        result = val - step;
    } else if (val < des - step) {
        result = val + step;
    } else {
        result = des;
    }
    return result;
}

// The int overload (rateslide(int, int, int) in the PSP build).
inline int rateslide(int val, int des, int step)
{
    int result;
    if (des + step < val) {
        result = val - step;
    } else if (val < des - step) {
        result = val + step;
    } else {
        result = des;
    }
    return result;
}

// Clamps x to [lo, hi] (a global helper in the PSP build). The upper clamp is the g++ minimum operator, which
// compiles to min.s. Written as an if with one result local (not a conditional expression): retail loads hi
// before the lo test, e.g. cRailslideMotion::setCrookedAngle.
inline float bracket(float lo, float v, float hi)
{
    float result;
    if (lo <= v) {
        result = v <? hi;
    } else {
        result = lo;
    }
    return result;
}

// The int overload (bracket(int, int, int) in the PSP build): a conditional expression with the g++ minimum.
inline int bracket(int lo, int v, int hi) { return lo <= v ? (v <? hi) : lo; }

// 0 below lo, 1 above hi, and the fraction of the way from lo to hi in between (a global helper in the PSP build).
inline float rampStep(const float minX, const float maxX, const float x)
{
    float result;
    if (minX <= x) {
        if (x <= maxX) {
            result = (x - minX) / (maxX - minX);
        } else {
            result = 1.0f;
        }
    } else {
        result = 0.0f;
    }
    return result;
}

// Moves current part of the way towards target, keeping the fraction smoothness of the old value, and puts the
// result in both result and current (a global helper in the PSP build).
inline void asymptote(t4Vector& newVal_outArg, t4Vector& lastVal_outArg, const t4Vector& target, float smoothness)
{
    newVal_outArg = smoothness * lastVal_outArg + (1.0f - smoothness) * target;
    lastVal_outArg = newVal_outArg;
}

// The point at w on the cubic whose coefficient rows are emat: (w^3, w^2, w, 1) times emat (a global helper in the
// PSP build). The PSP writes v through the float& accessors t4vect::w()/z()/y()/x(); the references stand in for
// them, so that GCC does not keep the address of v.Vector.W in a callee-saved register across a caller loop.
inline t4Vector splineEval(const t4Matrix& emat, float w)
{
    t4Vector v;
    float& vx = v.Vector.X;
    float& vy = v.Vector.Y;
    float& vz = v.Vector.Z;
    float& vw = v.Vector.W;
    vw = 1.0f;
    vz = w;
    vy = w * vz;
    vx = w * vy;
    return emat * v;
}

// The cubic's tangent at w: (3w^2, 2w, 1, 0) times emat (a global helper in the PSP build).
inline t4Vector splineSlope(const t4Matrix& emat, float w)
{
    t4Vector v;
    float& vx = v.Vector.X;
    float& vy = v.Vector.Y;
    float& vz = v.Vector.Z;
    float& vw = v.Vector.W;
    vw = 0.0f;
    vz = 1.0f;
    vy = w * 2.0f;
    vx = w * (w * 3.0f);
    return emat * v;
}

// t3Matrix helpers that need fSinCos (t3mat in the PSP build).
inline void t3Matrix::setRotation(const t3Vector& axis, float angle)
{
    float s, c;
    EA::Math::fSinCos(angle, s, c);
    float t = 1.0f - c;
    float tx = t * axis.Vector.X;
    float ty = t * axis.Vector.Y;
    float tz = t * axis.Vector.Z;
    float sx = s * axis.Vector.X;
    float sy = s * axis.Vector.Y;
    float sz = s * axis.Vector.Z;
    Matrix.M[0][0] = tx * axis.Vector.X + c;
    Matrix.M[1][0] = tx * axis.Vector.Y + sz;
    Matrix.M[2][0] = tx * axis.Vector.Z - sy;
    Matrix.M[0][1] = ty * axis.Vector.X - sz;
    Matrix.M[1][1] = ty * axis.Vector.Y + c;
    Matrix.M[2][1] = ty * axis.Vector.Z + sx;
    Matrix.M[0][2] = tz * axis.Vector.X + sy;
    Matrix.M[1][2] = tz * axis.Vector.Y - sx;
    Matrix.M[2][2] = tz * axis.Vector.Z + c;
}

inline void t3Matrix::rotate(const t3Vector& axis, float angle)
{
    t3Matrix rotation;
    rotation.setRotation(axis, angle);
    *this *= rotation;
}

// t4Matrix helpers that need fSinCos (t4mat in the PSP build).
inline void t4Matrix::makeAnimMat(const t3Vector& pos, const t3Vector& rot)
{
    float sx, cx, sy, cy, sz, cz;
    EA::Math::fSinCos(rot.Vector.X, sx, cx);
    EA::Math::fSinCos(rot.Vector.Y, sy, cy);
    EA::Math::fSinCos(rot.Vector.Z, sz, cz);
    float sxsy = sx * sy;
    float cxsz = cx * sz;
    Matrix.M[0][0] = cy * cz;
    Matrix.M[0][1] = -cy * sz;
    Matrix.M[0][2] = sy;
    Matrix.M[0][3] = 0.0f;
    Matrix.M[1][0] = sxsy * cz + cxsz;
    Matrix.M[1][1] = cx * cz - sxsy * sz;
    Matrix.M[1][2] = -sx * cy;
    Matrix.M[1][3] = 0.0f;
    Matrix.M[2][0] = sx * sz - cx * sy * cz;
    Matrix.M[2][1] = cxsz * sy + sx * cz;
    Matrix.M[2][2] = cx * cy;
    Matrix.M[2][3] = 0.0f;
    Matrix.M[3][0] = pos.Vector.X;
    Matrix.M[3][1] = pos.Vector.Y;
    Matrix.M[3][2] = pos.Vector.Z;
    Matrix.M[3][3] = 1.0f;
}

inline void t4Matrix::makeAnimDerivMat(const t3Vector& rot)
{
    float sy, cy, sz, cz;
    EA::Math::fSinCos(rot.Vector.Y, sy, cy);
    EA::Math::fSinCos(rot.Vector.Z, sz, cz);
    Matrix.M[0][0] = cy * cz;
    Matrix.M[0][1] = -cy * sz;
    Matrix.M[0][2] = sy;
    Matrix.M[0][3] = 0.0f;
    Matrix.M[1][0] = sz;
    Matrix.M[1][1] = cz;
    Matrix.M[1][2] = 0.0f;
    Matrix.M[1][3] = 0.0f;
    Matrix.M[2][0] = 0.0f;
    Matrix.M[2][1] = 0.0f;
    Matrix.M[2][2] = 1.0f;
    Matrix.M[2][3] = 0.0f;
    Matrix.M[3][0] = 0.0f;
    Matrix.M[3][1] = 0.0f;
    Matrix.M[3][2] = 0.0f;
    Matrix.M[3][3] = 1.0f;
}

// The rotation by angle about axis (PSP tquat::setrotation): *this = tQuaternion(cos, sin * axis).
inline void tquat::setrotation(const t4Vector& axis, float angle)
{
    float s, c;
    EA::Math::fSinCos(angle * 0.5f, s, c);
    *this = tQuaternion(c, s * axis.Vector.X, s * axis.Vector.Y, s * axis.Vector.Z);
}

inline void t4Matrix::setRotation(const t4Vector& axis, float angle)
{
    float s, c;
    EA::Math::fSinCos(angle, s, c);
    float t = 1.0f - c;
    float tx = t * axis.Vector.X;
    float ty = t * axis.Vector.Y;
    float tz = t * axis.Vector.Z;
    float sx = s * axis.Vector.X;
    float sy = s * axis.Vector.Y;
    float sz = s * axis.Vector.Z;
    Matrix.M[0][0] = tx * axis.Vector.X + c;
    Matrix.M[1][0] = tx * axis.Vector.Y + sz;
    Matrix.M[2][0] = tx * axis.Vector.Z - sy;
    Matrix.M[3][0] = 0.0f;
    Matrix.M[0][1] = ty * axis.Vector.X - sz;
    Matrix.M[1][1] = ty * axis.Vector.Y + c;
    Matrix.M[2][1] = ty * axis.Vector.Z + sx;
    Matrix.M[3][1] = 0.0f;
    Matrix.M[0][2] = tz * axis.Vector.X + sy;
    Matrix.M[1][2] = tz * axis.Vector.Y - sx;
    Matrix.M[2][2] = tz * axis.Vector.Z + c;
    Matrix.M[3][2] = 0.0f;
    Matrix.M[0][3] = 0.0f;
    Matrix.M[1][3] = 0.0f;
    Matrix.M[2][3] = 0.0f;
    Matrix.M[3][3] = 1.0f;
}

inline void t4Matrix::rotate(const t4Vector& axis, float angle)
{
    t4Matrix rotation;
    rotation.setRotation(axis, angle);
    *this *= rotation;
}

inline void t4Matrix::preRotate(const t4Vector& axis, float angle)
{
    t4Matrix old(*this);
    t4Vector offset = old.getOffset();
    old.setOffset(t4Vector::Origin);
    setRotation(axis, angle);
    setOffset(offset);
    *this *= old;
}

#endif /* EAMATH_H */
