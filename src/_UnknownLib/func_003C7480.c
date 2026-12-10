#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C7480", func_003C7480);
#ifdef SKIP_ASM
// A speaker layout: one word per speaker, a 16-bit angle and a 16-bit gain of 0x7FFF.
struct tUnknownLayout6 {
    int Unknown[6];
};
struct tUnknownLayout4 {
    int Unknown[4];
};

// The layouts func_003C38E0 pans with (+0x238 of sndgs).
struct tUnknownLayouts {
    struct tUnknownLayout6 a, b, c, d, e;
    struct tUnknownLayout4 f;
    int Unknown[2];
    struct tUnknownLayout4 g;
};

extern struct tUnknownLayouts D_0050AB20;
extern struct tUnknownLayout6 D_0044E1C8;
extern struct tUnknownLayout6 D_0044E1E0;
extern struct tUnknownLayout6 D_0044E1F8;
extern struct tUnknownLayout6 D_0044E210;
extern struct tUnknownLayout6 D_0044E228;
extern struct tUnknownLayout4 D_0044E240;
extern struct tUnknownLayout4 D_0044E250;

// Restores the default speaker layouts (SNDI_setDefaultSpeakerLayouts in DevvyDont's decomp; name kept func_): copies
// the seven default tables (five of six speakers, two of four) into the layouts the panner uses.
void func_003C7480(void)
{
    D_0050AB20.a = D_0044E1C8;
    D_0050AB20.b = D_0044E1E0;
    D_0050AB20.c = D_0044E1F8;
    D_0050AB20.d = D_0044E210;
    D_0050AB20.e = D_0044E228;
    D_0050AB20.f = D_0044E240;
    D_0050AB20.g = D_0044E250;
}
#endif
