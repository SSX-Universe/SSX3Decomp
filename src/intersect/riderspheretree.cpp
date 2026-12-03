#include "common.h"
#include "intersect/riderspheretree.h"
#include "realmem.h"

INCLUDE_ASM("intersect/riderspheretree", __16cRiderSphereTree);
#ifdef SKIP_ASM
cRiderSphereTree::cRiderSphereTree()
{
    boundBone = -1;
    sphMask = 0xFFFFFFFF;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", __16cRiderSphereTreeRC16cRiderSphereTree);
#ifdef SKIP_ASM
cRiderSphereTree::cRiderSphereTree(const cRiderSphereTree& other)
{
    *this = other;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", _$_16cRiderSphereTree);
#ifdef SKIP_ASM
cRiderSphereTree::~cRiderSphereTree()
{
}
#endif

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

INCLUDE_ASM("intersect/riderspheretree", __as__16cRiderSphereTreeRC16cRiderSphereTree);
#ifdef SKIP_ASM
// Copies the bounding sphere and the sphere list (only the spheres in use).
const cRiderSphereTree& cRiderSphereTree::operator=(const cRiderSphereTree& other)
{
    bonePoses = other.bonePoses;
    boundRad = other.boundRad;
    boundCen = other.boundCen;
    boundBone = other.boundBone;
    listLen = other.listLen;
    sphMask = other.sphMask;
    MEM_copy(sphList, other.sphList, listLen * sizeof(tSphereList));
    return *this;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", Update__16cRiderSphereTreeiPC8t4VectorPCfRC8t4Vectorf);
#ifdef SKIP_ASM
void cRiderSphereTree::Update(int numSpheres, const t4Vector* centres, const float* radii, const t4Vector& center,
                              float radius)
{
    listLen = numSpheres;
    for (int i = 0; i < listLen; i++) {
        sphList[i].cen = centres[i];
        sphList[i].rad = radii[i];
    }
    boundCen = center;
    boundRad = radius;
}
#endif

INCLUDE_ASM("intersect/riderspheretree", Update__16cRiderSphereTree);
#ifdef SKIP_ASM
void cRiderSphereTree::Update()
{
    for (int i = 0; i < listLen; i++)
        sphList[i].cen = bonePoses[sphList[i].bone].P;
    boundCen = bonePoses[boundBone].P;
}
#endif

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

