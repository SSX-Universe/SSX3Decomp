#include "common.h"

INCLUDE_ASM("_Unknown/func_002B1A70", func_002B1A70__Fv);
#ifdef SKIP_ASM
#include "sound/musicsys.h"

// Purges music stream 2.
void func_002B1A70()
{
    gMusicSys->STREAM_Purge(2);
}
#endif
