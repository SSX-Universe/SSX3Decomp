#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/func_002ADFB0", getMusicStreamSlot__Fi);
#ifdef SKIP_ASM
int* getMusicStreamSlot(int index)
{
    return gMusicStreamSlots[index];
}
#endif
