#include "common.h"
#include "shape.h"
#include "realmem.h"
#include "refpack.h"

void decodeRGB(unsigned int* dst, int stride, const unsigned char* src);
void decodeAlpha(unsigned int* dst, int stride, const unsigned char* src, int format);
INCLUDE_ASM("shape/cmn/unpackf", decodeAlpha__FPUiiPCUci);
#ifdef SKIP_ASM
// Writes the alpha of a 4x4 block of DXT3 (format 3: 4 bits a pixel) or DXT5 (8 bit endpoints and 3 bit indices)
// into the top byte of the pixels laid out by decodeRGB.
void decodeAlpha(unsigned int* dst, int stride, const unsigned char* src, int format)
{
    unsigned int row;
    unsigned int col;
    if (format == 3) {
        row = 0;
        do {
            row++;
            col = 0;
            do {
                unsigned char pair = *src++;
                unsigned int low = pair & 0xF;
                col++;
                *reinterpret_cast<long*>(dst) = static_cast<int>((low | low << 4) << 24) | (*reinterpret_cast<long*>(dst) & 0xFFFFFF);
                dst += 2;
                *reinterpret_cast<long*>(dst) = static_cast<int>(((pair & 0xF0) | pair >> 4) << 24) | (*reinterpret_cast<long*>(dst) & 0xFFFFFF);
                dst += 2;
            } while (col < 2);
            dst = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(dst) + stride - 0x20);
        } while (row < 4);
    } else {
        const unsigned char* in = src;
        unsigned char* out = reinterpret_cast<unsigned char*>(dst) + 3;
        unsigned char alpha0 = *in++;
        unsigned char alpha1 = *in++;
        const unsigned long* indices = reinterpret_cast<const unsigned long*>(in);
        unsigned char alpha2;
        unsigned char alpha3;
        unsigned char alpha4;
        unsigned char alpha5;
        unsigned char alpha6;
        unsigned char alpha7;
        unsigned long bits;
        int half;
        int line;
        int pixel;
        if (alpha0 > alpha1) {
            alpha2 = (alpha0 * 6 + alpha1 + 3) / 7;
            alpha3 = (alpha0 * 5 + alpha1 * 2 + 3) / 7;
            alpha4 = (alpha0 * 4 + alpha1 * 3 + 3) / 7;
            alpha5 = (alpha0 * 3 + alpha1 * 4 + 3) / 7;
            alpha6 = (alpha0 * 2 + alpha1 * 5 + 3) / 7;
            alpha7 = (alpha1 * 6 + alpha0 + 3) / 7;
        } else {
            alpha2 = (alpha0 * 4 + alpha1 + 2) / 5;
            alpha3 = (alpha0 * 3 + alpha1 * 2 + 2) / 5;
            alpha4 = (alpha0 * 2 + alpha1 * 3 + 2) / 5;
            alpha5 = (alpha0 + alpha1 * 4 + 2) / 5;
            alpha6 = 0;
            alpha7 = 0xFF;
        }
        half = 0;
        bits = *indices;
        do {
            half++;
            indices = reinterpret_cast<const unsigned long*>(reinterpret_cast<const char*>(indices) + 3);
            line = 0;
            do {
                line++;
                for (pixel = 0; pixel < 4; pixel++) {
                    unsigned int index = static_cast<unsigned int>(bits) & 7;
                    bits >>= 3;
                    switch (index) {
                    case 0:
                        *out = alpha0;
                        break;
                    case 1:
                        *out = alpha1;
                        break;
                    case 2:
                        *out = alpha2;
                        break;
                    case 3:
                        *out = alpha3;
                        break;
                    case 4:
                        *out = alpha4;
                        break;
                    case 5:
                        *out = alpha5;
                        break;
                    case 6:
                        *out = alpha6;
                        break;
                    case 7:
                        *out = alpha7;
                        break;
                    }
                    out += 4;
                }
                out += stride - 0x10;
            } while (line < 2);
            if (half > 1) {
                break;
            }
            bits = *indices;
        } while (true);
    }
}
#endif
INCLUDE_ASM("shape/cmn/unpackf", decodeRGB__FPUiiPCUc);
#ifdef SKIP_ASM
// Turns a 565 colour into the 1555 layout of the shape library (red and blue swapped, top bit set); 0 stays 0.
static inline void convertColour(unsigned long* colour)
{
    unsigned short c = *reinterpret_cast<unsigned short*>(colour);
    if (c) {
        c = (short)(((c >> 1) & 0x3E0) | 0x8000) | ((c & 0x1F) << 10) | (c >> 11);
    }
    *colour = c;
}

