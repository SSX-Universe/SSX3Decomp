#ifndef VISUALFX_WORLDLIGHTMAN_H
#define VISUALFX_WORLDLIGHTMAN_H

#include "common.h"
#include "vector.h"
#include "intersect/overlaplist.h"

struct tLightRecord;
class cBXNash;
struct tWorldPainterQuery;

// Size 0x40.
struct tOverlapListNode {
    /* 0x00 */ unsigned int RID; // tResourceID::m_ID
    /* 0x04 */ int iTick;
    /* 0x10 */ tBoundBox box;
    /* 0x30 */ cOverlapList* pOverlapList;
};

// Lights the world's instances. Same offsets as the PSP build so far. Only the members used by decompiled code
// are declared.
class cWorldLightMan {
public:
    ~cWorldLightMan();
    void purgeLightCache();
    void flushOverlapCache();
    void IntersectLights(const t4Vector& position, cOverlapList* overlapList, tLightRecord** lights, int maxLights);

    /* 0x00 */ cBXNash* m_pNash;
    /* 0x04 */ tWorldPainterQuery* m_pWPQuery;
    /* 0x08 */ char Unknown08[0x8];
    /* 0x10 */ tOverlapListNode OverlapNodeList[8];
};

#endif /* VISUALFX_WORLDLIGHTMAN_H */
