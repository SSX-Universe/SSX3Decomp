#include "common.h"
#include "movie/movieplayer.h"

// The Sony codec library allocation operators (only the ones defined are declared).
class PS2_SONY_CODEC_INTERNAL {
public:
    void* operator new[](unsigned int size);
};

extern char D_004953E8[]; // the allocation name

INCLUDE_ASM("_UnknownLib/PS2_SONY_CODEC_INTERNAL___vn_0042E180", __vn__23PS2_SONY_CODEC_INTERNALUi);
#ifdef SKIP_ASM
// Allocates through the movie library's memory hooks, with the library's default name and the usual flags.
void* PS2_SONY_CODEC_INTERNAL::operator new[](unsigned int size)
{
    return RCMP::rcmp_sys.Alloc(D_004953E8, size, 0, 0, RCMP::rcmp_sys.Unknown8);
}
#endif
