#include "common.h"
#include "intersect/worldrider.h"
#include "vector.h"
#include "intersect/intersectinfo.h"
#include "intersect/tree.h"

INCLUDE_ASM("_Unknown/cWorldRider", __11cWorldRiderP16cRiderSphereTreeb);
#ifdef SKIP_ASM
// The test's box is the tree's masked bounds; low precision for the low-detail test.
cWorldRider::cWorldRider(cRiderSphereTree* tree, bool isLow)
{
    origSt = tree;
    st = tree;
    mPrecision = isLow ? kIntPrecision_Low : kIntPrecision_Med;
    tree->GetMaskBoundBox(boxMin, boxMax);
    boxCenter = (boxMin + boxMax) * 0.5f;
}
#endif

INCLUDE_ASM("_Unknown/cWorldRider", _$_11cWorldRider);
#ifdef SKIP_ASM
cWorldRider::~cWorldRider()
{
}
#endif

INCLUDE_ASM("_Unknown/cWorldRider", IsInBoxTransformed__C11cWorldRiderRC8t3VectorT1);
#ifdef SKIP_ASM
bool cWorldRider::IsInBoxTransformed(const t3Vector& min, const t3Vector& max) const
{
    t4Vector r(st->boundRad, st->boundRad, st->boundRad, 0.0f);
    t4Vector lo = st->boundCen - r;
    t4Vector hi = st->boundCen + r;
    return max.x >= lo.x && min.x <= hi.x && max.y >= lo.y && min.y <= hi.y && max.z >= lo.z && min.z <= hi.z;
}
#endif

INCLUDE_ASM("_Unknown/cWorldRider", Transform__11cWorldRiderRC8t4Matrixf);
#ifdef SKIP_ASM
void cWorldRider::Transform(const t4Matrix& matrix, float scale)
{
    localTree = *st;
    st = &localTree;
    localTree.ApplyTransform(matrix, scale);
    isTransformed = true;
}
#endif

INCLUDE_ASM("_Unknown/cWorldRider", UnTransform__11cWorldRider);
#ifdef SKIP_ASM
void cWorldRider::UnTransform()
{
    st = origSt;
    isTransformed = false;
}
#endif

INCLUDE_ASM("_Unknown/cWorldRider", GetIdealParam__C11cWorldRider);
#ifdef SKIP_ASM
float cWorldRider::GetIdealParam() const
{
    return mPrecision != kIntPrecision_Low ? st->boundRad * 2.0f : -1.0f;
}
#endif

INCLUDE_ASM("_Unknown/cWorldRider", IsTriInt__C11cWorldRiderRC8t4VectorN31R8t4VectorT5Rf);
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

INCLUDE_ASM("_Unknown/cWorldRider", Is2SidedTriInt__C11cWorldRiderRC8t4VectorN31R8t4VectorT5Rf);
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

INCLUDE_ASM("_Unknown/cWorldRider", IsSphTreeInt__C11cWorldRiderP12bxSphereTreeP14tIntersectInfoi);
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

INCLUDE_ASM("_Unknown/cWorldRider", IsBoxInt__C11cWorldRiderRC8t3VectorT1P14tIntersectInfoi);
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
