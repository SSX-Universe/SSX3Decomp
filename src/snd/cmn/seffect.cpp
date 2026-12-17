#include "common.h"
#include "snd.h"

INCLUDE_ASM("snd/cmn/seffect", SNDI_fxlevelentry__Fii);
#ifdef SKIP_ASM
// The bus record of a render mode: 8 (bus 2), 4 (bus 0) or 0x100 (bus 1); 0 for any other.
SNDFXBUS* SNDI_fxlevelentry(int index, int flags)
{
    switch (flags & 0x71C) {
    case 8:
        return &sndgs.fxbus2[index];
    case 4:
        return &sndgs.fxbus0[index];
    case 0x100:
        return &sndgs.fxbus1[index];
    }
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/seffect", SNDI_fxbusflags__FUl);
#ifdef SKIP_ASM
// The render modes the bus flags select: 0x40 -> 8, 0x10 -> 4, 0x20 -> 0x100.
int SNDI_fxbusflags(unsigned long flags)
{
    int result = (flags & 0x40) ? 8 : 0;
    if (flags & 0x10) {
        result |= 4;
    }
    if (flags & 0x20) {
        result |= 0x100;
    }
    return result;
}
#endif

INCLUDE_ASM("snd/cmn/seffect", SNDI_fxrestore);
#ifdef SKIP_ASM
// Sets up the selected buses (all if none): stores the three settings in each one's record, resets it in the
// driver, then sets their level (value, or 0 when first is 0). Returns 0.
int SNDI_fxrestore(int mask, int value, int first, int second, int third)
{
    int bits;
    int bit;
    int base;
    if (!(mask & 0x1F8)) {
        mask |= 0x1F8;
    }
    bits = SNDI_fxbusflags(mask);
    bit = 4;
    base = mask & ~0x1F8;
    while (bits) {
        if (bit & bits) {
            SNDFXBUS* entry = SNDI_fxlevelentry(base, bit);
            entry->Unknown00 = first;
            entry->Unknown04.Word = second;
            entry->Unknown08.Word = third;
            SNDDRV_resetfx(base, bit);
            bits &= ~bit;
        }
        bit <<= 1;
    }
    SNDI_fxbuslevel(mask, first ? value : 0);
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/seffect", SNDI_fxbuslevel);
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
    for (i = 0; i < sndgs.voicestotal; i++) {
        CHANPUB* channel = &sndgs.chan[i];
        SNDfxlevel(channel->handle, index, channel->progfxlevel[index]);
    }
    SNDSYS_leavecritical();
    return 0;
}
#endif

INCLUDE_ASM("snd/cmn/seffect", SNDI_fxpairlevel__FiiiPf);
#ifdef SKIP_ASM
// Sets the index'th bus 2 record's pair of levels from values when the 8 bit of the flags is set, and applies them.
int SNDI_fxpairlevel(int index, int flags, int unused, float* values)
{
    if (flags & 0x8) {
        sndgs.fxbus2[index].Pair = *(SNDFXPAIR*)values;
    }
    SNDDRV_setfxpair(index, flags);
    return 0;
}
#endif
