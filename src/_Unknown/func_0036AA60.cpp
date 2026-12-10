#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_0036AA60", func_0036AA60__15cPS2GraphicsManiiPPc);
#ifdef SKIP_ASM
typedef int tUnknownQuadword __attribute__((mode(TI)));

// Writes the DMA packet (0xB0 bytes at *packet) that uploads a 16x16 32-bit image at main memory address x to the GS
// base pointer y: a GIF A+D list (BITBLTBUF, TRXPOS, TRXREG 16x16, TRXDIR host to local) and the IMAGE tag of 64
// quadwords, a ref tag at x, then an A+D write of TEXFLUSH; advances *packet (devvy:
// cPS2GraphicsMan::writeImageUpload16x16).
void cPS2GraphicsMan::func_0036AA60(int x, int y, char** packet)
{
    *(tUnknownQuadword*)(*packet + 0x00) = 0x10000006;
    *(unsigned long*)(*packet + 0x10) = ((unsigned long)0x10000000 << 32) | 4;
    *(unsigned long*)(*packet + 0x18) = 0xE;
    *(unsigned long*)(*packet + 0x20) = ((unsigned long)y << 32) | ((unsigned long)0x8000 << 33);
    *(unsigned long*)(*packet + 0x28) = 80;
    *(unsigned long*)(*packet + 0x30) = 0;
    *(unsigned long*)(*packet + 0x38) = 81;
    *(unsigned long*)(*packet + 0x40) = ((unsigned long)0x10 << 32) | 0x10;
    *(unsigned long*)(*packet + 0x48) = 82;
    *(unsigned long*)(*packet + 0x50) = 0;
    *(unsigned long*)(*packet + 0x58) = 83;
    *(tUnknownQuadword*)(*packet + 0x60) = ((tUnknownQuadword)0x08000000 << 32) | 0x40;
    *(unsigned long*)(*packet + 0x70) = ((unsigned long)x << 32) | 0x30000040;
    *(unsigned long*)(*packet + 0x78) = 0;
    *(tUnknownQuadword*)(*packet + 0x80) = 0x10000002;
    *(unsigned long*)(*packet + 0x90) = ((unsigned long)0x10000000 << 32) | 1;
    *(unsigned long*)(*packet + 0x98) = 0xE;
    *(unsigned long*)(*packet + 0xA0) = 0;
    *(unsigned long*)(*packet + 0xA8) = 0x3F;
    *packet += 0xB0;
}
#endif
