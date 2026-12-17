#include "common.h"
#include "intersect/intersectinfo.h"
#include "intersect/tree.h"
#include "intersect/worldsphtree.h"
#include "bx/memman.h"

INCLUDE_ASM("intersect/worldsphtree", __13cWorldSphTreeP12bxSphereTreeb);
#ifdef SKIP_ASM
cWorldSphTree::cWorldSphTree(bxSphereTree* ast, bool isLow)
{
    if (isLow) {
        mPrecision = kIntPrecision_Low;
    } else {
        mPrecision = kIntPrecision_Med;
    }
    st = origSt = ast;
    t4Vector center = ast->transCenter;
    float radius = ast->GetRadius();
    t4Vector corner;
    corner.Vector.X = center.Vector.X + radius;
    corner.Vector.Y = center.Vector.Y + radius;
    corner.Vector.Z = center.Vector.Z + radius;
    corner.Vector.W = 1.0f;
    boxCenter = center;
    boxMax = corner;
    corner.Vector.X = center.Vector.X - radius;
    corner.Vector.Y = center.Vector.Y - radius;
    corner.Vector.Z = center.Vector.Z - radius;
    corner.Vector.W = 1.0f;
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
bool cWorldSphTree::IsInBoxTransformed(const t3Vector& bMin, const t3Vector& bMax) const
{
    t4Vector extent(st->GetRadius(), st->GetRadius(), st->GetRadius(), 0.0f);
    t4Vector max = st->transCenter + extent;
    t4Vector min = st->transCenter - extent;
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
void cWorldSphTree::Transform(const t4Matrix& mat, float scale)
{
    *localTree = *st;
    st = localTree;
    localTree->TransformRel(mat, scale);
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
bool cWorldSphTree::IsTriInt(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n,
                             t4Vector& ipos, t4Vector& inorm, float& param) const
{
    t4Vector offset;
    bool hit = st->IsTriCollision(a, b, c, n, offset, ipos);
    if (hit) {
        param = ~offset;
        inorm = offset / param;
    }
    return hit;
}
#endif

INCLUDE_ASM("intersect/worldsphtree", Is2SidedTriInt__C13cWorldSphTreeRC8t4VectorN31R8t4VectorT5Rf);
#ifdef SKIP_ASM
bool cWorldSphTree::Is2SidedTriInt(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n,
                                   t4Vector& ipos, t4Vector& inorm, float& param) const
{
    t4Vector offset;
    bool hit = st->Is2SidedTriCollision(a, b, c, n, offset, ipos);
    if (hit) {
        param = ~offset;
        inorm = offset / param;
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

