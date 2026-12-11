#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5E58", SNDSYS_getheap);
#ifdef SKIP_ASM
int SNDSYS_isinitialized(void);

extern int sndheap[];
extern int sndheapsize[];

int SNDSYS_getheap(int kind, int* first, int* second)
{
    *first = 0;
    *second = 0;
    if (kind == 0) {
        if (!SNDSYS_isinitialized()) {
            return -4;
        }
        *first = sndheap[0];
        *second = sndheapsize[0];
    } else {
        return -5;
    }
    return 0;
}
#endif
