#include "common.h"
#include "be/belibrary.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "be/beintreward.h"
#include "bx/bxutil.h"
#include "fe/messagecenter.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_001E1EB8", func_001E1EB8__Fv);
#ifdef SKIP_ASM
// Posts the peak messages that func_001E1DD0 flagged (first or second record) and clears the flags.
void func_001E1EB8()
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    if (func_001E3A30(0x28)) {
        func_001E2220(0, 0);
        func_001E3A78(0x28, false);
    } else if (func_001E3A30(0x29)) {
        func_001E2220(0, 1);
        func_001E3A78(0x29, false);
    }
    if (func_001E3A30(0x2C)) {
        func_001E2220(1, 0);
        func_001E3A78(0x2C, false);
    } else if (func_001E3A30(0x2D)) {
        func_001E2220(1, 1);
        func_001E3A78(0x2D, false);
    }
    if (func_001E3A30(0x30)) {
        func_001E2220(2, 0);
        func_001E3A78(0x30, false);
    } else if (func_001E3A30(0x31)) {
        func_001E2220(2, 1);
        func_001E3A78(0x31, false);
    }
    if (func_001E3A30(0x2A)) {
        func_001E20D0(0, 0);
        func_001E3A78(0x2A, false);
    } else if (func_001E3A30(0x2B)) {
        func_001E20D0(0, 1);
        func_001E3A78(0x2B, false);
    }
    if (func_001E3A30(0x2E)) {
        func_001E20D0(1, 0);
        func_001E3A78(0x2E, false);
    } else if (func_001E3A30(0x2F)) {
        func_001E20D0(1, 1);
        func_001E3A78(0x2F, false);
    }
    if (func_001E3A30(0x32)) {
        func_001E20D0(2, 0);
        func_001E3A78(0x32, false);
    } else if (func_001E3A30(0x33)) {
        func_001E20D0(2, 1);
        func_001E3A78(0x33, false);
    }
}
#endif
