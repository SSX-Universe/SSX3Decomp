#include "common.h"
#include "render/bxps2tex.h"
#include <string.h>

// .data
unsigned int kSwizzleBlockOrderB[32] = {0x0, 0x1, 0x4, 0x5, 0x10, 0x11, 0x14, 0x15, 0x2, 0x3, 0x6, 0x7, 0x12, 0x13, 0x16, 0x17, 0x8, 0x9, 0xC, 0xD, 0x18, 0x19, 0x1C, 0x1D, 0xA, 0xB, 0xE, 0xF, 0x1A, 0x1B, 0x1E, 0x1F};
unsigned int kSwizzleColumnOrderB[32] = {0x0, 0x1, 0x4, 0x5, 0x10, 0x11, 0x14, 0x15, 0x2, 0x3, 0x6, 0x7, 0x12, 0x13, 0x16, 0x17, 0x8, 0x9, 0xC, 0xD, 0x18, 0x19, 0x1C, 0x1D, 0xA, 0xB, 0xE, 0xF, 0x1A, 0x1B, 0x1E, 0x1F};

INCLUDE_ASM("_Unknown/func_0038FC48", func_0038FC48__10cPS2TexManiiPUcT3);
#ifdef SKIP_ASM
// A row of a swizzle block, copied whole (no source name).
struct tUnknownTexRow16 {
    unsigned char b[16];
};

struct tUnknownTexRow32 {
    unsigned char b[32];
};

// Rearranges a 8-bit texture tile block by block: block (x, y) of the source goes through func_0038F930 and lands in
// the slot the two tables give (unnamed). The row pitches are fixed (0x80 in, 0x100 out).
int cPS2TexMan::func_0038FC48(int width, int height, unsigned char* src, unsigned char* dst)
{
    int slotX[32];
    int slotY[32];
    unsigned char block[0x100];
    unsigned char out[0x100];
    int n = 0;
    int i;
    int j;
    int k;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            int slot = kSwizzleColumnOrderB[n++];
            slotX[slot] = j;
            slotY[slot] = i;
        }
    }
    int blocksX = width / 16;
    int blocksY = height / 16;
    int srcPitch = 0x80;
    int dstPitch = 0x100;
    memset(block, 0, 0x100);
    memset(out, 0, 0x100);
    for (i = 0; i < blocksY; i++) {
        for (j = 0; j < blocksX; j++) {
            int id = kSwizzleBlockOrderB[i * blocksX + j];
            tUnknownTexRow16* srcRow = reinterpret_cast<tUnknownTexRow16*>(src + (i * 16) * srcPitch + j * 16);
            tUnknownTexRow16* blockRow = reinterpret_cast<tUnknownTexRow16*>(block);
            for (k = 0; k < 16; k++) {
                *blockRow = *srcRow;
                blockRow++;
                srcRow += 8;
            }
            func_0038F930(block, out);
            tUnknownTexRow32* outRow = reinterpret_cast<tUnknownTexRow32*>(out);
            tUnknownTexRow32* dstRow = reinterpret_cast<tUnknownTexRow32*>(dst + (slotY[id] * 8) * dstPitch + slotX[id] * 32);
            for (k = 0; k < 8; k++) {
                *dstRow = *outRow;
                outRow++;
                dstRow += 8;
            }
        }
    }
    return 0;
}
#endif
