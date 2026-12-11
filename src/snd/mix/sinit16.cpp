#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/mix/sinit16", MIXI_initunpack16);
#ifdef SKIP_ASM
void MIXI_initunpack16(void)
{
    sndmix.filterunpackinit[0][0] = SFILTER_unpackfinit;
    sndmix.filterunpacksize[0][0] = 0x2C;
    sndmix.filterunpackinit[0][1] = SFILTER_unpacklfinit;
    sndmix.filterunpacksize[0][1] = 0x30;
    sndmix.filterunpackinit[0][2] = SFILTER_unpackpfinit;
    sndmix.filterunpacksize[0][2] = 0x34;
}
#endif
