#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C92F8", func_003C92F8);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x18];
    void (*Unknown018[12])();
    char Unknown048[0x18];
    int Unknown060[12];
} tUnknown00515B40;

extern tUnknown00515B40 sndmix;
void func_003C9420();
void func_003C9618();
void func_003C9960();

void func_003C92F8()
{
    sndmix.Unknown018[6] = func_003C9420;
    sndmix.Unknown060[6] = 0x2C;
    sndmix.Unknown018[8] = func_003C9960;
    sndmix.Unknown060[8] = 0x3C;
    sndmix.Unknown018[7] = func_003C9618;
    sndmix.Unknown060[7] = 0x30;
    sndmix.Unknown018[9] = func_003C9420;
    sndmix.Unknown060[9] = 0x2C;
    sndmix.Unknown018[11] = func_003C9960;
    sndmix.Unknown060[11] = 0x3C;
    sndmix.Unknown018[10] = func_003C9618;
    sndmix.Unknown060[10] = 0x30;
}
#endif
