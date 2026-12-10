#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9268", func_003C9268);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x18];
    void (*Unknown018[6])();
    char Unknown030[0x30];
    int Unknown060[6];
} tUnknown00515B40;

extern tUnknown00515B40 sndmix;
void func_003C9AC8();
void func_003C9BC8();
void func_003C9D28();

void func_003C9268()
{
    sndmix.Unknown018[0] = func_003C9AC8;
    sndmix.Unknown060[0] = 0x2C;
    sndmix.Unknown018[1] = func_003C9BC8;
    sndmix.Unknown060[1] = 0x30;
    sndmix.Unknown018[2] = func_003C9D28;
    sndmix.Unknown060[2] = 0x34;
}
#endif
