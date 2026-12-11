#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B84E0", SNDI_fxpairlevel);
#ifdef SKIP_ASM
typedef struct {
    float Unknown00;
    float Unknown04;
} tUnknownPair;

typedef struct {
    tUnknownPair Pair;
    char Unknown08[0xC];
} tUnknown0050AB14; // 0x14 bytes

extern tUnknown0050AB14 D_0050AB14[];

void SNDDRV_setfxpair(int index, int flags);

// Sets the index'th entry's pair of levels from values when the 8 bit of the flags is set, and applies them.
int SNDI_fxpairlevel(int index, int flags, int unused, tUnknownPair* values)
{
    if (flags & 0x8) {
        D_0050AB14[index].Pair = *values;
    }
    SNDDRV_setfxpair(index, flags);
    return 0;
}
#endif
