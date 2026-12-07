#include "common.h"
#include "be/belibrary.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "bx/bxutil.h"
#include "fe/messagecenter.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_001E1550", func_001E1550__Fv);
#ifdef SKIP_ASM
// Posts the next rival message that is due: one of three for the first unopened peak whose rival event is open
// and not yet played, first for the time events and then for the points events.
void func_001E1550()
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int character = players->getRiderCharID(players->getHumanRider(false));

    if (!func_001E3A30(1)) {
        if (!players->isRivalEventLocked(0, static_cast<eBECharacters>(character), kPEAK_1, true)
            && !players->hasPlayedEvent(0, kLOCATION_ABC1, kGAMEEVENT_RIVALTIME)) {
            func_001E3A78(1, true);
            if (character != 3) {
                func_001E2FE0(BXrand() % 3, 0);
            } else {
                func_001E2FE0(BXrand() % 3 + 3, 0);
            }
        }
    } else if (!func_001E3A30(2)) {
        if (!players->isRivalEventLocked(0, static_cast<eBECharacters>(character), kPEAK_2, true)
            && !players->hasPlayedEvent(0, kLOCATION_DBC2, kGAMEEVENT_RIVALTIME)) {
            func_001E3A78(2, true);
            if (character != 7) {
                func_001E2FE0(BXrand() % 3 + 6, 0);
            } else {
                func_001E2FE0(BXrand() % 3 + 9, 0);
            }
        }
    } else if (!func_001E3A30(3)) {
        if (!players->isRivalEventLocked(0, static_cast<eBECharacters>(character), kPEAK_3, true)
            && !players->hasPlayedEvent(0, kLOCATION_EBC3, kGAMEEVENT_RIVALTIME)) {
            func_001E3A78(3, true);
            if (character != 8) {
                func_001E2FE0(BXrand() % 3 + 12, 0);
            } else {
                func_001E2FE0(BXrand() % 3 + 15, 0);
            }
        }
    }

    if (!func_001E3A30(4)) {
        if (!players->isRivalEventLocked(0, static_cast<eBECharacters>(character), kPEAK_1, false)
            && !players->hasPlayedEvent(0, kLOCATION_ABC1, kGAMEEVENT_RIVALPOINTS)) {
            func_001E3A78(4, true);
            if (character != 3) {
                func_001E2FE0(BXrand() % 3 + 18, 0);
            } else {
                func_001E2FE0(BXrand() % 3 + 21, 0);
            }
        }
    } else if (!func_001E3A30(5)) {
        if (!players->isRivalEventLocked(0, static_cast<eBECharacters>(character), kPEAK_2, false)
            && !players->hasPlayedEvent(0, kLOCATION_DBC2, kGAMEEVENT_RIVALPOINTS)) {
            func_001E3A78(5, true);
            if (character != 7) {
                func_001E2FE0(BXrand() % 3 + 24, 0);
            } else {
                func_001E2FE0(BXrand() % 3 + 27, 0);
            }
        }
    } else if (!func_001E3A30(6)) {
        if (!players->isRivalEventLocked(0, static_cast<eBECharacters>(character), kPEAK_3, false)
            && !players->hasPlayedEvent(0, kLOCATION_EBC3, kGAMEEVENT_RIVALPOINTS)) {
            func_001E3A78(6, true);
            if (character != 8) {
                func_001E2FE0(BXrand() % 3 + 30, 0);
            } else {
                func_001E2FE0(BXrand() % 3 + 33, 0);
            }
        }
    }
}
#endif
