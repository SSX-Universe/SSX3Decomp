#include "common.h"
#include "intersect/worldinttypes.h"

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

INCLUDE_ASM("intersect/worldline", IntersectSubPatch__C10cWorldLinePC12tPatchRecordRfT2R8t4VectorT4T2);

