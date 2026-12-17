#include "common.h"
#include "intersect/worldrider.h"
#include "vector.h"
#include "intersect/intersectinfo.h"
#include "intersect/tree.h"

INCLUDE_ASM("intersect/worldrider", __11cWorldRiderP16cRiderSphereTreeb);
#ifdef SKIP_ASM
// The test's box is the tree's masked bounds; low precision for the low-detail test.
cWorldRider::cWorldRider(cRiderSphereTree* ast, bool isLow)
{
    origSt = ast;
    st = ast;
    mPrecision = isLow ? kIntPrecision_Low : kIntPrecision_Med;
    ast->GetMaskBoundBox(boxMin, boxMax);
    boxCenter = (boxMin + boxMax) * 0.5f;
}
#endif

INCLUDE_ASM("intersect/worldrider", _$_11cWorldRider);
#ifdef SKIP_ASM
cWorldRider::~cWorldRider()
{
}
#endif

INCLUDE_ASM("intersect/worldrider", IsInBoxTransformed__C11cWorldRiderRC8t3VectorT1);
#ifdef SKIP_ASM
bool cWorldRider::IsInBoxTransformed(const t3Vector& bMin, const t3Vector& bMax) const
{
    t4Vector r(st->boundRad, st->boundRad, st->boundRad, 0.0f);
    t4Vector lo = st->boundCen - r;
    t4Vector hi = st->boundCen + r;
    return bMax.Vector.X >= lo.Vector.X && bMin.Vector.X <= hi.Vector.X && bMax.Vector.Y >= lo.Vector.Y && bMin.Vector.Y <= hi.Vector.Y && bMax.Vector.Z >= lo.Vector.Z && bMin.Vector.Z <= hi.Vector.Z;
}
#endif

INCLUDE_ASM("intersect/worldrider", Transform__11cWorldRiderRC8t4Matrixf);
#ifdef SKIP_ASM
void cWorldRider::Transform(const t4Matrix& mat, float scale)
{
    localTree = *st;
    st = &localTree;
    localTree.ApplyTransform(mat, scale);
    isTransformed = true;
}
#endif

INCLUDE_ASM("intersect/worldrider", UnTransform__11cWorldRider);
#ifdef SKIP_ASM
void cWorldRider::UnTransform()
{
    st = origSt;
    isTransformed = false;
}
#endif

INCLUDE_ASM("intersect/worldrider", GetIdealParam__C11cWorldRider);
#ifdef SKIP_ASM
float cWorldRider::GetIdealParam() const
{
    return mPrecision != kIntPrecision_Low ? st->boundRad * 2.0f : -1.0f;
}
#endif

INCLUDE_ASM("intersect/worldrider", IsTriInt__C11cWorldRiderRC8t4VectorN31R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldRider::IsTriInt(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n, t4Vector& ipos,
                      t4Vector& inorm, float& param) const
{
    t4Vector overlap;
    bool retVal = st->IsTriCollision(a, b, c, n, overlap, ipos);
    if (retVal) {
        param = ~overlap;
        inorm = overlap / param;
    }
    return retVal;
}
#endif

INCLUDE_ASM("intersect/worldrider", Is2SidedTriInt__C11cWorldRiderRC8t4VectorN31R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldRider::Is2SidedTriInt(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n, t4Vector& ipos,
                      t4Vector& inorm, float& param) const
{
    t4Vector overlap;
    bool retVal = st->Is2SidedTriCollision(a, b, c, n, overlap, ipos);
    if (retVal) {
        param = ~overlap;
        inorm = overlap / param;
    }
    return retVal;
}
#endif

INCLUDE_ASM("intersect/worldrider", IsSphTreeInt__C11cWorldRiderP12bxSphereTreeP14tIntersectInfoi);
#ifdef SKIP_ASM
int cWorldRider::IsSphTreeInt(bxSphereTree* tree, tIntersectInfo* ti, int num) const
{
    if (tree->IsRiderTreeCollision(st, ti->Inorm, ti->Ipos)) {
        ti->Iparam = ~ti->Inorm;
        ti->Inorm /= ti->Iparam;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("intersect/worldrider", IsBoxInt__C11cWorldRiderRC8t3VectorT1P14tIntersectInfoi);
#ifdef SKIP_ASM
int cWorldRider::IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, tIntersectInfo* ti, int num) const
{
    if (st->IsBoxCollision(bMin, bMax, ti->Inorm, ti->Ipos)) {
        ti->Iparam = ~ti->Inorm;
        ti->Inorm /= ti->Iparam;
        return 1;
    }
    return 0;
}
#endif
