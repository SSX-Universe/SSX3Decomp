#include "common.h"
#include "snd.h"

extern char* D_0050B9B0; // an object of the platform layer; its byte 0x13 holds the IOP CPU resample quality
extern "C" void MIX_setresamplequality(int value); // sets the resample quality

INCLUDE_ASM("_UnknownLib/func_003C0E28", SNDPLATFORM_outputset__Fv);
#ifdef SKIP_ASM
// Applies the output settings in sndgs.sso.set: clamps them to what the hardware can do, then (when the sound
// system is installed) moves the channels to the new channel count, or (before that) keeps them as they are.
// Returns 0.
int SNDPLATFORM_outputset()
{
    SNDSYSSET set = sndgs.sso.set;
    if (sndgs.installed) {
        sndgs.sso.set = sndgs.prevset;
        if (sndgs.prevset.outputspdifmode != set.outputspdifmode) {
            return 0;
        }
    }
    if (set.outputrate <= 24000) {
        set.outputrate = 24000;
    } else if (set.outputrate <= 36000) {
        set.outputrate = 36000;
    } else {
        set.outputrate = 48000;
    }
    if (set.outputrateiopcpu <= 24000) {
        set.outputrateiopcpu = 24000;
    } else if (set.outputrateiopcpu <= 36000) {
        set.outputrateiopcpu = 36000;
    } else {
        set.outputrateiopcpu = 48000;
    }
    if (set.outputspdifmode & 2) {
        set.voicesspu = 0x18;
        if (set.outputchannels < 4) {
            set.outputchannels = 4;
        }
    }
    if (set.outputspdifmode & 1) {
        if (set.outputchannels >= 3) {
            set.outputchannels = 2;
        }
        set.outputlfe = 0;
    }
    if (set.dtsquality > 100) {
        set.dtsquality = 100;
    }
    SNDSYSCAP* cap = reinterpret_cast<SNDSYSCAP*>(sndgs.sso.cap);
    if (set.outputchannels < cap->Unknown04) {
        set.outputchannels = cap->Unknown04;
    } else if (cap->Unknown05 < set.outputchannels) {
        set.outputchannels = cap->Unknown05;
    }
    if (set.outputchannels == 5) {
        set.outputlfe = 1;
    } else {
        set.outputlfe = 0;
    }
    SNDGLOBALSTATE* state = &sndgs;
    cap = reinterpret_cast<SNDSYSCAP*>(state->sso.cap);
    if (cap->Unknown06 < set.voicesmaincpu) {
        set.voicesmaincpu = cap->Unknown06;
    }
    if (set.voicesiopcpu > cap->Unknown07) {
        set.voicesiopcpu = cap->Unknown07;
    }
    if (cap->Unknown08 < set.voicesspu) {
        set.voicesspu = cap->Unknown08;
    }
    if (set.maxstreams > 0x20) {
        set.maxstreams = 0x20;
    }
    MIX_setresamplequality(set.resamplequality);
    if (state->sso.set.fastramaddr && (reinterpret_cast<unsigned int>(set.fastramaddr) & 0xF)) {
        set.fastramaddr = reinterpret_cast<void*>(((reinterpret_cast<unsigned int>(set.fastramaddr) + 0xF) >> 4) << 4);
        set.fastramsize -= 0x10;
    }
    if (sndgs.installed) {
        sndgs.sso.set.resamplequality = set.resamplequality;
        sndgs.sso.set.iopcpuresamplequality = set.iopcpuresamplequality;
        D_0050B9B0[0x13] = set.iopcpuresamplequality;
        if (sndgs.prevset.outputchannels != set.outputchannels) {
            sndgs.sso.set.outputchannels = set.outputchannels;
            for (int i = 0; i < sndgs.Unknown17E; i++) {
                CHANPUB* channel = reinterpret_cast<CHANPUB*>(i * 0x8C + reinterpret_cast<int>(sndgs.chan));
                if (channel->status == 1 && channel->masterchan < 0) {
                    SNDPLATFORM_set3dpos(i);
                }
            }
        }
    } else {
        sndgs.Unknown17E = set.voicesmaincpu + set.voicesiopcpu + set.voicesspu;
        sndgs.sso.set = set;
    }
    return 0;
}
#endif
