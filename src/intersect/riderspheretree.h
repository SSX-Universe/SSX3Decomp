#ifndef INTERSECT_RIDERSPHERETREE_H
#define INTERSECT_RIDERSPHERETREE_H

#include "common.h"
#include "vector.h"

struct tPose;

// One collision sphere: its centre in bone space, radius and bone. Size 0x20.
// The PSP build's t4Vector has an empty constructor, so tSphereList has one too. The cRiderSphereTree
// constructor's empty array-constructor loop is removed by the vec_mark peephole (scripts/patch_vecmark.py),
// leaving only its counter setup, as in retail.
struct tSphereList {
    tSphereList() {}

    /* 0x00 */ t4Vector cen;
    /* 0x10 */ float rad;
    /* 0x14 */ int bone;
};

// A rider's (or board's) collision spheres on its bone poses, with a bounding sphere and a mask of
// active spheres. Names from the PSP build. Size 0x2B0.
class cRiderSphereTree {
public:
    void Update(); // PSP name
    void GetMaskBoundBox(t4Vector& boxMin, t4Vector& boxMax) const; // PSP name
    void Draw() const; // PSP name; empty in retail
    // The box around every sphere, ignoring the mask (no callers in retail).
    void GetBoundBox(tBoundBox& box) const;
    cRiderSphereTree();
    cRiderSphereTree(const cRiderSphereTree& other);
    ~cRiderSphereTree();
    const cRiderSphereTree& operator=(const cRiderSphereTree& copy);
    void Init(float cursorRadius);
    void Init(const tPose* _bonePoses, int numSphere, const int* sphBone, const float* sphRadius, int _boundBone, float boundRadius);
    // Sets the spheres from a list of centres and radii, not attached to bones (PSP name).
    void Update(int numSphere, const t4Vector* sphCenter, const float* sphRadius, const t4Vector& boundCenter, float boundRadius);
    // Moves the bounding sphere and every collision sphere by an offset.
    void ApplyOffset(const t4Vector& offset);
    // Moves the spheres by a matrix and scales them (PSP name; defined in intersect/worldrider.cpp).
    void ApplyTransform(const t4Matrix& mat, float scale);
    void SetSphereMask(unsigned int mask) { sphMask = mask; }
    void ClearSphereMask() { sphMask = 0xFFFFFFFF; }
    // True when the two trees touch; fills the contact vector and position (PSP signature).
    bool IsRiderCollision(const cRiderSphereTree& oppBoarder, t4Vector& overlap, t4Vector& loc);
    // Triangle and box tests against the active spheres; fill the overlap vector and contact position (PSP names).
    bool IsTriCollision(const t4Vector& p1, const t4Vector& p2, const t4Vector& p3, const t4Vector& uNorm, t4Vector& overlap,
                        t4Vector& loc);
    bool Is2SidedTriCollision(const t4Vector& p1, const t4Vector& p2, const t4Vector& p3, const t4Vector& normal,
                              t4Vector& overlap, t4Vector& loc);
    bool IsBoxCollision(const t3Vector& bMin, const t3Vector& bMax, t4Vector& overlap, t4Vector& loc);

    /* 0x000 */ const tPose* bonePoses;
    /* 0x010 */ t4Vector boundCen;
    /* 0x020 */ float boundRad;
    /* 0x024 */ int boundBone;
    /* 0x028 */ unsigned int sphMask;
    /* 0x02C */ int listLen;
    /* 0x030 */ tSphereList sphList[20];
};

// The collision sphere mask for a rider on the ground (PSP name).
extern unsigned int kOnGroundSphereMask;
// The collision sphere mask for a rider in the air (3, in ai.sdata; name from the symbol list).
extern unsigned int kInAirSphereMask;

#endif /* INTERSECT_RIDERSPHERETREE_H */
