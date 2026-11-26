#ifndef WORLDPAINTER_WORLDPAINTERQUERY_H
#define WORLDPAINTER_WORLDPAINTERQUERY_H

#include "common.h"
#include "worldpainter/worldpainterlayer.h"

// Which painted layer and region id a query is about. Size 0x4 (names from the PSP build).
struct tWorldPainterRegionType {
    unsigned int m_layer : 8;
    unsigned int m_id : 24;
};

// A query of the world painter's regions; all queries are kept in a list. Size 0x18. Only the members used by
// decompiled code are declared.
class cWorldPainterQuery {
public:
    cWorldPainterQuery(tWorldPainterRegionType regionType);
    static void reset();
    tWPRegion* lookupRegion(cWorldPainterLayer* layer, float x, float y);

    /* 0x00 */ float* Result; // tWorldPainterQuery base (PSP 0x0..0x8): where the answer is written
    /* 0x04 */ char Unknown04[0x10];
    /* 0x14 */ cWorldPainterQuery* m_next;

    static cWorldPainterQuery* m_queryListStart;
};

#endif /* WORLDPAINTER_WORLDPAINTERQUERY_H */
