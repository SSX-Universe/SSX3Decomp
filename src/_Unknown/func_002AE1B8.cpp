#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/func_002AE1B8", findFreeMusicStreamSlot__Fv);
#ifdef SKIP_ASM
// The index of the first empty slot of gMusicStreamSlots (24 slots), or -1 when all are used.
int findFreeMusicStreamSlot(void)
{
    for (int i = 0; i < 24; i++) {
        if (gMusicStreamSlots[i] == 0)
            return i;
    }
    return -1;
}
#endif
