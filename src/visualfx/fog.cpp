#include "common.h"
#include "visualfx/fogparticleman.h"

INCLUDE_ASM("visualfx/fog", __15cFogParticleMan);
#ifdef SKIP_ASM
cFogParticleMan::cFogParticleMan()
{
    miNumSphere = 0;
}
#endif

