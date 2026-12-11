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

INCLUDE_ASM("_Unknown/func_001E1C10", postPeakForeshadowMessage__Fi);
#ifdef SKIP_ASM
// Posts a random message of a peak's category once neither of its two flags is set; on each peak one character
// (3, 7 and 8) gets the other category.
void postPeakForeshadowMessage(int peak)
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int character = players->getRiderCharID(players->getHumanRider(false));
    switch (peak) {
    case 0: {
        if (getMessageFlag(0x1C) || getMessageFlag(0x1D)) {
            return;
        }
        tUnknownMessageCategory* category;
        if (character != 3) {
            { tUnknownMessageCategory* tbl = kCareerMessageCategories; category = &tbl[0x1C]; }
        } else {
            { tUnknownMessageCategory* tbl = kCareerMessageCategories; category = &tbl[0x1D]; }
        }
        int item = pickRandomMessage(category, character);
        if (item != 0x100) {
            postMessage(item, 0);
        }
        break;
    }
    case 1: {
        if (getMessageFlag(0x1E) || getMessageFlag(0x1F)) {
            return;
        }
        tUnknownMessageCategory* category;
        if (character != 7) {
            { tUnknownMessageCategory* tbl = kCareerMessageCategories; category = &tbl[0x1E]; }
        } else {
            { tUnknownMessageCategory* tbl = kCareerMessageCategories; category = &tbl[0x1F]; }
        }
        int item = pickRandomMessage(category, character);
        if (item != 0x100) {
            postMessage(item, 0);
        }
        break;
    }
    case 2: {
        if (getMessageFlag(0x20) || getMessageFlag(0x21)) {
            return;
        }
        tUnknownMessageCategory* category;
        if (character != 8) {
            { tUnknownMessageCategory* tbl = kCareerMessageCategories; category = &tbl[0x20]; }
        } else {
            { tUnknownMessageCategory* tbl = kCareerMessageCategories; category = &tbl[0x21]; }
        }
        int item = pickRandomMessage(category, character);
        if (item != 0x100) {
            postMessage(item, 0);
        }
        break;
    }
    }
}
#endif
