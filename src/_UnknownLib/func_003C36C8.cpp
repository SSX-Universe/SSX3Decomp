#include "common.h"
#include "snd.h"

INCLUDE_ASM("_UnknownLib/func_003C36C8", SNDDRV_setfxpair);
#ifdef SKIP_ASM
extern float D_0050AB08[]; // floats the platform keeps (names unknown); [3] and [4] are used here

// With the 8 bit of the flags set, copies two of those floats (times 32767) into the voice table object.
extern "C" void SNDDRV_setfxpair(int unknown, int flags)
{
    if (SndDrvPs2.Unknown0CB0 != 0 && (flags & 0x8)) {
        SndDrvPs2.Unknown0CB0->Unknown014 = (int)(D_0050AB08[3] * 32767.0f);
        SndDrvPs2.Unknown0CB0->Unknown016 = (int)(D_0050AB08[4] * 32767.0f);
    }
}
#endif
