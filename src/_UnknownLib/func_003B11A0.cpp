#include "common.h"
#include "movie/movieplayer.h"

extern char D_004953E8[]; // the empty allocation name

// Only what this allocation needs of the codec (its constructor is in _UnknownLib/func_003B0948).
class PS2_SONY_CODEC_INTERNAL {
public:
    PS2_SONY_CODEC_INTERNAL();
    void* operator new(unsigned int size, void* place) { return place; }
};

namespace RCMP {
void* PS2_SONY_CODEC_create(void);
}

INCLUDE_ASM("_UnknownLib/func_003B11A0", PS2_SONY_CODEC_create__4RCMPv);
#ifdef SKIP_ASM
// Allocates 0x80 bytes through the movie library's memory hooks and constructs the codec in them (the name follows
// the library's other codec factories, e.g. MAD_CODEC_create and VP6_CODEC_create in the MoH/NASCAR symbols).
void* RCMP::PS2_SONY_CODEC_create(void)
{
    return new (RCMP::rcmp_sys.Alloc(D_004953E8, 0x80, 0, 0, RCMP::rcmp_sys.Unknown8)) PS2_SONY_CODEC_INTERNAL;
}
#endif
