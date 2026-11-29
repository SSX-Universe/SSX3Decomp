#ifndef INTERSECT_BXNASH_H
#define INTERSECT_BXNASH_H

#include "common.h"
#include "intersect/nash.h"

struct tAIFwdDiff;
class cWorldIntersectType;
struct tIntersectInfo;
struct tIntHint;

// Caches forward-difference data for the AI's terrain tests. Only what decompiled code uses is declared.
class cAIFwdDiffCache {
public:
    cAIFwdDiffCache();
    ~cAIFwdDiffCache();
    void Init(int size);

    /* 0x0 */ tAIFwdDiff* mCache;
    /* 0x4 */ tAIFwdDiff* mAgeQueue;
    /* 0x8 */ tAIFwdDiff** mPatchHash;
    /* 0xC */ unsigned int mHashSize;
};

// The world's collision octree (nash::Nash) plus the AI's forward-difference cache. Size 0xA8.
// Only the members used by decompiled code are declared.
class cBXNash : public nash::Nash {
public:
    void initTheAIFwdDiffCache();
    void purgeTheAIFwdDiffCache();
    // Intersects the terrain along the test (PSP name and signature).
    void terrainIntersect(cWorldIntersectType& test, tIntersectInfo& info, tIntHint* hint);

    /* 0xA4 */ cAIFwdDiffCache* TheAIFwdDiffCache;
};

#endif /* INTERSECT_BXNASH_H */
