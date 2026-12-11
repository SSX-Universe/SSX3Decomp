#include "common.h"
#include "shape.h"

INCLUDE_ASM("shape/cmn/shpgetoffset", SHAPE_getpixeloffset);
#ifdef SKIP_ASM
int SHAPE_getpixeloffset(const SHAPE* shape, int x, int y, int level)
{
    int px = x;
    int py = y;
    int width = shape->width;
    int height = shape->height;
    int depth = SHAPE_depth(shape);
    int type = *reinterpret_cast<const unsigned char*>(shape);
    int bpp = depth == 0xF ? 0x10 : depth;
    bpp = static_cast<unsigned char>(type) == 0x60 ? 0x40 : bpp;
    int levelOffset = 0;
    int i;
    if (static_cast<unsigned char>(type) == 0x60) {
        width = (width + 3) >> 2;
        height = (height + 3) >> 2;
    }
    for (i = 0; i < level; i++) {
        levelOffset = (levelOffset + 0xF) & ~0xF;
        levelOffset += width * height * bpp;
        if (width > 1) {
            width >>= 1;
        }
        if (height > 1) {
            height >>= 1;
        }
    }
    if (static_cast<unsigned char>(type) == 0x60) {
        px = x / 4;
        py = y / 4;
    }
    int offset;
    if (type - 0x20u < 2) {
        if (shape->Unknown0C & 0x2000) {
            if ((px & 0x1F) - 8u < 0x10) {
                px ^= 0x18;
            }
            if (static_cast<unsigned char>(type) == 0x21) {
                px <<= 5;
            } else if (static_cast<unsigned char>(type) == 0x20) {
                px <<= 4;
            }
            return px;
        }
        offset = py * ((width * bpp + 0xF) & ~0xF) + px * bpp;
    } else if (shape->Unknown0C & 0x2000) {
        offset = SHAPEI_pixeloffset(px, py, width, height, bpp);
    } else {
        offset = py * ((width * bpp + 0xF) & ~0xF) + px * bpp;
    }
    return offset + levelOffset;
}
#endif
INCLUDE_ASM("shape/cmn/shpgetoffset", SHAPE_getpixeladr);
#ifdef SKIP_ASM
void* SHAPE_getpixeladr(const SHAPE* shape, int x, int y, int level)
{
    const char* data = static_cast<const char*>(INLINESHAPE_data(shape));
    int px = x;
    int py = y;
    int width = shape->width;
    int height = shape->height;
    int depth = SHAPE_depth(shape);
    unsigned char type = static_cast<unsigned char>(shape->Unknown00);
    int bpp = depth == 0xF ? 0x10 : depth;
    bpp = type == 0x60 ? 0x40 : bpp;
    int levelOffset = 0;
    int i;
    if (type == 0x60) {
        width = (width + 3) >> 2;
        height = (height + 3) >> 2;
    }
    for (i = 0; i < level; i++) {
        levelOffset = (levelOffset + 0xF) & ~0xF;
        levelOffset += width * height * bpp;
        if (width > 1) {
            width >>= 1;
        }
        if (height > 1) {
            height >>= 1;
        }
    }
    if (type == 0x60) {
        px = x / 4;
        py = y / 4;
    }
    int offset;
    if (type - 0x20u < 2) {
        if (shape->Unknown0C & 0x2000) {
            if ((px & 0x1F) - 8u < 0x10) {
                px ^= 0x18;
            }
            if (type == 0x21) {
                px <<= 5;
            } else if (type == 0x20) {
                px <<= 4;
            }
            offset = px;
        } else {
            offset = py * ((width * bpp + 0xF) & ~0xF) + px * bpp + levelOffset;
        }
    } else if (shape->Unknown0C & 0x2000) {
        offset = SHAPEI_pixeloffset(px, py, width, height, bpp) + levelOffset;
    } else {
        offset = py * ((width * bpp + 0xF) & ~0xF) + px * bpp + levelOffset;
    }
    return const_cast<char*>(data) + (offset >> 3);
}
#endif
INCLUDE_ASM("shape/cmn/shpgetoffset", SHAPEI_pixeloffset);
#ifdef SKIP_ASM
int SHAPEI_pixeloffset(int x, int y, int width, int unused, int format)
{
    int offset = 0;
    switch (format) {
    case 4:
        offset = SHAPEI_pixeloffset4(x, y, width);
        break;
    case 8:
        offset = SHAPEI_pixeloffset8(x, y, width);
        break;
    case 0xF:
        offset = SHAPEI_pixeloffset16(x, y, width);
        break;
    case 0x10:
        offset = SHAPEI_pixeloffset16(x, y, width);
        break;
    case 0x20:
        offset = SHAPEI_pixeloffset32(x, y, width);
        break;
    }
    return offset;
}
#endif
INCLUDE_ASM("shape/cmn/shpgetoffset", SHAPEI_pixeloffset4);
#ifdef SKIP_ASM
int SHAPEI_pixeloffset4(int x, int y, int width)
{
    int lo = ((y & 0x70) >> 1) + ((x & 7) ^ ((y & 2) << 1) ^ (y & 4));
    int lx = (x & 0x18) + ((y & 2) << 1);
    y = ((y >> 7) << 5) + (((x & 0x60) >> 2) + ((y & 0xC) >> 1) + (y & 1));
    x = ((x >> 7) << 6) + lo;
    width = (y * width / 2 + x) << 5;
    return width + lx;
}
#endif
INCLUDE_ASM("shape/cmn/shpgetoffset", SHAPEI_pixeloffset8);
#ifdef SKIP_ASM
// 88.38%: same operations, the allocator keeps y in a4 instead of a3 and the swizzle column term in a4 instead of a1;
// see docs/problematic_functions.md.
int SHAPEI_pixeloffset8(int x, int y, int width)
{
    int lo = ((x & 0x70) >> 1) + ((x & 7) ^ ((y & 2) << 1) ^ (y & 4));
    int lx = ((x & 8) << 1) + ((y & 2) << 2);
    y = ((y >> 6) << 5) + (((y & 0x3C) >> 1) + (y & 1));
    x = (x >> 7) << 6;
    x += lo;
    width = (y * width / 2 + x) << 5;
    return width + lx;
}
#endif
INCLUDE_ASM("shape/cmn/shpgetoffset", SHAPEI_pixeloffset16);
#ifdef SKIP_ASM
// 73.18%: same operations; retail keeps x in a3 (copied from a0) and loads the pieces in another order; see docs/problematic_functions.md.
int SHAPEI_pixeloffset16(int x, int y, int width)
{
    int pageY = y >> 6;
    int pageX = x >> 6;
    int pagesPerRow = width >> 7;
    int inPage = (x & 0x30) / 2 + (y & 7);
    int lx = (x & 8) << 1;
    int a = (y & 0x38) + (x & 7);
    int b;
    if (pageX < pagesPerRow) {
        a += pageX << 6;
        b = (pageY << 6) + inPage;
    } else {
        a += (pageX - pagesPerRow) << 6;
        b = (pageY << 6) + (inPage + 0x20);
    }
    return (((b * width) / 2 + a) << 5) | lx;
}
#endif
INCLUDE_ASM("shape/cmn/shpgetoffset", SHAPEI_pixeloffset32);
#ifdef SKIP_ASM
int SHAPEI_pixeloffset32(int x, int y, int width)
{
    return (y * width + x) * 32;
}
#endif
