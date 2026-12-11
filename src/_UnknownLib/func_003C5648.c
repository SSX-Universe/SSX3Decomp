#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5648", SNDSYS_getoutputmode);
#ifdef SKIP_ASM
extern int sndoutputmode[];

int SNDSYS_getoutputmode(int* out) {
    *out = sndoutputmode[0];
    return 0;
}
#endif
