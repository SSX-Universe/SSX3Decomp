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

INCLUDE_ASM("_Unknown/func_001E2828", func_001E2828__Fii);
#ifdef SKIP_ASM
// func_001E2648 for game event 5.
void func_001E2828(int location, int rank)
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int character = players->getRiderCharID(players->getHumanRider(false));
    switch (location) {
    case 14:
        if (func_001E3A30(0x19)) {
            return;
        }
        func_001E32C8(4);
        func_001E32C8(0x19);
        if (rank == 0) {
            func_001E3A78(0x19, true);
            if (character != 3) {
                func_001E2FE0(0x80, 0);
            } else {
                func_001E2FE0(0x82, 0);
            }
        } else {
            if (character != 3) {
                func_001E2FE0(0x7F, 0);
            } else {
                func_001E2FE0(0x81, 0);
            }
        }
        break;
    case 15:
        if (func_001E3A30(0x1A)) {
            return;
        }
        func_001E32C8(5);
        func_001E32C8(0x1A);
        if (rank == 0) {
            func_001E3A78(0x1A, true);
            if (character != 7) {
                func_001E2FE0(0x84, 0);
            } else {
                func_001E2FE0(0x86, 0);
            }
        } else {
            if (character != 7) {
                func_001E2FE0(0x83, 0);
            } else {
                func_001E2FE0(0x85, 0);
            }
        }
        break;
    case 16:
        if (func_001E3A30(0x1B)) {
            return;
        }
        func_001E32C8(6);
        func_001E32C8(0x1B);
        if (rank == 0) {
            func_001E3A78(0x1B, true);
            if (character != 8) {
                func_001E2FE0(0x88, 0);
            } else {
                func_001E2FE0(0x8A, 0);
            }
        } else {
            if (character != 8) {
                func_001E2FE0(0x87, 0);
            } else {
                func_001E2FE0(0x89, 0);
            }
        }
        break;
    }
}
#endif
