// Out-of-line copies of the inlines in festate.h (see docs/decomp_workflow.md, "Inline copies").
// Out-of-line copies of the inlines in festate.h (see docs/decomp_workflow.md, "Inline copies"): cFEState's three
// constructors and its destructor.
#include "common.h"
#include "fe/fecustom.h"
#ifdef SKIP_ASM
#pragma implementation "festate.h"
#endif
#include "fe/festate.h"

INCLUDE_ASM("inline/festate_1DD6A8", __8cFEState);

INCLUDE_ASM("inline/festate_1DD6A8", __8cFEStateP9cUIEngine);

INCLUDE_ASM("inline/festate_1DD6A8", __8cFEStateP9cUIEngineP8cUIState);

INCLUDE_ASM("inline/festate_1DD6A8", _$_8cFEState);

INCLUDE_ASM("inline/festate_1DD6A8", func_001DD778);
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

// Out-of-line copy of cFEState::setControllerMask from fe/festate.h (see src/inline/README.md); it continues
// the run of inline/festate_1DD6A8 after _Unknown/func_001DD778.
#ifdef SKIP_ASM
#pragma implementation "festate.h"
#endif

INCLUDE_ASM("inline/festate_1DD6A8", setControllerMask__8cFEStatecc);
