#include "common.h"
#include "movie/movieplayer.h"

extern char D_004953E8[]; // the empty allocation name
extern "C" void* func_003B0948(void* memory);

INCLUDE_ASM("_UnknownLib/func_003B11A0", func_003B11A0);
#ifdef SKIP_ASM
// Allocates 0x80 bytes through the movie library's memory hooks and constructs an object in them (func_003B0948).
extern "C" void* func_003B11A0(void)
{
    return func_003B0948(RCMP::rcmp_sys.Alloc(D_004953E8, 0x80, 0, 0, RCMP::rcmp_sys.Unknown8));
}
#endif
