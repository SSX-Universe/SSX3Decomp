#include "common.h"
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

INCLUDE_ASM("intersect/bxtree", func_00327F18);

INCLUDE_ASM("intersect/bxtree", func_00328030);

