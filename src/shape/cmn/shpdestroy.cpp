#include "common.h"
#include "shape.h"

INCLUDE_ASM("shape/cmn/shpdestroy", SHAPE_destroy);
#ifdef SKIP_ASM
void SHAPE_destroy(SHAPE* shape)
{
    *reinterpret_cast<unsigned char*>(shape) = 0;
    D_0044C458[0](shape);
}
#endif
