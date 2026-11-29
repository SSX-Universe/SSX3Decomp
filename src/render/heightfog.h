#ifndef RENDER_HEIGHTFOG_H
#define RENDER_HEIGHTFOG_H

#include "common.h"

// Fog that thickens towards the ground. Only the settings used by decompiled code are declared (PSP names).
class cHeightFog {
public:
    static int m_Enable;
    static float m_StartHeight;
    static float m_Thickness;
};

#endif /* RENDER_HEIGHTFOG_H */
