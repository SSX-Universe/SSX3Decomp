#include "common.h"
#include "snd.h"

// A packet-player channel. PSP type and field names; only the fields used so far, at the PS2 offsets.
struct SNDPACKETCHAN {
    /* 0x00 */ volatile int shandle; // PSP name; the bank sound playing the channel
    /* 0x04 */ char Unknown04[0x3C];
    /* 0x40 */ volatile short maxpackets; // PSP name
    /* 0x42 */ char Unknown42[0x6];
    /* 0x48 */ volatile unsigned int totalframes;
    /* 0x4C */ volatile unsigned int outstandingframes;
    /* 0x50 */ void* pplatformmem;  // PSP name (PSP 0x54; the PS2 has no outstandingplatformframes)
    /* 0x54 */ void* preleasefunc;  // PSP name; a function
    /* 0x58 */ void* pframesfunc;   // PSP name; a function
    /* 0x5C */ void* pclientdata;   // PSP name
    /* 0x60 */ char Unknown60[0x2];
    /* 0x62 */ unsigned char Unknown62; // the number of entries in Unknown64
    /* 0x63 */ char Unknown63;
    /* 0x64 */ void* Unknown64[1];     // buffers SNDPKTPLAY_stop frees (SNDMEMI_free); the count is Unknown62
};

// The packet players' state (PSP type).
struct SNDPACKETSTATE {
    /* 0x000 */ char Unknown000[0x304];
    /* 0x304 */ SNDPACKETCHAN* ppc[32];
};
extern SNDPACKETSTATE D_005157B8;

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_gethighchannel__Fii);

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_overhead__Fi);
#ifdef SKIP_ASM
// Bytes a packet player needs for channels channels: 0x9C of header plus 0x20 per channel.
int SNDPKTPLAYI_overhead(int channels)
{
    return channels * 0x20 + 0x9C;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_overhead);
#ifdef SKIP_ASM
int SNDPKTPLAY_overhead(int channels)
{
    return SNDPKTPLAYI_overhead(channels) + SNDPLATFORM_packetoverhead();
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_create);
#ifdef SKIP_ASM
// 88.03%, see docs/problematic_functions.md.
int SNDPKTPLAY_create(void* preleasefunc, void* pframesfunc, void* pclientdata, void* mem, int memsize)
{
    SNDPACKETCHAN* pc;
    void* platformmem;
    int i;

    i = 0;
    SNDSYS_entercritical();
    for (; i < D_0050A8E8.sso.set.maxstreams; i++) {
        if (D_005157B8.ppc[i] == 0) {
            goto found;
        }
    }
    SNDSYS_leavecritical();
    return -9;
found:
    if (SNDPLATFORM_packetplaycreate(i, mem) < 0) {
        SNDSYS_leavecritical();
        return -6;
    }
    // The platform's part of mem comes first; the channel follows it.
    platformmem = mem;
    mem = (char*)mem + SNDPLATFORM_packetoverhead();
    memsize -= SNDPLATFORM_packetoverhead();
    pc = (SNDPACKETCHAN*)mem;
    pc->maxpackets = (unsigned int)(memsize - 0x9C) >> 5;
    pc->pplatformmem = platformmem;
    pc->preleasefunc = preleasefunc;
    pc->pframesfunc = pframesfunc;
    pc->pclientdata = pclientdata;
    pc->shandle = -1;
    D_005157B8.ppc[i] = pc;
    SNDSYS_leavecritical();
    return i;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_start);

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_submit);

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_submitspace);

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_framesoutstanding);
#ifdef SKIP_ASM
int SNDPKTPLAY_framesoutstanding(int chan)
{
    SNDPACKETCHAN* pc = D_005157B8.ppc[chan];
    return pc->totalframes + pc->outstandingframes;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", func_003C6CC0);
#ifdef SKIP_ASM
int func_003C6CC0(int chan)
{
    return D_005157B8.ppc[chan]->outstandingframes;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_purge);
#ifdef SKIP_ASM
// Purging queued packets isn't supported by this build; always fails with -15.
int SNDPKTPLAY_purge(int chan, int a, int b)
{
    return -15;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_stop);
#ifdef SKIP_ASM
int SNDPKTPLAY_stop(int chan)
{
    SNDPACKETCHAN* pc = D_005157B8.ppc[chan];
    int i;

    SNDstop(pc->shandle);
    SNDPKTPLAYI_flushcallbackdata();
    SNDPKTPLAY_purge(chan, 0, 0x7FFFFFFF);
    pc->shandle = -1;
    for (i = 0; i < pc->Unknown62; i++) {
        if (pc->Unknown64[i] != 0) {
            SNDMEMI_free(pc->Unknown64[i]);
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_destroy);

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_get__FiiPiT2);

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_freeframes__Fiii);

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAYI_flushcallbackdata__Fv);
