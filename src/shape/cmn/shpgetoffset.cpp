#include "common.h"
#include "shape.h"

INCLUDE_ASM("shape/cmn/shpgetoffset", SHAPE_getpixeloffset);
#ifdef SKIP_ASM
int SHAPE_getpixeloffset(const SHAPE* shape, int x, int y, int level)
{
    int width, height, bpp, offset, i, bitOffset, px, py;
    px = x;
    py = y;
    offset = 0;
    width = shape->width;
    height = shape->height;
    bpp = SHAPE_depth(shape);
    if (bpp == 15) {
        bpp = 16;
    }
    if (static_cast<unsigned char>(shape->Unknown00) == 0x60) {
        bpp = 64;
    }
    if (static_cast<unsigned char>(shape->Unknown00) == 0x60) {
        width = (width + 3) >> 2;
        height = (height + 3) >> 2;
    }
    for (i = 0; i < level; i++) {
        offset = (offset + 15) & ~15;
        offset += width * height * bpp;
        if (width >= 2) {
            width >>= 1;
        }
        if (height >= 2) {
            height >>= 1;
        }
    }
    if (static_cast<unsigned char>(shape->Unknown00) == 0x60) {
        px = x / 4;
        py = y / 4;
    }
    if ((static_cast<unsigned char>(shape->Unknown00) == 0x20 || static_cast<unsigned char>(shape->Unknown00) == 0x21) &&
        (shape->Unknown0C & 0x2000)) {
        bitOffset = px;
        if (static_cast<unsigned int>((px & 0x1F) - 8) <= 15) {
            bitOffset = px ^ 0x18;
        }
        if (static_cast<unsigned char>(shape->Unknown00) == 0x21) {
            bitOffset <<= 5;
        } else if (static_cast<unsigned char>(shape->Unknown00) == 0x20) {
            bitOffset <<= 4;
        }
        return bitOffset;
    } else if (shape->Unknown0C & 0x2000) {
        bitOffset = SHAPEI_pixeloffset(px, py, width, height, bpp);
    } else {
        bitOffset = py * ((width * bpp + 15) & ~15) + px * bpp;
    }
    return bitOffset + offset;
}
#endif
INCLUDE_ASM("shape/cmn/shpgetoffset", SHAPE_getpixeladr);
#ifdef SKIP_ASM
void* SHAPE_getpixeladr(const SHAPE* shape, int x, int y, int level)
{
    char* data;
    int width;
    int height;
    int bpp;
    int offset;
    int i;
    int px;
    int py;
    int pos;
    int bitOffset;

    data = static_cast<char*>(const_cast<void*>(INLINESHAPE_data(shape)));
    width = shape->width;
    height = shape->height;
    px = x;
    py = y;
    bpp = SHAPE_depth(shape);
    if (bpp == 15) {
        bpp = 16;
    }
    offset = 0;
    if (static_cast<unsigned char>(shape->Unknown00) == 0x60) {
        bpp = 64;
    }
    if (static_cast<unsigned char>(shape->Unknown00) == 0x60) {
        width = (width + 3) >> 2;
        height = (height + 3) >> 2;
    }
    for (i = 0; i < level; i++) {
        offset = (offset + 15) & ~15;
        offset += width * height * bpp;
        if (width >= 2) {
            width >>= 1;
        }
        if (height >= 2) {
            height >>= 1;
        }
    }
    if (static_cast<unsigned char>(shape->Unknown00) == 0x60) {
        px = x / 4;
        py = y / 4;
    }
    if ((static_cast<unsigned char>(shape->Unknown00) == 0x20 || static_cast<unsigned char>(shape->Unknown00) == 0x21) && (shape->Unknown0C & 0x2000)) {
        pos = px;
        if (static_cast<unsigned int>((pos & 0x1F) - 8) < 16) {
            pos ^= 0x18;
        }
        if (static_cast<unsigned char>(shape->Unknown00) == 0x21) {
            pos <<= 5;
        } else if (static_cast<unsigned char>(shape->Unknown00) == 0x20) {
            pos <<= 4;
        }
        bitOffset = pos;
    } else {
        if (shape->Unknown0C & 0x2000) {
            pos = SHAPEI_pixeloffset(px, py, width, height, bpp);
        } else {
            pos = py * ((width * bpp + 15) & ~15) + px * bpp;
        }
        bitOffset = pos + offset;
    }
    return data + (bitOffset >> 3);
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
int SHAPEI_pixeloffset8(int x, int y, int width)
{
    int bit;
    int pagex;
    int pagey;
    int newx;
    int newy;
    int lx;

    bit = y & 2;
    pagex = x >> 7;
    pagey = y >> 6;
    newx = ((x & 0x70) >> 1) + ((x & 7) ^ (bit << 1) ^ (y & 4));
    newy = ((y & 0x3C) >> 1) + (y & 1);
    y = (pagey << 5) + newy;
    lx = ((x & 8) << 1) + (bit << 2);
    x = (pagex << 6) + newx;
    return ((y * width / 2 + x) << 5) + lx;
}
#endif
INCLUDE_ASM("shape/cmn/shpgetoffset", SHAPEI_pixeloffset16);
#ifdef SKIP_ASM
int SHAPEI_pixeloffset16(int x, int y, int width)
{
    int pageY = y >> 6;
    int pageX = x >> 6;
    int pagesPerRow = width >> 7;
    int lx = (x & 8) << 1;
    int lo = (y & 0x38) + (x & 7);
    int inPage = (x & 0x30) / 2 + (y & 7);
    if (pageX < pagesPerRow) {
        x = (pageX << 6) + lo;
        y = (pageY << 6) + inPage;
    } else {
        // A literal 0x20 here is reassociated by fold ((pageY << 6) + inPage) + 0x20; a variable keeps the
        // shift expanded before the add, so pageY dies first in this arm as in retail.
        int halfPage = 0x20;
        x = ((pageX - pagesPerRow) << 6) + lo;
        y = (pageY << 6) + (inPage + halfPage);
    }
    return (((y * width) / 2 + x) << 5) | lx;
}
#endif
INCLUDE_ASM("shape/cmn/shpgetoffset", SHAPEI_pixeloffset32);
#ifdef SKIP_ASM
int SHAPEI_pixeloffset32(int x, int y, int width)
{
    return (y * width + x) * 32;
}
#endif
