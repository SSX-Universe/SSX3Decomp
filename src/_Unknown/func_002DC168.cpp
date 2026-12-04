#include "common.h"
#include "visualfx/fogparticleman.h"

INCLUDE_ASM("_Unknown/func_002DC168", _FogSortFuc__15cFogParticleManPCvT1);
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
