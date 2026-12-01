#ifndef WORLDPAINTER_WORLDPAINTERQUERY_H
#define WORLDPAINTER_WORLDPAINTERQUERY_H

#include "common.h"
#include "worldpainter/worldpainterlayer.h"
#include "visualfx/renderstateman.h"

// Which painted layer and region id a query is about. Size 0x4 (names from the PSP build).
struct tWorldPainterRegionType {
    tWorldPainterRegionType() {}
    tWorldPainterRegionType(unsigned int layer, unsigned int id)
    {
        m_layer = layer;
        m_id = id;
    }

    unsigned int m_layer : 8;
    unsigned int m_id : 24;
};

// A query of the world painter's regions; all queries are kept in a list. Size 0x18. Only the members used by
// decompiled code are declared.
class cWorldPainterQuery : public tWorldPainterQuery {
public:
    cWorldPainterQuery(tWorldPainterRegionType regionType);
    virtual ~cWorldPainterQuery();
    // The region data at a position (a tWPInGameData subclass for the query type).
    virtual tWPInGameData* queryPosition(float x, float y, float travelDistance);
    static void reset();
    tWPRegion* lookupRegion(cWorldPainterLayer* layer, float x, float y);

    /* 0x08 */ float m_x; // the last position queried
    /* 0x0C */ float m_y;
    /* 0x10 */ tWorldPainterRegionType m_regionType;
    /* 0x14 */ cWorldPainterQuery* m_next;

    static cWorldPainterQuery* m_queryListStart;
};

#endif /* WORLDPAINTER_WORLDPAINTERQUERY_H */
