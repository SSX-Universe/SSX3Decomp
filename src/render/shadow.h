#ifndef RENDER_SHADOW_H
#define RENDER_SHADOW_H

#pragma interface

#include "common.h"
#include "_Unknown/cVisualEffect.h"

// The rider shadows. Only the settings used by decompiled code are declared (PSP names).
class cShadow : public cVisualEffect {
public:
    virtual ~cShadow() {} // PSP name; out-of-line copy in _Unknown/func_002F8280
    static int m_Enable;
    static int m_ShowShadowPolys;
    static float m_ShadowDirX;
    static float m_ShadowDirY;
    static float m_ShadowDirZ;
    static float m_Length;
    static float m_Intensity;
    static float m_StartUV;
    static float m_EndUV;
};

#endif /* RENDER_SHADOW_H */
