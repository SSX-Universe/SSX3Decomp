#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/func_002AF480", pathxSND_getdrylevel);
#ifdef SKIP_ASM
// The word at +0x14 of the gMusicStreamSlots entry, or -8 for an empty slot.
extern "C" int pathxSND_getdrylevel(int index)
{
    int* entry = gMusicStreamSlots[index];
    if (entry != 0)
        return entry[5];
    return -8;
}
#endif
