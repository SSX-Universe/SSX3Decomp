#include "common.h"
#include "realmem.h"
#include "eamath.h"
#include "intersect/tree.h"
#include "intersect/riderspheretree.h"
#include "render/graphicsman.h"
#include "argb.h"

INCLUDE_ASM("intersect/bxtree", __as__12bxSphereTreeRC12bxSphereTree);
#ifdef SKIP_ASM
// Copies the transform and the info block, which treeInfo is pointed at; the scale, worst case and sort
// axes aren't copied.
bxSphereTree& bxSphereTree::operator=(const bxSphereTree& aTree)
{
    for (int i = 0; i < 8; i++) {
        axis[i] = aTree.axis[i];
    }
    transCenter = aTree.transCenter;
    staticInfo = aTree.staticInfo;
    treeInfo = &staticInfo;
    return *this;
}
#endif

INCLUDE_ASM("intersect/bxtree", Load__12bxSphereTreePUci);
#ifdef SKIP_ASM
// Points the tree at its packed data: two sizes, the header fields, then the levels and the compressed tree.
int bxSphereTree::Load(unsigned char* staticBuf, int aTreeID)
{
    if (staticBuf == 0) {
        return 0;
    }
    staticInfo.treeID = aTreeID;
    staticInfo.lastBufID = 0;
    treeInfo = &staticInfo;
    staticInfo.refCount = 1;
    int compressedSize;
    int bitSize;
    MEM_copy(&compressedSize, staticBuf, sizeof(compressedSize));
    MEM_copy(&bitSize, staticBuf + 4, sizeof(bitSize));
    MEM_copy(&treeInfo->isCompressed, staticBuf + 8, sizeof(treeInfo->isCompressed));
    MEM_copy(&treeInfo->depth, staticBuf + 0xC, sizeof(treeInfo->depth));
    MEM_copy(&treeInfo->rootCenter, staticBuf + 0x10, sizeof(t3Vector));
    MEM_copy(&treeInfo->centerOfMass, staticBuf + 0x1C, sizeof(t3Vector));
    MEM_copy(treeInfo->momentOfInertia, staticBuf + 0x28, sizeof(treeInfo->momentOfInertia));
    MEM_copy(treeInfo->invMomentOfInertia, staticBuf + 0x4C, sizeof(treeInfo->invMomentOfInertia));
    // One cursor walks the variable part: the levels, the compressed tree, then to the end of the data.
    unsigned char* cursor = staticBuf + 0x70;
    treeInfo->levels = reinterpret_cast<tLevel*>(cursor);
    cursor += (treeInfo->depth + 1) * sizeof(tLevel);
    treeInfo->cmpTree = cursor;
    cursor += bitSize;
    cursor += compressedSize;
    if (treeInfo->isCompressed) {
        treeInfo->bitTree = 0;
    } else {
        treeInfo->bitTree = treeInfo->cmpTree;
    }
    t4Vector center;
    center.Vector.X = treeInfo->rootCenter.Vector.X;
    center.Vector.Y = treeInfo->rootCenter.Vector.Y;
    center.Vector.Z = treeInfo->rootCenter.Vector.Z;
    center.Vector.W = 1.0f;
    transCenter = center;
    return cursor - staticBuf;
}
#endif

INCLUDE_ASM("intersect/bxtree", IsRiderTreeCollision__12bxSphereTreePC16cRiderSphereTreeR8t4VectorT2);
#ifdef SKIP_ASM
bool bxSphereTree::IsRiderTreeCollision(const cRiderSphereTree* aTree, t4Vector& overlap, t4Vector& loc)
{
    decompressTree();
    if (!isSphereCollision(aTree->boundCen, aTree->boundRad, transCenter, 0, 0, overlap, loc)) {
        return false;
    }
    if (aTree->listLen == 0) {
        return true;
    }
    for (int i = 0; i < aTree->listLen; i++) {
        if (isSphereCollision(aTree->sphList[i].cen, aTree->sphList[i].rad, transCenter, 0, 0, overlap, loc)) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("intersect/bxtree", Is2SidedTriCollision__12bxSphereTreeRC8t4VectorN31R8t4VectorT5);
#ifdef SKIP_ASM
// IsTriCollision against the side of the triangle the tree's centre is on.
bool bxSphereTree::Is2SidedTriCollision(const t4Vector& p1, const t4Vector& p2, const t4Vector& p3,
                                        const t4Vector& normal, t4Vector& overlap, t4Vector& loc)
{
    float dist = normal * (transCenter - p1);
    if (EA::Math::fAbs(dist) > GetRadius()) {
        return false;
    }
    if (dist < 0.0f) {
        return IsTriCollision(p1, p2, p3, normal * -1.0f, overlap, loc);
    }
    return IsTriCollision(p1, p2, p3, normal, overlap, loc);
}
#endif

INCLUDE_ASM("intersect/bxtree", Draw__12bxSphereTree);
#ifdef SKIP_ASM
// Draws the tree's leaf spheres (debug).
void bxSphereTree::Draw()
{
    decompressTree();
    drawLeaves(treeInfo->depth, transCenter, 0, 0);
}
#endif

INCLUDE_ASM("intersect/bxtree", drawLeaves__12bxSphereTreeiRC8t4Vectorii);
#ifdef SKIP_ASM
// Debug drawing: walks the tree down to the given depth and draws each leaf's sphere (green) at its centre.
void bxSphereTree::drawLeaves(int desLevel, const t4Vector& center, int level, int index)
{
    if (level < desLevel) {
        float offset = treeInfo->levels[level + 1].cenOffset;
        for (int i = 0; i < 8; i++) {
            if ((treeInfo->bitTree[index] >> i) & 1) {
                t4Vector childCenter = center + axis[i] * offset;
                drawLeaves(desLevel, childCenter, level + 1, index + (i + 1) * treeInfo->levels[level].indexOffset);
            }
        }
    } else {
        GrMan->DrawSphere(center, treeInfo->levels[level].radius * scale, tARGB(1.0f, 0.0f, 1.0f, 0.0f), 4);
    }
}
#endif
