#ifndef WORLDPAINTER_WORLDPAINTERLAYER_H
#define WORLDPAINTER_WORLDPAINTERLAYER_H

#include "common.h"

class cQuadTree;
struct tWPData;

// Which painted layer and region id a query is about. Size 0x4 (names from the PSP build).
struct tWorldPainterRegionType {
    tWorldPainterRegionType() {}
    tWorldPainterRegionType(int layer, int id)
    {
        m_layer = layer;
        m_id = id;
    }

    unsigned int m_layer : 8;
    unsigned int m_id : 24;
};

// One painted region (names from the PSP build). Size 0x8.
struct tWPRegion {
    /* 0x0 */ int m_iRegionType;
    /* 0x4 */ void* m_pData; // PSP name (a union with an offset there); saved as an offset from the layer, -1 for none
    const tWPData* getData() const { return reinterpret_cast<const tWPData*>(m_pData); } // no source name
};

// A layer of the world painter: a quad tree whose leaves hold region indices. Size 0xC. Only the members used
// by decompiled code are declared.
class cWorldPainterLayer {
public:
    // The region index at a position, or -1 for none.
    void resolve();
    int getQuadTreeContents(float iGridX, float iGridY) const;
    tWPRegion* getRegion(int iRegionIndex) { return &m_pRegions[iRegionIndex]; }

    // The saved offsets (July 17 names, from resolve's asserts) become pointers in resolve (the PSP's tWPLayer
    // has unnamed unions here).
    union {
        /* 0x0 */ int m_iQuadTreeOffset;
        /* 0x0 */ cQuadTree* m_pQuadTree;
    };
    /* 0x4 */ int m_iNumRegions;
    union {
        /* 0x8 */ int m_iRegionOffset;
        /* 0x8 */ tWPRegion* m_pRegions;
    };
};

#endif /* WORLDPAINTER_WORLDPAINTERLAYER_H */
