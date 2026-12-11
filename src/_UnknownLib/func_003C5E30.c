#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5E30", SNDSYS_setheap);
#ifdef SKIP_ASM
extern int sndheap[];
extern int sndheapsize[];

int SNDSYS_setheap(int busy, int value1, int value2)
{
    if (busy == 0) {
        sndheap[0] = value1;
        sndheapsize[0] = value2;
        return 0;
    }
    return -5;
}
#endif
