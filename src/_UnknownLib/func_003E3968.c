#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E3968", fi_cmp);
#ifdef SKIP_ASM
extern int D_0051ED80[];

// Compares two unsigned words, counting the equal pairs in D_0051ED80.
int fi_cmp(const unsigned int* a, const unsigned int* b)
{
    long difference = (long)*a - (long)*b;
    if (difference < 0) {
        return -1;
    }
    if (difference > 0) {
        return 1;
    }
    D_0051ED80[0]++;
    return 0;
}
#endif
