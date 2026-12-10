#include "common.h"
#include "render/bxps2tex.h"
#include <string.h>

INCLUDE_ASM("_Unknown/func_0038FED0", func_0038FED0__10cPS2TexManiiPUcT3);
#ifdef SKIP_ASM
// Rearranges a whole 4-bit texture in 128x128 tiles through func_0038F9C0 (unnamed; no caller). Returns -1 when a
// side is not a power of two up to 1024.
int cPS2TexMan::func_0038FED0(int width, int height, unsigned char* src, unsigned char* dst)
{
    unsigned char tile[0x2000];
    unsigned char out[0x2000];
    int i;
    int j;
    int k;

    for (i = 0; i < 11; i++) {
        if (width == (0x400 >> i)) {
            break;
        }
    }
    if (i == 11) {
        return -1;
    }
    memset(tile, 0, 0x2000);
    memset(out, 0, 0x2000);
    for (i = 0; i < 11; i++) {
        if (height == (0x400 >> i)) {
            break;
        }
    }
    if (i == 11) {
        return -1;
    }

    int tilesX = (width - 1) / 128 + 1;
    int tilesY = (height - 1) / 128 + 1;
    int srcRowBytes;
    int srcRows;
    int dstRows;
    int dstRowBytes;
    if (tilesX == 1) {
        srcRowBytes = width / 2;
        dstRows = width / 4;
    } else {
        srcRowBytes = 0x40;
        dstRows = 0x20;
    }
    if (tilesY == 1) {
        srcRows = height;
        dstRowBytes = height * 2;
    } else {
        dstRowBytes = 0x100;
        srcRows = 0x80;
    }

    for (i = 0; i < tilesY; i++) {
        for (j = 0; j < tilesX; j++) {
            unsigned char* tileRow = tile;
            unsigned char* srcRow = src + srcRowBytes * (tilesX << 7) * i + srcRowBytes * j;
            for (k = 0; k < srcRows; k++) {
                memcpy(tileRow, srcRow, srcRowBytes);
                srcRow += srcRowBytes * tilesX;
                tileRow += 0x40;
            }
            func_0038F9C0(0x80, 0x80, tile, out);
            unsigned char* outRow = out;
            unsigned char* dstRow = dst + dstRowBytes * (tilesX << 5) * i + dstRowBytes * j;
            for (k = 0; k < dstRows; k++) {
                memcpy(dstRow, outRow, dstRowBytes);
                dstRow += dstRowBytes * tilesX;
                outRow += 0x100;
            }
        }
    }
    return 0;
}
#endif
