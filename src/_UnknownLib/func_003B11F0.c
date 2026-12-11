#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B11F0", IsVideoChunkTag);
#ifdef SKIP_ASM
extern int D_00495448[];

int IsVideoChunkTag(int value)
{
    unsigned int i;
    for (i = 0; i < 2; i++) {
        if (D_00495448[i] == value) {
            return 1;
        }
    }
    return 0;
}
#endif
