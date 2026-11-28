#ifndef INTERSECT_TREE_H
#define INTERSECT_TREE_H

#include "common.h"
#include "vector.h"

struct t4Matrix;

// One level of a sphere tree (PSP layout). Size 0xC.
struct tLevel {
    /* 0x0 */ float radius;
    /* 0x4 */ float cenOffset;
    /* 0x8 */ int indexOffset;
};

// A sphere tree's shared data. Only the members used by decompiled code are declared.
struct tSphTreeInfo {
    /* 0x00 */ char Unknown00[0x20];
    /* 0x20 */ tLevel* levels;
    /* 0x24 */ char Unknown24[0x5C];
};

// A tree of bounding spheres. Only the members used by decompiled code are declared.
class SphereTree {
public:
    SphereTree();
    void init();
    float GetRadius() const;
    static void initCache(int, int, int, int);
    static void purgeCache();
    void TransformRel(const t4Matrix& matrix, float scale);

    /* 0x00 */ t4Vector axis[8];
    /* 0x80 */ t4Vector transCenter;
    /* 0x90 */ float scale;
    /* 0x94 */ float worstCase;
    /* 0x98 */ tSphTreeInfo* treeInfo;
    /* 0x9C */ int sortAxis[8]; // pads the class to 0xC0

    static unsigned char** buffers;
    static int* bufID;
    static int bufNum;
    static unsigned char** bigBuffers;
    static int* bigBufID;
    static int bigBufNum;
};

// The PSP build's bxSphereTree adds its info block after the base.
class bxSphereTree : public SphereTree {
public:
    bxSphereTree& operator=(const bxSphereTree& other);
    // Reads the tree from data; returns the number of bytes read (0 if data is null).
    int Load(unsigned char* data, int size);

    /* 0xC0 */ tSphTreeInfo staticInfo;
};

#endif /* INTERSECT_TREE_H */
