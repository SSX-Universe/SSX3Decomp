#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sattrdef", SND_attrsetdef);
#ifdef SKIP_ASM
// Fills a sample attribute record with the defaults: full volume, centre pan, render mode 8, nothing else.
int SND_attrsetdef(SNDSAMPLEATTR* attr)
{
    int i;
    attr->vol = 0x7F;
    attr->pan = 0x40;
    attr->rendermode = 8;
    attr->priority = 0;
    attr->detune = 0;
    attr->fxlevel0 = 0;
    attr->bendrange = 0;
    attr->platformver = 0;
    for (i = 0; i < 4; i++) {
        attr->puserdata[i] = 0;
        attr->userdatasize[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        attr->azimuth[i] = 0;
        attr->ptsdata[i] = 0;
    }
    return 0;
}
#endif
