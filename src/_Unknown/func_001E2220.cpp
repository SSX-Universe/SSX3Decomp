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

INCLUDE_ASM("_Unknown/func_001E2220", postPeakMessage2__Fii);
#ifdef SKIP_ASM
// postPeakMessage for the other three categories (flags 0x22, 0x24 and 0x26).
void postPeakMessage2(int peak, int second)
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    switch (peak) {
    case 0: {
        if (getMessageFlag(0x22)) {
            return;
        }
        tUnknownMessageCategory* categories = kCareerMessageCategories;
        if (second) {
            setMessageFlag(0x22, true);
            postMessage(categories[0x22].FirstItem + 1, 0);
        } else {
            postMessage(categories[0x22].FirstItem, 0);
        }
        break;
    }
    case 1: {
        if (getMessageFlag(0x24)) {
            return;
        }
        tUnknownMessageCategory* categories = kCareerMessageCategories;
        if (second) {
            setMessageFlag(0x24, true);
            postMessage(categories[0x24].FirstItem + 1, 0);
        } else {
            postMessage(categories[0x24].FirstItem, 0);
        }
        break;
    }
    case 2: {
        if (getMessageFlag(0x26)) {
            return;
        }
        tUnknownMessageCategory* categories = kCareerMessageCategories;
        if (second) {
            setMessageFlag(0x26, true);
            postMessage(categories[0x26].FirstItem + 1, 0);
        } else {
            postMessage(categories[0x26].FirstItem, 0);
        }
        break;
    }
    }
}
#endif
