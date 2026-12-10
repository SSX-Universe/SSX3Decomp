#ifndef RENDER_SNOWSURFACE_H
#define RENDER_SNOWSURFACE_H

// Inline methods have out-of-line copies in _Unknown units (#pragma implementation).
#pragma interface

#include "common.h"
#include "_Unknown/cVisualEffect.h"

// The snow surface rendering. Only the settings used by decompiled code are declared (PSP names).
class cSnowSurface : public cVisualEffect {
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
