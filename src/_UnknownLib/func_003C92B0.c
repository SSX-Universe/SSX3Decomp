#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C92B0", func_003C92B0);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x18];
    void (*Unknown018[6])();
    char Unknown030[0x30];
    int Unknown060[6];
} tUnknown00515B40;

extern tUnknown00515B40 sndmix;
void func_003CA028();
void func_003CA388();
void func_003CA610();

void func_003C92B0()
{
    sndmix.Unknown018[3] = func_003CA028;
    sndmix.Unknown060[3] = 0x2C;
    sndmix.Unknown060[4] = 0x54;
    sndmix.Unknown018[4] = func_003CA388;
    sndmix.Unknown018[5] = func_003CA610;
    sndmix.Unknown060[5] = 0x3C;
}
#endif
