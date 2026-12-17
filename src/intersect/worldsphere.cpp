#include "common.h"
#include "eamath.h"
#include "intersect/worldsphere.h"
#include "intersect/intersectinfo.h"
#include "intersect/tree.h"

#ifdef SKIP_ASM
bool gIsBoxSphereInt(const t3Vector& boxMin, const t3Vector& boxMax, const t4Vector& center, float radius,
                     t4Vector& normal, t4Vector& dir, float& distance);
#endif

INCLUDE_ASM("intersect/worldsphere", __12cWorldSphereRC8t4Vectorfb);
#ifdef SKIP_ASM
cWorldSphere::cWorldSphere(const t4Vector& acen, float arad, bool isLow)
{
    if (isLow) {
        mPrecision = kIntPrecision_Low;
    } else {
        mPrecision = kIntPrecision_Med;
    }
    cen = origCen = acen;
    origRad = rad = arad;
    t4Vector corner;
    corner.Vector.X = acen.Vector.X + arad;
    corner.Vector.Y = acen.Vector.Y + arad;
    corner.Vector.Z = acen.Vector.Z + arad;
    corner.Vector.W = 1.0f;
    boxMax = corner;
    corner.Vector.X = acen.Vector.X - arad;
    corner.Vector.Y = acen.Vector.Y - arad;
    corner.Vector.Z = acen.Vector.Z - arad;
    corner.Vector.W = 1.0f;
    boxMin = corner;
    boxCenter = acen;
}
#endif

INCLUDE_ASM("intersect/worldsphere", IsInBoxTransformed__C12cWorldSphereRC8t3VectorT1);
#ifdef SKIP_ASM
bool cWorldSphere::IsInBoxTransformed(const t3Vector& bMin, const t3Vector& bMax) const
{
    t4Vector extent(rad, rad, rad, 0.0f);
    t4Vector max = cen + extent;
    t4Vector min = cen - extent;
    if ((bMin.Vector.X > max.Vector.X && min.Vector.X < bMin.Vector.X) || (bMax.Vector.X < max.Vector.X && bMax.Vector.X < min.Vector.X)) {
        return false;
    }
    if ((bMin.Vector.Y > max.Vector.Y && min.Vector.Y < bMin.Vector.Y) || (bMax.Vector.Y < max.Vector.Y && bMax.Vector.Y < min.Vector.Y)) {
        return false;
    }
    if ((bMin.Vector.Z > max.Vector.Z && min.Vector.Z < bMin.Vector.Z) || (bMax.Vector.Z < max.Vector.Z && bMax.Vector.Z < min.Vector.Z)) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("intersect/worldsphere", Transform__12cWorldSphereRC8t4Matrixf);
#ifdef SKIP_ASM
void cWorldSphere::Transform(const t4Matrix& mat, float scale)
{
    cen = mat * origCen;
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
int cWorldSphere::IsSphTreeInt(bxSphereTree* tree, tIntersectInfo* ti, int num) const
{
    if (tree->IsSphereCollision(cen, rad, ti->Inorm, ti->Ipos)) {
        float length = ~ti->Inorm;
        ti->Iparam = length;
        ti->Inorm /= length;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("intersect/worldsphere", IsBoxInt__C12cWorldSphereRC8t3VectorT1P14tIntersectInfoi);
#ifdef SKIP_ASM
int cWorldSphere::IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, tIntersectInfo* ti, int num) const
{
    return gIsBoxSphereInt(bMin, bMax, cen, rad, ti->Ipos, ti->Inorm, ti->Iparam) != 0;
}
#endif

INCLUDE_ASM("intersect/worldsphere", IsTriInt__C12cWorldSphereRC8t4VectorN31R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldSphere::IsTriInt(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n,
                            t4Vector& ipos, t4Vector& inorm, float& param) const
{
    float dist;
    if (isIntersectingPlane(n, a, dist)) {
        ipos = cen - n * dist;
        if (gIsPointInsideTri(a, b, c, ipos, 0.0001f)) {
            inorm = n;
            param = rad - dist;
            return true;
        }
        if (edgeSphereCollision(a, b, c)) {
            inorm = n;
            param = rad - dist;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("intersect/worldsphere", Is2SidedTriInt__C12cWorldSphereRC8t4VectorN31R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldSphere::Is2SidedTriInt(const t4Vector& a, const t4Vector& b, const t4Vector& c,
                                  const t4Vector& normal, t4Vector& ipos, t4Vector& inorm, float& param) const
{
    t4Vector newNorm = normal;
    float dist;
    if (isIntersectingPlane(normal, a, dist)) {
        if (dist < 0.0f) {
            dist = -dist;
            newNorm *= -1.0f;
        }
        ipos = cen - newNorm * dist;
        if (gIsPointInsideTri(a, b, c, ipos, 0.0001f) || edgeSphereCollision(a, b, c)) {
            inorm = newNorm;
            param = rad - dist;
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("intersect/worldsphere", planeDistance__FRC8t4VectorT0);
#ifdef SKIP_ASM
float planeDistance(const t4Vector& norm, const t4Vector& point)
{
    return -(norm * point);
}
#endif

INCLUDE_ASM("intersect/worldsphere", closestPointOnLine__FRC8t4VectorN20);
#ifdef SKIP_ASM
t4Vector closestPointOnLine(const t4Vector& lPoint1, const t4Vector& lPoint2, const t4Vector& testPoint)
{
    t4Vector toPoint = testPoint - lPoint1;
    t4Vector edge = lPoint2 - lPoint1;
    t4Vector dir = !edge;
    float t = dir * toPoint;
    float length = ~edge;
    if (t <= 0.0f) {
        return lPoint1;
    }
    if (length <= t) {
        return lPoint2;
    }
    t4Vector point = lPoint1 + dir * t;
    return point;
}
#endif

INCLUDE_ASM("intersect/worldsphere", edgeSphereCollision__C12cWorldSphereRC8t4VectorN21);
#ifdef SKIP_ASM
bool cWorldSphere::edgeSphereCollision(const t4Vector& a, const t4Vector& b, const t4Vector& c) const
{
    t4Vector closest;
    t4Vector tri[3] = { a, b, c };
    for (int i = 0; i < 3; i++) {
        closest = closestPointOnLine(tri[i], tri[(i + 1) % 3], cen);
        t4Vector offset = cen - closest;
        if (~offset < rad) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("intersect/worldsphere", isIntersectingPlane__C12cWorldSphereRC8t4VectorT1Rf);
#ifdef SKIP_ASM
bool cWorldSphere::isIntersectingPlane(const t4Vector& pNorm, const t4Vector& pPoint, float& dist) const
{
    float offset = planeDistance(pNorm, pPoint);
    dist = pNorm * cen + offset;
    return EA::Math::fAbs(dist) < rad;
}
#endif
