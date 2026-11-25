#ifndef INTERSECT_BXNASH_H
#define INTERSECT_BXNASH_H

#include "common.h"

// Caches forward-difference data for the AI's terrain tests. Only what decompiled code uses is declared.
class cAIFwdDiffCache {
public:
    cAIFwdDiffCache();
    ~cAIFwdDiffCache();
    void Init(int size);

    /* 0x0 */ char Unknown0[0x10];
};

// The world's collision octree (nash::Nash) plus the AI's forward-difference cache. Size 0xA8.
// Only the members used by decompiled code are declared.
class cBXNash {
public:
    void initTheAIFwdDiffCache();
    void purgeTheAIFwdDiffCache();

    /* 0x00 */ char Unknown00[0xA4]; // nash::Nash
    /* 0xA4 */ cAIFwdDiffCache* TheAIFwdDiffCache;
};

#endif /* INTERSECT_BXNASH_H */
