#ifndef INTERSECT_TREE_H
#define INTERSECT_TREE_H

#include "common.h"

// A tree of bounding spheres. Only the methods used by decompiled code are declared.
class SphereTree {
public:
    float GetRadius() const;
};

// The PSP build's bxSphereTree adds its info block after the base.
class bxSphereTree : public SphereTree {
};

#endif /* INTERSECT_TREE_H */
