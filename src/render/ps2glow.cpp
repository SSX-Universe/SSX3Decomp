#include "common.h"
#include "render/ps2graphicsman.h"
#include "libgraph.h"
#include "render/ps2scratchpad.h"
#include "eamath.h"
#include "render/bxps2tex.h"
#include "render/depthfog.h"
#include "visualfx/lightglow.h"

// The inputs BuildDepthFogTable last built each view's table from; it returns early when none has changed.
extern int gGlowFogTableBuilt[2];   // 1 once the view's table has been built
#ifdef SKIP_ASM
int gGlowNearIndex[2];   // near index
int gGlowFarIndex[2];   // far index
int gGlowFogColour[2];   // fog colour (red, green, blue bytes)
int gGlowFogExponent[2];   // exponent
float gGlowFogDensity[2]; // density
#endif

// exp(x) as its Taylor series up to x^7. No PSP counterpart; retail evaluates the fog falloff this way
// (bulletin 388).
static inline float func_0036A428_exp(float x)
{
    float r = x * 0.00019841273f + 0.001388889f;
    r = r * x + 0.008333334f;
    return ((((r * x + 0.041666668f) * x + 0.16666667f) * x + 0.5f) * x + 1.0f) * x + 1.0f;
}

INCLUDE_ASM("render/ps2glow", BuildDepthFogTable__15cPS2GraphicsManPci);
#ifdef SKIP_ASM
// Fills table with view index's 256-entry depth fog CLUT (swizzled CSM1 order): the fog colour, with an alpha that
// ramps from 0 at the far plane's depth to 0x80 at the near plane's (linearly, or by exp(-d) or exp(-d^2) when the
// exponent is 1 or 2). Skipped when the inputs match the last build for this view.
// 99.8%: only the exponential series' fv0 and fv1 differ. See docs/problematic_functions.md.
void cPS2GraphicsMan::BuildDepthFogTable(char* table, int index)
{
    tDepthFogState* state = &DepthFogStates[index];
    t4Vector nearPoint = SavedScreenMatrix[index] * t4Vector(0.0f, 0.0f, state->NearPlane, 1.0f);
    t4Vector farPoint = SavedScreenMatrix[index] * t4Vector(0.0f, 0.0f, state->FarPlane, 1.0f);
    nearPoint *= 1.0f / nearPoint.Vector.W;
    farPoint *= 1.0f / farPoint.Vector.W;
    int nearIndex = bracket(0, static_cast<int>(nearPoint.Vector.Z) >> 8, 0xFF);
    int farIndex = bracket(0, static_cast<int>(farPoint.Vector.Z) >> 8, 0xFF);
    int range = nearIndex - farIndex + 1;
    if (range <= 0) {
        range = 1;
    }
    int colour = static_cast<int>(state->Colour.R * 255.0f) | static_cast<int>(state->Colour.G * 255.0f) << 8 |
                 static_cast<int>(state->Colour.B * 255.0f) << 16;
    float scale = 1.0f / range;
    if (gGlowFogTableBuilt[index] != 0 && nearIndex == gGlowNearIndex[index] && farIndex == gGlowFarIndex[index] &&
        colour == gGlowFogColour[index] && state->Exponent == gGlowFogExponent[index] && state->Density == gGlowFogDensity[index]) {
        return;
    }
    gGlowFogTableBuilt[index] = 1;
    gGlowNearIndex[index] = nearIndex;
    gGlowFarIndex[index] = farIndex;
    gGlowFogColour[index] = colour;
    gGlowFogExponent[index] = state->Exponent;
    gGlowFogDensity[index] = state->Density;
    tScratchpadRing* ring = SPRMan;
    int* clut = reinterpret_cast<int*>(ring->GetBuffer(table, 0x400, 0));
    switch (state->Exponent) {
    case 0:
        for (int i = 0; i < nearIndex; i++) {
            int slot = i & ~0x18;
            slot |= (i & 8) << 1;
            slot |= (i & 0x10) >> 1;
            int ramp = (((farIndex >? i) - farIndex) << 7) / range;
            ramp = bracket(0, ramp, 0x80);
            clut[slot] = colour | ramp << 24;
        }
        break;
    case 1:
        for (int i = 0; i < nearIndex; i++) {
            int slot = i & ~0x18;
            slot |= (i & 8) << 1;
            slot |= (i & 0x10) >> 1;
            float d = -(state->Density * 0.1f * static_cast<float>(nearIndex - (farIndex >? i) + 1) * scale);
            float fog = bracket(0.0f, func_0036A428_exp(d), 1.0f);
            clut[slot] = colour | static_cast<int>(fog * 128.0f) << 24;
        }
        break;
    case 2:
        for (int i = 0; i < nearIndex; i++) {
            int slot = i & ~0x18;
            slot |= (i & 8) << 1;
            slot |= (i & 0x10) >> 1;
            float d = state->Density * 0.1f * static_cast<float>(nearIndex - (farIndex >? i) + 1) * scale;
            float fog = bracket(0.0f, func_0036A428_exp(-(d * d)), 1.0f);
            clut[slot] = colour | static_cast<int>(fog * 128.0f) << 24;
        }
        break;
    }
    for (int i = nearIndex; i < 0x100; i++) {
        clut[(i & ~0x18) | ((i & 8) << 1) | ((i & 0x10) >> 1)] = colour | 0x80 << 24;
    }
    ring->Flush(0x400, 4);
}
#endif

INCLUDE_ASM("render/ps2glow", WriteImageUpload16x16__15cPS2GraphicsManiiPPc);
#ifdef SKIP_ASM
typedef int tQuadword __attribute__((mode(TI)));

