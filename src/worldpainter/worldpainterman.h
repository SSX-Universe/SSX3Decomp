#ifndef WORLDPAINTER_WORLDPAINTERMAN_H
#define WORLDPAINTER_WORLDPAINTERMAN_H

#include "common.h"

class cWorldPainterSection;

// Only the members used by decompiled code are declared.
class cWorldPainterMan {
public:
    cWorldPainterMan();
    static void reset();

    /* 0x0 */ unsigned int m_uiNumSections;
    /* 0x4 */ cWorldPainterSection* m_pCache;
};

#endif /* WORLDPAINTER_WORLDPAINTERMAN_H */
