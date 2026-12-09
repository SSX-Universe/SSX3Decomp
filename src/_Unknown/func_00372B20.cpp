#include "common.h"

INCLUDE_ASM("_Unknown/func_00372B20", TexRefCompare__6TexRefPCvT1);
#ifdef SKIP_ASM
// A descriptive name (no source has it): the qsort comparator of the texture references, by their first word.
struct TexRef {
    int Unknown0;
    static int TexRefCompare(const void* a, const void* b);
};

int TexRef::TexRefCompare(const void* a, const void* b)
{
    return static_cast<const TexRef*>(a)->Unknown0 - static_cast<const TexRef*>(b)->Unknown0;
}
#endif
