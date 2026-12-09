#include "common.h"
#include "movie/movieplayer.h"

extern char D_004953E8[]; // the empty allocation name

// The Sony codec library allocation operators (only the one defined here is declared).
class PS2_SONY_CODEC_INTERNAL {
public:
    void* operator new(unsigned int size);
};

INCLUDE_ASM("_UnknownLib/PS2_SONY_CODEC_INTERNAL___nw_0042E1C0", __nw__23PS2_SONY_CODEC_INTERNALUi);
#ifdef SKIP_ASM
// Allocates through the movie library's memory hooks, like RCMP::PspAvPlayer::operator new.
void* PS2_SONY_CODEC_INTERNAL::operator new(unsigned int size)
{
    return RCMP::rcmp_sys.Alloc(D_004953E8, size, 0, 0, RCMP::rcmp_sys.Unknown8);
}
#endif
