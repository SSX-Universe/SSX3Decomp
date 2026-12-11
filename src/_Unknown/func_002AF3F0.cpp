#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("_Unknown/func_002AF3F0", func_002AF3F0);
#ifdef SKIP_ASM
// The first word of the gMusicStreamSlots entry when its byte at +0x64 is clear, else -1 (func_002AF3B8 is the opposite test).
extern "C" int func_002AF3F0(int index)
{
    int* entry = gMusicStreamSlots[index];
    if (entry != 0 && reinterpret_cast<char*>(entry)[0x64] == 0)
        return *entry;
    return -1;
}
#endif
