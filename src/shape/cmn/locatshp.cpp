#include "common.h"
#include "shape.h"

INCLUDE_ASM("shape/cmn/locatshp", SHAPE_locatez);
INCLUDE_ASM("shape/cmn/locatshp", SHAPE_locate);
#ifdef SKIP_ASM
SHAPE* SHAPE_locate(void* file, const char* name)
{
    return SHAPE_locatez(file, name);
}
#endif
