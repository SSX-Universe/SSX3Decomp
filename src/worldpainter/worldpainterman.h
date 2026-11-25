#ifndef WORLDPAINTER_WORLDPAINTERMAN_H
#define WORLDPAINTER_WORLDPAINTERMAN_H

#include "common.h"

class cWorldPainterSection;
class cWorldPainterQuery;
struct tWorldPainterRegionType;

// Only the members used by decompiled code are declared.
class cWorldPainterMan {
public:
    cWorldPainterMan();
    static void reset();
    cWorldPainterQuery* getQuery(const tWorldPainterRegionType& regionType);

    /* 0x0 */ unsigned int m_uiNumSections;
    /* 0x4 */ cWorldPainterSection* m_pCache;
};

#endif /* WORLDPAINTER_WORLDPAINTERMAN_H */
