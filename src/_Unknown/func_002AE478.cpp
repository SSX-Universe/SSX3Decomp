#include "common.h"
#include "snd.h"

INCLUDE_ASM("_Unknown/func_002AE478", PATHI_memsize__Fii);
#ifdef SKIP_ASM
// Unnamed: the memory a pathx sound player slot needs, 0x70 plus 12 per request, plus SNDSTRM_overhead when there are
// priorities/streams, rounded up to the next multiple of 16 (an aligned size grows by 16).
int PATHI_memsize(int requests, int priority)
{
    int size = requests * 0xC + 0x70;
    if (priority > 0) {
        size += SNDSTRM_overhead(requests, priority);
    }
    return size + (0x10 - (size & 0xF));
}
#endif
