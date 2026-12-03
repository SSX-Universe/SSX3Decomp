#include "common.h"
#include "render/dmautil.h"

// EE hardware registers (names from Sony's eeregs.h).
#define EE_REG(addr) reinterpret_cast<volatile unsigned int*>(addr)
#define D1_CHCR EE_REG(0x10009000)
#define D1_QWC EE_REG(0x10009020)
#define D1_TADR EE_REG(0x10009030)
#define D2_CHCR EE_REG(0x1000A000)
#define D2_TADR EE_REG(0x1000A030)
#define GIF_MODE EE_REG(0x10003010)
#define D_CTRL EE_REG(0x1000E000)
#define D_PCR EE_REG(0x1000E020)

INCLUDE_ASM("render/dmautil", func_00371EA0__FPvi);
#ifdef SKIP_ASM
void func_00371EA0(void* data, int flags)
{
    if (flags & 4) {
        while (*D1_CHCR & 0x100) {
        }
    }
    if (reinterpret_cast<unsigned int>(data) > 0x6FFFFFFF) {
        *D1_TADR = (reinterpret_cast<unsigned int>(data) & 0x3FF0) | 0x80000000;
    } else {
        *D1_TADR = reinterpret_cast<unsigned int>(data);
    }
    *D1_QWC = 0;
    if (flags & 1) {
        *D1_CHCR = 0x145;
    } else {
        *D1_CHCR = 0x105;
    }
    if (flags & 2) {
        while (*D1_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", func_00371F98__FPvi);
#ifdef SKIP_ASM
void func_00371F98(void* data, int flags)
{
    if (flags & 4) {
        while (*D2_CHCR & 0x100) {
        }
    }
    *GIF_MODE = 4;
    if (reinterpret_cast<unsigned int>(data) > 0x6FFFFFFF) {
        *D2_TADR = (reinterpret_cast<unsigned int>(data) & 0x3FF0) | 0x80000000;
    } else {
        *D2_TADR = reinterpret_cast<unsigned int>(data);
    }
    if (flags & 1) {
        *D2_CHCR = 0x144;
    } else {
        *D2_CHCR = 0x104;
    }
    if (flags & 2) {
        while (*D2_CHCR & 0x100) {
        }
    }
}
#endif

INCLUDE_ASM("render/dmautil", func_00372098__Fi);
#ifdef SKIP_ASM
void func_00372098(int enable)
{
    if (enable) {
        *D_CTRL |= 1;
        *D_PCR;
        *D_PCR = 1;
    } else {
        *D_CTRL &= ~1u;
    }
}
#endif

