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

INCLUDE_ASM("_Unknown/func_001E20D0", func_001E20D0__Fii);
#ifdef SKIP_ASM
// Posts a peak's message: the category's second record (setting its flag) when second is set, else the first.
void func_001E20D0(int peak, int second)
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    switch (peak) {
    case 0: {
        if (func_001E3A30(0x23)) {
            return;
        }
        tUnknownMessageCategory* categories = kCareerMessageCategories;
        if (second) {
            func_001E3A78(0x23, true);
            func_001E2FE0(categories[0x23].FirstItem + 1, 0);
        } else {
            func_001E2FE0(categories[0x23].FirstItem, 0);
        }
        break;
    }
    case 1: {
        if (func_001E3A30(0x25)) {
            return;
        }
        tUnknownMessageCategory* categories = kCareerMessageCategories;
        if (second) {
            func_001E3A78(0x25, true);
            func_001E2FE0(categories[0x25].FirstItem + 1, 0);
        } else {
            func_001E2FE0(categories[0x25].FirstItem, 0);
        }
        break;
    }
    case 2: {
        if (func_001E3A30(0x27)) {
            return;
        }
        tUnknownMessageCategory* categories = kCareerMessageCategories;
        if (second) {
            func_001E3A78(0x27, true);
            func_001E2FE0(categories[0x27].FirstItem + 1, 0);
        } else {
            func_001E2FE0(categories[0x27].FirstItem, 0);
        }
        break;
    }
    }
}
#endif
