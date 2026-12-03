#include "common.h"
#include "intersect/worldrider.h"
#include "vector.h"

INCLUDE_ASM("_Unknown/func_0032F650", __11cWorldRiderP16cRiderSphereTreeb);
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
