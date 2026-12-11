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

INCLUDE_ASM("_Unknown/func_001E20D0", postPeakMessage__Fii);
#ifdef SKIP_ASM
// Posts a peak's message: the category's second record (setting its flag) when second is set, else the first.
void postPeakMessage(int peak, int second)
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    switch (peak) {
    case 0: {
        if (getMessageFlag(0x23)) {
            return;
        }
        tUnknownMessageCategory* categories = kCareerMessageCategories;
        if (second) {
            setMessageFlag(0x23, true);
            postMessage(categories[0x23].FirstItem + 1, 0);
        } else {
            postMessage(categories[0x23].FirstItem, 0);
        }
        break;
    }
    case 1: {
        if (getMessageFlag(0x25)) {
            return;
        }
        tUnknownMessageCategory* categories = kCareerMessageCategories;
        if (second) {
            setMessageFlag(0x25, true);
            postMessage(categories[0x25].FirstItem + 1, 0);
        } else {
            postMessage(categories[0x25].FirstItem, 0);
        }
        break;
    }
    case 2: {
        if (getMessageFlag(0x27)) {
            return;
        }
        tUnknownMessageCategory* categories = kCareerMessageCategories;
        if (second) {
            setMessageFlag(0x27, true);
            postMessage(categories[0x27].FirstItem + 1, 0);
        } else {
            postMessage(categories[0x27].FirstItem, 0);
        }
        break;
    }
    }
}
#endif
