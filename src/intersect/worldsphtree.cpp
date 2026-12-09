#include "common.h"
#include "intersect/intersectinfo.h"
#include "intersect/tree.h"
#include "intersect/worldsphtree.h"
#include "bx/memman.h"

INCLUDE_ASM("intersect/worldsphtree", __13cWorldSphTreeP12bxSphereTreeb);
#ifdef SKIP_ASM
cWorldSphTree::cWorldSphTree(bxSphereTree* tree, bool isLow)
{
    if (isLow) {
        mPrecision = kIntPrecision_Low;
    } else {
        mPrecision = kIntPrecision_Med;
    }
    st = origSt = tree;
    t4Vector center = tree->transCenter;
    float radius = tree->GetRadius();
    t4Vector corner;
    corner.x = center.x + radius;
    corner.y = center.y + radius;
    corner.z = center.z + radius;
    corner.w = 1.0f;
    boxCenter = center;
    boxMax = corner;
    corner.x = center.x - radius;
    corner.y = center.y - radius;
    corner.z = center.z - radius;
    corner.w = 1.0f;
    boxMin = corner;
    localTree = new ("SphereTree", 0, 0) bxSphereTree;
}
#endif

INCLUDE_ASM("intersect/worldsphtree", _$_13cWorldSphTree);
#ifdef SKIP_ASM
cWorldSphTree::~cWorldSphTree()
{
    delete localTree;
}
#endif

INCLUDE_RODATA("intersect/worldsphtree", D_0048E550);

INCLUDE_RODATA("intersect/worldsphtree", D_0048E560);

INCLUDE_RODATA("intersect/worldsphtree", D_0048E578);

INCLUDE_RODATA("intersect/worldsphtree", _vt$11cWorldRider);

INCLUDE_RODATA("intersect/worldsphtree", _vt$13cWorldSphTree);

INCLUDE_ASM("intersect/worldsphtree", IsInBoxTransformed__C13cWorldSphTreeRC8t3VectorT1);
#ifdef SKIP_ASM
bool cWorldSphTree::IsInBoxTransformed(const t3Vector& lo, const t3Vector& hi) const
{
    t4Vector extent(st->GetRadius(), st->GetRadius(), st->GetRadius(), 0.0f);
    t4Vector max = st->transCenter + extent;
    t4Vector min = st->transCenter - extent;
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

INCLUDE_ASM("intersect/worldsphtree", GetIdealParam__C13cWorldSphTree);
#ifdef SKIP_ASM
// The shape's diameter, or -1 when it has no precision level.
float cWorldSphTree::GetIdealParam() const
{
    return mPrecision != kIntPrecision_Low ? st->GetRadius() * 2.0f : -1.0f;
}
#endif

INCLUDE_ASM("intersect/worldsphtree", Transform__13cWorldSphTreeRC8t4Matrixf);
#ifdef SKIP_ASM
// Transforms a local copy of the tree and uses that from now on.
void cWorldSphTree::Transform(const t4Matrix& matrix, float scale)
{
    *localTree = *st;
    st = localTree;
    localTree->TransformRel(matrix, scale);
    isTransformed = true;
}
#endif

INCLUDE_ASM("intersect/worldsphtree", UnTransform__13cWorldSphTree);
#ifdef SKIP_ASM
void cWorldSphTree::UnTransform()
{
    st = origSt;
    isTransformed = false;
}
#endif

INCLUDE_ASM("intersect/worldsphtree", IsTriInt__C13cWorldSphTreeRC8t4VectorN31R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldSphTree::IsTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                             t4Vector& point, t4Vector& hitNormal, float& t) const
{
    t4Vector offset;
    bool hit = st->IsTriCollision(p0, p1, p2, normal, offset, point);
    if (hit) {
        t = ~offset;
        hitNormal = offset / t;
    }
    return hit;
}
#endif

INCLUDE_ASM("intersect/worldsphtree", Is2SidedTriInt__C13cWorldSphTreeRC8t4VectorN31R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldSphTree::Is2SidedTriInt(const t4Vector& p0, const t4Vector& p1, const t4Vector& p2, const t4Vector& normal,
                                   t4Vector& point, t4Vector& hitNormal, float& t) const
{
    t4Vector offset;
    bool hit = st->Is2SidedTriCollision(p0, p1, p2, normal, offset, point);
    if (hit) {
        t = ~offset;
        hitNormal = offset / t;
    }
    return hit;
}
#endif

INCLUDE_ASM("intersect/worldsphtree", IsSphTreeInt__C13cWorldSphTreeP12bxSphereTreeP14tIntersectInfoi);
#ifdef SKIP_ASM
int cWorldSphTree::IsSphTreeInt(bxSphereTree* tree, tIntersectInfo* ti, int num) const
{
    if (st->IsTreeCollision(*tree, ti->Inorm, ti->Ipos)) {
        ti->Iparam = ~ti->Inorm;
        ti->Inorm /= ti->Iparam;
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("intersect/worldsphtree", IsBoxInt__C13cWorldSphTreeRC8t3VectorT1P14tIntersectInfoi);
#ifdef SKIP_ASM
int cWorldSphTree::IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, tIntersectInfo* ti, int num) const
{
    if (st->IsBoxCollision(bMin, bMax, ti->Inorm, ti->Ipos)) {
        ti->Iparam = ~ti->Inorm;
        ti->Inorm /= ti->Iparam;
        return 1;
    }
    return 0;
}
#endif

