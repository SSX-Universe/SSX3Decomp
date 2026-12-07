#include "common.h"
#include "render/ps2graphicsman.h"
#include "visualfx/lightglow.h"

INCLUDE_ASM("_Unknown/func_0036C740", func_0036C740__15cPS2GraphicsMani);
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
