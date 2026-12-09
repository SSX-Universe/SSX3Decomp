#include "common.h"
#include "shape.h"
#include "realmem.h"
#include <stdio.h>

INCLUDE_ASM("shape/cmn/creates", SHAPE_bpctobpp__Fi);
#ifdef SKIP_ASM
// The depth of the shape type for a pixel format; 0 means 32 bits.
int SHAPE_bpctobpp(int bpc)
{
    SHAPE shape;
    if (bpc == 0) {
        bpc = 0x20;
    }
    *reinterpret_cast<unsigned char*>(&shape) = SHAPE_type(bpc);
    return SHAPE_depth(&shape);
}
#endif
INCLUDE_ASM("shape/cmn/creates", SHAPE_imagesize__Fiiii);
#ifdef SKIP_ASM
// The size in bytes of an image with the given number of mip levels: each level rows are padded to whole bytes
// and each level after the first starts on a 16-byte boundary. 0 for a size or format it cannot handle.
int SHAPE_imagesize(int width, int height, int bpc, int levels)
{
    int bpp = SHAPE_bpctobpp(bpc);
    int bits = 16;
    int size = 0;
    int level;
    if (bpp != 0xF) {
        bits = bpp;
    }
    if (static_cast<unsigned int>(width - 1) > 0xFFFF || height <= 0 || height > 0x10000
        || width * height > 1000000000 || SHAPE_type(bpp) == 0) {
        return 0;
    }
    for (level = 0; level <= levels; level++) {
        int w = width >> level;
        int h = height >> level;
        if (w < 1) {
            w = 1;
        }
        if (h < 1) {
            h = 1;
        }
        if (size != 0) {
            size = (size + 0xF) & -16;
        }
        size += ((w * bits + 7) / 8) * h;
        if (w == 1 && h == 1) {
            break;
        }
    }
    return size;
}
#endif
INCLUDE_ASM("shape/cmn/creates", GetNumberOfColours__Fi);
#ifdef SKIP_ASM
int GetNumberOfColours(int bpp)
{
    switch (bpp) {
    case 8:
        return 256;
    case 4:
        return 16;
    }
    return 0;
}
#endif
INCLUDE_ASM("shape/cmn/creates", SHAPE_createsize__Fiiiiiii);
#ifdef SKIP_ASM
// The size of a shape file image: the header and pixels, then (for formats of 8 bits or fewer with a palette) the
// palette image, then two optional blocks of extra data with 8 and 0x10 byte headers.
// 94.37%: see docs/problematic_functions.md (shape/cmn/creates SHAPE_createsize).
int SHAPE_createsize(int width, int height, int bpc, int clutBpc, int levels, int extraSize1, int extraSize2)
{
    int bpp = SHAPE_bpctobpp(bpc);
    int size = SHAPE_imagesize(width, height, bpc, levels);
    size += 0x10;
    if (bpp < 9 && clutBpc != 0) {
        if (clutBpc == 0xF) {
            clutBpc = 16;
        }
        if (size != 0) {
            size = (size + 0xF) & -16;
        }
        int palette = (GetNumberOfColours(bpp) * clutBpc + 7) / 8;
        palette += 0x10;
        size = palette + ((size + 0xF) & -16); // retail aligns twice
    }
    if (extraSize1 != 0) {
        size += 8 + extraSize1;
    }
    if (extraSize2 != 0) {
        size += 0x10 + extraSize2;
    }
    return size;
}
#endif
INCLUDE_ASM("shape/cmn/creates", SHAPE_createat__FPviiiiiii);
#ifdef SKIP_ASM
// Builds a shape file image at the given address (sized by SHAPE_createsize): the image header, then for formats of
// 8 bits or fewer a palette image (a grey ramp for 32-bit palettes, otherwise all set bits), then the optional extra
// blocks (type 0x6F with its size, and type 0x69 tagged "USE"). Each header's upper 24 bits link to the next block.
void SHAPE_createat(void* at, int width, int height, int bpc, int clutBpc, int levels, int extraSize1, int extraSize2)
{
    if (bpc == 0) {
        bpc = 0x20;
    }
    SHAPE* shape = static_cast<SHAPE*>(at);
    int type = SHAPE_type(bpc);
    MEM_fill(shape, 0, 0x10);
    shape->Unknown0C = (shape->Unknown0C & 0x0FFFFFFF) | (levels << 28);
    *reinterpret_cast<unsigned char*>(shape) = type;
    shape->width = width;
    shape->height = height;
    char* prev = static_cast<char*>(at);
    char* next = prev + (SHAPE_imagesize(width, height, bpc, levels) + 0x10);

    if (bpc < 9 && clutBpc != 0) {
        int colours = GetNumberOfColours(bpc);
        int clutType = SHAPE_cluttype(clutBpc);
        int bits = 16;
        if (clutBpc != 0xF) {
            bits = clutBpc;
        }
        int offset = (next - prev + 0xF) & -16;
        *reinterpret_cast<int*>(prev) = *reinterpret_cast<unsigned char*>(prev) | (offset << 8);
        next = prev + offset;
        SHAPE* clut = reinterpret_cast<SHAPE*>(next);
        MEM_fill(clut, 0, 0x10);
        *reinterpret_cast<unsigned char*>(clut) = clutType;
        clut->height = 1;
        clut->width = colours;
        if (clutBpc >= 0x20) {
            unsigned char* entry;
            if (clut->Unknown0C & 0x1000) {
                entry = reinterpret_cast<unsigned char*>(clut) + *reinterpret_cast<int*>(clut + 1);
            } else {
                entry = reinterpret_cast<unsigned char*>(clut + 1);
            }
            for (int i = 0; i < colours; i++) {
                entry[i * 4 + 2] = i;
                entry[i * 4 + 1] = i;
                entry[i * 4 + 0] = i;
                entry[i * 4 + 3] = 0xFF;
            }
        } else {
            MEM_fill(const_cast<void*>(INLINESHAPE_data(clut)), 0xFFFFFFFF, colours * bits / 8);
        }
        prev = next;
        next += colours * bits / 8 + 0x10;
    }

    if (extraSize1 != 0) {
        *reinterpret_cast<int*>(prev) = *reinterpret_cast<unsigned char*>(prev) | ((next - prev) << 8);
        int size = extraSize1 + 8;
        MEM_fill(next, 0, size);
        prev = next;
        reinterpret_cast<int*>(next)[1] = extraSize1;
        *reinterpret_cast<unsigned char*>(next) = 0x6F;
        next += size;
    }

    if (extraSize2 != 0) {
        *reinterpret_cast<int*>(prev) = *reinterpret_cast<unsigned char*>(prev) | ((next - prev) << 8);
        MEM_fill(next, 0, extraSize2 + 0x10);
        *reinterpret_cast<unsigned char*>(next) = 0x69;
        reinterpret_cast<SHAPE*>(next)->height = 0x10;
        reinterpret_cast<int*>(next)[4] = 0x455355;
    }
}
#endif
INCLUDE_ASM("shape/cmn/creates", SHAPE_create__Fiiiiiiii);
#ifdef SKIP_ASM
// Points at MEM_allocalign (an entry in a table of memory function pointers in the retail data; an incomplete array
// keeps it out of the gp-relative small data like retail).
void SHAPE_createat(void* at, int width, int height, int bpc, int clutBpc, int levels, int extraSize1, int extraSize2);

// Allocates a shape file image of the size SHAPE_createsize gives and builds it with SHAPE_createat. The
// allocation is named "SHP<width>x<height>x<bpc>".
void* SHAPE_create(int width, int height, int bpc, int clutBpc, int levels, int flags, int extraSize1, int extraSize2)
{
    void* shape = 0;
    int size = SHAPE_createsize(width, height, bpc, clutBpc, levels, extraSize1, extraSize2);
    if (size != 0) {
        char name[16];
        sprintf(name, "SHP%dx%dx%d", width, height, bpc);
        shape = SHAPE_memallocalign[0](name, size, 0, 0x10, flags);
        if (shape != 0) {
            SHAPE_createat(shape, width, height, bpc, clutBpc, levels, extraSize1, extraSize2);
        }
    }
    return shape;
}
#endif

INCLUDE_RODATA("shape/cmn/creates", D_004956B0);

