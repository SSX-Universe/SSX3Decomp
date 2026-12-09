#include "common.h"
#include "snd.h"

INCLUDE_ASM("_Unknown/func_002AF580", func_002AF580);
#ifdef SKIP_ASM
// One music stream slot (unnamed, see D_004D3E98 and func_002AF838).
struct tUnknownStreamSlot {
    /* 0x00 */ int Handle;
    char Unknown04[0x10];
    /* 0x14 */ int Value;
    char Unknown18[0x4C];
    /* 0x64 */ char IsSound;
};
extern tUnknownStreamSlot* D_004D3E98[];

// Sets a value on the music slot with the index, through func_003B8700 for a bank sound or func_003B8010 for a
// stream, and keeps it in the slot (unnamed). Returns the result, or -8 for an empty slot.
extern "C" int func_002AF580(int index, int value)
{
    tUnknownStreamSlot* slot = D_004D3E98[index];
    int result = -8;
    if (slot) {
        SNDSYS_entercritical();
        if (slot->IsSound) {
            result = func_003B8700(slot->Handle, value);
        } else {
            result = func_003B8010(slot->Handle, value);
        }
        SNDSYS_leavecritical();
        slot->Value = value;
    }
    return result;
}
#endif
