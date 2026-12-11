#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/func_002ADFB0", getMusicStreamSlot__Fi);
#ifdef SKIP_ASM
int* getMusicStreamSlot(int index)
{
    return D_004D3E98[index];
}
#endif
