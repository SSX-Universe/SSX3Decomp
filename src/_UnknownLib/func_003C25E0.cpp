#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C25E0", SNDPLATFORM_setpitch__Fi);
#ifdef SKIP_ASM
// The voice pitch is samplerate scaled to the output rate (4096 = 1.0), times finalpitch. SPU voices (rendermode 8,
// at 48000 Hz, clamped to 0x3FFF; the second core's copy too when outputspdifmode is 2) and rendermode 0x100 voices
// (at outputrateiopcpu) are written straight into the voice table; the rest (at outputrate) go through
// func_003C8A88.
int SNDPLATFORM_setpitch(int key)
{
    CHANPUB* chan = &D_0050A8E8.chan[key];
    unsigned int pitch;
    int i;

    if (chan->rendermode & 8) {
        pitch = (unsigned int)((chan->samplerate << 12) / 48000 * chan->finalpitch) >> 12;
        if (pitch >= 0x4000) {
            pitch = 0x3FFF;
        }
        for (i = 0; i < chan->numchan; i++) {
            D_0050AD00.Unknown0CB0->Unknown020[chan->voices[i]].Unknown4 = pitch;
            if (D_0050A8E8.sso.set.outputspdifmode == 2) {
                D_0050AD00.Unknown0CB0->Unknown020[chan->voices[i] + 24].Unknown4 = pitch;
            }
        }
    } else if (chan->rendermode & 0x100) {
        pitch = (unsigned int)((chan->samplerate << 12) / D_0050A8E8.sso.set.outputrateiopcpu * chan->finalpitch) >> 12;
        for (i = 0; i < chan->numchan; i++) {
            D_0050AD00.Unknown0CB0->Unknown1A0[chan->voices[i] - D_0050A8E8.sso.set.voicesspu].Unknown4 = pitch;
        }
    } else {
        pitch = (unsigned int)((chan->samplerate << 12) / D_0050A8E8.sso.set.outputrate * chan->finalpitch) >> 8;
        for (i = 0; i < chan->numchan; i++) {
            func_003C8A88(chan->voices[i] - (D_0050A8E8.sso.set.voicesspu + D_0050A8E8.sso.set.voicesiopcpu), pitch);
        }
    }
    return 0;
}
#endif
