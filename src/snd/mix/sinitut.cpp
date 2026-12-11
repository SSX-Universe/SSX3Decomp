#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/mix/sinitut", MIXI_initunpackmt);
#ifdef SKIP_ASM
void MIXI_initunpackmt(void)
{
    sndmix.filterunpackinit[2][0] = SFILTER_unpackmtfinit;
    sndmix.filterunpacksize[2][0] = 0x2C;
    sndmix.filterunpackinit[2][2] = SFILTER_unpackmtpfinit;
    sndmix.filterunpacksize[2][2] = 0x3C;
    sndmix.filterunpackinit[2][1] = SFILTER_unpackmtlfinit;
    sndmix.filterunpacksize[2][1] = 0x30;
    sndmix.filterunpackinit[3][0] = SFILTER_unpackmtfinit;
    sndmix.filterunpacksize[3][0] = 0x2C;
    sndmix.filterunpackinit[3][2] = SFILTER_unpackmtpfinit;
    sndmix.filterunpacksize[3][2] = 0x3C;
    sndmix.filterunpackinit[3][1] = SFILTER_unpackmtlfinit;
    sndmix.filterunpacksize[3][1] = 0x30;
}
#endif
