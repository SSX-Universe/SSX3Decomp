#include "common.h"
#include "movie/movieplayer.h"

extern char D_004953E8[]; // the empty allocation name

// Only what this allocation needs of the codec (its constructor is in _UnknownLib/func_003B0948).
class PS2_SONY_CODEC_INTERNAL {
public:
    PS2_SONY_CODEC_INTERNAL();
    void* operator new(unsigned int size, void* place) { return place; }
};

INCLUDE_ASM("_UnknownLib/func_003B11A0", func_003B11A0__Fv);
#ifdef SKIP_ASM
// Allocates 0x80 bytes through the movie library's memory hooks and constructs the codec in them.
void* func_003B11A0(void)
{
    return new (RCMP::rcmp_sys.Alloc(D_004953E8, 0x80, 0, 0, RCMP::rcmp_sys.Unknown8)) PS2_SONY_CODEC_INTERNAL;
}
#endif
