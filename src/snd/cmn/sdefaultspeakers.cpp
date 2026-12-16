// descriptive file name: no PSP, FIFA 2005, NASCAR 2005, GoldenEye or MoH object holds this function. It sits
// between sgettag and the mixer. C++ like the other SNDI_ functions (NASCAR and FIFA mangle them).
#include "common.h"
#include "snd.h"

// A speaker layout: one word per speaker, a 16-bit angle and a 16-bit gain of 0x7FFF.
struct SNDSPEAKERLAYOUT6 {
    int Unknown[6];
};
struct tLayout4 {
    int Unknown[4];
};

// The default layouts: five of six speakers, two of four.
SNDSPEAKERLAYOUT6 sndspkrlayout0 = { { 0x7FFF0000, 0x7FFF0000, 0x7FFF0000, 0x7FFF0000, 0x7FFF0000, 0x7FFF0000 } };
SNDSPEAKERLAYOUT6 sndspkrlayout1 = { { 0x7FFF0000, 0x7FFF0000, 0x7FFF0000, 0x7FFF0000, 0x7FFF0000, 0x00000000 } };
SNDSPEAKERLAYOUT6 sndspkrlayout2 = { { 0x7FFF0000, 0x7FFF0000, 0x7FFF0000, 0x7FFF0000, 0x7FFF0000, 0x00000000 } };
SNDSPEAKERLAYOUT6 sndspkrlayout3 = { { 0x7FFFE000, 0x7FFF0000, 0x7FFF2000, 0x7FFF2000, 0x7FFFE000, 0x00000000 } };
SNDSPEAKERLAYOUT6 sndspkrlayout4 = { { 0x7FFF2000, 0x7FFF0000, 0x7FFFE000, 0x7FFF6000, 0x7FFFA000, 0x00000000 } };
tLayout4 sndspkrlayout5 = { { 0x7FFFE000, 0x7FFF2000, 0x7FFF2000, 0x7FFFE000 } };
tLayout4 sndspkrlayout6 = { { 0x7FFF2000, 0x7FFFE000, 0x7FFF6000, 0x7FFFA000 } };

INCLUDE_ASM("snd/cmn/sdefaultspeakers", SNDI_defaultspeakers__Fv);
#ifdef SKIP_ASM

// The layouts SNDPLATFORM_set3dpos pans with (+0x238 of sndgs).
struct SNDSPEAKERLAYOUTS {
    SNDSPEAKERLAYOUT6 a, b, c, d, e;
    tLayout4 f;
    int Unknown[2];
    tLayout4 g;
};

extern SNDSPEAKERLAYOUTS D_0050AB20; // sndgs.Unknown238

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