// Writes the 4x4 pixels of a DXT colour block (two 565 endpoints, then 2-bit indices) as 64-bit pixels.
void decodeRGB(unsigned int* dst, int stride, const unsigned char* src)
{
    unsigned long pal[4];
    unsigned long bits = *reinterpret_cast<const unsigned long*>(src);
    unsigned long c0 = ((bits & 0x1F) << 3) | ((bits & 0x7E0) << 5) | ((bits & 0xF800) << 8);
    unsigned long c1 = ((bits >> 13) & 0xF8) | ((bits >> 11) & 0xFC00) | ((bits & 0xF8000000UL) >> 8);
    pal[1] = c1 | 0x40204;
    pal[0] = c0 | 0x40204;
    if (c0 >= c1) {
        int r0 = c0 & 0xFF0000;
        int g0 = c0 & 0xFF00;
        int b0 = c0 & 0xFF;
        int r1 = c1 & 0xFF0000;
        int g1 = c1 & 0xFF00;
        int b1 = c1 & 0xFF;
        pal[2] = (((r0 * 5 + r1 * 3) >> 3) & 0xFF0000) | (((g0 * 5 + g1 * 3) >> 3) & 0xFF00) | (((b0 * 5 + b1 * 3) >> 3) & 0xFF);
        pal[3] = (((r0 * 3 + r1 * 5) >> 3) & 0xFF0000) | (((g0 * 3 + g1 * 5) >> 3) & 0xFF00) | (((b0 * 3 + b1 * 5) >> 3) & 0xFF) | 0xFF000000UL;
    } else {
        int r0 = c0 & 0xFF0000;
        int g0 = c0 & 0xFF00;
        int b0 = c0 & 0xFF;
        int r1 = c1 & 0xFF0000;
        int g1 = c1 & 0xFF00;
        int b1 = c1 & 0xFF;
        pal[2] = (static_cast<unsigned long>((r0 + r1) | (g0 + g1) | (b0 + b1)) >> 1) | 0xFF000000UL;
        pal[3] = 0;
    }
    pal[0] |= 0xFF000000UL;
    pal[1] |= 0xFF000000UL;
    pal[2] |= 0xFF000000UL;
    convertColour(&pal[0]);
    convertColour(&pal[1]);
    convertColour(&pal[2]);
    convertColour(&pal[3]);
    unsigned int index;
    index = src[4];
    reinterpret_cast<unsigned long*>(dst)[0] = pal[index & 3];
    reinterpret_cast<unsigned long*>(dst)[1] = pal[(index >> 2) & 3];
    reinterpret_cast<unsigned long*>(dst)[2] = pal[(index >> 4) & 3];
    reinterpret_cast<unsigned long*>(dst)[3] = pal[index >> 6];
    dst = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(dst) + stride);
    index = src[5];
    reinterpret_cast<unsigned long*>(dst)[0] = pal[index & 3];
    reinterpret_cast<unsigned long*>(dst)[1] = pal[(index >> 2) & 3];
    reinterpret_cast<unsigned long*>(dst)[2] = pal[(index >> 4) & 3];
    reinterpret_cast<unsigned long*>(dst)[3] = pal[index >> 6];
    dst = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(dst) + stride);
    index = src[6];
    reinterpret_cast<unsigned long*>(dst)[0] = pal[index & 3];
    reinterpret_cast<unsigned long*>(dst)[1] = pal[(index >> 2) & 3];
    reinterpret_cast<unsigned long*>(dst)[2] = pal[(index >> 4) & 3];
    reinterpret_cast<unsigned long*>(dst)[3] = pal[index >> 6];
    dst = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(dst) + stride);
    index = src[7];
    reinterpret_cast<unsigned long*>(dst)[0] = pal[index & 3];
    reinterpret_cast<unsigned long*>(dst)[1] = pal[(index >> 2) & 3];
    reinterpret_cast<unsigned long*>(dst)[2] = pal[(index >> 4) & 3];
    reinterpret_cast<unsigned long*>(dst)[3] = pal[index >> 6];
}
#endif
INCLUDE_ASM("shape/cmn/unpackf", hasAlpha__FPCvii);
#ifdef SKIP_ASM
// Whether any 16-byte block of the DXT3 (alpha at 0, 8 bytes per block pair) or DXT5 data has a non-opaque alpha.
int hasAlpha(const void* data, int count, int format)
{
    if (format == 3) {
        const unsigned long* src = static_cast<const unsigned long*>(data);
        int blocks = count / 16;
        int i;
        for (i = 0; i < blocks; i++) {
            if (*src++ != 0xFFFFFFFFUL) {
                return 1;
            }
            if (*src != 0xFFFFFFFFUL) {
                return 1;
            }
            src += 3;
        }
    } else {
        const char* src = static_cast<const char*>(data);
        int blocks = count / 16;
        int i;
        for (i = 0; i < blocks; i++) {
            if (*reinterpret_cast<const unsigned short*>(src) != 0xFFFF) {
                return 1;
            }
            src += 0x20;
        }
    }
    return 0;
}
#endif
INCLUDE_ASM("shape/cmn/unpackf", undxtpack__FPCvPviii);
#ifdef SKIP_ASM
// Decodes DXT1 (format 1), DXT3 (3) or DXT5 (5) blocks into the 32 bit pixel layout of the shape library.
void undxtpack(const void* src, void* dst, int width, int height, int format)
{
    char* out = static_cast<char*>(dst);
    const char* in = static_cast<const char*>(src);
    int x;
    int y;
    int pixels = width * height;
    if (format == 3 || format == 5) {
        if (hasAlpha(in, pixels, format)) {
            for (y = 0; y < height; y += 4) {
                for (x = 0; x < width; x += 4) {
                    decodeRGB(reinterpret_cast<unsigned int*>(out), width << 3, reinterpret_cast<const unsigned char*>(in + 8));
                    decodeAlpha(reinterpret_cast<unsigned int*>(out), width << 3, reinterpret_cast<const unsigned char*>(in), format);
                    out += 0x20;
                    in += 0x10;
                }
                out += width * 6 * 4;
            }
        } else {
            for (y = 0; y < height; y += 4) {
                for (x = 0; x < width; x += 4) {
                    decodeRGB(reinterpret_cast<unsigned int*>(out), width << 3, reinterpret_cast<const unsigned char*>(in + 8));
                    out += 0x20;
                    in += 0x10;
                }
                out += width * 6 * 4;
            }
        }
    } else {
        for (y = 0; y < height; y += 4) {
            for (x = 0; x < width; x += 4) {
                decodeRGB(reinterpret_cast<unsigned int*>(out), width << 2, reinterpret_cast<const unsigned char*>(in));
                out += 0x20;
                in += 8;
            }
            out += width * 6 * 4;
        }
    }
}
#endif
INCLUDE_ASM("shape/cmn/unpackf", SHAPE_unpack);
#ifdef SKIP_ASM
static const char kUnpackedName[] = "unShp";
static const char kDxtName[] = "undxt";
// The pixel type: the low byte of the first word. The rest is the offset of the attached blocks.
static inline unsigned char& shapeType(SHAPE* shape)
{
    return *reinterpret_cast<unsigned char*>(shape);
}

