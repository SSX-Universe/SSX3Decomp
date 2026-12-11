#ifndef RENDER_HEIGHTFOG_H
#define RENDER_HEIGHTFOG_H

#pragma interface

#include "common.h"
#include "_Unknown/cVisualEffect.h"

// Fog that thickens towards the ground. Only the settings used by decompiled code are declared (PSP names).
class cHeightFog : public cVisualEffect {
public:
    virtual ~cHeightFog() {} // PSP name; out-of-line copy in inline/heightfog_2F8250
    static int m_Enable;
    static float m_StartHeight;
    static float m_Thickness;
};

#endif /* RENDER_HEIGHTFOG_H */
