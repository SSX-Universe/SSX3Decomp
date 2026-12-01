#include "common.h"
#include "shape.h"

INCLUDE_ASM("shape/cmn/shpgetoffset", func_003B3E40);
INCLUDE_ASM("shape/cmn/shpgetoffset", func_003B4010);
INCLUDE_ASM("shape/cmn/shpgetoffset", func_003B4218);
#ifdef SKIP_ASM
int func_003B4218(int x, int y, int width, int unused, int format)
{
    int offset = 0;
    switch (format) {
    case 4:
        offset = func_003B42B0(x, y, width);
        break;
    case 8:
        offset = func_003B4338(x, y, width);
        break;
    case 0xF:
        offset = func_003B43C0(x, y, width);
        break;
    case 0x10:
        offset = func_003B43C0(x, y, width);
        break;
    case 0x20:
        offset = func_003B4448(x, y, width);
        break;
    }
    return offset;
}
#endif
INCLUDE_ASM("shape/cmn/shpgetoffset", func_003B42B0);
INCLUDE_ASM("shape/cmn/shpgetoffset", func_003B4338);
INCLUDE_ASM("shape/cmn/shpgetoffset", func_003B43C0);
INCLUDE_ASM("shape/cmn/shpgetoffset", func_003B4448);
#ifdef SKIP_ASM
int func_003B4448(int x, int y, int width)
{
    return (y * width + x) * 32;
}
#endif
