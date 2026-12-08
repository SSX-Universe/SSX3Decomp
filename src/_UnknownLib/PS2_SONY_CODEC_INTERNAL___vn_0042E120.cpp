#include "common.h"
#include "movie/movieplayer.h"

// The Sony codec library allocation operators (only the one defined here is declared).
class PS2_SONY_CODEC_INTERNAL {
public:
    void* operator new[](unsigned int size, const char* name, int align, int offset, int flags);
};

INCLUDE_ASM("_UnknownLib/PS2_SONY_CODEC_INTERNAL___vn_0042E120", __vn__23PS2_SONY_CODEC_INTERNALUiPCciii);
#ifdef SKIP_ASM
// Allocates through the movie library's memory hooks.
void* PS2_SONY_CODEC_INTERNAL::operator new[](unsigned int size, const char* name, int align, int offset, int flags)
{
    return RCMP::rcmp_sys.Alloc(name, size, align, offset, flags);
}
#endif
