#include "common.h"
#include "shape.h"

INCLUDE_ASM("shape/cmn/shpisclut", SHAPE_isclut__Fi);
#ifdef SKIP_ASM
// Whether a shape pixel type is palettized (has a CLUT). SHAPE_clonesize and SHAPE_cloneat pass the type byte.
int SHAPE_isclut(int type)
{
    int result = 0;
    switch (type) {
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x24:
    case 0x29:
    case 0x2A:
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x30:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x38:
        result = 1;
        break;
    }
    return result;
}
#endif

INCLUDE_RODATA("shape/cmn/shpisclut", D_00495828);

