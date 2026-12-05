#include "common.h"
#include "snd.h"

// A packet-player channel. PSP type and field names; only the fields used so far, at the PS2 offsets.
struct SNDPACKETCHAN {
    /* 0x00 */ volatile int shandle; // PSP name; the bank sound playing the channel
    /* 0x04 */ char Unknown04[0x44];
    /* 0x48 */ volatile unsigned int totalframes;
    /* 0x4C */ volatile unsigned int outstandingframes;
    /* 0x50 */ char Unknown50[0x12];
    /* 0x62 */ unsigned char Unknown62; // the number of entries in Unknown64
    /* 0x63 */ char Unknown63;
    /* 0x64 */ void* Unknown64[1];     // buffers SNDPKTPLAY_stop frees (func_003B5E98); the count is Unknown62
};

// The packet players' state (PSP type).
struct SNDPACKETSTATE {
    /* 0x000 */ char Unknown000[0x304];
    /* 0x304 */ SNDPACKETCHAN* ppc[32];
};
extern SNDPACKETSTATE D_005157B8;

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_overhead);
#ifdef SKIP_ASM
int SNDPKTPLAY_overhead(int channels)
{
    return SNDPKTPLAYI_overhead(channels) + SNDPLATFORM_packetoverhead();
}
#endif

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_create);

INCLUDE_ASM("snd/cmn/spktplay", func_003C6760);

INCLUDE_ASM("snd/cmn/spktplay", func_003C6AB8);

INCLUDE_ASM("snd/cmn/spktplay", func_003C6C28);

INCLUDE_ASM("snd/cmn/spktplay", func_003C6C98);
#ifdef SKIP_ASM
int func_003C6C98(int chan)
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

INCLUDE_ASM("snd/cmn/spktplay", func_003C6CE0);

INCLUDE_ASM("snd/cmn/spktplay", SNDPKTPLAY_stop);
#ifdef SKIP_ASM
int SNDPKTPLAY_stop(int chan)
{
    SNDPACKETCHAN* pc = D_005157B8.ppc[chan];
    int i;

    SNDstop(pc->shandle);
    func_003C7080();
    func_003C6CE0(chan, 0, 0x7FFFFFFF);
    pc->shandle = -1;
    for (i = 0; i < pc->Unknown62; i++) {
        if (pc->Unknown64[i] != 0) {
            func_003B5E98(pc->Unknown64[i]);
        }
    }
    return 0;
}
#endif
