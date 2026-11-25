#ifndef VISUALFX_WORLDLIGHTMAN_H
#define VISUALFX_WORLDLIGHTMAN_H

#include "common.h"
#include "vector.h"
#include "intersect/overlaplist.h"

struct tLightRecord;

// Size 0x40.
struct tOverlapListNode {
    /* 0x00 */ int RID; // tResourceID
    /* 0x04 */ int iTick;
    /* 0x10 */ tBoundBox box;
    /* 0x30 */ cOverlapList* pOverlapList;
};

// Lights the world's instances. Same offsets as the PSP build so far. Only the members used by decompiled code
// are declared.
class cWorldLightMan {
public:
    void purgeLightCache();
    void IntersectLights(const t4Vector& position, cOverlapList* overlapList, tLightRecord** lights, int maxLights);

    /* 0x00 */ char Unknown00[0x10];
    /* 0x10 */ tOverlapListNode OverlapNodeList[8];
};

#endif /* VISUALFX_WORLDLIGHTMAN_H */
