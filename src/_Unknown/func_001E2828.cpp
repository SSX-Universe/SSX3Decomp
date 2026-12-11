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

INCLUDE_ASM("_Unknown/func_001E2828", postFreestyleRankMessage__Fii);
#ifdef SKIP_ASM
// postRaceRankMessage for game event 5.
void postFreestyleRankMessage(int location, int rank)
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int character = players->getRiderCharID(players->getHumanRider(false));
    switch (location) {
    case 14:
        if (getMessageFlag(0x19)) {
            return;
        }
        remCategoryMessages(4);
        remCategoryMessages(0x19);
        if (rank == 0) {
            setMessageFlag(0x19, true);
            if (character != 3) {
                postMessage(0x80, 0);
            } else {
                postMessage(0x82, 0);
            }
        } else {
            if (character != 3) {
                postMessage(0x7F, 0);
            } else {
                postMessage(0x81, 0);
            }
        }
        break;
    case 15:
        if (getMessageFlag(0x1A)) {
            return;
        }
        remCategoryMessages(5);
        remCategoryMessages(0x1A);
        if (rank == 0) {
            setMessageFlag(0x1A, true);
            if (character != 7) {
                postMessage(0x84, 0);
            } else {
                postMessage(0x86, 0);
            }
        } else {
            if (character != 7) {
                postMessage(0x83, 0);
            } else {
                postMessage(0x85, 0);
            }
        }
        break;
    case 16:
        if (getMessageFlag(0x1B)) {
            return;
        }
        remCategoryMessages(6);
        remCategoryMessages(0x1B);
        if (rank == 0) {
            setMessageFlag(0x1B, true);
            if (character != 8) {
                postMessage(0x88, 0);
            } else {
                postMessage(0x8A, 0);
            }
        } else {
            if (character != 8) {
                postMessage(0x87, 0);
            } else {
                postMessage(0x89, 0);
            }
        }
        break;
    }
}
#endif
