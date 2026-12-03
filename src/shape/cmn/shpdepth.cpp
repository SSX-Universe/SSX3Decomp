#include "common.h"
#include "shape.h"

// The bit depth of each shape pixel type (see docs/unnamed_symbols.md).
extern const unsigned char D_0044C3D0[128];

INCLUDE_ASM("shape/cmn/shpdepth", SHAPE_depth);
INCLUDE_ASM("shape/cmn/shpdepth", SHAPE_depth__Fi);
#ifdef SKIP_ASM
// The bit depth of a shape pixel type (the low 7 bits of the type byte).
int SHAPE_depth(int type)
{
    return D_0044C3D0[type & 0x7F];
}
#endif
