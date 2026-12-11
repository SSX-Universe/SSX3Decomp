#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C7480", SNDI_defaultspeakers);
#ifdef SKIP_ASM
// A speaker layout: one word per speaker, a 16-bit angle and a 16-bit gain of 0x7FFF.
struct SNDSPEAKERLAYOUT6 {
    int Unknown[6];
};
struct tUnknownLayout4 {
    int Unknown[4];
};

// The layouts func_003C38E0 pans with (+0x238 of sndgs).
struct SNDSPEAKERLAYOUTS {
    struct SNDSPEAKERLAYOUT6 a, b, c, d, e;
    struct tUnknownLayout4 f;
    int Unknown[2];
    struct tUnknownLayout4 g;
};

extern struct SNDSPEAKERLAYOUTS D_0050AB20;
extern struct SNDSPEAKERLAYOUT6 sndspkrlayout0;
extern struct SNDSPEAKERLAYOUT6 sndspkrlayout1;
extern struct SNDSPEAKERLAYOUT6 sndspkrlayout2;
extern struct SNDSPEAKERLAYOUT6 sndspkrlayout3;
extern struct SNDSPEAKERLAYOUT6 sndspkrlayout4;
extern struct tUnknownLayout4 sndspkrlayout5;
extern struct tUnknownLayout4 sndspkrlayout6;

// Restores the default speaker layouts (SNDI_setDefaultSpeakerLayouts in DevvyDont's decomp; name kept func_): copies
// the seven default tables (five of six speakers, two of four) into the layouts the panner uses.
void SNDI_defaultspeakers(void)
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
