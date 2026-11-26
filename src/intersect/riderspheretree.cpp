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
#ifdef SKIP_ASM
void cRiderSphereTree::Init(const tPose* poses, int numSpheres, const int* bones, const float* radii, int bone,
                            float radius)
{
    ClearSphereMask();
    listLen = numSpheres;
    for (int i = 0; i < listLen; i++) {
        sphList[i].bone = bones[i];
        sphList[i].rad = radii[i];
    }
    bonePoses = poses;
    boundRad = radius;
    boundBone = bone;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", func_00329A28);

INCLUDE_ASM("intersect/riderspheretree", func_00329A90);

INCLUDE_ASM("intersect/riderspheretree", func_00329AE0);

INCLUDE_ASM("intersect/riderspheretree", ApplyOffset__16cRiderSphereTreeRC8t4Vector);
#ifdef SKIP_ASM
void cRiderSphereTree::ApplyOffset(const t4Vector& offset)
{
    boundCen += offset;
    for (int i = 0; i < listLen; i++) {
        sphList[i].cen += offset;
    }
}
#endif

