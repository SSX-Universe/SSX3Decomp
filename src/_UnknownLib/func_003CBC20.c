#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CBC20", SNDI_channelmap);
#ifdef SKIP_ASM
extern unsigned char sndchannelmap[][6][6];

// A table lookup with 1-based indices.
int SNDI_channelmap(int first, int second, int third)
{
    return sndchannelmap[first - 1][second - 1][third - 1];
}
#endif
