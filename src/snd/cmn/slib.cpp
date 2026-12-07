#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/slib", iSNDcalcvol__Fi);
#ifdef SKIP_ASM
// A channel's volume: the patch, programmed and envelope volumes, then the volume LFO, the volume table and the
// master volume.
void iSNDcalcvol(int channel)
{
    CHANPUB* chan = &D_0050A8E8.chan[channel];

    chan->finalvol = static_cast<float>(chan->builtinvol * (chan->programmedVol >> 16) * (chan->envvol >> 16)) /
                     2048383.0f;
    if (chan->pvollfo != 0) {
        chan->finalvol = chan->finalvol * chan->pvollfo[chan->curvollfoentry] / 127.0f;
    }
    if (chan->pvoltable != 0) {
        chan->finalvol = chan->pvoltable[static_cast<int>(chan->finalvol * 127.0f)];
    }
    chan->finalvol = chan->finalvol * D_0050A8E8.Unknown175 / 127.0f;
}
#endif
