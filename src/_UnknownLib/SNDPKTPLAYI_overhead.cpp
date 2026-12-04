#include "common.h"

INCLUDE_ASM("_UnknownLib/SNDPKTPLAYI_overhead", SNDPKTPLAYI_overhead__Fi);
#ifdef SKIP_ASM
// Bytes a packet player needs for channels channels: 0x9C of header plus 0x20 per channel.
int SNDPKTPLAYI_overhead(int channels)
{
    return channels * 0x20 + 0x9C;
}
#endif
