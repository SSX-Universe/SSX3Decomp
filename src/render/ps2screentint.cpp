// descriptive file name: after the PSP build's pspscreentint.cpp. cPS2TexMan's swizzle helpers and cPS2GraphicsMan's
// screen-tint passes, between render/visualeffectstest and render/renderToggles in retail; one .data piece (the swizzle
// tables, 0x44B9E0-0x44C1DF).
#include "common.h"
#include "render/bxps2tex.h"

// .data
unsigned int kSwizzle4Order[256] = {0x0, 0x44, 0x8, 0x4C, 0x10, 0x54, 0x18, 0x5C, 0x1, 0x45, 0x9, 0x4D, 0x11, 0x55, 0x19, 0x5D, 0x2, 0x46, 0xA, 0x4E, 0x12, 0x56, 0x1A, 0x5E, 0x3, 0x47, 0xB, 0x4F, 0x13, 0x57, 0x1B, 0x5F, 0x4, 0x40, 0xC, 0x48, 0x14, 0x50, 0x1C, 0x58, 0x5, 0x41, 0xD, 0x49, 0x15, 0x51, 0x1D, 0x59, 0x6, 0x42, 0xE, 0x4A, 0x16, 0x52, 0x1E, 0x5A, 0x7, 0x43, 0xF, 0x4B, 0x17, 0x53, 0x1F, 0x5B, 0x20, 0x64, 0x28, 0x6C, 0x30, 0x74, 0x38, 0x7C, 0x21, 0x65, 0x29, 0x6D, 0x31, 0x75, 0x39, 0x7D, 0x22, 0x66, 0x2A, 0x6E, 0x32, 0x76, 0x3A, 0x7E, 0x23, 0x67, 0x2B, 0x6F, 0x33, 0x77, 0x3B, 0x7F, 0x24, 0x60, 0x2C, 0x68, 0x34, 0x70, 0x3C, 0x78, 0x25, 0x61, 0x2D, 0x69, 0x35, 0x71, 0x3D, 0x79, 0x26, 0x62, 0x2E, 0x6A, 0x36, 0x72, 0x3E, 0x7A, 0x27, 0x63, 0x2F, 0x6B, 0x37, 0x73, 0x3F, 0x7B, 0x4, 0x40, 0xC, 0x48, 0x14, 0x50, 0x1C, 0x58, 0x5, 0x41, 0xD, 0x49, 0x15, 0x51, 0x1D, 0x59, 0x6, 0x42, 0xE, 0x4A, 0x16, 0x52, 0x1E, 0x5A, 0x7, 0x43, 0xF, 0x4B, 0x17, 0x53, 0x1F, 0x5B, 0x0, 0x44, 0x8, 0x4C, 0x10, 0x54, 0x18, 0x5C, 0x1, 0x45, 0x9, 0x4D, 0x11, 0x55, 0x19, 0x5D, 0x2, 0x46, 0xA, 0x4E, 0x12, 0x56, 0x1A, 0x5E, 0x3, 0x47, 0xB, 0x4F, 0x13, 0x57, 0x1B, 0x5F, 0x24, 0x60, 0x2C, 0x68, 0x34, 0x70, 0x3C, 0x78, 0x25, 0x61, 0x2D, 0x69, 0x35, 0x71, 0x3D, 0x79, 0x26, 0x62, 0x2E, 0x6A, 0x36, 0x72, 0x3E, 0x7A, 0x27, 0x63, 0x2F, 0x6B, 0x37, 0x73, 0x3F, 0x7B, 0x20, 0x64, 0x28, 0x6C, 0x30, 0x74, 0x38, 0x7C, 0x21, 0x65, 0x29, 0x6D, 0x31, 0x75, 0x39, 0x7D, 0x22, 0x66, 0x2A, 0x6E, 0x32, 0x76, 0x3A, 0x7E, 0x23, 0x67, 0x2B, 0x6F, 0x33, 0x77, 0x3B, 0x7F};

