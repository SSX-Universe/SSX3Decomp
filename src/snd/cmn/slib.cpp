#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/slib", iSNDcalcvol__Fi);
#ifdef SKIP_ASM
// A channel's volume: the patch, programmed and envelope volumes, then the volume LFO, the volume table and the
// master volume.
void iSNDcalcvol(int voice)
{
    CHANPUB* pv = &sndgs.chan[voice];

    pv->finalvol = static_cast<float>(pv->builtinvol * (pv->programmedVol >> 16) * (pv->envvol >> 16)) /
                     2048383.0f;
    if (pv->pvollfo != 0) {
        pv->finalvol = pv->finalvol * pv->pvollfo[pv->curvollfoentry] / 127.0f;
    }
    if (pv->pvoltable != 0) {
        pv->finalvol = pv->pvoltable[SNDI_ftoifast(pv->finalvol * 127.0f)];
    }
    pv->finalvol = pv->finalvol * sndgs.mastervol / 127.0f;
}
#endif
