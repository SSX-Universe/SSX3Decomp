#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C92F8", MIXI_initunpackmt);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x18];
    void (*Unknown018[12])();
    char Unknown048[0x18];
    int Unknown060[12];
} tUnknown00515B40;

extern tUnknown00515B40 sndmix;
void SFILTER_unpackmtfinit();
void SFILTER_unpackmtlfinit();
void SFILTER_unpackmtpfinit();

void MIXI_initunpackmt()
{
    sndmix.Unknown018[6] = SFILTER_unpackmtfinit;
    sndmix.Unknown060[6] = 0x2C;
    sndmix.Unknown018[8] = SFILTER_unpackmtpfinit;
    sndmix.Unknown060[8] = 0x3C;
    sndmix.Unknown018[7] = SFILTER_unpackmtlfinit;
    sndmix.Unknown060[7] = 0x30;
    sndmix.Unknown018[9] = SFILTER_unpackmtfinit;
    sndmix.Unknown060[9] = 0x2C;
    sndmix.Unknown018[11] = SFILTER_unpackmtpfinit;
    sndmix.Unknown060[11] = 0x3C;
    sndmix.Unknown018[10] = SFILTER_unpackmtlfinit;
    sndmix.Unknown060[10] = 0x30;
}
#endif
