#include "common.h"
#include "render/ps2graphicsman.h"
#include "render/depthfog.h"
#include "visualfx/lightglow.h"

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036ABA0__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_0036ABA0(int index)
{
    tUnknownDepthFogState* state = &Unknown6C64[index];
    state->NearPlane = cDepthFog::NearPlane();
    state->FarPlane = cDepthFog::FarPlane();
    state->Exponent = cDepthFog::Exponent();
    state->Density = cDepthFog::Density();
    state->Colour = cDepthFog::Colour();
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036AC00__15cPS2GraphicsManiPPUlPPc);

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036AE20);

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036B158);

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036B5E8);

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036B9D8);

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036C188);

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036C398);

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036C740__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_0036C740(int index)
{
    tUnknownLightGlowState* state = &Unknown6CD4[index];
    state->MinIntensity = cLightGlow::PS2MinIntensity();
    state->ModIntensity = cLightGlow::PS2ModIntensity();
    state->CopyIntensity = cLightGlow::PS2CopyIntensity();
    state->FrameSrcScale = cLightGlow::PS2FrameSrcScale();
    state->FrameDstScale = cLightGlow::PS2FrameDstScale();
    state->IntensityTex2 = cLightGlow::PS2IntensityTex2();
    state->IntensityTex3 = cLightGlow::PS2IntensityTex3();
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036C790__15cPS2GraphicsManiPPUlPPc);
