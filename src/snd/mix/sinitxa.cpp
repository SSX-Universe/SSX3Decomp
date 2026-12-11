#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/mix/sinitxa", MIXI_initunpackxa);
#ifdef SKIP_ASM
void MIXI_initunpackxa(void)
{
    sndmix.filterunpackinit[1][0] = SFILTER_unpackxafinit;
    sndmix.filterunpacksize[1][0] = 0x2C;
    sndmix.filterunpacksize[1][1] = 0x54;
    sndmix.filterunpackinit[1][1] = SFILTER_unpackxalfinit;
    sndmix.filterunpackinit[1][2] = SFILTER_unpackxapfinit;
    sndmix.filterunpacksize[1][2] = 0x3C;
}
#endif
