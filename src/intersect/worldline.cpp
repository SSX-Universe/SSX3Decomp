#include "common.h"
#include "intersect/worldinttypes.h"
#include "intersect/intersectinfo.h"
#include "world/worldcache.h"

INCLUDE_ASM("intersect/worldline", __10cWorldLineRC8t4VectorT1f13tIntPrecision);
#ifdef SKIP_ASM
// The box is the segment's bounds.
cWorldLine::cWorldLine(const t4Vector& ap0, const t4Vector& ap1, float aIdealParam, tIntPrecision precision)
{
    mPrecision = precision;
    p0 = origP0 = ap0;
    dp = origDp = ap1 - ap0;
    idealParam = aIdealParam;
    boxMax = t4Vector(ap1.Vector.X < ap0.Vector.X ? ap0.Vector.X : ap1.Vector.X, ap1.Vector.Y < ap0.Vector.Y ? ap0.Vector.Y : ap1.Vector.Y,
                      ap1.Vector.Z < ap0.Vector.Z ? ap0.Vector.Z : ap1.Vector.Z, 1.0f);
    boxMin = t4Vector(ap0.Vector.X < ap1.Vector.X ? ap0.Vector.X : ap1.Vector.X, ap0.Vector.Y < ap1.Vector.Y ? ap0.Vector.Y : ap1.Vector.Y,
                      ap0.Vector.Z < ap1.Vector.Z ? ap0.Vector.Z : ap1.Vector.Z, 1.0f);
    boxCenter = (boxMin + boxMax) / 2.0f;
}
#endif

