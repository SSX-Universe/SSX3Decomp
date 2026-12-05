#include "common.h"

// The Sony codec library allocation operators (only the one defined here is declared).
class PS2_SONY_CODEC_INTERNAL {
public:
    void* operator new[](unsigned int size, void* place);
};

INCLUDE_ASM("_UnknownLib/PS2_SONY_CODEC_INTERNAL___vn", __vn__23PS2_SONY_CODEC_INTERNALUiPv);
#ifdef SKIP_ASM
// Placement new[]: returns place.
void* PS2_SONY_CODEC_INTERNAL::operator new[](unsigned int size, void* place)
{
    return place;
}
#endif