// Writes the DMA packet (0xB0 bytes at *packet) that uploads a 16x16 32-bit image at main memory address x to the GS
// base pointer y: a GIF A+D list (BITBLTBUF, TRXPOS, TRXREG 16x16, TRXDIR host to local) and the IMAGE tag of 64
// quadwords, a ref tag at x, then an A+D write of TEXFLUSH; advances *packet (devvy:
// cPS2GraphicsMan::writeImageUpload16x16).
void cPS2GraphicsMan::WriteImageUpload16x16(int x, int y, char** packet)
{
    *(tQuadword*)(*packet + 0x00) = DMA_TAG_CNT | 6;
    *(unsigned long*)(*packet + 0x10) = SCE_GIF_SET_TAG(4, 0, 0, 0, SCE_GIF_PACKED, 1);
    *(unsigned long*)(*packet + 0x18) = SCE_GIF_PACKED_AD;
    *(unsigned long*)(*packet + 0x20) = ((unsigned long)y << 32) | ((unsigned long)0x8000 << 33);
    *(unsigned long*)(*packet + 0x28) = SCE_GS_BITBLTBUF;
    *(unsigned long*)(*packet + 0x30) = 0;
    *(unsigned long*)(*packet + 0x38) = SCE_GS_TRXPOS;
    *(unsigned long*)(*packet + 0x40) = ((unsigned long)0x10 << 32) | 0x10;
    *(unsigned long*)(*packet + 0x48) = SCE_GS_TRXREG;
    *(unsigned long*)(*packet + 0x50) = 0;
    *(unsigned long*)(*packet + 0x58) = SCE_GS_TRXDIR;
    *(tQuadword*)(*packet + 0x60) = SCE_GIF_SET_TAG(0x40, 0, 0, 0, SCE_GIF_IMAGE, 0);
    *(unsigned long*)(*packet + 0x70) = ((unsigned long)x << 32) | (DMA_TAG_REF | 0x40);
    *(unsigned long*)(*packet + 0x78) = 0;
    *(tQuadword*)(*packet + 0x80) = DMA_TAG_CNT | 2;
    *(unsigned long*)(*packet + 0x90) = SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_PACKED, 1);
    *(unsigned long*)(*packet + 0x98) = SCE_GIF_PACKED_AD;
    *(unsigned long*)(*packet + 0xA0) = 0;
    *(unsigned long*)(*packet + 0xA8) = SCE_GS_TEXFLUSH;
    *packet += 0xB0;
}
#endif

