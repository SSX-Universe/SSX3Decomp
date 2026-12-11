#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003B83A0", SNDI_fxbuslevel);
#ifdef SKIP_ASM
// Sets a level for one index and one or more of the effect buses selected by bits 0x10, 0x20 and 0x40 (all of 0x1F8's
// bits if none is given), for kind 0x40 also sets its pan pair, and applies it to every channel.
int SNDI_fxbuslevel(int flags, int value)
{
    int index = flags & ~0x1F8;
    int i;
    int selectsFx;
    float levels[2];
    if ((flags & 0x1F8) == 0) {
        flags |= 0x1F8;
    }
    if (flags & 0x10) {
        sndgs.fxbus0[index].Unknown02 = value;
    }
    if (flags & 0x20) {
        sndgs.fxbus1[index].Unknown02 = value;
    }
    selectsFx = flags & 0x40;
    if (selectsFx) {
        sndgs.fxbus2[index].Unknown02 = value;
    }
    SNDSYS_entercritical();
    if (selectsFx) {
        levels[1] = levels[0] = static_cast<float>(value) * 0.0078740157f;
        SNDI_fxpairlevel(index, 8, 0, levels);
    }
    for (i = 0; i < sndgs.Unknown17E; i++) {
        CHANPUB* channel = &sndgs.chan[i];
        SNDfxlevel(channel->handle, index, channel->progfxlevel[index]);
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif
