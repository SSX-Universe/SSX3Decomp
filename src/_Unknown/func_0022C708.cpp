#include "common.h"
#include "main/game.h"
#include "visualfx/fogparticleman.h"

INCLUDE_ASM("_Unknown/func_0022C708", renderFogVolumes__5cGameRC18FrustumIntersector);
#ifdef SKIP_ASM
void cGame::renderFogVolumes(const FrustumIntersector& frustum)
{
    int count;
    tParticleInstanceRecord* const* volumes = frustum.getfogvolumesinside(count);
    if (count) {
        FogMan->addFogInstance(const_cast<const tParticleInstanceRecord**>(volumes), count, kGMClipCodes_Unknown);
    }
    volumes = frustum.getfogvolumescrossing(count);
    if (count) {
        FogMan->addFogInstance(const_cast<const tParticleInstanceRecord**>(volumes), count, static_cast<GMClipCodes>(2));
    }
    FogMan->render();
}
#endif
