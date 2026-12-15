#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/slib", iSNDcalcvol__Fi);
#ifdef SKIP_ASM
// PSP helper name. The PS2 table index uses a direct conversion without a rounding bias.
static inline int SNDI_ftoifast(float value)
{
    return static_cast<int>(value);
}

// A channel's volume: the patch, programmed and envelope volumes, then the volume LFO, the volume table and the
// master volume.
// 99.81%: conversion scratch register differs (see docs/problematic_functions.md).
void iSNDcalcvol(int channel)
{
    CHANPUB* chan = &sndgs.chan[channel];

    chan->finalvol = static_cast<float>(chan->builtinvol * (chan->programmedVol >> 16) * (chan->envvol >> 16)) /
                     2048383.0f;
    if (chan->pvollfo != 0) {
        chan->finalvol = chan->finalvol * chan->pvollfo[chan->curvollfoentry] / 127.0f;
    }
    if (chan->pvoltable != 0) {
        chan->finalvol = chan->pvoltable[SNDI_ftoifast(chan->finalvol * 127.0f)];
    }
    chan->finalvol = chan->finalvol * sndgs.Unknown175 / 127.0f;
}
#endif
