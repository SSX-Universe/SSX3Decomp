#include "common.h"
#include "render/bxps2tex.h"
#include <string.h>

INCLUDE_ASM("_Unknown/func_00390198", func_00390198__10cPS2TexManiiPcT3);
#ifdef SKIP_ASM
// Rearranges a whole 8-bit texture in 128x64 tiles through func_0038FC48 (unnamed). Returns -1 when a side is
// not a power of two up to 1024.
int cPS2TexMan::func_00390198(int width, int height, char* buffer, char* data)
{
    unsigned char tile[0x2000];
    unsigned char out[0x2000];
    unsigned char* src = reinterpret_cast<unsigned char*>(buffer);
    unsigned char* dst = reinterpret_cast<unsigned char*>(data);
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
    for (i = 0; i < 11; i++) {
        if (height == (0x400 >> i)) {
            break;
        }
    }
    if (i == 11) {
        return -1;
    }
    memset(tile, 0, 0x2000);
    memset(out, 0, 0x2000);
    int lastX = (width - 1) / 128;
    int tilesY = (height - 1) / 64 + 1;
    int tilesX = lastX + 1;
    int srcRowBytes;
    int dstRowBytes;
    int srcRows;
    int dstRows;
    if (lastX == 0) {
        srcRowBytes = width;
        dstRowBytes = srcRowBytes * 2;
    } else {
        srcRowBytes = 0x80;
        dstRowBytes = 0x100;
    }
    if (tilesY == 1) {
        srcRows = height;
        dstRows = height / 2;
    } else {
        srcRows = 0x40;
        dstRows = 0x20;
    }
    for (i = 0; i < tilesY; i++) {
        int rowsPerTile = tilesX << 6;
        int srcStep = srcRowBytes * rowsPerTile;
        for (j = 0; j < tilesX; j++) {
            unsigned char* srcRow = src + srcStep * i + srcRowBytes * j;
            unsigned char* tileRow = tile;
            for (k = 0; k < srcRows; k++) {
                memcpy(tileRow, srcRow, srcRowBytes);
                srcRow += srcRowBytes * tilesX;
                tileRow += 0x80;
            }
            func_0038FC48(0x80, 0x40, tile, out);
            int dstStep = dstRowBytes * dstRows * tilesX;
            unsigned char* dstRow = dst + dstStep * i + dstRowBytes * j;
            unsigned char* outRow = out;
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
