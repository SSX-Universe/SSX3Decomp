#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9268", MIXI_initunpack16);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x18];
    void (*Unknown018[6])();
    char Unknown030[0x30];
    int Unknown060[6];
} tUnknown00515B40;

extern tUnknown00515B40 sndmix;
void SFILTER_unpackfinit();
void SFILTER_unpacklfinit();
void SFILTER_unpackpfinit();

void MIXI_initunpack16()
{
    sndmix.Unknown018[0] = SFILTER_unpackfinit;
    sndmix.Unknown060[0] = 0x2C;
    sndmix.Unknown018[1] = SFILTER_unpacklfinit;
    sndmix.Unknown060[1] = 0x30;
    sndmix.Unknown018[2] = SFILTER_unpackpfinit;
    sndmix.Unknown060[2] = 0x34;
}
#endif
