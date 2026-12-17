#ifndef INTERSECT_WORLDSPHTREE_H
#define INTERSECT_WORLDSPHTREE_H

#include "common.h"
#include "intersect/tree.h"
#include "intersect/worldinttypes.h"

// A sphere tree used as a world object's intersection shape. Size 0x70.
class cWorldSphTree : public cWorldIntersectType {
public:
    cWorldSphTree(bxSphereTree* ast, bool isLow);
    float GetIdealParam() const;
    // False when the box around the tree's bounding sphere lies wholly to one side of the box lo to hi.
    bool IsInBoxTransformed(const t3Vector& bMin, const t3Vector& bMax) const;
    void Transform(const t4Matrix& mat, float scale);
    virtual ~cWorldSphTree(); // the last slot (cWorldIntersectType's destructor isn't virtual)
    // Goes back to the tree the shape was built from.
    void UnTransform();
    int IsSphTreeInt(bxSphereTree* tree, tIntersectInfo* ti, int num) const;
    int IsBoxInt(const t3Vector& bMin, const t3Vector& bMax, tIntersectInfo* ti, int num) const;
    bool IsTriInt(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n,
                  t4Vector& ipos, t4Vector& inorm, float& param) const;
    bool Is2SidedTriInt(const t4Vector& a, const t4Vector& b, const t4Vector& c, const t4Vector& n,
                        t4Vector& ipos, t4Vector& inorm, float& param) const;

    /* 0x60 */ bxSphereTree* st;
    /* 0x64 */ bxSphereTree* origSt;
    /* 0x68 */ bxSphereTree* localTree;
};

#endif /* INTERSECT_WORLDSPHTREE_H */
