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

// A sphere tree's shared data (PSP layout; the PSP's two t3Matrix members are float[9] here). Size 0x80.
struct tSphTreeInfo {
    /* 0x00 */ int treeID;
    /* 0x04 */ int lastBufID;
    /* 0x08 */ int isCompressed;
    /* 0x0C */ int depth;
    /* 0x10 */ int refCount;
    /* 0x14 */ t3Vector rootCenter;
    /* 0x20 */ tLevel* levels;
    /* 0x24 */ unsigned char* cmpTree;
    /* 0x28 */ unsigned char* bitTree;
    /* 0x2C */ t3Vector centerOfMass;
    /* 0x38 */ float momentOfInertia[9];
    /* 0x5C */ float invMomentOfInertia[9];
};

// A tree of bounding spheres. Only the members used by decompiled code are declared.
class SphereTree {
public:
    SphereTree();
    void init();
    float GetRadius() const;
    static void initCache(int numBuffers, int depth, int numBigBuffers, int bigDepth);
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
    static int bufPtr;
    static unsigned char** bigBuffers;
    static int* bigBufID;
    static int bigBufNum;
    static int bigBufPtr;
    static int bigBufDepth;
};

// The PSP build's bxSphereTree adds its info block after the base.
class bxSphereTree : public SphereTree {
public:
    bxSphereTree& operator=(const bxSphereTree& other);
    // Reads the tree from data; returns the number of bytes read (0 if data is null).
    int Load(unsigned char* data, int treeID);

    /* 0xC0 */ tSphTreeInfo staticInfo;
};

#endif /* INTERSECT_TREE_H */