INCLUDE_ASM("render/ps2glow", CopyFogSettings__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::CopyFogSettings(int index)
{
    tDepthFogState* state = &DepthFogStates[index];
    state->NearPlane = cDepthFog::NearPlane();
    state->FarPlane = cDepthFog::FarPlane();
    state->Exponent = cDepthFog::Exponent();
    state->Density = cDepthFog::Density();
    state->Colour = cDepthFog::Colour();
}
#endif

INCLUDE_ASM("render/ps2glow", QueueDepthFogPass__15cPS2GraphicsManiPPUlPPc);
#ifdef SKIP_ASM
char gDepthFogTables[0x800]; // the depth fog tables, 1KB per view

// Ported from DevvyDont's queueDepthFogPass.
void cPS2GraphicsMan::QueueDepthFogPass(int index, unsigned long** chain, char** upload)
{
    if (cDepthFog::m_Enable == 0) {
        return;
    }
    if (cDepthFog::m_OverrideWP != 0) {
        CopyFogSettings(index);
    }
    tDepthFogState* state = &DepthFogStates[index];
    if (state->Density == 0.0f && state->Exponent != 0) {
        return;
    }
    char* table = gDepthFogTables + (index << 10);
    BuildDepthFogTable(table, index);
    tScratchpadRing* ring = SPRMan;
    char* packet = ring->GetBuffer(*upload, -1, 0);
    int block = mTexMan->mTexMem.allocBlock(0x400, 0x7FFFFFFF, 0, 0, true);
    tTexBlock* record = &mTexMan->mTexMem.mBlocks[block];
    WriteImageUpload16x16(reinterpret_cast<int>(table), record->mBlockAddr >> 8, &packet);
    *upload = ring->FlushTo(packet, 4);
    packet = ring->GetBuffer(*upload, -1, 0);
    int zPage = ZBufferPage;
    int framePage = FrameBufferPage;
    int height = GetScreenHeight();
    WriteZToFrameCopy(index, zPage, framePage, height * 2, &packet);
    *upload = ring->FlushTo(packet, 4);
    packet = ring->GetBuffer(*upload, -1, 0);
    WriteFogDraw(index, record->mBlockAddr >> 8, &packet);
    *upload = ring->FlushTo(packet, 4);
    mTexMan->mTexMem.freeBlock(block);
    mTexMan->appendUploadPacket(*chain);
}
#endif

INCLUDE_ASM("render/ps2glow", WriteZToFrameCopy__15cPS2GraphicsManiiiiPPc);
#ifdef SKIP_ASM
// A GIF packet that draws the z buffer (read as a texture at zPage) into the frame buffer at framePage, in strips
// 16 pixels wide and height lines tall, centred in the 4096-unit XYOFFSET space; the DMA tag goes in front.
// Ported from DevvyDont's writeZToFrameCopy.
void cPS2GraphicsMan::WriteZToFrameCopy(int index, int zPage, int framePage, int height, char** packet)
{
    unsigned int full = 0x1000;
    int width = FrameWidth;
    int frameHeight = FrameHeight;
    int offsetX = ((full - GetScreenWidth()) >> 1) << 4;
    int offsetY = ((full - GetScreenHeight()) >> 1) << 4;
    int columns = width / 8;
    int zBase = ZBufferPage;
    unsigned long* p = reinterpret_cast<unsigned long*>(*packet);
    p += 2;
    p[0] = SCE_GIF_SET_TAG(columns * 2 + 11, 0, 0, 0, SCE_GIF_PACKED, 1);
    p[1] = SCE_GIF_PACKED_AD;
    unsigned int frameWidth = GetScreenWidth() >> 6;
    p[2] = framePage | (static_cast<unsigned long>(frameWidth) << 16) | (static_cast<unsigned long>(0x3FFF0200) << 16);
    p[3] = SCE_GS_FRAME_1;
    p[4] = static_cast<unsigned long>(static_cast<unsigned int>(zBase | 0x1000000))
           | (static_cast<unsigned long>(0x8000) << 17);
    p[5] = SCE_GS_ZBUF_1;
    p[6] = 0x30000;
    p[7] = SCE_GS_TEST_1;
    p[8] = offsetX | (static_cast<unsigned long>(offsetY) << 32);
    p[9] = SCE_GS_XYOFFSET_1;
    p[10] = (static_cast<unsigned long>(width - 1) << 16) | (static_cast<unsigned long>(frameHeight * 2 - 1) << 48);
    p[11] = SCE_GS_SCISSOR_1;
    p[12] = 0;
    p[13] = SCE_GS_TEXFLUSH;
    p[14] = static_cast<unsigned long>(0x8000) << 24;
    p[15] = SCE_GS_TEXA;
    p[16] = 0;
    p[17] = SCE_GS_TEX1_1;
    unsigned int textureWidth = GetScreenWidth() >> 6;
    p[18] = (zPage << 5) | (static_cast<unsigned long>(textureWidth) << 14) | (static_cast<unsigned long>(60082) << 20);
    p[19] = SCE_GS_TEX0_1;
    p[20] = 0x116;
    p[21] = SCE_GS_PRIM;
    p[22] = 0x3F80000080808080;
    p[23] = SCE_GS_RGBAQ;
    p += 24;
    for (int i = 0; i < columns; i += 2) {
        int j = i * 0x80;
        int x0 = offsetX + 0x80 + j;
        int x1 = offsetX + 0x100 + j;
        int u0 = 8 + j;
        int u1 = 136 + j;
        p[0] = u0 | 0x80000;
        p[1] = SCE_GS_UV;
        p[2] = x0 | (static_cast<unsigned long>(offsetY) << 16);
        p[3] = SCE_GS_XYZ2;
        p[4] = u1 | (static_cast<unsigned long>(height * 16 + 8) << 16);
        p[5] = SCE_GS_UV;
        p[6] = x1 | (static_cast<unsigned long>(offsetY + height * 16) << 16);
        p[7] = SCE_GS_XYZ2;
        p += 8;
    }
    *reinterpret_cast<unsigned long*>(*packet) = ((p - reinterpret_cast<unsigned long*>(*packet)) / 2 - 1) | DMA_TAG_CNT;
    reinterpret_cast<unsigned long*>(*packet)[1] = 0;
    *packet = reinterpret_cast<char*>(p);
}
#endif

INCLUDE_ASM("render/ps2glow", WriteFogDraw__15cPS2GraphicsManiiPPc);
#ifdef SKIP_ASM
// The depth fog pass's draw: a GIF packet that redraws the saved scissor rectangle of view index in 32-pixel
// strips, textured from the frame buffer with the fog table at texBase as its clut, then restores FRAME,
// XYOFFSET and the current scissor. The DMA tag goes in front; advances *packet.
void cPS2GraphicsMan::WriteFogDraw(int index, int texBase, char** packet)
{
    int offsetX;
    int stripX;
    unsigned int full = 0x1000;
    int x = SavedScissor[index].X;
    int y = SavedScissor[index].Y;
    int width = SavedScissor[index].W;
    int height = SavedScissor[index].H;
    offsetX = (((full - GetScreenWidth()) >> 1) + x) << 4;
    int bottom = y + height;
    full = (((full - GetScreenHeight()) >> 1) + y) << 4;
    int offsetY = full;
    stripX = x;
    int u = x;
    int columns = width / 32;
    unsigned long* p = reinterpret_cast<unsigned long*>(*packet);
    int framePage = FrameBufferPage;
    int zPage = ZBufferPage;
    p[0] = (columns * 4 + 12) | DMA_TAG_CNT;
    reinterpret_cast<unsigned long*>(*packet)[1] = 0;
    p += 2;
    p[0] = SCE_GIF_SET_TAG(columns * 4 + 11, 0, 0, 0, SCE_GIF_PACKED, 1);
    p[1] = SCE_GIF_PACKED_AD;
    unsigned int frameWidth = GetScreenWidth() >> 6;
    p[2] = static_cast<unsigned int>(framePage) | (static_cast<unsigned long>(frameWidth) << 16);
    p[3] = SCE_GS_FRAME_1;
    p[4] = static_cast<unsigned int>(zPage | 0x1000000) | (static_cast<unsigned long>(0x8000) << 17);
    p[5] = SCE_GS_ZBUF_1;
    p[6] = 0x70000;
    p[7] = SCE_GS_TEST_1;
    p[8] = offsetX | (static_cast<unsigned long>(offsetY) << 32);
    p[9] = SCE_GS_XYOFFSET_1;
    p[10] = 1;
    p[11] = SCE_GS_ALPHA_1;
    p[12] = 0;
    p[13] = SCE_GS_TEXFLUSH;
    p[14] = stripX | (static_cast<unsigned long>(stripX + width - 1) << 16) | (static_cast<unsigned long>(y) << 32)
            | (static_cast<unsigned long>(bottom - 1) << 48);
    p[15] = SCE_GS_SCISSOR_1;
    p[16] = 0;
    p[17] = SCE_GS_TEX1_1;
    // PSMT8H, 1024 x 1024, RGBA, decal, with the fog table at texBase as the clut (CBP).
    unsigned long texture = static_cast<unsigned int>(framePage << 5) | (static_cast<unsigned long>(GetScreenWidth() >> 6) << 14);
    unsigned long format = static_cast<unsigned long>(texBase) << 37 | static_cast<unsigned long>(0xEA9B) << 20;
    p[18] = texture | format
            | (static_cast<unsigned long>(0x8000) << 46);
    p[19] = SCE_GS_TEX0_1;
    p[20] = 0x156;
    p[21] = SCE_GS_PRIM;
    p[22] = 0x3F80000080808080;
    p[23] = SCE_GS_RGBAQ;
    p += 24;
    for (int i = 0; i < columns; i++) {
        p[0] = ((u << 4) + 8) | (static_cast<unsigned long>((y << 4) + 8) << 16);
        p[1] = SCE_GS_UV;
        p[2] = ((stripX << 4) + offsetX) | (static_cast<unsigned long>(offsetY + (y << 4)) << 16)
               | (static_cast<unsigned long>(0xFFFF) << 32);
        p[3] = SCE_GS_XYZ2;
        p[4] = ((u << 4) + 0x208) | (static_cast<unsigned long>((bottom << 4) + 8) << 16);
        p[5] = SCE_GS_UV;
        p[6] = ((stripX << 4) + 0x200 + offsetX) | (static_cast<unsigned long>(offsetY + (bottom << 4)) << 16)
               | (static_cast<unsigned long>(0xFFFF) << 32);
        p[7] = SCE_GS_XYZ2;
        p += 8;
        u += 32;
        stripX += 32;
    }
    p[0] = DMA_TAG_CNT | 4;
    p[1] = 0;
    p[2] = SCE_GIF_SET_TAG(3, 1, 0, 0, SCE_GIF_PACKED, 1);
    p[3] = SCE_GIF_PACKED_AD;
    int restorePage = FrameBufferPage;
    p[4] = static_cast<unsigned int>(restorePage) | (static_cast<unsigned long>(GetScreenWidth() >> 6) << 16);
    p[5] = SCE_GS_FRAME_1;
    // The restored XYOFFSET is the plain centring offset (retail reloads 0x1000 here; full now holds the Y offset).
    int centreX = ((0x1000 - GetScreenWidth()) >> 1) << 4;
    int centreY = ((0x1000 - GetScreenHeight()) >> 1) << 4;
    p[6] = centreX | (static_cast<unsigned long>(centreY) << 32);
    p[7] = SCE_GS_XYOFFSET_1;
    p[8] = Scissor.X | (static_cast<unsigned long>(Scissor.X + (Scissor.W - 1)) << 16)
           | (static_cast<unsigned long>(Scissor.Y) << 32)
           | (static_cast<unsigned long>(Scissor.Y + (Scissor.H - 1)) << 48);
    p[9] = SCE_GS_SCISSOR_1;
    p += 10;
    *packet = reinterpret_cast<char*>(p);
}
#endif

INCLUDE_ASM("render/ps2glow", WriteFogBlend__15cPS2GraphicsManiPPc);
#ifdef SKIP_ASM
// A GIF packet that blends view index's depth fog colour over its saved scissor rectangle in 32-pixel strips,
// then restores FRAME, XYOFFSET and the current scissor; the DMA tag goes in front. Ported from DevvyDont's
// writeFogBlend.
void cPS2GraphicsMan::WriteFogBlend(int index, char** packet)
{
    tDepthFogState* fog = &DepthFogStates[index];
    int x = SavedScissor[index].X;
    int y = SavedScissor[index].Y;
    int width = SavedScissor[index].W;
    int height = SavedScissor[index].H;
    int offsetX = (((0x1000 - GetScreenWidth()) >> 1) + x) << 4;
    int offsetY = (((0x1000 - GetScreenHeight()) >> 1) + y) << 4;
    int columns = width / 32;
    int framePage = FrameBufferPage;
    int zPage = ZBufferPage;
    unsigned long* p = reinterpret_cast<unsigned long*>(*packet);
    p += 2;
    p[0] = SCE_GIF_SET_TAG(columns * 2 + 7, 0, 0, 0, SCE_GIF_PACKED, 1);
    p[1] = SCE_GIF_PACKED_AD;
    unsigned int frameWidth = GetScreenWidth() >> 6;
    p[2] = static_cast<unsigned long>(static_cast<unsigned int>(framePage)) | (static_cast<unsigned long>(frameWidth) << 16);
    p[3] = SCE_GS_FRAME_1;
    p[4] = static_cast<unsigned long>(static_cast<unsigned int>(zPage | 0x1000000))
           | (static_cast<unsigned long>(0x8000) << 17);
    p[5] = SCE_GS_ZBUF_1;
    p[6] = 0x70000;
    p[7] = SCE_GS_TEST_1;
    p[8] = offsetX | (static_cast<unsigned long>(offsetY) << 32);
    p[9] = SCE_GS_XYOFFSET_1;
    p[10] = 0x11;
    p[11] = SCE_GS_ALPHA_1;
    p[12] = 0x46;
    p[13] = SCE_GS_PRIM;
    p[14] = static_cast<unsigned long>(static_cast<int>(fog->Colour.R * 256.0f))
            | (static_cast<unsigned long>(static_cast<int>(fog->Colour.G * 256.0f)) << 8)
            | (static_cast<unsigned long>(static_cast<int>(fog->Colour.B * 256.0f)) << 16) | 0x3F80000080000000;
    p[15] = SCE_GS_RGBAQ;
    p += 16;
    int stripX = 0; // the strip's pixel offset from the left edge
    for (int i = 0; i < columns; i++) {
        int x0 = offsetX + stripX * 16;
        p[0] = x0 | (static_cast<unsigned long>(offsetY) << 16) | (static_cast<unsigned long>(0x7FFF) << 32);
        p[1] = SCE_GS_XYZ2;
        p[2] = (x0 + 0x200) | (static_cast<unsigned long>(offsetY + height * 16) << 16)
               | (static_cast<unsigned long>(0x7FFF) << 32);
        p[3] = SCE_GS_XYZ2;
        p += 4;
        stripX += 32;
    }
    *reinterpret_cast<unsigned long*>(*packet) = ((p - reinterpret_cast<unsigned long*>(*packet)) / 2 - 1) | DMA_TAG_CNT;
    reinterpret_cast<unsigned long*>(*packet)[1] = 0;
    p[0] = DMA_TAG_CNT | 4;
    p[1] = 0;
    p[2] = SCE_GIF_SET_TAG(3, 1, 0, 0, SCE_GIF_PACKED, 1);
    p[3] = SCE_GIF_PACKED_AD;
    unsigned int framePage2 = FrameBufferPage;
    unsigned int frameWidth2 = GetScreenWidth() >> 6;
    p[4] = static_cast<unsigned long>(framePage2) | (static_cast<unsigned long>(frameWidth2) << 16);
    p[5] = SCE_GS_FRAME_1;
    int centreX = ((0x1000 - GetScreenWidth()) >> 1) << 4;
    int centreY = ((0x1000 - GetScreenHeight()) >> 1) << 4;
    p[6] = centreX | (static_cast<unsigned long>(centreY) << 32);
    p[7] = SCE_GS_XYOFFSET_1;
    p[8] = static_cast<unsigned long>(Scissor.X) | (static_cast<unsigned long>(Scissor.X + (Scissor.W - 1)) << 16)
           | (static_cast<unsigned long>(Scissor.Y) << 32)
           | (static_cast<unsigned long>(Scissor.Y + (Scissor.H - 1)) << 48);
    p[9] = SCE_GS_SCISSOR_1;
    p += 10;
    *packet = reinterpret_cast<char*>(p);
}
#endif

INCLUDE_ASM("render/ps2glow", QueueOffsetBlur__15cPS2GraphicsManiiiiiiifiiiiPPc);
#ifdef SKIP_ASM
// Ported from DevvyDont's cPS2GraphicsMan_queueOffsetBlur. The GS setup packet: FRAME_1 (24-bit, alpha masked),
// ZBUF without writes, TEST always, ALPHA Cs + Cd with FIX 0x80, SCISSOR, TEX1 bilinear, TEX0 (24-bit, modulate),
// CLAMP region clamped to the source rectangle, then PRIM and the grey RGBAQ. Pass 1 overwrites (PRIM 0x116) and
// passes 2 to 4 blend (0x156), offset by (-, -), (+, +), (+, -) and (-, +). Each pass draws 32-pixel column sprites.
// The GIF tag counts cols * 4 * passes + 13 registers although only four offsets exist.
void cPS2GraphicsMan::QueueOffsetBlur(int texBase, int texWidth, int u, int v, int uWidth, int vHeight, int frameAddr,
                                    float intensity, int width, int height, int offset, int passes, char** upload)
{
    int uStart = (u << 4) + 8 + offset;
    int uRange = ((u + uWidth) << 4) + 8 - offset - uStart;
    int vStart = (v << 4) + 8 + offset;
    int vEnd = ((v + vHeight) << 4) + 8 - offset;
    int cols = width / 32;
    tScratchpadRing* ring = SPRMan;
    int zBase = ZBufferPage;
    int xEnd = width << 4;
    int x0;
    int x1;
    unsigned long* packet = reinterpret_cast<unsigned long*>(ring->GetBuffer(*upload, -1, 0));
    int grey = (int)(intensity / (float)passes);
    int frameWidth = width / 64;
    if (frameWidth <= 0) {
        frameWidth = 1;
    }
    int texBufWidth = texWidth / 64;
    if (texBufWidth <= 0) {
        texBufWidth = 1;
    }
    packet[0] = (cols * 4 * passes + 14) | DMA_TAG_CNT;
    packet[1] = 0;
    packet += 2;
    packet[0] = SCE_GIF_SET_TAG(cols * 4 * passes + 13, 0, 0, 0, SCE_GIF_PACKED, 1);
    packet[1] = SCE_GIF_PACKED_AD;
    packet[2] = (frameAddr >> 5) | ((unsigned long)frameWidth << 16) | 0xFF00000001000000;
    packet[3] = SCE_GS_FRAME_1;
    packet[4] = (zBase | 0x1000000) | ((unsigned long)0x8000 << 17);
    packet[5] = SCE_GS_ZBUF_1;
    packet[6] = 0x30000;
    packet[7] = SCE_GS_TEST_1;
    packet[8] = 0;
    packet[9] = SCE_GS_XYOFFSET_1;
    packet[10] = 0x68 | ((unsigned long)0x80 << 32);
    packet[11] = SCE_GS_ALPHA_1;
    packet[12] = 0;
    packet[13] = SCE_GS_TEXFLUSH;
    packet[14] = ((unsigned long)(width - 1) << 16) | ((unsigned long)(height - 1) << 48);
    packet[15] = SCE_GS_SCISSOR_1;
    packet[16] = 0x60;
    packet[17] = SCE_GS_TEX1_1;
    packet[18] = texBase | ((unsigned long)texBufWidth << 14) | ((unsigned long)54530 << 19);
    packet[19] = SCE_GS_TEX0_1;
    packet[20] = 0xA | ((unsigned long)u << 4) | ((unsigned long)(u + uWidth - 1) << 14) | ((unsigned long)v << 24) |
                 ((unsigned long)(v + vHeight - 1) << 34);
    packet[21] = SCE_GS_CLAMP_1;
    packet += 22;
    packet[0] = 0x116;
    packet[1] = 0;
    packet[2] = grey | ((unsigned long)grey << 8) | ((unsigned long)grey << 16) | 0x3F80000080000000;
    packet[3] = SCE_GS_RGBAQ;
    packet += 4;
    *upload = ring->FlushTo(reinterpret_cast<char*>(packet), 4);

    packet = reinterpret_cast<unsigned long*>(ring->GetBuffer(*upload, -1, 0));
    x1 = 0x200;
    x0 = 0;
    for (int i = 0; i < cols; i++) {
        int ua = uStart + x0 * uRange / xEnd;
        int ub = uStart + x1 * uRange / xEnd;
        packet[0] = (ua - offset) | ((unsigned long)(vStart - offset) << 16);
        packet[1] = SCE_GS_UV;
        packet[2] = x0;
        packet[3] = SCE_GS_XYZ2;
        packet[4] = (ub - offset) | ((unsigned long)(vEnd - offset) << 16);
        packet[5] = SCE_GS_UV;
        packet[6] = x1 | ((unsigned long)(height << 4) << 16);
        packet[7] = SCE_GS_XYZ2;
        x0 += 0x200;
        x1 = (x1 + 0x200 < xEnd) ? x1 + 0x200 : xEnd;
        packet += 8;
    }
    packet[0] = 0x156;
    packet[1] = 0;
    packet += 2;
    *upload = ring->FlushTo(reinterpret_cast<char*>(packet), 4);
    if (passes < 2) {
        return;
    }

    packet = reinterpret_cast<unsigned long*>(ring->GetBuffer(*upload, -1, 0));
    x1 = 0x200;
    x0 = 0;
    for (int i = 0; i < cols; i++) {
        int ua = uStart + x0 * uRange / xEnd;
        int ub = uStart + x1 * uRange / xEnd;
        packet[0] = (ua + offset) | ((unsigned long)(vStart + offset) << 16);
        packet[1] = SCE_GS_UV;
        packet[2] = x0;
        packet[3] = SCE_GS_XYZ2;
        packet[4] = (ub + offset) | ((unsigned long)(vEnd + offset) << 16);
        packet[5] = SCE_GS_UV;
        packet[6] = x1 | ((unsigned long)(height << 4) << 16);
        packet[7] = SCE_GS_XYZ2;
        x0 += 0x200;
        x1 = (x1 + 0x200 < xEnd) ? x1 + 0x200 : xEnd;
        packet += 8;
    }
    *upload = ring->FlushTo(reinterpret_cast<char*>(packet), 4);
    if (passes < 3) {
        return;
    }

    packet = reinterpret_cast<unsigned long*>(ring->GetBuffer(*upload, -1, 0));
    x1 = 0x200;
    x0 = 0;
    for (int i = 0; i < cols; i++) {
        int ua = uStart + x0 * uRange / xEnd;
        int ub = uStart + x1 * uRange / xEnd;
        packet[0] = (ua + offset) | ((unsigned long)(vStart - offset) << 16);
        packet[1] = SCE_GS_UV;
        packet[2] = x0;
        packet[3] = SCE_GS_XYZ2;
        packet[4] = (ub + offset) | ((unsigned long)(vEnd - offset) << 16);
        packet[5] = SCE_GS_UV;
        packet[6] = x1 | ((unsigned long)(height << 4) << 16);
        packet[7] = SCE_GS_XYZ2;
        x0 += 0x200;
        x1 = (x1 + 0x200 < xEnd) ? x1 + 0x200 : xEnd;
        packet += 8;
    }
    *upload = ring->FlushTo(reinterpret_cast<char*>(packet), 4);
    if (passes < 4) {
        return;
    }

    packet = reinterpret_cast<unsigned long*>(ring->GetBuffer(*upload, -1, 0));
    x0 = 0;
    x1 = 0x200;
    for (int i = 0; i < cols; i++) {
        int ua = uStart + x0 * uRange / xEnd;
        int ub = uStart + x1 * uRange / xEnd;
        packet[0] = (ua - offset) | ((unsigned long)(vStart + offset) << 16);
        packet[1] = SCE_GS_UV;
        packet[2] = x0;
        packet[3] = SCE_GS_XYZ2;
        packet[4] = (ub - offset) | ((unsigned long)(vEnd + offset) << 16);
        packet[5] = SCE_GS_UV;
        packet[6] = x1 | ((unsigned long)(height << 4) << 16);
        packet[7] = SCE_GS_XYZ2;
        x0 += 0x200;
        x1 = (x1 + 0x200 < xEnd) ? x1 + 0x200 : xEnd;
        packet += 8;
    }
    *upload = ring->FlushTo(reinterpret_cast<char*>(packet), 4);
}
#endif

INCLUDE_ASM("render/ps2glow", QueueGreySubtract__15cPS2GraphicsManiiiiiPPc);
#ifdef SKIP_ASM
// Ported from DevvyDont's cPS2GraphicsMan_queueGreySubtract. Queues a GS pass that subtracts a grey level from a
// frame-buffer area and scales what is left: (Cd - grey) * alpha / 128 (FRAME_1 24-bit with alpha masked, ALPHA
// (Cd - Cs) * FIX with FIX = alpha, PRIM 0x146 in the grey colour). It draws width / 32 sprites covering width by
// height. A width below 32 makes the strip count 0 (and the step a division by zero).
void cPS2GraphicsMan::QueueGreySubtract(int frameAddr, int width, int height, int grey, int alpha, char** upload)
{
    int cols = width / 32;
    int step = (width / cols) << 4;
    tScratchpadRing* ring = SPRMan;
    unsigned long* packet = reinterpret_cast<unsigned long*>(ring->GetBuffer(*upload, -1, 0));
    int frameWidth = width / 64;
    if (frameWidth <= 0) {
        frameWidth = 1;
    }
    packet[0] = (cols * 2 + 7) | DMA_TAG_CNT;
    packet[1] = 0;
    packet += 2;
    packet[0] = SCE_GIF_SET_TAG(cols * 2 + 6, 0, 0, 0, SCE_GIF_PACKED, 1);
    packet[1] = SCE_GIF_PACKED_AD;
    packet[2] = (frameAddr >> 5) | ((unsigned long)frameWidth << 16) | 0xFF00000001000000;
    packet[3] = SCE_GS_FRAME_1;
    packet[4] = 0;
    packet[5] = SCE_GS_XYOFFSET_1;
    packet[6] = 0xA1 | ((unsigned long)alpha << 32);
    packet[7] = SCE_GS_ALPHA_1;
    packet[8] = 0;
    packet[9] = SCE_GS_TEXFLUSH;
    packet += 10;
    packet[0] = 0x146;
    packet[1] = 0;
    packet[2] = grey | ((unsigned long)grey << 8) | ((unsigned long)grey << 16) | 0x3F80000080000000;
    packet[3] = SCE_GS_RGBAQ;
    packet += 4;
    int x0 = 0;
    int x1 = step;
    for (int i = 0; i < cols; i++) {
        packet[0] = x0;
        packet[1] = SCE_GS_XYZ2;
        packet[2] = x1 | ((unsigned long)(height << 4) << 16);
        packet[3] = SCE_GS_XYZ2;
        x0 += step;
        x1 += step;
        packet += 4;
    }
    *upload = ring->FlushTo(reinterpret_cast<char*>(packet), 4);
}
#endif

INCLUDE_ASM("render/ps2glow", QueueTextureAdd__15cPS2GraphicsManiiiiiiiiiiPPc);
#ifdef SKIP_ASM
// Ported from DevvyDont's queueTextureAdd.
void cPS2GraphicsMan::QueueTextureAdd(int texBase, int texWidth, int texHeight, int frameAddr, int x, int y, int width,
                                    int height, int grey, int alpha, char** upload)
{
    int cols = width / 32;
    int step = (texWidth / cols) << 4;
    tScratchpadRing* ring = SPRMan;
    int zPage = ZBufferPage;
    unsigned long* packet = reinterpret_cast<unsigned long*>(ring->GetBuffer(*upload, -1, 0));
    packet[0] = (cols * 4 + 13) | DMA_TAG_CNT;
    packet[1] = 0;
    packet += 2;
    packet[0] = SCE_GIF_SET_TAG(cols * 4 + 12, 0, 0, 0, SCE_GIF_PACKED, 1);
    packet[1] = SCE_GIF_PACKED_AD;
    unsigned long frame = frameAddr >> 5;
    unsigned long* frameWord = packet + 2;
    if (GetScreenWidth() >> 6) {
        frame = frame | (static_cast<unsigned long>(GetScreenWidth() >> 6) << 16) | 0xFF00000001000000;
    } else {
        frame = frame | 0xFF00000001010000;
    }
    *frameWord = frame;
    int textureWidth = texWidth / 64;
    if (textureWidth <= 0) {
        textureWidth = 1;
    }
    packet[3] = SCE_GS_FRAME_1;
    packet[4] = (zPage | 0x1000000) | (static_cast<unsigned long>(0x8000) << 17);
    packet[5] = SCE_GS_ZBUF_1;
    packet[6] = 0x30000;
    packet[7] = SCE_GS_TEST_1;
    packet[8] = 0;
    packet[9] = SCE_GS_XYOFFSET_1;
    packet[10] = 0x29 | (static_cast<unsigned long>(alpha) << 32);
    packet[11] = SCE_GS_ALPHA_1;
    packet[12] = 0;
    packet[13] = SCE_GS_TEXFLUSH;
    packet[14] = x | (static_cast<unsigned long>(x + width - 1) << 16) | (static_cast<unsigned long>(y) << 32)
                 | (static_cast<unsigned long>(y + height - 1) << 48);
    packet[15] = SCE_GS_SCISSOR_1;
    packet[16] = 0x60;
    packet[17] = SCE_GS_TEX1_1;
    packet[18] = texBase | (static_cast<unsigned long>(textureWidth) << 14) | (static_cast<unsigned long>(54530) << 19);
    packet[19] = SCE_GS_TEX0_1;
    packet[20] = 0xA | (static_cast<unsigned long>(texWidth - 1) << 14) | (static_cast<unsigned long>(texHeight - 1) << 34);
    packet[21] = SCE_GS_CLAMP_1;
    packet[22] = 0x156;
    packet[23] = SCE_GS_PRIM;
    packet[24] = grey | (static_cast<unsigned long>(grey) << 8) | (static_cast<unsigned long>(grey) << 16)
                 | (static_cast<unsigned long>(grey) << 24) | 0x3F80000000000000;
    packet[25] = SCE_GS_RGBAQ;
    packet += 26;
    int u0 = 8;
    int u1 = step + 8;
    int x0 = x << 4;
    for (int i = 0; i < cols; i++) {
        packet[0] = u0;
        packet[1] = SCE_GS_UV;
        packet[2] = x0 | (static_cast<unsigned long>(y << 4) << 16);
        packet[3] = SCE_GS_XYZ2;
        packet[4] = u1 | (static_cast<unsigned long>(texHeight << 4) << 16);
        packet[5] = SCE_GS_UV;
        packet[6] = (x0 + 0x200) | (static_cast<unsigned long>((y + height) << 4) << 16);
        packet[7] = SCE_GS_XYZ2;
        x0 += 0x200;
        u0 += step;
        u1 += step;
        packet += 8;
    }
    *upload = ring->FlushTo(reinterpret_cast<char*>(packet), 4);
}
#endif

INCLUDE_ASM("render/ps2glow", CopyGlowSettings__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::CopyGlowSettings(int index)
{
    tLightGlowState* state = &LightGlowStates[index];
    state->MinIntensity = cLightGlow::PS2MinIntensity();
    state->ModIntensity = cLightGlow::PS2ModIntensity();
    state->CopyIntensity = cLightGlow::PS2CopyIntensity();
    state->FrameSrcScale = cLightGlow::PS2FrameSrcScale();
    state->FrameDstScale = cLightGlow::PS2FrameDstScale();
    state->IntensityTex2 = cLightGlow::PS2IntensityTex2();
    state->IntensityTex3 = cLightGlow::PS2IntensityTex3();
}
#endif

INCLUDE_ASM("render/ps2glow", QueueGlowPass__15cPS2GraphicsManiPPUlPPc);
#ifdef SKIP_ASM
// The light glow (bloom) pass for view index: captures the view into a small texture, subtracts the threshold,
// then blurs it down three times, adding each level back over the view, and restores FRAME and XYOFFSET.
// Ported from DevvyDont's queueLightGlowPass.
void cPS2GraphicsMan::QueueGlowPass(int index, unsigned long** chain, char** upload)
{
    if (cLightGlow::m_Enable == 0) {
        return;
    }
    if (cLightGlow::m_OverrideWP != 0) {
        CopyGlowSettings(index);
    }
    tLightGlowState* glow = &LightGlowStates[index];
    int alpha[4] = {
        static_cast<int>(cLightGlow::m_PS2IntensityTex0 * 127.5f),
        static_cast<int>(cLightGlow::m_PS2IntensityTex1 * 127.5f),
        static_cast<int>(glow->IntensityTex2 * 127.5f),
        static_cast<int>(glow->IntensityTex3 * 127.5f),
    };
    if (alpha[3] == 0 && alpha[2] == 0 && alpha[1] == 0 && alpha[0] == 0) {
        return;
    }
    int base = ZBufferPage << 5;
    int buffers[2];
    buffers[0] = base;
    buffers[1] = base + 0x400;
    int offset = static_cast<int>(cLightGlow::m_PS2JitterTex * 16.0f);
    int source = base;
    int texHeight = 1 << cLightGlow::m_PS2CaptureSize;
    int texWidth = texHeight;
    int x = SavedScissor[index].X;
    int y = SavedScissor[index].Y;
    int width = SavedScissor[index].W;
    int framePage = FrameBufferPage;
    int height = SavedScissor[index].H;
    int screenWidth = GetScreenWidth();
    int frameAddr = framePage << 5;
    QueueOffsetBlur(frameAddr, screenWidth, x, y, width, height, source, glow->FrameSrcScale * 127.5f, texWidth,
                  texHeight, 0, 1, upload);
    QueueGreySubtract(source, texWidth, texHeight, static_cast<int>(glow->MinIntensity * 127.5f),
                  static_cast<int>(cLightGlow::m_PS2ModIntensity * 127.5f), upload);
    for (int i = 0; i < 3; i++) {
        if (alpha[i] != 0) {
            QueueTextureAdd(source, texWidth, texHeight, frameAddr, x, y, width, height, alpha[i],
                          static_cast<int>(glow->FrameDstScale * 127.5f), upload);
        }
        int previous = source;
        int previousWidth = texWidth;
        int previousHeight = texHeight;
        source = buffers[(i + 1) & 1];
        texWidth >>= 1;
        texHeight >>= 1;
        QueueOffsetBlur(previous, previousWidth, 0, 0, previousWidth, previousHeight, source,
                      glow->CopyIntensity * 127.5f, texWidth, texHeight, offset, 4, upload);
    }
    if (alpha[3] != 0) {
        QueueTextureAdd(source, texWidth, texHeight, frameAddr, x, y, width, height, alpha[3],
                      static_cast<int>(glow->FrameDstScale * 127.5f), upload);
    }
    unsigned long* packet = UNCACHED_ACCEL(unsigned long*, *upload);
    unsigned int full = 0x1000;
    int offsetX = ((full - GetScreenWidth()) >> 1) << 4;
    int offsetY = ((full - GetScreenHeight()) >> 1) << 4;
    packet[0] = DMA_TAG_CNT | 3;
    packet[1] = 0;
    packet[2] = SCE_GIF_SET_TAG(2, 1, 0, 0, SCE_GIF_PACKED, 1);
    packet[3] = SCE_GIF_PACKED_AD;
    packet[4] = framePage | (static_cast<unsigned long>(GetScreenWidth() >> 6) << 16);
    packet[5] = SCE_GS_FRAME_1;
    packet[6] = offsetX | (static_cast<unsigned long>(offsetY) << 32);
    packet[7] = SCE_GS_XYOFFSET_1;
    packet += 8;
    *upload = reinterpret_cast<char*>(reinterpret_cast<unsigned int>(packet) & 0x0FFFFFFF);
    mTexMan->appendUploadPacket(*chain);
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
int gGlowFogTableBuilt[2] = {0, 0};
#endif
int cLightGlow::m_Enable = 1;
int cLightGlow::m_OverrideWP = 0;
int cLightGlow::m_PS2CaptureSize = 8;
float cLightGlow::m_PS2MinIntensity = 1.0f;
float cLightGlow::m_PS2ModIntensity = 1.0f;
float cLightGlow::m_PS2CopyIntensity = 1.0f;
float cLightGlow::m_PS2FrameSrcScale = 1.0f;
float cLightGlow::m_PS2FrameDstScale = 1.0f;
float cLightGlow::m_PS2IntensityTex0 = 0.0f;
float cLightGlow::m_PS2IntensityTex1 = 0.0f;
float cLightGlow::m_PS2IntensityTex2 = 0.0f;
float cLightGlow::m_PS2IntensityTex3 = 0.0f;
float cLightGlow::m_PS2JitterTex = 2.0f;
int cLightGlow::m_PS2ShowTextures = 0;
float cLightGlow::m_Size = 1.0f;
float cLightGlow::m_Cutoff = 0.0f;
float cLightGlow::m_ColourPower = 1.0f;
float cLightGlow::m_ColourScale = 0.0f;
float cLightGlow::m_ColourAmbient = 0.0f;
float cLightGlow::m_SizePower = 1.0f;
float cLightGlow::m_SizeScale = 0.0f;
float cLightGlow::m_SizeAmbient = 0.0f;
float cLightGlow::m_FadeRate = 0.0f;
int cLightGlow::m_ClearAlpha = 255;
float cLightGlow::m_IntensityR = 0.299f;
float cLightGlow::m_IntensityG = 0.587f;
float cLightGlow::m_IntensityB = 0.114f;
float cLightGlow::m_IntensityA = 0.0f;
float cLightGlow::m_IntensityScale = 0.3333f;
int cLightGlow::m_Texture = 0;
#endif
