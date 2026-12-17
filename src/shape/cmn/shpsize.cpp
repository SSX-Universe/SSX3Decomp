#include "common.h"
#include "shape.h"
#include "refpack.h"
#include <string.h>

INCLUDE_ASM("shape/cmn/shpsize", SHAPE_size__FiiiUib);
#ifdef SKIP_ASM
// The size in bytes of an image of a shape type, with its 0x10-byte header; 0 for an empty image. A swizzled
// 32-bit image (types 0x20 and 0x21) is padded across whole 32-pixel rows; otherwise each of the levels + 1 mip
// levels is padded to whole bytes and starts on a 16-byte boundary (types 0x60-0x62 are in 4x4 blocks).
int SHAPE_size(int shptype, int width, int height, unsigned int mipmaps, bool swizzled)
{
    int size;
    SHAPE shape;
    int bits;

    size = 0;
    *reinterpret_cast<unsigned char*>(&shape) = shptype;
    bits = SHAPE_depth(&shape);
    if (bits == 0xF) {
        bits = 16;
    }
    if (static_cast<unsigned int>(shptype - 0x20) < 2 && swizzled) {
        int column = width & 0x1F;
        if (static_cast<unsigned int>(column - 0x10) < 8) {
            width = (width & -32) + 0x18;
        } else if (static_cast<unsigned int>(column - 8) < 8) {
            width += 8;
        }
        size = (width * bits) / 8;
    } else {
        unsigned int level;
        for (level = 0; level <= mipmaps; level++) {
            int w = width >> level;
            int h = height >> level;
            if (w <= 0) {
                w = 1;
            }
            if (h <= 0) {
                h = 1;
            }
            if (static_cast<unsigned int>(shptype - 0x60) < 3) {
                w = (w + 3) & -4;
                h = (h + 3) & -4;
            }
            if (size != 0) {
                size = (size + 0xF) & -16;
            }
            size += ((w * bits + 7) / 8) * h;
        }
    }
    return size != 0 ? size + 0x10 : 0;
}
#endif

INCLUDE_ASM("shape/cmn/shpsize", SHAPE_size);
#ifdef SKIP_ASM
// The size in bytes of one block of a shape chain: an image (type byte below 0x69 or a packed image with bit 0x80
// set) or one of the attached blocks (0x69 name, 0x6F and 0x7C data, 0x70 long name).
int SHAPE_size(const SHAPE* shape)
{
    int size = 0;
    switch (static_cast<unsigned int>(*reinterpret_cast<const unsigned char*>(shape))) {
    case 0x70:
        return strlen(reinterpret_cast<const char*>(shape) + 4) + 5;
    case 0x6F:
        return reinterpret_cast<const int*>(shape)[1] + 8;
    case 0x7C:
        return reinterpret_cast<const int*>(shape)[1] * 8 + 8;
    case 0x69: {
        const unsigned short* half = reinterpret_cast<const unsigned short*>(shape);
        if ((half[3] & 0x10) != 0) {
            int length = half[2];
            if (length == 0) {
                length = 0xF0;
            }
            return length + 0x10;
        }
        return 0x10;
    }
    default:
        if (*reinterpret_cast<const unsigned char*>(shape) & 0x80) {
            int unpacked = 0;
            const void* data;
            if (shape->Unknown0C & 0x1000) {
                data = reinterpret_cast<const char*>(shape) + *reinterpret_cast<const int*>(shape + 1);
            } else {
                data = shape + 1;
            }
            if (sizerefpack(data, &unpacked) != 0) {
                size = unpacked + 0x10;
            }
        } else {
            size = SHAPE_size(*reinterpret_cast<const unsigned char*>(shape), shape->width, shape->height,
                              shape->Unknown0C >> 28, (static_cast<int>(shape->Unknown0C) >> 13) & 1);
        }
        return size;
    }
}
#endif

INCLUDE_ASM("shape/cmn/shpsize", func_003B3CCC);
#ifdef SKIP_ASM
// Never called: an out-of-line copy of INLINESHAPE_count (see docs/unnamed_symbols.md). Hand-written in the original:
// the load comes before the jr and the delay slot is left as a nop, where GCC puts the load in the delay slot. It is
// defined here as top-level assembly like SHAPE_pointer (shpsubs.cpp); the C declaration is in shape.h.
__asm__(".text\n"
        ".align 2\n"
        ".globl func_003B3CCC\n"
        ".ent func_003B3CCC\n"
        "func_003B3CCC:\n"
        ".set push\n"
        ".set noreorder\n"
        "lw $2, 0x8($4)\n"
        "jr $31\n"
        "nop\n"
        ".set pop\n"
        ".end func_003B3CCC\n");
#endif
