#include "common.h"
#include "render/ps2graphicsman.h"
#include "render/depthfog.h"

INCLUDE_ASM("_Unknown/func_0036ABA0", func_0036ABA0__15cPS2GraphicsMani);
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
