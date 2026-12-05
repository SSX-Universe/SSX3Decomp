#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003BA938", iSNDcalcpitch__Fi);
#ifdef SKIP_ASM
// Works out a channel's pitch: the detune (the initial detune plus the pitch bend and the pitch LFO, each scaled by
// its range) becomes a linear pitch once and is cached in detunepitch; finalpitch is that times progpitch.
void iSNDcalcpitch(int key)
{
    CHANPUB* chan = &D_0050A8E8.chan[key];

    if (chan->detunepitch == 0) {
        int detune = chan->initialdetune;

        if (chan->bendrange != 0) {
            signed char bend;

            if (chan->pbendtable != 0) {
                bend = chan->pbendtable[chan->pitchbend];
            } else {
                bend = chan->pitchbend;
            }
            detune += ((bend - 0x40) * chan->bendrange) >> 6;
        }
        if (chan->ppitchlfo != 0) {
            detune += ((chan->ppitchlfo[chan->curpitchlfoentry] - 0x40) * chan->pitchlfodepth) >> 6;
        }
        chan->detunepitch = iSNDdetunetolinear(detune);
    }
    chan->finalpitch = (chan->detunepitch * chan->progpitch) >> 12;
}
#endif
