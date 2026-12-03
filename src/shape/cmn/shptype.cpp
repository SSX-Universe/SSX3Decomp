#include "common.h"
#include "shape.h"

INCLUDE_ASM("shape/cmn/shptype", SHAPE_type);
#ifdef SKIP_ASM
// The shape type for a pixel format: 4 and 8 bits (palettised, 1 and 2), 15 and 16 bits (3), 32 bits (5); the
// formats 0x22B (555), 0x613 (1555) and 0x22B8 (8888) are the same types. 0 for a format it cannot handle.
int SHAPE_type(int format)
{
    int type = 0;
    switch (format) {
    case 4:
        type = 1;
        break;
    case 8:
        type = 2;
        break;
    case 0xF:
    case 0x10:
    case 0x22B:
    case 0x613:
        type = 3;
        break;
    case 0x20:
    case 0x22B8:
        type = 5;
        break;
    }
    return type;
}
#endif
