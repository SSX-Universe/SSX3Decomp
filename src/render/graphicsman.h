#ifndef RENDER_GRAPHICSMAN_H
#define RENDER_GRAPHICSMAN_H

#include "common.h"
#include "vector.h"

// The graphics manager. Only the members used by decompiled code are declared.
class cGraphicsMan {
public:
    int GetScreenXOffset();
    int GetScreenYOffset();

    /* 0x0 */ t2Vector m_screenOffset;
};

#endif /* RENDER_GRAPHICSMAN_H */