unsigned int kSwizzle8Order[128] = {0x0, 0x24, 0x8, 0x2C, 0x1, 0x25, 0x9, 0x2D, 0x2, 0x26, 0xA, 0x2E, 0x3, 0x27, 0xB, 0x2F, 0x4, 0x20, 0xC, 0x28, 0x5, 0x21, 0xD, 0x29, 0x6, 0x22, 0xE, 0x2A, 0x7, 0x23, 0xF, 0x2B, 0x10, 0x34, 0x18, 0x3C, 0x11, 0x35, 0x19, 0x3D, 0x12, 0x36, 0x1A, 0x3E, 0x13, 0x37, 0x1B, 0x3F, 0x14, 0x30, 0x1C, 0x38, 0x15, 0x31, 0x1D, 0x39, 0x16, 0x32, 0x1E, 0x3A, 0x17, 0x33, 0x1F, 0x3B, 0x4, 0x20, 0xC, 0x28, 0x5, 0x21, 0xD, 0x29, 0x6, 0x22, 0xE, 0x2A, 0x7, 0x23, 0xF, 0x2B, 0x0, 0x24, 0x8, 0x2C, 0x1, 0x25, 0x9, 0x2D, 0x2, 0x26, 0xA, 0x2E, 0x3, 0x27, 0xB, 0x2F, 0x14, 0x30, 0x1C, 0x38, 0x15, 0x31, 0x1D, 0x39, 0x16, 0x32, 0x1E, 0x3A, 0x17, 0x33, 0x1F, 0x3B, 0x10, 0x34, 0x18, 0x3C, 0x11, 0x35, 0x19, 0x3D, 0x12, 0x36, 0x1A, 0x3E, 0x13, 0x37, 0x1B, 0x3F};
unsigned int kSwizzleBlockOrderA[32] = {0x0, 0x2, 0x8, 0xA, 0x1, 0x3, 0x9, 0xB, 0x4, 0x6, 0xC, 0xE, 0x5, 0x7, 0xD, 0xF, 0x10, 0x12, 0x18, 0x1A, 0x11, 0x13, 0x19, 0x1B, 0x14, 0x16, 0x1C, 0x1E, 0x15, 0x17, 0x1D, 0x1F};
unsigned int kSwizzleColumnOrderA[32] = {0x0, 0x1, 0x4, 0x5, 0x10, 0x11, 0x14, 0x15, 0x2, 0x3, 0x6, 0x7, 0x12, 0x13, 0x16, 0x17, 0x8, 0x9, 0xC, 0xD, 0x18, 0x19, 0x1C, 0x1D, 0xA, 0xB, 0xE, 0xF, 0x1A, 0x1B, 0x1E, 0x1F};
unsigned int kSwizzleBlockOrderB[32] = {0x0, 0x1, 0x4, 0x5, 0x10, 0x11, 0x14, 0x15, 0x2, 0x3, 0x6, 0x7, 0x12, 0x13, 0x16, 0x17, 0x8, 0x9, 0xC, 0xD, 0x18, 0x19, 0x1C, 0x1D, 0xA, 0xB, 0xE, 0xF, 0x1A, 0x1B, 0x1E, 0x1F};
unsigned int kSwizzleColumnOrderB[32] = {0x0, 0x1, 0x4, 0x5, 0x10, 0x11, 0x14, 0x15, 0x2, 0x3, 0x6, 0x7, 0x12, 0x13, 0x16, 0x17, 0x8, 0x9, 0xC, 0xD, 0x18, 0x19, 0x1C, 0x1D, 0xA, 0xB, 0xE, 0xF, 0x1A, 0x1B, 0x1E, 0x1F};
INCLUDE_ASM("render/ps2screentint", Swizzle4Block__10cPS2TexManPUcT1);
#ifdef SKIP_ASM
// Swizzles four 64-byte blocks of 4-bit texels through the kSwizzle4Order nibble order (the odd blocks use its
// second half), two nibbles per output byte (unnamed).
int cPS2TexMan::Swizzle4Block(unsigned char* src, unsigned char* dst)
{
    unsigned int n = 0;
    unsigned int i;
    unsigned char* block = src;
    for (i = 0; i < 4; i++) {
        unsigned int k = (i & 1) << 7;
        unsigned int j;
        for (j = 0; j < 16; j++) {
            const unsigned int* order = &kSwizzle4Order[k];
            unsigned int m;
            for (m = 0; m < 4; m++) {
                unsigned int index = *order++;
                int loShift = (index & 1) * 4;
                unsigned int byte = index >> 1;
                unsigned char* loSrc = &block[byte];
                index = *order++;
                k += 2;
                int hiShift = (index & 1) * 4;
                byte = index >> 1;
                int lo = (*loSrc & (0xF << loShift)) >> loShift;
                unsigned char hi = (block[byte] & (0xF << hiShift)) >> hiShift;
                dst[n] = lo | ((hi * 0x10) & ~0xF);
                n++;
            }
        }
        block += 0x40;
    }
    return 0;
}
#endif

