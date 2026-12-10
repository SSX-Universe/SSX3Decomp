#include "common.h"
#include "render/bxps2tex.h"
#include <string.h>

// .data
unsigned int kSwizzleBlockOrderA[32] = {0x0, 0x2, 0x8, 0xA, 0x1, 0x3, 0x9, 0xB, 0x4, 0x6, 0xC, 0xE, 0x5, 0x7, 0xD, 0xF, 0x10, 0x12, 0x18, 0x1A, 0x11, 0x13, 0x19, 0x1B, 0x14, 0x16, 0x1C, 0x1E, 0x15, 0x17, 0x1D, 0x1F};
unsigned int kSwizzleColumnOrderA[32] = {0x0, 0x1, 0x4, 0x5, 0x10, 0x11, 0x14, 0x15, 0x2, 0x3, 0x6, 0x7, 0x12, 0x13, 0x16, 0x17, 0x8, 0x9, 0xC, 0xD, 0x18, 0x19, 0x1C, 0x1D, 0xA, 0xB, 0xE, 0xF, 0x1A, 0x1B, 0x1E, 0x1F};

INCLUDE_ASM("_Unknown/func_0038F9C0", func_0038F9C0__10cPS2TexManiiPUcT3);
#ifdef SKIP_ASM
// A row of a swizzle block, copied whole (no source name).
struct tUnknownTexRow16 {
    unsigned char b[16];
};

struct tUnknownTexRow32 {
    unsigned char b[32];
};

// Rearranges a 4-bit texture tile block by block: block (x, y) of the source goes through func_0038F820 and lands in
// the slot the two tables give (unnamed). The row pitches are fixed (0x40 in, 0x100 out).
int cPS2TexMan::func_0038F9C0(int width, int height, unsigned char* src, unsigned char* dst)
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
            int slot = kSwizzleColumnOrderA[n++];
            slotX[slot] = j;
            slotY[slot] = i;
        }
    }
    int blocksX = width / 32;
    int blocksY = height / 16;
    int srcPitch = 0x40;
    int dstPitch = 0x100;
    memset(block, 0, 0x100);
    memset(out, 0, 0x100);
    for (i = 0; i < blocksY; i++) {
        for (j = 0; j < blocksX; j++) {
            int id = kSwizzleBlockOrderA[i * blocksX + j];
            tUnknownTexRow16* srcRow = reinterpret_cast<tUnknownTexRow16*>(src + (i * 16) * srcPitch + j * 16);
            tUnknownTexRow16* blockRow = reinterpret_cast<tUnknownTexRow16*>(block);
            for (k = 0; k < 16; k++) {
                *blockRow = *srcRow;
                blockRow++;
                srcRow += 4;
            }
            func_0038F820(block, out);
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
