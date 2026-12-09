#include "common.h"
#include "snd.h"

INCLUDE_ASM("_Unknown/func_002AF608", func_002AF608);
#ifdef SKIP_ASM
// A sound of a music stream slot (unnamed). Size 0xC.
struct tUnknownStreamSound {
    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Handle;
    /* 0x8 */ int Value;
};

// One music stream slot (unnamed, see D_004D3E98 and func_002AF838).
struct tUnknownStreamSlot {
    /* 0x00 */ int StreamHandle;
    char Unknown04[0x4];
    /* 0x08 */ int Volume;
    char Unknown0C[0x58];
    /* 0x64 */ char IsSound;
    char Unknown65[7];
    /* 0x6C */ tUnknownStreamSound* Sound;
};
extern tUnknownStreamSlot* D_004D3E98[];

// Fades the music slot with the index to a volume over time (a tenth of it for a bank sound), unless skip is set
// (unnamed). Returns the result, or 0 when skipped.
extern "C" int func_002AF608(int index, int volume, int time, char skip)
{
    tUnknownStreamSlot* slot = D_004D3E98[index];
    int result = 0;
    if (!skip) {
        SNDSYS_entercritical();
        slot->Volume = volume;
        if (slot->IsSound) {
            result = SNDautovol(slot->Sound->Handle, time / 10, volume);
        } else {
            result = SNDSTRM_autovol(slot->StreamHandle, time, volume);
        }
        SNDSYS_leavecritical();
    }
    return result;
}
#endif