// The shape's attached blocks (palette, name...), 0 when it has none.
static inline SHAPE* shapeAttached(SHAPE* shape)
{
    return ((shape->Unknown00 & ~0xFF) >> 8)
               ? reinterpret_cast<SHAPE*>(reinterpret_cast<char*>(shape) + ((shape->Unknown00 & ~0xFF) >> 8))
               : 0;
}

// Returns a usable copy of a shape: unpacked when it is packed (type bit 0x80), decoded to 32 bit when it is DXT
// (types 0x60-0x62), otherwise a plain clone. The attached blocks follow the image in the copy.
void* SHAPE_unpack(void* image)
{
    SHAPE* shape = static_cast<SHAPE*>(image);
    SHAPE header;
    SHAPE* old = shape;
    int attachedSize = 0;
    int size = 0;
    if (shape == 0) {
        return 0;
    }
    if (((shape->Unknown00 & ~0xFF) >> 8) ? reinterpret_cast<char*>(shape) + ((shape->Unknown00 & ~0xFF) >> 8) : 0) {
        attachedSize = SHAPE_clonesize(shapeAttached(shape));
    }
    if (shapeType(shape) & 0x80) {
        header = *old;
        shapeType(&header) &= 0x7F;
        size = SHAPE_size(&header);
        shape = static_cast<SHAPE*>(SHAPE_memalloc(kUnpackedName, size + attachedSize, 0));
        MEM_copy(shape, old, 16);
        unpack(old + 1, shape + 1);
        shapeType(shape) &= 0x7F;
    } else {
        int format = 0;
        if (shapeType(shape) == 0x60) {
            format = 1;
        } else if (shapeType(shape) == 0x61) {
            format = 3;
        } else if (shapeType(shape) == 0x62) {
            format = 5;
        }
        if (format) {
            short remW;
            short remH;
            int width;
            int height;
            int mipWidth;
            int mipHeight;
            int i;
            header = *old;
            remW = header.width % 4;
            remH = header.height % 4;
            width = header.width;
            height = header.height;
            if (remW) {
                width += 4 - remW;
            }
            if (remH) {
                height += 4 - remH;
            }
            header.width = width;
            header.height = height;
            shapeType(&header) = 5;
            size = SHAPE_size(&header);
            shape = static_cast<SHAPE*>(SHAPE_memalloc(kDxtName, size + attachedSize, 0));
            MEM_copy(shape, old, 16);
            shapeType(shape) = 5;
            shape->width = width;
            shape->height = height;
            for (i = 0, mipWidth = width, mipHeight = height; i < static_cast<int>(shape->Unknown0C >> 28) + 1; i++) {
                undxtpack(func_003B4010(old, 0, 0, i), func_003B4010(shape, 0, 0, i), mipWidth, mipHeight, format);
                if (mipWidth >= 2) {
                    mipWidth >>= 1;
                }
                if (mipHeight >= 2) {
                    mipHeight >>= 1;
                }
            }
        } else {
            attachedSize = 0;
            shape = SHAPE_clone(shape);
        }
    }
    if (attachedSize) {
        shape->Unknown00 = shapeType(shape) | (size << 8);
        SHAPE_cloneat(reinterpret_cast<char*>(shape) + size, shapeAttached(old));
    }
    return shape;
}
#endif

INCLUDE_RODATA("shape/cmn/unpackf", D_004956E0);

INCLUDE_RODATA("shape/cmn/unpackf", D_004956E8);