#include "render/bxps2tex.h"

// .data

INCLUDE_ASM("render/ps2screentint", Swizzle8Block__10cPS2TexManPUcT1);
#ifdef SKIP_ASM
// Swizzles four 64-byte blocks through the kSwizzle8Order byte order (the odd blocks use its second half) (unnamed).
int cPS2TexMan::Swizzle8Block(unsigned char* src, unsigned char* dst)
{
    int n = 0;
    for (unsigned int i = 0; i < 4; i++) {
        unsigned int k = (i & 1) * 64;
        for (unsigned int j = 0; j < 16; j++) {
            for (unsigned int m = 0; m < 4; m++) {
                dst[n++] = src[kSwizzle8Order[k++]];
            }
        }
        src += 64;
    }
    return 0;
}
#endif

#include "render/bxps2tex.h"
#include <string.h>

// .data

INCLUDE_ASM("render/ps2screentint", Swizzle4Tile__10cPS2TexManiiPUcT3);
#ifdef SKIP_ASM
// A row of a swizzle block, copied whole (no source name).
struct tSwizzleRow16 {
    unsigned char b[16];
};

struct tTexRow32 {
    unsigned char b[32];
};

// Rearranges a 4-bit texture tile block by block: block (x, y) of the source goes through Swizzle4Block and lands in
// the slot the two tables give (unnamed). The row pitches are fixed (0x40 in, 0x100 out).
int cPS2TexMan::Swizzle4Tile(int width, int height, unsigned char* src, unsigned char* dst)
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
    memset(block, 0, sizeof(block));
    memset(out, 0, sizeof(out));
    for (i = 0; i < blocksY; i++) {
        for (j = 0; j < blocksX; j++) {
            int id = kSwizzleBlockOrderA[i * blocksX + j];
            tSwizzleRow16* srcRow = reinterpret_cast<tSwizzleRow16*>(src + (i * 16) * srcPitch + j * 16);
            tSwizzleRow16* blockRow = reinterpret_cast<tSwizzleRow16*>(block);
            for (k = 0; k < 16; k++) {
                *blockRow = *srcRow;
                blockRow++;
                srcRow += 4;
            }
            Swizzle4Block(block, out);
            tTexRow32* outRow = reinterpret_cast<tTexRow32*>(out);
            tTexRow32* dstRow = reinterpret_cast<tTexRow32*>(dst + (slotY[id] * 8) * dstPitch + slotX[id] * 32);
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

#include "render/bxps2tex.h"
#include <string.h>

// .data

INCLUDE_ASM("render/ps2screentint", Swizzle8Tile__10cPS2TexManiiPUcT3);
#ifdef SKIP_ASM
// A row of a swizzle block, copied whole (no source name).
// Rearranges a 8-bit texture tile block by block: block (x, y) of the source goes through Swizzle8Block and lands in
// the slot the two tables give (unnamed). The row pitches are fixed (0x80 in, 0x100 out).
int cPS2TexMan::Swizzle8Tile(int width, int height, unsigned char* src, unsigned char* dst)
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
    memset(block, 0, sizeof(block));
    memset(out, 0, sizeof(out));
    for (i = 0; i < blocksY; i++) {
        for (j = 0; j < blocksX; j++) {
            int id = kSwizzleBlockOrderB[i * blocksX + j];
            tSwizzleRow16* srcRow = reinterpret_cast<tSwizzleRow16*>(src + (i * 16) * srcPitch + j * 16);
            tSwizzleRow16* blockRow = reinterpret_cast<tSwizzleRow16*>(block);
            for (k = 0; k < 16; k++) {
                *blockRow = *srcRow;
                blockRow++;
                srcRow += 8;
            }
            Swizzle8Block(block, out);
            tTexRow32* outRow = reinterpret_cast<tTexRow32*>(out);
            tTexRow32* dstRow = reinterpret_cast<tTexRow32*>(dst + (slotY[id] * 8) * dstPitch + slotX[id] * 32);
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

#include "render/bxps2tex.h"
#include <string.h>

INCLUDE_ASM("render/ps2screentint", Swizzle4__10cPS2TexManiiPUcT3);
#ifdef SKIP_ASM
// Rearranges a whole 4-bit texture in 128x128 tiles through Swizzle4Tile (unnamed; no caller). Returns -1 when a
// side is not a power of two up to 1024.
int cPS2TexMan::Swizzle4(int width, int height, unsigned char* src, unsigned char* dst)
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
    memset(tile, 0, sizeof(tile));
    memset(out, 0, sizeof(out));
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
            Swizzle4Tile(0x80, 0x80, tile, out);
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

#include "render/bxps2tex.h"
#include <string.h>

INCLUDE_ASM("render/ps2screentint", Swizzle8__10cPS2TexManiiPcT3);
#ifdef SKIP_ASM
// Rearranges a whole 8-bit texture in 128x64 tiles through Swizzle8Tile (unnamed). Returns -1 when a side is
// not a power of two up to 1024.
int cPS2TexMan::Swizzle8(int width, int height, char* buffer, char* data)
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
    memset(tile, 0, sizeof(tile));
    memset(out, 0, sizeof(out));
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
            Swizzle8Tile(0x80, 0x40, tile, out);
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

#include "render/ps2graphicsman.h"
#include "render/screentint.h"

INCLUDE_ASM("render/ps2screentint", SaveScreenTint__15cPS2GraphicsMani);
#ifdef SKIP_ASM
void cPS2GraphicsMan::SaveScreenTint(int index)
{
    tScreenTintState* state = &ScreenTintStates[index];
    state->ColourR = cScreenTint::ColourR();
    state->ColourG = cScreenTint::ColourG();
    state->ColourB = cScreenTint::ColourB();
    state->FillR = cScreenTint::FillR();
    state->FillG = cScreenTint::FillG();
    state->FillB = cScreenTint::FillB();
}
#endif

#include "render/ps2graphicsman.h"
#include "render/ps2scratchpad.h"
#include "render/bxps2tex.h"
#include "render/screentint.h"

INCLUDE_ASM("render/ps2screentint", QueueScreenTintPass__15cPS2GraphicsManiPPUlPPc);
#ifdef SKIP_ASM
// Queues the screen tint pass of the view on the scratchpad ring (devvy: queueScreenTintPass): nothing when the tint
// is off or still at its neutral setting (colour 1, 1, 1 and fill 0, 0, 0), refreshing the view's setting from the
// statics first when OverrideWP is set.
void cPS2GraphicsMan::QueueScreenTintPass(int index, unsigned long** chain, char** upload)
{
    if (cScreenTint::Enable() == 0) {
        return;
    }
    if (cScreenTint::OverrideWP() != 0) {
        SaveScreenTint(index);
    }
    tScreenTintState* state = &ScreenTintStates[index];
    if (state->ColourR == 1.0f && state->ColourG == 1.0f && state->ColourB == 1.0f && state->FillR == 0.0f &&
        state->FillG == 0.0f && state->FillB == 0.0f) {
        return;
    }
    tScratchpadRing* ring = SPRMan;
    char* packet = ring->GetBuffer(*upload, -1, 0);
    DrawScreenTintPass(index, &packet);
    *upload = ring->FlushTo(packet, 4);
    mTexMan->appendUploadPacket(*chain);
}
#endif

#include "render/ps2graphicsman.h"
#include "libgraph.h"

INCLUDE_ASM("render/ps2screentint", DrawScreenTintPass__15cPS2GraphicsManiPPc);
#ifdef SKIP_ASM
// The screen tint pass's draw (queued by QueueScreenTintPass): a GIF packet that multiplies view index's saved scissor
// rectangle by its tint colour (the frame buffer redrawn through itself in 32-pixel strips, modulated by the colour)
// and, when any fill channel is above zero, adds the fill colour over it in a second set of strips. Then it restores
// FRAME, XYOFFSET and the current scissor; the DMA tag goes in front. Advances *packet.
// 97.4%: only the order of a few instructions at the start differs (docs/problematic_functions.md).
void cPS2GraphicsMan::DrawScreenTintPass(int index, char** packet)
{
    tScreenTintState* tint = &ScreenTintStates[index];
    int x, y, width, height, left, u, framePage, zPage, fillR, fillG, fillB;
    framePage = FrameBufferPage;
    zPage = ZBufferPage;
    fillR = static_cast<int>(tint->FillR * 127.5f);
    fillG = static_cast<int>(tint->FillG * 127.5f);
    fillB = static_cast<int>(tint->FillB * 127.5f);
    height = SavedScissor[index].H;
    width = SavedScissor[index].W;
    x = SavedScissor[index].X;
    y = SavedScissor[index].Y;
    left = u = x;
    int offsetX = (((0x1000 - width) / 2) + x) << 4;
    int offsetY = (((0x1000 - height) / 2) + y) << 4;
    int columns = width / 32;
    int fill = 0;
    if (fillR > 0 || fillG > 0 || fillB > 0) {
        fill = 1;
    }
    unsigned long* p = reinterpret_cast<unsigned long*>(*packet);
    p += 2;
    p[0] = (columns * 4 + (10 + (columns * 2 + 3) * fill)) | SCE_GIF_SET_TAG(0, 0, 0, 0, SCE_GIF_PACKED, 1);
    p[1] = SCE_GIF_PACKED_AD;
    unsigned int frameWidth = GetScreenWidth() >> 6;
    p[2] = static_cast<unsigned long>(static_cast<unsigned int>(framePage)) | (static_cast<unsigned long>(frameWidth) << 16);
    p[3] = SCE_GS_FRAME_1;
    p[4] = static_cast<unsigned long>(static_cast<unsigned int>(zPage | 0x1000000))
           | (static_cast<unsigned long>(0x8000) << 17);
    p[5] = SCE_GS_ZBUF_1;
    p[6] = 0x30000;
    p[7] = SCE_GS_TEST_1;
    p[8] = offsetX | (static_cast<unsigned long>(offsetY) << 32);
    p[9] = SCE_GS_XYOFFSET_1;
    p[10] = x | (static_cast<unsigned long>(x + width - 1) << 16) | (static_cast<unsigned long>(y) << 32)
            | (static_cast<unsigned long>(y + height - 1) << 48);
    p[11] = SCE_GS_SCISSOR_1;
    p[12] = 5;
    p[13] = SCE_GS_CLAMP_1;
    p[14] = 0;
    p[15] = SCE_GS_TEX1_1;
    unsigned int textureWidth = GetScreenWidth() >> 6;
    p[16] = static_cast<unsigned long>(static_cast<unsigned int>(framePage << 5))
            | (static_cast<unsigned long>(textureWidth) << 14) | (static_cast<unsigned long>(0xD500) << 19);
    p[17] = SCE_GS_TEX0_1;
    p[18] = 0x116;
    p[19] = SCE_GS_PRIM;
    p[20] = static_cast<unsigned long>(static_cast<int>(tint->ColourR * 127.5f))
            | (static_cast<unsigned long>(static_cast<int>(tint->ColourG * 127.5f)) << 8)
            | (static_cast<unsigned long>(static_cast<int>(tint->ColourB * 127.5f)) << 16) | 0x3F80000080000000;
    p[21] = SCE_GS_RGBAQ;
    p += 22;
    for (int i = 0; i < columns; i++) {
        p[0] = ((u << 4) + 8) | (static_cast<unsigned long>((y << 4) + 8) << 16);
        p[1] = SCE_GS_UV;
        p[2] = ((left << 4) + offsetX) | (static_cast<unsigned long>(offsetY + (y << 4)) << 16)
               | (static_cast<unsigned long>(0xFFFF) << 32);
        p[3] = SCE_GS_XYZ2;
        p[4] = ((u << 4) + 0x208) | (static_cast<unsigned long>(((y + height) << 4) + 8) << 16);
        p[5] = SCE_GS_UV;
        p[6] = ((left << 4) + 0x200 + offsetX) | (static_cast<unsigned long>(offsetY + ((y + height) << 4)) << 16)
               | (static_cast<unsigned long>(0xFFFF) << 32);
        p[7] = SCE_GS_XYZ2;
        p += 8;
        u += 32;
        left += 32;
    }
    if (fill) {
        p[0] = 0x48;
        p[1] = SCE_GS_ALPHA_1;
        p[2] = 0x46;
        p[3] = SCE_GS_PRIM;
        p[4] = fillR | (static_cast<unsigned long>(fillG) << 8) | (static_cast<unsigned long>(fillB) << 16)
               | 0x3F80000080000000;
        p[5] = SCE_GS_RGBAQ;
        p += 6;
        u = x;
        for (int i = 0; i < columns; i++) {
            p[0] = ((u << 4) + offsetX) | (static_cast<unsigned long>(offsetY + (y << 4)) << 16)
                   | (static_cast<unsigned long>(0xFFFF) << 32);
            p[1] = SCE_GS_XYZ2;
            p[2] = ((u << 4) + 0x200 + offsetX) | (static_cast<unsigned long>(offsetY + ((y + height) << 4)) << 16)
                   | (static_cast<unsigned long>(0xFFFF) << 32);
            p[3] = SCE_GS_XYZ2;
            p += 4;
            u += 32;
        }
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
