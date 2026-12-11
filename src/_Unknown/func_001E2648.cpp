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

INCLUDE_ASM("_Unknown/func_001E2648", postRaceRankMessage__Fii);
#ifdef SKIP_ASM
// Posts a location's first-place (rank 0) or other message once, for game event 4 (postRankMessage).
void postRaceRankMessage(int location, int rank)
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int character = players->getRiderCharID(players->getHumanRider(false));
    switch (location) {
    case 14:
        if (getMessageFlag(0x16)) {
            return;
        }
        remCategoryMessages(1);
        remCategoryMessages(0x16);
        if (rank == 0) {
            setMessageFlag(0x16, true);
            if (character != 3) {
                postMessage(0x74, 0);
            } else {
                postMessage(0x76, 0);
            }
        } else {
            if (character != 3) {
                postMessage(0x73, 0);
            } else {
                postMessage(0x75, 0);
            }
        }
        break;
    case 15:
        if (getMessageFlag(0x17)) {
            return;
        }
        remCategoryMessages(2);
        remCategoryMessages(0x17);
        if (rank == 0) {
            setMessageFlag(0x17, true);
            if (character != 7) {
                postMessage(0x78, 0);
            } else {
                postMessage(0x7A, 0);
            }
        } else {
            if (character != 7) {
                postMessage(0x77, 0);
            } else {
                postMessage(0x79, 0);
            }
        }
        break;
    case 16:
        if (getMessageFlag(0x18)) {
            return;
        }
        remCategoryMessages(3);
        remCategoryMessages(0x18);
        if (rank == 0) {
            setMessageFlag(0x18, true);
            if (character != 8) {
                postMessage(0x7C, 0);
            } else {
                postMessage(0x7E, 0);
            }
        } else {
            if (character != 8) {
                postMessage(0x7B, 0);
            } else {
                postMessage(0x7D, 0);
            }
        }
        break;
    }
}
#endif
