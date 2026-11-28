#ifndef INTERSECT_OVERLAPLIST_H
#define INTERSECT_OVERLAPLIST_H

#include "common.h"
#include "vector.h"

// The set of world instances overlapping a bound box. Only the methods used by decompiled code are declared.
class cBXNash;
struct tInstanceRecord;
struct tPatchRecord;
class cTypedSpaceNode;

class cOverlapList {
public:
    cOverlapList(cBXNash* nash_)
    {
        nash = nash_;
        deletecount = 0;
        numinstances = 0xFFFFFFFF;
        numpatches = 0xFFFFFFFF;
        numtyped = 0xFFFFFFFF;
    }
    void geteverything(const tBoundBox& box);
    unsigned int getNumTyped() { return numtyped; }
    cTypedSpaceNode* getTyped(int index) { return typed[index]; }

    // Layout from the PSP debug info. Size 0xA14.
    /* 0x000 */ cBXNash* nash;
    /* 0x004 */ unsigned int deletecount;
    /* 0x008 */ unsigned int numinstances;
    /* 0x00C */ tInstanceRecord* instances[64];
    /* 0x10C */ unsigned int numpatches;
    /* 0x110 */ tPatchRecord* patches[64];
    /* 0x210 */ unsigned int numtyped;
    /* 0x214 */ cTypedSpaceNode* typed[512];
};

#endif /* INTERSECT_OVERLAPLIST_H */
