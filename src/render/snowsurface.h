#ifndef RENDER_SNOWSURFACE_H
#define RENDER_SNOWSURFACE_H

#include "common.h"

// The snow surface rendering. Only the settings used by decompiled code are declared (PSP names).
class cSnowSurface {
public:
    static int m_Enable;
    static int m_EnablePatchReflect;
    static float m_Base;
    static float m_Bump;
    static float m_Noise;
    static float m_MinColourScale;
    static float m_MaxColourScale;
};

#endif /* RENDER_SNOWSURFACE_H */
