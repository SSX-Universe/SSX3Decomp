#include "common.h"
#include "render/ps2graphicsman.h"
#include "render/depthfog.h"

INCLUDE_ASM("_Unknown/func_0036ABA0", func_0036ABA0__15cPS2GraphicsMani);
#ifdef SKIP_ASM
// Not matching (about 44%): same reads and writes, but retail loads each static right before its store.
// See docs/problematic_functions.md.
void cPS2GraphicsMan::func_0036ABA0(int index)
{
    tUnknownDepthFogState* state = &Unknown6C64[index];
    state->NearPlane = cDepthFog::m_NearPlane;
    state->FarPlane = cDepthFog::m_FarPlane;
    state->Exponent = cDepthFog::m_Exponent;
    state->Density = cDepthFog::m_Density;
    state->Colour = cDepthFog::m_Colour;
}
#endif
