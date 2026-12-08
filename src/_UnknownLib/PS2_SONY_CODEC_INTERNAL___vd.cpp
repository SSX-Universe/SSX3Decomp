#include "common.h"
#include "movie/movieplayer.h"

// The Sony codec library allocation operators (only the one defined here is declared).
class PS2_SONY_CODEC_INTERNAL {
public:
    void operator delete[](void* ptr);
};

INCLUDE_ASM("_UnknownLib/PS2_SONY_CODEC_INTERNAL___vd", __vd__23PS2_SONY_CODEC_INTERNALPv);
#ifdef SKIP_ASM
// Frees through the movie library's memory hooks.
void PS2_SONY_CODEC_INTERNAL::operator delete[](void* ptr)
{
    RCMP::rcmp_sys.Free(ptr);
}
#endif
