#include "common.h"
#include "realmem.h"
#include "intersect/tree.h"

INCLUDE_ASM("intersect/bxtree", __as__12bxSphereTreeRC12bxSphereTree);
#ifdef SKIP_ASM
// Copies the transform and the info block, which treeInfo is pointed at; the scale, worst case and sort
// axes aren't copied.
bxSphereTree& bxSphereTree::operator=(const bxSphereTree& other)
{
    for (int i = 0; i < 8; i++) {
        axis[i] = other.axis[i];
    }
    transCenter = other.transCenter;
    staticInfo = other.staticInfo;
    treeInfo = &staticInfo;
    return *this;
}
#endif

INCLUDE_ASM("intersect/bxtree", Load__12bxSphereTreePUci);
#ifdef SKIP_ASM
// 98.04%: register choice in the level/tree pointers (docs/problematic_functions.md).
// Points the tree at its packed data: two sizes, the header fields, then the levels and the compressed tree.
int bxSphereTree::Load(unsigned char* data, int treeID)
{
    if (data == 0) {
        return 0;
    }
    staticInfo.treeID = treeID;
    staticInfo.lastBufID = 0;
    treeInfo = &staticInfo;
    staticInfo.refCount = 1;
    int compressedSize;
    int bitSize;
    MEM_copy(&compressedSize, data, 4);
    MEM_copy(&bitSize, data + 4, 4);
    MEM_copy(&treeInfo->isCompressed, data + 8, 4);
    MEM_copy(&treeInfo->depth, data + 0xC, 4);
    MEM_copy(&treeInfo->rootCenter, data + 0x10, sizeof(t3Vector));
    MEM_copy(&treeInfo->centerOfMass, data + 0x1C, sizeof(t3Vector));
    MEM_copy(treeInfo->momentOfInertia, data + 0x28, sizeof(treeInfo->momentOfInertia));
    MEM_copy(treeInfo->invMomentOfInertia, data + 0x4C, sizeof(treeInfo->invMomentOfInertia));
    tLevel* levels = reinterpret_cast<tLevel*>(data + 0x70);
    treeInfo->levels = levels;
    int numLevels = treeInfo->depth + 1;
    unsigned char* cmpTree = reinterpret_cast<unsigned char*>(levels + numLevels);
    treeInfo->cmpTree = cmpTree;
    unsigned char* end = cmpTree + bitSize + compressedSize;
    if (treeInfo->isCompressed) {
        treeInfo->bitTree = 0;
    } else {
        treeInfo->bitTree = treeInfo->cmpTree;
    }
    t4Vector center;
    center.x = treeInfo->rootCenter.x;
    center.y = treeInfo->rootCenter.y;
    center.z = treeInfo->rootCenter.z;
    center.w = 1.0f;
    transCenter = center;
    return end - data;
}
#endif

INCLUDE_ASM("intersect/bxtree", IsRiderTreeCollision__12bxSphereTreePC16cRiderSphereTreeR8t4VectorT2);

INCLUDE_ASM("intersect/bxtree", Is2SidedTriCollision__12bxSphereTreeRC8t4VectorN31R8t4VectorT5);

