#ifndef WORLDPAINTER_WORLDPAINTERMAN_H
#define WORLDPAINTER_WORLDPAINTERMAN_H

#include "common.h"

class cWorldPainterQuery;
class cWorldPainterLayer;
struct tWorldPainterRegionType;

// The head of a section's world painter data. Size 0x8.
struct tWPHeader {
    /* 0x0 */ int m_iVersion;
    /* 0x4 */ int m_iNumLayers;
};

// One section's world painter data. Size 0xC.
class cWorldPainterSection {
public:
    cWorldPainterSection();
    ~cWorldPainterSection();
    void unload();
    void resolve();
    cWorldPainterLayer** getWPLayers() { return reinterpret_cast<cWorldPainterLayer**>(m_pWPHeader + 1); }
    int getNumWPLayers() const { return m_pWPHeader->m_iNumLayers; }

    /* 0x0 */ short m_iState;
    /* 0x2 */ short m_iStreamed;
    /* 0x4 */ int m_iAsyncHandle;
    /* 0x8 */ tWPHeader* m_pWPHeader;
};

// Only the members used by decompiled code are declared.
class cWorldPainterMan {
public:
    cWorldPainterMan();
    ~cWorldPainterMan();
    void init(int numSections);
    static void reset();
    cWorldPainterQuery* getQuery(const tWorldPainterRegionType& regionType);

    /* 0x0 */ unsigned int m_uiNumSections;
    /* 0x4 */ cWorldPainterSection* m_pCache;
};

#endif /* WORLDPAINTER_WORLDPAINTERMAN_H */
