#ifndef INTERSECT_WORLDSPHTREE_H
#define INTERSECT_WORLDSPHTREE_H

#include "common.h"
#include "intersect/tree.h"
#include "intersect/worldinttypes.h"

// A sphere tree used as a world object's intersection shape. Size 0x70.
class cWorldSphTree : public cWorldIntersectType {
public:
    cWorldSphTree(bxSphereTree* tree, bool isLow);
    float GetIdealParam() const;
    // False when the box around the tree's bounding sphere lies wholly to one side of the box lo to hi.
    bool IsInBoxTransformed(const t3Vector& lo, const t3Vector& hi) const;
    void Transform(const t4Matrix& matrix, float scale);

    /* 0x60 */ bxSphereTree* st;
    /* 0x64 */ bxSphereTree* origSt;
    /* 0x68 */ bxSphereTree* localTree;
};

#endif /* INTERSECT_WORLDSPHTREE_H */
