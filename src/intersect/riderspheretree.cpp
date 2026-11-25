#include "common.h"
#include "intersect/riderspheretree.h"

INCLUDE_ASM("intersect/riderspheretree", __16cRiderSphereTree);
#ifdef SKIP_ASM
// 0% (same behaviour): see docs/problematic_functions.md. Retail keeps only the setup of the dead
// sphList constructor loop; this build keeps the whole empty loop.
cRiderSphereTree::cRiderSphereTree()
{
    boundBone = -1;
    sphMask = 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", _$_16cRiderSphereTree);

INCLUDE_ASM("intersect/riderspheretree", __as__16cRiderSphereTreeRC16cRiderSphereTree);

INCLUDE_ASM("intersect/riderspheretree", Init__16cRiderSphereTreef);
#ifdef SKIP_ASM
// A single sphere of the given radius, not attached to a bone (the cursor).
void cRiderSphereTree::Init(float cursorRadius)
{
    sphMask = 0xFFFFFFFF;
    listLen = 1;
    boundRad = cursorRadius;
    sphList[0].rad = cursorRadius;
    boundBone = -1;
    sphList[0].bone = -1;
    bonePoses = 0;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", Init__16cRiderSphereTreePC5tPoseiPCiPCfif);

INCLUDE_ASM("intersect/riderspheretree", func_00329A28);

INCLUDE_ASM("intersect/riderspheretree", func_00329A90);

INCLUDE_ASM("intersect/riderspheretree", func_00329AE0);

INCLUDE_ASM("intersect/riderspheretree", func_00329B40);

