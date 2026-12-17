// descriptive file name: the end of the PS2 sound driver. The PSP DWARF puts these six in library/psp/snddrv.c, and
// FIFA 2005 snddrv.o and MOH/GoldenEye list them inside snddrv in this order, but on the PS2 they sit after
// snd/extern/coda (mtdecf), away from snd/ps2/snddrv (0x3C07A8-0x3C51E8), so they were built as a separate unit.
#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDDRV_getmastervoice__Fi);
#ifdef SKIP_ASM
// Returns the channel holding a voice's multi-channel sound (its masterchan), or the voice's own channel when it has
// none.
int SNDDRV_getmastervoice(int voice)
{
    CHANPUB* chan;
    voice += sndgs.sso.set.voicesspu;
    voice += sndgs.sso.set.voicesiopcpu;
    chan = &sndgs.chan[voice];
    return chan->masterchan == -1 ? voice : chan->masterchan;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDDRV_getsamplechan__Fi);
#ifdef SKIP_ASM
// Which sample channel (1 to 5) of its master a voice is; 0 when it has no master (the master's own slot 0 also gives
// 0). Devvy: SNDDRV_getsamplechan.
int SNDDRV_getsamplechan(int voice)
{
    SNDGLOBALSTATE* state = &sndgs;
    int index = voice + state->sso.set.voicesspu + state->sso.set.voicesiopcpu;
    CHANPUB* channel;
    int master;
    short* member;
    int slot;

    channel = &state->chan[index];
    master = channel->masterchan;
    if (master == -1) {
        return 0;
    }
    member = &state->chan[master].voices[1];
    for (slot = 1; slot < 6; slot++, member++) {
        if (*member == index) {
            return slot;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDPLATFORM_packetoverhead__Fv);
#ifdef SKIP_ASM
int SNDPLATFORM_packetoverhead()
{
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDPLATFORM_packetplaycreate__FiPv);
#ifdef SKIP_ASM
int SNDPLATFORM_packetplaycreate(int pktchan, void* pmem)
{
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDPLATFORM_packetplaydestroy__Fi);
#ifdef SKIP_ASM
int SNDPLATFORM_packetplaydestroy(int pktchan)
{
    return 0;
}
#endif

INCLUDE_ASM("snd/ps2/snddrv_tail", SNDPLATFORM_packetplay__FiiiiiiP15SNDSAMPLEFORMATP13SNDSAMPLEATTR);
#ifdef SKIP_ASM
// Starts the voices of a packet channel (the channel must be a SPU or IOP one: rendermode bits 4 and not 8); returns 0.
int SNDPLATFORM_packetplay(int chan, int voice, int timemult, int pad2, int lowpasscutoff, int highpasscutoff,
                           SNDSAMPLEFORMAT* format, SNDSAMPLEATTR* attributes)
{
    CHANPUB* channel = &sndgs.chan[voice];
    int i;

    if ((channel->rendermode & 8) == 0) {
        if (channel->rendermode & 4) {
            for (i = 0; i < channel->numchan; i++) {
                MIX_playinit(channel->voices[i] - (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu),
                             format->samplerep, 0, 0, (void*)0xFFFFFFFF, attributes->ptsdata[i], channel->numchan,
                             channel->frames, -1, -1, 0, 0, attributes->platformver, i);
            }
            SNDPLATFORM_setpitch(channel->voices[0]);
            SNDPLATFORM_set3dpos(channel->voices[0]);
            SNDPLATFORM_setfxlevel(channel->voices[0], 0);
            SNDPLATFORM_timemult(channel->voices[0], timemult);
            SNDDRV_setcliplevel(channel->voices[0], pad2);
            SNDPLATFORM_lowpass(channel->voices[0], lowpasscutoff);
            SNDPLATFORM_highpass(channel->voices[0], highpasscutoff);
            for (i = 0; i < channel->numchan; i++) {
                MIX_play(channel->voices[i] - (sndgs.sso.set.voicesspu + sndgs.sso.set.voicesiopcpu));
            }
        }
    }
    return 0;
}
#endif
