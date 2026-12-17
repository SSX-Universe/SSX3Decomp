#include "common.h"
#include "shape.h"

// The bit depth of each shape pixel type (see docs/unnamed_symbols.md).
unsigned char shapetypetobpp[128] = {
    0, 4, 8, 15, 24, 32, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    4, 8, 8, 16, 16, 15, 32, 0, 4, 8, 16, 0, 12, 0, 4, 0,
    15, 32, 24, 0, 24, 0, 0, 0, 0, 16, 32, 0, 32, 15, 32, 0,
    16, 16, 15, 32, 0, 0, 0, 0, 32, 15, 0, 0, 0, 0, 0, 0,
    4, 8, 15, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 4, 8, 15, 16, 16, 24, 32, 0,
    4, 8, 8, 0, 8, 16, 24, 16, 16, 0, 32, 0, 12, 16, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 16, 4, 4, 8, 0, 32, 15, 24
};

INCLUDE_ASM("shape/cmn/shpdepth", SHAPE_depth);
#ifdef SKIP_ASM
// The bit depth of a shape, from its type byte (the low 7 bits; bit 0x80 marks a packed shape).
int SHAPE_depth(const SHAPE* shape)
{
    return shapetypetobpp[*reinterpret_cast<const unsigned char*>(shape) & 0x7F];
}
#endif
INCLUDE_ASM("shape/cmn/shpdepth", SHAPE_depth__Fi);
#ifdef SKIP_ASM
// The bit depth of a shape pixel type (the low 7 bits of the type byte).
int SHAPE_depth(int shptype)
{
    return shapetypetobpp[shptype & 0x7F];
}
#endif
