// descriptive file name: no PSP, FIFA 2005, NASCAR 2005, GoldenEye or MoH object holds this function. It sits
// between sgettag and the mixer. C++ like the other SNDI_ functions (NASCAR and FIFA mangle them).
#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/sdefaultspeakers", SNDI_defaultspeakers__Fv);
#ifdef SKIP_ASM
// A speaker layout: one word per speaker, a 16-bit angle and a 16-bit gain of 0x7FFF.
struct SNDSPEAKERLAYOUT6 {
    int Unknown[6];
};
struct tLayout4 {
    int Unknown[4];
};

// The layouts func_003C38E0 pans with (+0x238 of sndgs).
struct SNDSPEAKERLAYOUTS {
    SNDSPEAKERLAYOUT6 a, b, c, d, e;
    tLayout4 f;
    int Unknown[2];
    tLayout4 g;
};

extern SNDSPEAKERLAYOUTS D_0050AB20; // sndgs.Unknown238
extern SNDSPEAKERLAYOUT6 sndspkrlayout0;
extern SNDSPEAKERLAYOUT6 sndspkrlayout1;
extern SNDSPEAKERLAYOUT6 sndspkrlayout2;
extern SNDSPEAKERLAYOUT6 sndspkrlayout3;
extern SNDSPEAKERLAYOUT6 sndspkrlayout4;
extern tLayout4 sndspkrlayout5;
extern tLayout4 sndspkrlayout6;

// Restores the default speaker layouts (descriptive name): copies
// the seven default tables (five of six speakers, two of four) into the layouts the panner uses.
void SNDI_defaultspeakers()
{
    D_0050AB20.a = sndspkrlayout0;
    D_0050AB20.b = sndspkrlayout1;
    D_0050AB20.c = sndspkrlayout2;
    D_0050AB20.d = sndspkrlayout3;
    D_0050AB20.e = sndspkrlayout4;
    D_0050AB20.f = sndspkrlayout5;
    D_0050AB20.g = sndspkrlayout6;
}
#endif
