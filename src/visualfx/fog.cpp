#include "common.h"
#include <stdlib.h>
#include "render/graphicsman.h"
#include "visualfx/fogparticleman.h"

INCLUDE_ASM("visualfx/fog", __15cFogParticleMan);
#ifdef SKIP_ASM
cFogParticleMan::cFogParticleMan()
{
    miNumSphere = 0;
}
#endif

INCLUDE_ASM("visualfx/fog", render__15cFogParticleMan);
#ifdef SKIP_ASM
// Draws this frame's fog spheres back to front with the fog texture, then empties the list.
void cFogParticleMan::render()
{
    if (miNumSphere != 0) {
        qsort(mSortKey, miNumSphere, sizeof(tFogSortKey), _FogSortFuc);
        cGraphicsMan::TheGraphicsMan->PushDrawState();
        int texture = cGraphicsMan::TheGraphicsMan->getEffectTexMap(4);
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(7);
        cGraphicsMan::TheGraphicsMan->SetAlphaSort(2, 0x3FF);
        cGraphicsMan::TheGraphicsMan->SetTexture(texture, 0);
        cGraphicsMan::TheGraphicsMan->SetTextureClamp(3);
        cGraphicsMan::TheGraphicsMan->SetTexture(-1, 1);
        cGraphicsMan::TheGraphicsMan->SetBlendMode(5);
        cGraphicsMan::TheGraphicsMan->SetDepthMask(1);
        cGraphicsMan::TheGraphicsMan->SetPixelTest(0, 3, 0);
        platformrender();
        cGraphicsMan::TheGraphicsMan->PopDrawState();
        miNumSphere = 0;
    }
}
#endif

INCLUDE_ASM("visualfx/fog", _FogSortFuc__15cFogParticleManPCvT1);
#ifdef SKIP_ASM
int cFogParticleMan::_FogSortFuc(const void* a, const void* b)
{
    const tFogSortKey* ka = static_cast<const tFogSortKey*>(a);
    const tFogSortKey* kb = static_cast<const tFogSortKey*>(b);
    if (ka->miZ < kb->miZ) {
        return 1;
    }
    if (kb->miZ < ka->miZ) {
        return -1;
    }
    return 0;
}
#endif

