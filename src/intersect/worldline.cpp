#include "common.h"
#include "intersect/worldinttypes.h"
#include "intersect/intersectinfo.h"

INCLUDE_ASM("intersect/worldline", __10cWorldLineRC8t4VectorT1f13tIntPrecision);
#ifdef SKIP_ASM
// The box is the segment's bounds.
cWorldLine::cWorldLine(const t4Vector& start, const t4Vector& end, float ideal, tIntPrecision precision)
{
    mPrecision = precision;
    p0 = origP0 = start;
    dp = origDp = end - start;
    idealParam = ideal;
    boxMax = t4Vector(end.x < start.x ? start.x : end.x, end.y < start.y ? start.y : end.y,
                      end.z < start.z ? start.z : end.z, 1.0f);
    boxMin = t4Vector(start.x < end.x ? start.x : end.x, start.y < end.y ? start.y : end.y,
                      start.z < end.z ? start.z : end.z, 1.0f);
    boxCenter = (boxMin + boxMax) / 2.0f;
}
#endif

INCLUDE_ASM("intersect/worldline", IsInBoxTransformed__C10cWorldLineRC8t3VectorT1);
#ifdef SKIP_ASM
bool cWorldLine::IsInBoxTransformed(const t3Vector& min, const t3Vector& max) const
{
    t4Vector end = p0 + dp;
    if ((p0.x < min.x && end.x < min.x) || (p0.x > max.x && end.x > max.x)) {
        return false;
    }
    if ((p0.y < min.y && end.y < min.y) || (p0.y > max.y && end.y > max.y)) {
        return false;
    }
    if ((p0.z < min.z && end.z < min.z) || (p0.z > max.z && end.z > max.z)) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("intersect/worldline", Transform__10cWorldLineRC8t4Matrixf);
#ifdef SKIP_ASM
void cWorldLine::Transform(const t4Matrix& matrix, float scale)
{
    t4Vector scales(scale, scale, scale, 1.0f);
    p0 = (matrix * origP0).scale(scales);
    dp = (matrix * origDp).scale(scales);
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
bool cWorldLine::IsTriInt(const t4Vector& v0, const t4Vector& v1, const t4Vector& v2, const t4Vector& normal,
                          t4Vector& point, t4Vector& hitNormal, float& t) const
{
    float approach = dp * normal;
    if (fabsf(approach) < 1.0e-10f) {
        return false;
    }
    t = ((v0 - p0) * normal) / approach;
    if (t < 0.0f || t > 1.0f) {
        return false;
    }
    point = p0 + dp * t;
    hitNormal = normal;
    return gIsPointInsideTri(v0, v1, v2, point, 0.0001f);
}
#endif

INCLUDE_ASM("intersect/worldline", Is2SidedTriInt__C10cWorldLineRC8t4VectorN31R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldLine::Is2SidedTriInt(const t4Vector& v0, const t4Vector& v1, const t4Vector& v2, const t4Vector& normal,
                                t4Vector& point, t4Vector& hitNormal, float& t) const
{
    if (dp * normal < 0.0f) {
        return IsTriInt(v0, v1, v2, -normal, point, hitNormal, t);
    }
    return IsTriInt(v0, v1, v2, normal, point, hitNormal, t);
}
#endif

INCLUDE_ASM("intersect/worldline", IsSphTreeInt__C10cWorldLineP12bxSphereTreeP14tIntersectInfoi);
#ifdef SKIP_ASM
// Line tests don't hit sphere trees.
int cWorldLine::IsSphTreeInt(bxSphereTree* tree, tIntersectInfo* info, int max) const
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
    const float* pMin = &bMin.x;
    const float* pMax = &bMax.x;
    const float* pdp = &dp.x;
    const float* pp0 = &p0.x;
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

