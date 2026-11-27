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
    tOverlapListNode() { RID = 0xFFFFFFFF; }

    /* 0x00 */ unsigned int RID; // tResourceID::m_ID
    /* 0x04 */ int iTick;
    /* 0x10 */ tBoundBox box;
    /* 0x30 */ cOverlapList* pOverlapList;
};

// A cached light result. Size 0x180 on the PS2 (0x90 in the PSP build); only the ID is declared.
struct tLightCacheEntry {
    tLightCacheEntry() { RID = 0xFFFFFFFF; }

    /* 0x000 */ unsigned int RID; // tResourceID::m_ID
    /* 0x004 */ char Unknown004[0x17C];
};

// Lights the world's instances. Same offsets as the PSP build so far. Only the members used by decompiled code
// are declared.
class cWorldLightMan {
public:
    cWorldLightMan(cBXNash* nash);
    ~cWorldLightMan();
    void initLightCache();
    void purgeLightCache();
    void flushOverlapCache();
    // False when position is out of the light's range. cosAngle, if wanted, is the cosine between the
    // light's direction and the direction from the light to position.
    bool CalcLightDist(const t4Vector* position, const tLightRecord* light, float* distance,
                       float* invDistance, float* cosAngle);
    void IntersectLights(const t4Vector& position, cOverlapList* overlapList, tLightRecord** lights, int maxLights);

    /* 0x00 */ cBXNash* m_pNash;
    /* 0x04 */ tWorldPainterQuery* m_pWPQuery;
    /* 0x08 */ char Unknown08[0x8];
    /* 0x10 */ tOverlapListNode OverlapNodeList[8];
    /* 0x210 */ tLightCacheEntry LightCacheArray[32];
};

#endif /* VISUALFX_WORLDLIGHTMAN_H */
