#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/func_002AF4B0", pathxSND_getfxlevel);
#ifdef SKIP_ASM
// The word at +0x10 of the gMusicStreamSlots entry, or -8 for an empty slot.
extern "C" int pathxSND_getfxlevel(int index)
{
    int* entry = gMusicStreamSlots[index];
    if (entry != 0)
        return entry[4];
    return -8;
}
#endif
