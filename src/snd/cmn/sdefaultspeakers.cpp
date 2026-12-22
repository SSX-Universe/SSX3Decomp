// descriptive file name: no PSP, FIFA 2005, NASCAR 2005, GoldenEye or MoH object holds this function. It sits
// between sgettag and the mixer. C++ like the other SNDI_ functions (NASCAR and FIFA mangle them).
#include "common.h"
#include "snd.h"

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

// Restores the default speaker layouts (descriptive name): copies
// the seven default tables (five of six speakers, two of four) into the layouts the panner uses.
void SNDI_defaultspeakers()
{
    sndgs.speakers.defaults.a = sndspkrlayout0;
    sndgs.speakers.defaults.b = sndspkrlayout1;
    sndgs.speakers.defaults.c = sndspkrlayout2;
    sndgs.speakers.defaults.d = sndspkrlayout3;
    sndgs.speakers.defaults.e = sndspkrlayout4;
    sndgs.speakers.defaults.f = sndspkrlayout5;
    sndgs.speakers.defaults.g = sndspkrlayout6;
}
#endif
