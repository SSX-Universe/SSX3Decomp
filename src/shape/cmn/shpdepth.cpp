#include "common.h"
#include "shape.h"

// The bit depth of each shape pixel type (see docs/unnamed_symbols.md).
extern const unsigned char shapetypetobpp[128];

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
int SHAPE_depth(int type)
{
    return shapetypetobpp[type & 0x7F];
}
#endif
