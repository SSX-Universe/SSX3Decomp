#include "common.h"
#include "visualfx/lensfx.h"
#include "bx/memman.h"
#include "render/ps2graphicsman.h"
#include "render/dmautil.h"
#include "eekernel.h"
#include "libgraph.h"
#include "eamath.h"

// EE and GS hardware registers (names from Sony's eeregs.h).
#define EE_REG(addr) reinterpret_cast<volatile unsigned int*>(addr)
#define GS_REG(addr) reinterpret_cast<volatile unsigned long*>(addr)
#define VIF1_STAT EE_REG(0x10003C00)
#define D1_CHCR EE_REG(0x10009000)
#define D1_MADR EE_REG(0x10009010)
#define D1_QWC EE_REG(0x10009020)
#define D2_CHCR EE_REG(0x1000A000)
#define GS_CSR GS_REG(0x12001000)
#define GS_BUSDIR GS_REG(0x12001040)

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3B48[] = "LensFX";
char D_004A3B50[] = " ";
#endif

INCLUDE_ASM("visualfx/ps2lensfx", construct__10cLensFxMan);
#ifdef SKIP_ASM
cLensFxMan* cLensFxMan::construct()
{
    return new ("LensFX", 0, 0) cPS2LensFxMan;
}
#endif

INCLUDE_ASM("visualfx/ps2lensfx", __13cPS2LensFxMan);
#ifdef SKIP_ASM
cPS2LensFxMan::cPS2LensFxMan()
{
}
#endif

INCLUDE_ASM("visualfx/ps2lensfx", _$_13cPS2LensFxMan);
#ifdef SKIP_ASM
cPS2LensFxMan::~cPS2LensFxMan()
{
}
#endif

INCLUDE_ASM("visualfx/ps2lensfx", sampleZBuffer__13cPS2LensFxManR10cLightHaloRf);
#ifdef SKIP_ASM
// Reads the z buffer under the halo's sample rectangle back from the GS (a local-to-host transfer through VIF1)
// and sets depth to how much of the halo is visible: the share of its box's samples no further than the halo,
// or when part of the box is off screen, how far that share is above a half (0 at worst).
// 99.75%: only the samples and visible float registers swap. See docs/problematic_functions.md.
bool cPS2LensFxMan::sampleZBuffer(cLightHalo& halo, float& depth)
{
    tRect& sampleRect = halo.mZSRect;
    int sampleX = (int)halo.mZSRect.X;
    int sampleY = (int)halo.mZSRect.Y;
    int sampleW = (int)halo.mZSRect.W;
    int sampleH = (int)halo.mZSRect.H;
    int boxX = (int)halo.mZRect.X;
    int boxY = (int)halo.mZRect.Y;
    int boxW = (int)halo.mZRect.W;
    int boxH = (int)halo.mZRect.H;
    unsigned int haloZ = (unsigned int)halo.mZDist;
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(GrMan);
    tDisplayMode* mode = &graphics->DisplayModes[graphics->CurrentDisplayMode];
    Unknown64A0[0] = 0x1000000000008001;
    Unknown64A0[1] = 0xE;
    Unknown64A0[2] = 0;
    Unknown64A0[3] = 0x61; // FINISH
    Unknown64C0[0] = 0x1000000000008004;
    Unknown64C0[1] = 0xE;
    Unknown64C0[2] = static_cast<unsigned int>(graphics->Unknown5A80 << 5) |
                     static_cast<unsigned long>(mode->Unknown88 >> 6) << 16 |
                     static_cast<unsigned long>(static_cast<unsigned int>(mode->Unknown98)) << 24 |
                     static_cast<unsigned long>(static_cast<unsigned int>(mode->Unknown98)) << 56;
    Unknown64C0[3] = 0x50; // BITBLTBUF
    Unknown64C0[4] = sampleX | static_cast<unsigned long>(sampleY) << 16;
    Unknown64C0[5] = 0x51; // TRXPOS
    Unknown64C0[6] = sampleW | static_cast<unsigned long>(sampleH) << 32;
    Unknown64C0[7] = 0x52; // TRXREG
    Unknown64C0[8] = 1;
    Unknown64C0[9] = 0x53; // TRXDIR: local to host
    FlushCache(0);
    while (*D1_CHCR & 0x100) {
    }
    while (*D2_CHCR & 0x100) {
    }
    while (*VIF1_STAT & 0x1F000003) {
    }
    while ((*GS_CSR & 0xC000) != 0x4000) {
    }
    *GS_CSR = 2;
    sceGsSyncPath(0, 0);
    sendGifDma(Unknown64A0, 2, 6);
    while (!(*GS_CSR & 2)) {
    }
    *GS_CSR = 2;
    sendGifDma(Unknown64C0, 5, 6);
    *VIF1_STAT = 0x800000;
    *GS_BUSDIR = 1;
    *D1_MADR = reinterpret_cast<unsigned int>(Unknown6510);
    *D1_QWC = ((int)(sampleRect.W * sampleRect.H) * 3) >> 4;
    *D1_CHCR = 0x100;
    while (*D1_CHCR & 0x100) {
    }
    while (*D2_CHCR & 0x100) {
    }
    while (*VIF1_STAT & 0x1F000003) {
    }
    while ((*GS_CSR & 0xC000) != 0x4000) {
    }
    *VIF1_STAT = 0;
    *GS_BUSDIR = 0;
    sceGsSyncPath(0, 0);
    float samples = 0.0f;
    float visible = 0.0f;
    for (int y = 0; y < sampleH; y++) {
        for (int x = 0; x < sampleW; x++) {
            int px = sampleX + x;
            int py = sampleY + y;
            if (px < boxX || px >= boxX + boxW || py < boxY || py >= boxY + boxH) {
                continue;
            }
            unsigned char* sample = &Unknown6510[(y * sampleW + x) * 3];
            unsigned int z = sample[0] | sample[1] << 8 | sample[2] << 16;
            samples += 1.0f;
            if (!(haloZ < z)) {
                visible += 1.0f;
            }
        }
    }
    float area = halo.mZRect.W * halo.mZRect.H;
    float result;
    if (samples == area) {
        result = visible / samples;
    } else {
        float half = area * 0.5f;
        result = (visible - half) / half >? 0.0f;
    }
    depth = result;
    return true;
}
#endif
