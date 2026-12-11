#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_003905E8", DrawScreenTintPass__15cPS2GraphicsManiPPc);
#ifdef SKIP_ASM
// The screen tint pass's draw (queued by QueueScreenTintPass): a GIF packet that multiplies view index's saved scissor
// rectangle by its tint colour (the frame buffer redrawn through itself in 32-pixel strips, modulated by the colour)
// and, when any fill channel is above zero, adds the fill colour over it in a second set of strips. Then it restores
// FRAME, XYOFFSET and the current scissor; the DMA tag goes in front. Advances *packet.
void cPS2GraphicsMan::DrawScreenTintPass(int index, char** packet)
{
    tUnknownScreenTintState* tint = &Unknown6CA4[index];
    int framePage = Unknown5A84;
    int zPage = Unknown5A80;
    int bottom = Unknown59B0[index].H;
    int width = Unknown59B0[index].W;
    int x = Unknown59B0[index].X;
    int fillR = static_cast<int>(tint->FillR * 127.5f);
    int fillG = static_cast<int>(tint->FillG * 127.5f);
    int fillB = static_cast<int>(tint->FillB * 127.5f);
    int y = Unknown59B0[index].Y;
    int offsetY = (((0x1000 - bottom) / 2) + y) << 4;
    int offsetX = (((0x1000 - width) / 2) + x) << 4;
    int columns = width / 32;
    int left = x;
    int fill = 0;
    if (fillR > 0 || fillG > 0 || fillB > 0) {
        fill = 1;
    }
    unsigned long* p = reinterpret_cast<unsigned long*>(*packet);
    p += 2;
    p[0] = (columns * 4 + 10 + (columns * 2 + 3) * fill) | (static_cast<unsigned long>(0x8000) << 45);
    p[1] = 0xE;
    bottom += y;
    unsigned int frameWidth = GetScreenWidth() >> 6;
    p[2] = static_cast<unsigned long>(static_cast<unsigned int>(framePage)) | (static_cast<unsigned long>(frameWidth) << 16);
    p[3] = 0x4C; // FRAME_1
    p[4] = static_cast<unsigned long>(static_cast<unsigned int>(zPage | 0x1000000))
           | (static_cast<unsigned long>(0x8000) << 17);
    p[5] = 0x4E; // ZBUF_1
    p[6] = 0x30000;
    p[7] = 0x47; // TEST_1
    p[8] = offsetX | (static_cast<unsigned long>(offsetY) << 32);
    p[9] = 0x18; // XYOFFSET_1
    p[10] = x | (static_cast<unsigned long>(x + width - 1) << 16) | (static_cast<unsigned long>(y) << 32)
            | (static_cast<unsigned long>(bottom - 1) << 48);
    p[11] = 0x40; // SCISSOR_1
    p[12] = 5;
    p[13] = 8; // CLAMP_1
    p[14] = 0;
    p[15] = 0x14; // TEX1_1
    unsigned int textureWidth = GetScreenWidth() >> 6;
    p[16] = static_cast<unsigned long>(static_cast<unsigned int>(framePage << 5))
            | (static_cast<unsigned long>(textureWidth) << 14) | (static_cast<unsigned long>(0xD500) << 19);
    p[17] = 6; // TEX0_1
    p[18] = 0x116;
    p[19] = 0; // PRIM
    p[20] = static_cast<unsigned long>(static_cast<int>(tint->ColourR * 127.5f))
            | (static_cast<unsigned long>(static_cast<int>(tint->ColourG * 127.5f)) << 8)
            | (static_cast<unsigned long>(static_cast<int>(tint->ColourB * 127.5f)) << 16) | 0x3F80000080000000;
    p[21] = 1; // RGBAQ
    p += 22;
    for (int i = 0; i < columns; i++) {
        int u = (x << 4) + i * 0x200;
        int sx = (left << 4) + i * 0x200;
        p[0] = (u + 8) | (static_cast<unsigned long>((y << 4) + 8) << 16);
        p[1] = 3; // UV
        p[2] = (sx + offsetX) | (static_cast<unsigned long>(offsetY + (y << 4)) << 16)
               | (static_cast<unsigned long>(0xFFFF) << 32);
        p[3] = 5; // XYZ2
        p[4] = (u + 0x208) | (static_cast<unsigned long>((bottom << 4) + 8) << 16);
        p[5] = 3;
        p[6] = (sx + 0x200 + offsetX) | (static_cast<unsigned long>(offsetY + (bottom << 4)) << 16)
               | (static_cast<unsigned long>(0xFFFF) << 32);
        p[7] = 5;
        p += 8;
    }
    if (fill) {
        p[0] = 0x48;
        p[1] = 0x42; // ALPHA_1
        p[2] = 0x46;
        p[3] = 0; // PRIM
        p[4] = fillR | (static_cast<unsigned long>(fillG) << 8) | (static_cast<unsigned long>(fillB) << 16)
               | 0x3F80000080000000;
        p[5] = 1; // RGBAQ
        p += 6;
        for (int i = 0; i < columns; i++) {
            int u = (x << 4) + i * 0x200;
            p[0] = (u + offsetX) | (static_cast<unsigned long>(offsetY + (y << 4)) << 16)
                   | (static_cast<unsigned long>(0xFFFF) << 32);
            p[1] = 5; // XYZ2
            p[2] = (u + 0x200 + offsetX) | (static_cast<unsigned long>(offsetY + (bottom << 4)) << 16)
                   | (static_cast<unsigned long>(0xFFFF) << 32);
            p[3] = 5;
            p += 4;
        }
    }
    *reinterpret_cast<unsigned long*>(*packet) = ((p - reinterpret_cast<unsigned long*>(*packet)) / 2 - 1) | 0x10000000;
    reinterpret_cast<unsigned long*>(*packet)[1] = 0;
    p[0] = 0x10000004;
    p[1] = 0;
    p[2] = (static_cast<unsigned long>(0x10000000) << 32) | 0x8003;
    p[3] = 0xE;
    unsigned int framePage2 = Unknown5A84;
    unsigned int frameWidth2 = GetScreenWidth() >> 6;
    p[4] = static_cast<unsigned long>(framePage2) | (static_cast<unsigned long>(frameWidth2) << 16);
    p[5] = 0x4C; // FRAME_1
    int centreX = ((0x1000 - GetScreenWidth()) >> 1) << 4;
    int centreY = ((0x1000 - GetScreenHeight()) >> 1) << 4;
    p[6] = centreX | (static_cast<unsigned long>(centreY) << 32);
    p[7] = 0x18; // XYOFFSET_1
    p[8] = static_cast<unsigned long>(Scissor.X) | (static_cast<unsigned long>(Scissor.X + (Scissor.W - 1)) << 16)
           | (static_cast<unsigned long>(Scissor.Y) << 32)
           | (static_cast<unsigned long>(Scissor.Y + (Scissor.H - 1)) << 48);
    p[9] = 0x40; // SCISSOR_1
    p += 10;
    *packet = reinterpret_cast<char*>(p);
}
#endif
