#ifndef RENDER_SHELLRENDERER_H
#define RENDER_SHELLRENDERER_H

#include "common.h"

// The shell renderer's settings, edited by cShellRendererMenu (main/visualeffectsmenu). Retail has no shell renderer
// code; the settings are in .sdata before cSnowSurface's (still an asm data piece).
class cShellRenderer {
public:
    static int m_Enable;
    static int m_ModelTextureId;
    static int m_ShellTextureId;
    static int m_NearPlane;
    static int m_FarPlane;
    static int m_DistScale;
    static float m_DepthScale;
    static float m_DepthBrightness;
    static int m_MaxShells;
};

#endif
