#include "common.h"
#include <stdlib.h>
#include "visualfx/fogparticleman.h"
#include "render/graphicsman.h"

INCLUDE_ASM("_Unknown/func_002DBF98", render__15cFogParticleMan);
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
