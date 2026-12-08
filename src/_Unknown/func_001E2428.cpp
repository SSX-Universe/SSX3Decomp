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

INCLUDE_ASM("_Unknown/func_001E2428", func_001E2428__Fi);
#ifdef SKIP_ASM
// Posts a peak's message 0xFC-0xFE once, flagged by 0x39-0x3B. Peak 1 tests flag 0x3A but sets 0x39 (as
// retail does).
void func_001E2428(int peak)
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    switch (peak) {
    case 0:
        if (!func_001E3A30(0x39)) {
            func_001E3A78(0x39, true);
            func_001E2FE0(0xFC, 0);
        }
        break;
    case 1:
        if (!func_001E3A30(0x3A)) {
            func_001E3A78(0x39, true);
            func_001E2FE0(0xFD, 0);
        }
        break;
    case 2:
        if (!func_001E3A30(0x3B)) {
            func_001E3A78(0x3B, true);
            func_001E2FE0(0xFE, 0);
        }
        break;
    }
}
#endif
