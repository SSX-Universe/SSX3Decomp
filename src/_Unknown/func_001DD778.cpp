#include "common.h"
#include "fe/fecustom.h"

INCLUDE_ASM("_Unknown/func_001DD778", func_001DD778);
#ifdef SKIP_ASM
// The unnamed owner: reaches the front end hooks through the object at 0x10 and keeps a controller mask at 0x15.
struct tUnknownCustomHolder {
    /* 0x0 */ cFECustom* Custom;
};
struct tUnknownCtrlMaskOwner {
    char Unknown00[0x10];
    /* 0x10 */ tUnknownCustomHolder* Holder;
    char Unknown14[1];
    /* 0x15 */ unsigned char FreeCtrlMask;
};

// Keeps the controllers no player of the first count has claimed (unnamed).
extern "C" void func_001DD778(tUnknownCtrlMaskOwner* owner, char count)
{
    unsigned char mask = 0xFF;
    cFECustom* custom = owner->Holder->Custom;
    for (int i = 0; i < count; i++) {
        mask &= ~custom->getPlayerCtrlMask(i);
    }
    owner->FreeCtrlMask = mask;
}
#endif
