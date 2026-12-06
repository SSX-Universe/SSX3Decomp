#include "common.h"
#include "render/ps2graphicsman.h"
#include "visualfx/lightglow.h"

INCLUDE_ASM("_Unknown/func_0036C740", func_0036C740__15cPS2GraphicsMani);
#ifdef SKIP_ASM
// Not matching (about 33%): same reads and writes, but retail loads each static right before its store.
// See docs/problematic_functions.md.
void cPS2GraphicsMan::func_0036C740(int index)
{
    tUnknownLightGlowState* state = &Unknown6CD4[index];
    state->MinIntensity = cLightGlow::m_PS2MinIntensity;
    state->ModIntensity = cLightGlow::m_PS2ModIntensity;
    state->CopyIntensity = cLightGlow::m_PS2CopyIntensity;
    state->FrameSrcScale = cLightGlow::m_PS2FrameSrcScale;
    state->FrameDstScale = cLightGlow::m_PS2FrameDstScale;
    state->IntensityTex2 = cLightGlow::m_PS2IntensityTex2;
    state->IntensityTex3 = cLightGlow::m_PS2IntensityTex3;
}
#endif
