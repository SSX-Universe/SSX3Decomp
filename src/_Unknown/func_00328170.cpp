#include "common.h"
#include "intersect/tree.h"

INCLUDE_ASM("_Unknown/func_00328170", Draw__12bxSphereTree);
#ifdef SKIP_ASM
// Draws the tree's leaf spheres (debug).
void bxSphereTree::Draw()
{
    decompressTree();
    drawLeaves(treeInfo->depth, transCenter, 0, 0);
}
#endif