INCLUDE_ASM("intersect/worldline", IsInBoxTransformed__C10cWorldLineRC8t3VectorT1);
#ifdef SKIP_ASM
bool cWorldLine::IsInBoxTransformed(const t3Vector& bMin, const t3Vector& bMax) const
{
    t4Vector p1 = p0 + dp;
    if ((p0.Vector.X < bMin.Vector.X && p1.Vector.X < bMin.Vector.X) || (p0.Vector.X > bMax.Vector.X && p1.Vector.X > bMax.Vector.X)) {
        return false;
    }
    if ((p0.Vector.Y < bMin.Vector.Y && p1.Vector.Y < bMin.Vector.Y) || (p0.Vector.Y > bMax.Vector.Y && p1.Vector.Y > bMax.Vector.Y)) {
        return false;
    }
    if ((p0.Vector.Z < bMin.Vector.Z && p1.Vector.Z < bMin.Vector.Z) || (p0.Vector.Z > bMax.Vector.Z && p1.Vector.Z > bMax.Vector.Z)) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("intersect/worldline", Transform__10cWorldLineRC8t4Matrixf);
#ifdef SKIP_ASM
void cWorldLine::Transform(const t4Matrix& mat, float scale)
{
    t4Vector scales(scale, scale, scale, 1.0f);
    p0 = (mat * origP0).scale(scales);
    dp = (mat * origDp).scale(scales);
    isTransformed = true;
}
#endif

INCLUDE_ASM("intersect/worldline", UnTransform__10cWorldLine);
#ifdef SKIP_ASM
void cWorldLine::UnTransform()
{
    p0 = origP0;
    dp = origDp;
    isTransformed = false;
}
#endif

INCLUDE_ASM("intersect/worldline", IsTriInt__C10cWorldLineRC8t4VectorN31R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldLine::IsTriInt(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n,
                          t4Vector& ipos, t4Vector& inorm, float& param) const
{
    float approach = dp * n;
    if (fabsf(approach) < 1.0e-10f) {
        return false;
    }
    param = ((a - p0) * n) / approach;
    if (param < 0.0f || param > 1.0f) {
        return false;
    }
    ipos = p0 + dp * param;
    inorm = n;
    return gIsPointInsideTri(a, b, c, ipos, 0.0001f);
}
#endif

INCLUDE_ASM("intersect/worldline", Is2SidedTriInt__C10cWorldLineRC8t4VectorN31R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldLine::Is2SidedTriInt(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n,
                                t4Vector& ipos, t4Vector& inorm, float& param) const
{
    if (dp * n < 0.0f) {
        return IsTriInt(a, b, c, -n, ipos, inorm, param);
    }
    return IsTriInt(a, b, c, n, ipos, inorm, param);
}
#endif

INCLUDE_ASM("intersect/worldline", IsSphTreeInt__C10cWorldLineP12bxSphereTreeP14tIntersectInfoi);
#ifdef SKIP_ASM
// Line tests don't hit sphere trees.
int cWorldLine::IsSphTreeInt(bxSphereTree* tree, tIntersectInfo* ti, int num) const
{
    return 0;
}
#endif

INCLUDE_ASM("intersect/worldline", IsBoxInt__C10cWorldLineRC8t3VectorT1P14tIntersectInfoi);
#ifdef SKIP_ASM
// Slab test of the segment against the box (PSP names): up to two hits, where it enters and where it leaves,
// each with the face's axis normal.
int cWorldLine::IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, tIntersectInfo* ti, int num) const
{
    const float* pMin = &bMin.Vector.X;
    const float* pMax = &bMax.Vector.X;
    const float* pdp = &dp.Vector.X;
    const float* pp0 = &p0.Vector.X;
    int nmin = -1;
    int nmax = -1;
    float tmin = -1.0f;
    float tmax = 2.0f;
    for (int i = 0; i < 3; i++, pMin++, pMax++, pdp++, pp0++) {
        if (fabsf(*pdp) > 1.0e-10f) {
            float t0 = (*pMin - *pp0) / *pdp;
            float t1 = (*pMax - *pp0) / *pdp;
            int m = i * 2;
            if (t1 < t0) {
                float t = t0;
                m++;
                t0 = t1;
                t1 = t;
            }
            if (t0 > tmin) {
                tmin = t0;
                nmin = m;
            }
            if (t1 < tmax) {
                tmax = t1;
                nmax = m ^ 1;
            }
            if (tmax < tmin || tmax < 0.0f || tmin > 1.0f) {
                return 0;
            }
        }
    }
    static const t4Vector norms[6] = {
        t4Vector(-1.0f, 0.0f, 0.0f, 0.0f), t4Vector(1.0f, 0.0f, 0.0f, 0.0f), t4Vector(0.0f, -1.0f, 0.0f, 0.0f),
        t4Vector(0.0f, 1.0f, 0.0f, 0.0f),  t4Vector(0.0f, 0.0f, -1.0f, 0.0f), t4Vector(0.0f, 0.0f, 1.0f, 0.0f),
    };
    int idx = 0;
    if (tmin >= 0.0f) {
        ti[idx].Init();
        ti[idx].Inorm = norms[nmin];
        ti[idx].Ipos = p0 + dp * tmin;
        ti[idx].Iparam = tmin;
        idx++;
    }
    if (tmax < 1.0f) {
        ti[idx].Init();
        ti[idx].Inorm = norms[nmax];
        ti[idx].Ipos = p0 + dp * tmax;
        ti[idx].Iparam = tmax;
        idx++;
    }
    return idx;
}
#endif

INCLUDE_ASM("intersect/worldline", IntersectSubPatch__C10cWorldLinePC12tPatchRecordRfT2R8t4VectorT4T2);
#ifdef SKIP_ASM
// Component k of the four rows.
static inline t4Vector SubPatchColumn(const t4Matrix& rows, int k)
{
    return t4Vector(rows.Matrix.M[0][k], rows.Matrix.M[1][k], rows.Matrix.M[2][k], rows.Matrix.M[3][k]);
}

// Refines (u, v) by four Newton steps on the patch towards the line. Each step solves [dP/du dP/dv -dp] * delta =
// p0 - P(u, v); if u or v leaves [0, 1] it returns without a hit, else it writes P(u, v) and the surface normal.
// The line parameter isn't kept (DevvyDont's port).
void cWorldLine::IntersectSubPatch(const tPatchRecord* pPatch, float& s, float& t, t4Vector& ipos, t4Vector& inorm,
                                   float&) const
{
    const t4Matrix& mat0 = pPatch->m_fBm0;
    const t4Matrix& mat1 = pPatch->m_fBm1;
    const t4Matrix& mat2 = pPatch->m_fBm2;
    const t4Matrix& mat3 = pPatch->m_fBm3;
    t4Vector surface;
    t4Matrix rows;
    float v2 = t * t;
    float v3 = t * v2;
    float u2 = s * s;
    float u3 = s * u2;
    t4Vector vPowers(v3, v2, t, 1.0f);
    t4Vector uPowers(u3, u2, s, 1.0f);
    rows.setXAxis(mat0 * uPowers);
    rows.setYAxis(mat1 * uPowers);
    rows.setZAxis(mat2 * uPowers);
    rows.setOffset(mat3 * uPowers);
    surface = t4Vector(SubPatchColumn(rows, 0) * vPowers, SubPatchColumn(rows, 1) * vPowers,
                       SubPatchColumn(rows, 2) * vPowers, 1.0f);
    t4Vector vSlope(3.0f * v2, 2.0f * t, 1.0f, 0.0f);
    t4Vector uSlope(3.0f * u2, 2.0f * s, 1.0f, 0.0f);
    float dvx = vSlope * SubPatchColumn(rows, 0);
    float dvy = vSlope * SubPatchColumn(rows, 1);
    float dvz = vSlope * SubPatchColumn(rows, 2);
    rows.setXAxis(mat0 * uSlope);
    rows.setYAxis(mat1 * uSlope);
    rows.setZAxis(mat2 * uSlope);
    rows.setOffset(mat3 * uSlope);
    float dux = vPowers * SubPatchColumn(rows, 0);
    float duy = vPowers * SubPatchColumn(rows, 1);
    float duz = vPowers * SubPatchColumn(rows, 2);
    for (int i = 0; i < 4; i++) {
        t3Vector offset(p0 - surface);
        t3Matrix jacobian;
        jacobian.Matrix.M[0][0] = dux;
        jacobian.Matrix.M[1][0] = dvx;
        jacobian.Matrix.M[2][0] = -dp.Vector.X;
        jacobian.Matrix.M[0][1] = duy;
        jacobian.Matrix.M[1][1] = dvy;
        jacobian.Matrix.M[2][1] = -dp.Vector.Y;
        jacobian.Matrix.M[0][2] = duz;
        jacobian.Matrix.M[1][2] = dvz;
        jacobian.Matrix.M[2][2] = -dp.Vector.Z;
        jacobian.invert();
        t3Vector delta = jacobian * offset;
        s += delta.Vector.X;
        t += delta.Vector.Y;
        if (s < 0.0f || 1.0f < s || t < 0.0f || 1.0f < t) {
            return;
        }
        v2 = t * t;
        v3 = t * v2;
        u2 = s * s;
        u3 = s * u2;
        vPowers = t4Vector(v3, v2, t, 1.0f);
        uPowers = t4Vector(u3, u2, s, 1.0f);
        rows.setXAxis(mat0 * uPowers);
        rows.setYAxis(mat1 * uPowers);
        rows.setZAxis(mat2 * uPowers);
        rows.setOffset(mat3 * uPowers);
        surface = t4Vector(SubPatchColumn(rows, 0) * vPowers, SubPatchColumn(rows, 1) * vPowers,
                           SubPatchColumn(rows, 2) * vPowers, 1.0f);
        vSlope = t4Vector(3.0f * v2, 2.0f * t, 1.0f, 0.0f);
        uSlope = t4Vector(3.0f * u2, 2.0f * s, 1.0f, 0.0f);
        dvx = vSlope * SubPatchColumn(rows, 0);
        dvy = vSlope * SubPatchColumn(rows, 1);
        dvz = vSlope * SubPatchColumn(rows, 2);
        rows.setXAxis(mat0 * uSlope);
        rows.setYAxis(mat1 * uSlope);
        rows.setZAxis(mat2 * uSlope);
        rows.setOffset(mat3 * uSlope);
        dux = vPowers * SubPatchColumn(rows, 0);
        duy = vPowers * SubPatchColumn(rows, 1);
        duz = vPowers * SubPatchColumn(rows, 2);
    }
    t4Vector du(dux, duy, duz, 0.0f);
    t4Vector dv(dvx, dvy, dvz, 0.0f);
    t4Vector hitNormal = !(dv % du);
    ipos = surface;
    inorm = hitNormal;
}
#endif

