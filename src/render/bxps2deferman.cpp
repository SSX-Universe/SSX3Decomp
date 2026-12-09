#include "common.h"
#include "render/ps2defermanager.h"
#include "render/ps2graphicsman.h"
#include "render/bxps2ds.h"

INCLUDE_ASM("render/bxps2deferman", func_00364360__16cPS2DeferManagerPPUl);
#ifdef SKIP_ASM
// Writes the packet that sets up a draw state for the chain: a VIF/GIF header, the blend mode, the register
// writes for the draw state's two contexts (clamp, alpha, z buffer, test) and the closing tags.
void cPS2DeferManager::func_00364360(unsigned long** chain)
{
    cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(D_004A5B80);
    sDrawState state;
    tUnknownGSPacket packet;
    state = sDrawState::s_defaultDrawState;
    (*chain)[0] = 0x10000001;
    (*chain)[1] = 0;
    (*chain)[2] = 0;
    (*chain)[3] = 0x8000UL << 45;
    *chain += 4;
    func_00364CD0((state.Unknown0[0] & 0x3C0) >> 6, 0, state.UnknownC & 0x3FFFFFFF, chain);
    packet.Unknown0 = 0;
    packet.Unknown8 = *chain;
    packet.Unknown4 = reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(*chain) + 0x30);
    packet.func_003625C0((state.Unknown0[0] & 0xC) >> 2, 0);
    packet.func_00362478((state.Unknown0[1] & 0x7C) >> 2, (static_cast<unsigned int>(state.Unknown0[0]) >> 12) & 0xFF, 0);
    packet.func_00362660(graphics->Unknown5A80, graphics->Unknown5A40, (static_cast<unsigned int>(state.Unknown0[1]) >> 22) & 1, 0);
    packet.func_003626D8((static_cast<unsigned int>(state.Unknown0[1]) >> 23) & 3, (static_cast<unsigned int>(state.Unknown0[1]) >> 20) & 3,
                         (state.Unknown0[1] & 0xFF000) >> 12, 0);
    packet.func_003625C0((state.Unknown0[0] & 0x30) >> 4, 1);
    packet.func_00362478((state.Unknown0[1] & 0xF80) >> 7, (static_cast<unsigned int>(state.Unknown0[0]) >> 20) & 0xFF, 1);
    packet.func_00362660(graphics->Unknown5A80, graphics->Unknown5A40, (static_cast<unsigned int>(state.Unknown0[1]) >> 23) & 1, 1);
    packet.func_003626D8((static_cast<unsigned int>(state.Unknown0[1]) >> 25) & 3, (static_cast<unsigned int>(state.Unknown0[1]) >> 22) & 3,
                         (state.Unknown0[1] & 0xFF000) >> 12, 1);
    packet.func_003627A8(*chain, 1);
}
#endif
