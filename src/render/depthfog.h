#ifndef RENDER_DEPTHFOG_H
#define RENDER_DEPTHFOG_H

#include "common.h"
#include "argb.h"

// The depth fog. Only the settings used by decompiled code are declared (PSP names).
class cDepthFog {
public:
    static int& Enable() { return m_Enable; }
    static int m_Enable;
    static int m_OverrideWP;
    static float m_NearPlane;
    static float m_FarPlane;
    static int m_Exponent;
    static float m_Density;
    static float m_XBoxDensityScale;
    static tARGB m_Colour;
};

#endif /* RENDER_DEPTHFOG_H */
