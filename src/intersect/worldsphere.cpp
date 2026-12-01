#include "common.h"
#include "intersect/worldsphere.h"
#include "intersect/intersectinfo.h"
#include "intersect/tree.h"

#ifdef SKIP_ASM
bool gIsBoxSphereInt(const t3Vector& boxMin, const t3Vector& boxMax, const t4Vector& center, float radius,
                     t4Vector& normal, t4Vector& dir, float& distance);
#endif

INCLUDE_ASM("intersect/worldsphere", __12cWorldSphereRC8t4Vectorfb);
#ifdef SKIP_ASM
cWorldSphere::cWorldSphere(const t4Vector& center, float radius, bool isLow)
{
    if (isLow) {
        mPrecision = kIntPrecision_Low;
    } else {
        mPrecision = kIntPrecision_Med;
    }
    cen = origCen = center;
    origRad = rad = radius;
    t4Vector corner;
    corner.x = center.x + radius;
    corner.y = center.y + radius;
    corner.z = center.z + radius;
    corner.w = 1.0f;
    boxMax = corner;
    corner.x = center.x - radius;
    corner.y = center.y - radius;
    corner.z = center.z - radius;
    corner.w = 1.0f;
    boxMin = corner;
    boxCenter = center;
}
#endif

INCLUDE_ASM("intersect/worldsphere", IsInBoxTransformed__C12cWorldSphereRC8t3VectorT1);
#ifdef SKIP_ASM
bool cWorldSphere::IsInBoxTransformed(const t3Vector& lo, const t3Vector& hi) const
{
    t4Vector extent(rad, rad, rad, 0.0f);
    t4Vector max = cen + extent;
    t4Vector min = cen - extent;
    if ((lo.x > max.x && min.x < lo.x) || (hi.x < max.x && hi.x < min.x)) {
        return false;
    }
    if ((lo.y > max.y && min.y < lo.y) || (hi.y < max.y && hi.y < min.y)) {
        return false;
    }
    if ((lo.z > max.z && min.z < lo.z) || (hi.z < max.z && hi.z < min.z)) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("intersect/worldsphere", Transform__12cWorldSphereRC8t4Matrixf);
#ifdef SKIP_ASM
void cWorldSphere::Transform(const t4Matrix& matrix, float scale)
{
    cen = matrix * origCen;
    rad = scale * origRad;
    isTransformed = true;
}
#endif

INCLUDE_ASM("intersect/worldsphere", UnTransform__12cWorldSphere);
#ifdef SKIP_ASM
void cWorldSphere::UnTransform()
{
    cen = origCen;
    rad = origRad;
    isTransformed = false;
}
#endif

INCLUDE_ASM("intersect/worldsphere", IsSphTreeInt__C12cWorldSphereP12bxSphereTreeP14tIntersectInfoi);
#ifdef SKIP_ASM
int cWorldSphere::IsSphTreeInt(bxSphereTree* tree, tIntersectInfo* info, int max) const
{
    if (tree->IsSphereCollision(cen, rad, info->Inorm, info->Ipos)) {
        float length = ~info->Inorm;
        info->Iparam = length;
        info->Inorm /= length;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("intersect/worldsphere", IsBoxInt__C12cWorldSphereRC8t3VectorT1P14tIntersectInfoi);
#ifdef SKIP_ASM
int cWorldSphere::IsBoxInt(const t3Vector& min, const t3Vector& max, tIntersectInfo* info, int maxHits) const
{
    return gIsBoxSphereInt(min, max, cen, rad, info->Ipos, info->Inorm, info->Iparam) != 0;
}
#endif

INCLUDE_ASM("intersect/worldsphere", IsTriInt__C12cWorldSphereRC8t4VectorN31R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldSphere::IsTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                            t4Vector& point, t4Vector& hitNormal, float& t) const
{
    float dist;
    if (isIntersectingPlane(normal, p0, dist)) {
        point = cen - normal * dist;
        if (gIsPointInsideTri(p0, p1, p2, point, 0.0001f) || edgeSphereCollision(p0, p1, p2)) {
            hitNormal = normal;
            t = rad - dist;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("intersect/worldsphere", Is2SidedTriInt__C12cWorldSphereRC8t4VectorN31R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldSphere::Is2SidedTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2,
                                  const t4Vector& normal, t4Vector& point, t4Vector& hitNormal, float& t) const
{
    t4Vector n = normal;
    float dist;
    if (isIntersectingPlane(normal, p0, dist)) {
        if (dist < 0.0f) {
            dist = -dist;
            n *= -1.0f;
        }
        point = cen - n * dist;
        if (gIsPointInsideTri(p0, p1, p2, point, 0.0001f) || edgeSphereCollision(p0, p1, p2)) {
            hitNormal = n;
            t = rad - dist;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("intersect/worldsphere", func_003300F8__FRC8t4VectorT0);
#ifdef SKIP_ASM
float func_003300F8(const t4Vector& a, const t4Vector& b)
{
    return -(a * b);
}
#endif

INCLUDE_ASM("intersect/worldsphere", func_00330128);

INCLUDE_ASM("intersect/worldsphere", edgeSphereCollision__C12cWorldSphereRC8t4VectorN21);

INCLUDE_ASM("intersect/worldsphere", isIntersectingPlane__C12cWorldSphereRC8t4VectorT1Rf);

