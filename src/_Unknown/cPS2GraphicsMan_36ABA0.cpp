#include "common.h"
#include "render/ps2graphicsman.h"
#include "render/ps2scratchpad.h"
#include "render/depthfog.h"
#include "visualfx/lightglow.h"

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036ABA0__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_0036ABA0(int index)
{
    tUnknownDepthFogState* state = &Unknown6C64[index];
    state->NearPlane = cDepthFog::NearPlane();
    state->FarPlane = cDepthFog::FarPlane();
    state->Exponent = cDepthFog::Exponent();
    state->Density = cDepthFog::Density();
    state->Colour = cDepthFog::Colour();
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036AC00__15cPS2GraphicsManiPPUlPPc);

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036AE20);

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036B158);

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036B5E8);

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036B9D8__15cPS2GraphicsManiiiiiiifiiiiPPc);
#ifdef SKIP_ASM
// Ported from DevvyDont's cPS2GraphicsMan_queueOffsetBlur. The GS setup packet: FRAME_1 (24-bit, alpha masked),
// ZBUF without writes, TEST always, ALPHA Cs + Cd with FIX 0x80, SCISSOR, TEX1 bilinear, TEX0 (24-bit, modulate),
// CLAMP region clamped to the source rectangle, then PRIM and the grey RGBAQ. Pass 1 overwrites (PRIM 0x116) and
// passes 2 to 4 blend (0x156), offset by (-, -), (+, +), (+, -) and (-, +). Each pass draws 32-pixel column sprites.
// The GIF tag counts cols * 4 * passes + 13 registers although only four offsets exist.
void cPS2GraphicsMan::func_0036B9D8(int texBase, int texWidth, int u, int v, int uWidth, int vHeight, int frameAddr,
                                    float intensity, int width, int height, int offset, int passes, char** upload)
{
    int uStart = (u << 4) + 8 + offset;
    int uRange = ((u + uWidth) << 4) + 8 - offset - uStart;
    int vStart = (v << 4) + 8 + offset;
    int vEnd = ((v + vHeight) << 4) + 8 - offset;
    int cols = width / 32;
    tUnknownScratchpadRing* ring = D_004A4474;
    int zBase = Unknown5A80;
    int xEnd = width << 4;
    int x0;
    int x1;
    unsigned long* packet = reinterpret_cast<unsigned long*>(ring->func_0038F460(*upload, -1, 0));
    int grey = (int)(intensity / (float)passes);
    int frameWidth = width / 64;
    if (frameWidth <= 0) {
        frameWidth = 1;
    }
    int texBufWidth = texWidth / 64;
    if (texBufWidth <= 0) {
        texBufWidth = 1;
    }
    packet[0] = (cols * 4 * passes + 14) | 0x10000000;
    packet[1] = 0;
    packet += 2;
    packet[0] = (cols * 4 * passes + 13) | ((unsigned long)0x8000 << 45);
    packet[1] = 0xE;
    packet[2] = (frameAddr >> 5) | ((unsigned long)frameWidth << 16) | 0xFF00000001000000;
    packet[3] = 0x4C;
    packet[4] = (zBase | 0x1000000) | ((unsigned long)0x8000 << 17);
    packet[5] = 0x4E;
    packet[6] = 0x30000;
    packet[7] = 0x47;
    packet[8] = 0;
    packet[9] = 0x18;
    packet[10] = 0x68 | ((unsigned long)0x80 << 32);
    packet[11] = 0x42;
    packet[12] = 0;
    packet[13] = 0x3F;
    packet[14] = ((unsigned long)(width - 1) << 16) | ((unsigned long)(height - 1) << 48);
    packet[15] = 0x40;
    packet[16] = 0x60;
    packet[17] = 0x14;
    packet[18] = texBase | ((unsigned long)texBufWidth << 14) | ((unsigned long)54530 << 19);
    packet[19] = 6;
    packet[20] = 0xA | ((unsigned long)u << 4) | ((unsigned long)(u + uWidth - 1) << 14) | ((unsigned long)v << 24) |
                 ((unsigned long)(v + vHeight - 1) << 34);
    packet[21] = 8;
    packet += 22;
    packet[0] = 0x116;
    packet[1] = 0;
    packet[2] = grey | ((unsigned long)grey << 8) | ((unsigned long)grey << 16) | 0x3F80000080000000;
    packet[3] = 1;
    packet += 4;
    *upload = ring->func_0038F668(reinterpret_cast<char*>(packet), 4);

    packet = reinterpret_cast<unsigned long*>(ring->func_0038F460(*upload, -1, 0));
    x1 = 0x200;
    x0 = 0;
    for (int i = 0; i < cols; i++) {
        int ua = uStart + x0 * uRange / xEnd;
        int ub = uStart + x1 * uRange / xEnd;
        packet[0] = (ua - offset) | ((unsigned long)(vStart - offset) << 16);
        packet[1] = 3;
        packet[2] = x0;
        packet[3] = 5;
        packet[4] = (ub - offset) | ((unsigned long)(vEnd - offset) << 16);
        packet[5] = 3;
        packet[6] = x1 | ((unsigned long)(height << 4) << 16);
        packet[7] = 5;
        x0 += 0x200;
        x1 = (x1 + 0x200 < xEnd) ? x1 + 0x200 : xEnd;
        packet += 8;
    }
    packet[0] = 0x156;
    packet[1] = 0;
    packet += 2;
    *upload = ring->func_0038F668(reinterpret_cast<char*>(packet), 4);
    if (passes < 2) {
        return;
    }

    packet = reinterpret_cast<unsigned long*>(ring->func_0038F460(*upload, -1, 0));
    x1 = 0x200;
    x0 = 0;
    for (int i = 0; i < cols; i++) {
        int ua = uStart + x0 * uRange / xEnd;
        int ub = uStart + x1 * uRange / xEnd;
        packet[0] = (ua + offset) | ((unsigned long)(vStart + offset) << 16);
        packet[1] = 3;
        packet[2] = x0;
        packet[3] = 5;
        packet[4] = (ub + offset) | ((unsigned long)(vEnd + offset) << 16);
        packet[5] = 3;
        packet[6] = x1 | ((unsigned long)(height << 4) << 16);
        packet[7] = 5;
        x0 += 0x200;
        x1 = (x1 + 0x200 < xEnd) ? x1 + 0x200 : xEnd;
        packet += 8;
    }
    *upload = ring->func_0038F668(reinterpret_cast<char*>(packet), 4);
    if (passes < 3) {
        return;
    }

    packet = reinterpret_cast<unsigned long*>(ring->func_0038F460(*upload, -1, 0));
    x1 = 0x200;
    x0 = 0;
    for (int i = 0; i < cols; i++) {
        int ua = uStart + x0 * uRange / xEnd;
        int ub = uStart + x1 * uRange / xEnd;
        packet[0] = (ua + offset) | ((unsigned long)(vStart - offset) << 16);
        packet[1] = 3;
        packet[2] = x0;
        packet[3] = 5;
        packet[4] = (ub + offset) | ((unsigned long)(vEnd - offset) << 16);
        packet[5] = 3;
        packet[6] = x1 | ((unsigned long)(height << 4) << 16);
        packet[7] = 5;
        x0 += 0x200;
        x1 = (x1 + 0x200 < xEnd) ? x1 + 0x200 : xEnd;
        packet += 8;
    }
    *upload = ring->func_0038F668(reinterpret_cast<char*>(packet), 4);
    if (passes < 4) {
        return;
    }

    packet = reinterpret_cast<unsigned long*>(ring->func_0038F460(*upload, -1, 0));
    x0 = 0;
    x1 = 0x200;
    for (int i = 0; i < cols; i++) {
        int ua = uStart + x0 * uRange / xEnd;
        int ub = uStart + x1 * uRange / xEnd;
        packet[0] = (ua - offset) | ((unsigned long)(vStart + offset) << 16);
        packet[1] = 3;
        packet[2] = x0;
        packet[3] = 5;
        packet[4] = (ub - offset) | ((unsigned long)(vEnd + offset) << 16);
        packet[5] = 3;
        packet[6] = x1 | ((unsigned long)(height << 4) << 16);
        packet[7] = 5;
        x0 += 0x200;
        x1 = (x1 + 0x200 < xEnd) ? x1 + 0x200 : xEnd;
        packet += 8;
    }
    *upload = ring->func_0038F668(reinterpret_cast<char*>(packet), 4);
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036C188__15cPS2GraphicsManiiiiiPPc);
#ifdef SKIP_ASM
// Ported from DevvyDont's cPS2GraphicsMan_queueGreySubtract. Queues a GS pass that subtracts a grey level from a
// frame-buffer area and scales what is left: (Cd - grey) * alpha / 128 (FRAME_1 24-bit with alpha masked, ALPHA
// (Cd - Cs) * FIX with FIX = alpha, PRIM 0x146 in the grey colour). It draws width / 32 sprites covering width by
// height. A width below 32 makes the strip count 0 (and the step a division by zero).
void cPS2GraphicsMan::func_0036C188(int frameAddr, int width, int height, int grey, int alpha, char** upload)
{
    int cols = width / 32;
    int step = (width / cols) << 4;
    tUnknownScratchpadRing* ring = D_004A4474;
    unsigned long* packet = reinterpret_cast<unsigned long*>(ring->func_0038F460(*upload, -1, 0));
    int frameWidth = width / 64;
    if (frameWidth <= 0) {
        frameWidth = 1;
    }
    packet[0] = (cols * 2 + 7) | 0x10000000;
    packet[1] = 0;
    packet += 2;
    packet[0] = (cols * 2 + 6) | ((unsigned long)0x8000 << 45);
    packet[1] = 0xE;
    packet[2] = (frameAddr >> 5) | ((unsigned long)frameWidth << 16) | 0xFF00000001000000;
    packet[3] = 0x4C;
    packet[4] = 0;
    packet[5] = 0x18;
    packet[6] = 0xA1 | ((unsigned long)alpha << 32);
    packet[7] = 0x42;
    packet[8] = 0;
    packet[9] = 0x3F;
    packet += 10;
    packet[0] = 0x146;
    packet[1] = 0;
    packet[2] = grey | ((unsigned long)grey << 8) | ((unsigned long)grey << 16) | 0x3F80000080000000;
    packet[3] = 1;
    packet += 4;
    int x0 = 0;
    int x1 = step;
    for (int i = 0; i < cols; i++) {
        packet[0] = x0;
        packet[1] = 5;
        packet[2] = x1 | ((unsigned long)(height << 4) << 16);
        packet[3] = 5;
        x0 += step;
        x1 += step;
        packet += 4;
    }
    *upload = ring->func_0038F668(reinterpret_cast<char*>(packet), 4);
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036C398);

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036C740__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::func_0036C740(int index)
{
    tUnknownLightGlowState* state = &Unknown6CD4[index];
    state->MinIntensity = cLightGlow::PS2MinIntensity();
    state->ModIntensity = cLightGlow::PS2ModIntensity();
    state->CopyIntensity = cLightGlow::PS2CopyIntensity();
    state->FrameSrcScale = cLightGlow::PS2FrameSrcScale();
    state->FrameDstScale = cLightGlow::PS2FrameDstScale();
    state->IntensityTex2 = cLightGlow::PS2IntensityTex2();
    state->IntensityTex3 = cLightGlow::PS2IntensityTex3();
}
#endif

INCLUDE_ASM("_Unknown/cPS2GraphicsMan_36ABA0", func_0036C790__15cPS2GraphicsManiPPUlPPc);
