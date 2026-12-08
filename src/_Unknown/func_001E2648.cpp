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

INCLUDE_ASM("_Unknown/func_001E2648", func_001E2648__Fii);
#ifdef SKIP_ASM
// Posts a location's first-place (rank 0) or other message once, for game event 4 (func_001E25D8).
void func_001E2648(int location, int rank)
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    int character = players->getRiderCharID(players->getHumanRider(false));
    switch (location) {
    case 14:
        if (func_001E3A30(0x16)) {
            return;
        }
        func_001E32C8(1);
        func_001E32C8(0x16);
        if (rank == 0) {
            func_001E3A78(0x16, true);
            if (character != 3) {
                func_001E2FE0(0x74, 0);
            } else {
                func_001E2FE0(0x76, 0);
            }
        } else {
            if (character != 3) {
                func_001E2FE0(0x73, 0);
            } else {
                func_001E2FE0(0x75, 0);
            }
        }
        break;
    case 15:
        if (func_001E3A30(0x17)) {
            return;
        }
        func_001E32C8(2);
        func_001E32C8(0x17);
        if (rank == 0) {
            func_001E3A78(0x17, true);
            if (character != 7) {
                func_001E2FE0(0x78, 0);
            } else {
                func_001E2FE0(0x7A, 0);
            }
        } else {
            if (character != 7) {
                func_001E2FE0(0x77, 0);
            } else {
                func_001E2FE0(0x79, 0);
            }
        }
        break;
    case 16:
        if (func_001E3A30(0x18)) {
            return;
        }
        func_001E32C8(3);
        func_001E32C8(0x18);
        if (rank == 0) {
            func_001E3A78(0x18, true);
            if (character != 8) {
                func_001E2FE0(0x7C, 0);
            } else {
                func_001E2FE0(0x7E, 0);
            }
        } else {
            if (character != 8) {
                func_001E2FE0(0x7B, 0);
            } else {
                func_001E2FE0(0x7D, 0);
            }
        }
        break;
    }
}
#endif
