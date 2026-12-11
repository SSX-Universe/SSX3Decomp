#include "common.h"
#include "be/belibrary.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "bx/bxutil.h"
#include "fe/messagecenter.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_001E1550", postRivalMessages__Fv);
#ifdef SKIP_ASM
// Posts the next rival message that is due: one of three for the first unopened peak whose rival event is open
// and not yet played, first for the time events and then for the points events.
void postRivalMessages()
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    cBENewPlayerInterface* players =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int character = players->getRiderCharID(players->getHumanRider(false));

    if (!getMessageFlag(1)) {
        if (!players->isRivalEventLocked(0, static_cast<eBECharacters>(character), kPEAK_1, true)
            && !players->hasPlayedEvent(0, kLOCATION_ABC1, kGAMEEVENT_RIVALTIME)) {
            setMessageFlag(1, true);
            if (character != 3) {
                postMessage(BXrand() % 3, 0);
            } else {
                postMessage(BXrand() % 3 + 3, 0);
            }
        }
    } else if (!getMessageFlag(2)) {
        if (!players->isRivalEventLocked(0, static_cast<eBECharacters>(character), kPEAK_2, true)
            && !players->hasPlayedEvent(0, kLOCATION_DBC2, kGAMEEVENT_RIVALTIME)) {
            setMessageFlag(2, true);
            if (character != 7) {
                postMessage(BXrand() % 3 + 6, 0);
            } else {
                postMessage(BXrand() % 3 + 9, 0);
            }
        }
    } else if (!getMessageFlag(3)) {
        if (!players->isRivalEventLocked(0, static_cast<eBECharacters>(character), kPEAK_3, true)
            && !players->hasPlayedEvent(0, kLOCATION_EBC3, kGAMEEVENT_RIVALTIME)) {
            setMessageFlag(3, true);
            if (character != 8) {
                postMessage(BXrand() % 3 + 12, 0);
            } else {
                postMessage(BXrand() % 3 + 15, 0);
            }
        }
    }

    if (!getMessageFlag(4)) {
        if (!players->isRivalEventLocked(0, static_cast<eBECharacters>(character), kPEAK_1, false)
            && !players->hasPlayedEvent(0, kLOCATION_ABC1, kGAMEEVENT_RIVALPOINTS)) {
            setMessageFlag(4, true);
            if (character != 3) {
                postMessage(BXrand() % 3 + 18, 0);
            } else {
                postMessage(BXrand() % 3 + 21, 0);
            }
        }
    } else if (!getMessageFlag(5)) {
        if (!players->isRivalEventLocked(0, static_cast<eBECharacters>(character), kPEAK_2, false)
            && !players->hasPlayedEvent(0, kLOCATION_DBC2, kGAMEEVENT_RIVALPOINTS)) {
            setMessageFlag(5, true);
            if (character != 7) {
                postMessage(BXrand() % 3 + 24, 0);
            } else {
                postMessage(BXrand() % 3 + 27, 0);
            }
        }
    } else if (!getMessageFlag(6)) {
        if (!players->isRivalEventLocked(0, static_cast<eBECharacters>(character), kPEAK_3, false)
            && !players->hasPlayedEvent(0, kLOCATION_EBC3, kGAMEEVENT_RIVALPOINTS)) {
            setMessageFlag(6, true);
            if (character != 8) {
                postMessage(BXrand() % 3 + 30, 0);
            } else {
                postMessage(BXrand() % 3 + 33, 0);
            }
        }
    }
}
#endif
