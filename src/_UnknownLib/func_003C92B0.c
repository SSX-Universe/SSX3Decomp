#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C92B0", MIXI_initunpackxa);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x18];
    void (*Unknown018[6])();
    char Unknown030[0x30];
    int Unknown060[6];
} tUnknown00515B40;

extern tUnknown00515B40 sndmix;
void SFILTER_unpackxafinit();
void SFILTER_unpackxalfinit();
void SFILTER_unpackxapfinit();

void MIXI_initunpackxa()
{
    sndmix.Unknown018[3] = SFILTER_unpackxafinit;
    sndmix.Unknown060[3] = 0x2C;
    sndmix.Unknown060[4] = 0x54;
    sndmix.Unknown018[4] = SFILTER_unpackxalfinit;
    sndmix.Unknown018[5] = SFILTER_unpackxapfinit;
    sndmix.Unknown060[5] = 0x3C;
}
#endif
