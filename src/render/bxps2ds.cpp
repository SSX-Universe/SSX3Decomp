#include "common.h"
#include "render/bxps2ds.h"

INCLUDE_ASM("render/bxps2ds", func_003623D8__16tUnknownGSPacketiiii);
#ifdef SKIP_ASM
// Not matching: same behaviour, different registers (see docs/problematic_functions.md).
void tUnknownGSPacket::func_003623D8(int x, int w, int y, int h)
{
    int x1 = w - 1 + x;
    int y1 = h - 1 + y;
    unsigned long scissor = (unsigned long)x | ((unsigned long)x1 << 16) | ((unsigned long)y << 32) |
                            ((unsigned long)y1 << 48);
    Unknown4[0] = scissor;
    Unknown4[1] = 0x40;
    Unknown4[2] = scissor;
    Unknown4[3] = 0x41;
    Unknown4 += 4;
    Unknown0 += 2;
}
#endif

INCLUDE_ASM("render/bxps2ds", func_00362448__16tUnknownGSPacket);
#ifdef SKIP_ASM
void tUnknownGSPacket::func_00362448()
{
    Unknown4[0] = 0;
    Unknown4[1] = 0x3F;
    Unknown4 += 2;
    Unknown0++;
}
#endif

INCLUDE_ASM("render/bxps2ds", func_00362478);

INCLUDE_ASM("render/bxps2ds", func_003625C0__16tUnknownGSPacketii);
#ifdef SKIP_ASM
void tUnknownGSPacket::func_003625C0(int mode, int context)
{
    int reg;
    switch (context) {
    case 0:
        reg = 8;
        break;
    case 1:
        reg = 9;
        break;
    default:
        reg = 8;
        break;
    }
    switch (mode) {
    case 3:
        Unknown4[0] = 5;
        break;
    case 1:
        Unknown4[0] = 4;
        break;
    case 2:
        Unknown4[0] = 1;
        break;
    default:
        Unknown4[0] = 0;
        break;
    }
    Unknown4[1] = reg;
    Unknown4 += 2;
    Unknown0++;
}
#endif

INCLUDE_ASM("render/bxps2ds", func_00362660__16tUnknownGSPacketiiii);
#ifdef SKIP_ASM
void tUnknownGSPacket::func_00362660(int zbp, int psm, int zmsk, int context)
{
    int reg;
    switch (context) {
    case 0:
        reg = 0x4E;
        break;
    case 1:
        reg = 0x4F;
        break;
    default:
        reg = 0x4E;
        break;
    }
    unsigned long zbuf = (unsigned long)(unsigned int)zbp | ((unsigned long)(unsigned int)(psm - 0x30) << 24);
    Unknown4[0] = zmsk == 1 ? zbuf | (1UL << 32) : zbuf;
    Unknown4[1] = reg;
    Unknown4 += 2;
    Unknown0++;
}
#endif

INCLUDE_ASM("render/bxps2ds", func_003626D8__16tUnknownGSPacketiiii);
#ifdef SKIP_ASM
// Not matching: same behaviour, different registers (see docs/problematic_functions.md).
void tUnknownGSPacket::func_003626D8(int depthTest, int alphaTest, int aref, int context)
{
    int reg;
    switch (context) {
    case 0:
        reg = 0x47;
        break;
    case 1:
        reg = 0x48;
        break;
    default:
        reg = 0x47;
        break;
    }
    int atst;
    switch (alphaTest) {
    case 2:
        atst = 2;
        break;
    case 3:
        atst = 6;
        break;
    case 1:
    default:
        atst = 1;
        break;
    }
    int ztst = 1;
    switch (depthTest) {
    case 0:
        ztst = 3;
        break;
    case 1:
        ztst = 2;
        break;
    case 2:
        break;
    }
    Unknown4[0] = 1 | ((unsigned long)atst << 1) | ((unsigned long)(unsigned int)aref << 4) | (1 << 12) | (1 << 16) |
                  ((unsigned long)ztst << 17);
    Unknown4[1] = reg;
    Unknown4 += 2;
    Unknown0++;
}
#endif

INCLUDE_ASM("render/bxps2ds", func_003627A8);

INCLUDE_ASM("render/bxps2ds", func_00362978__18tUnknownDMAChainerUiUi);
#ifdef SKIP_ASM
void tUnknownDMAChainer::func_00362978(unsigned int address, unsigned int tail)
{
    if (Unknown0C) {
        unsigned long* tag = reinterpret_cast<unsigned long*>(Unknown10 | 0x30000000);
        tag[0] = ((unsigned long)address << 32) | 0x20000000;
        tag[1] = 0;
        Unknown10 = tail;
        return;
    }
    Unknown0C = address;
    Unknown10 = tail;
}
#endif

INCLUDE_ASM("render/bxps2ds", func_003629B8);

INCLUDE_ASM("render/bxps2ds", func_00362CC8);

INCLUDE_ASM("render/bxps2ds", func_00362DE8);

INCLUDE_ASM("render/bxps2ds", func_00363490);

INCLUDE_ASM("render/bxps2ds", func_00363C20);

INCLUDE_ASM("render/bxps2ds", func_00364050);

INCLUDE_ASM("render/bxps2ds", func_00364240);
