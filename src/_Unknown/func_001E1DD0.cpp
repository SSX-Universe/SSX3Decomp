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

INCLUDE_ASM("_Unknown/func_001E1DD0", flagPeakEventMessage__Fiii);
#ifdef SKIP_ASM
// For game events 6-11, sets the event's flag (or the one after it when unknown is set) unless the event's
// category flag is already set.
void flagPeakEventMessage(int peak, int gameEvent, int unknown)
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    int flag = 0;
    switch (gameEvent) {
    case 6:
        if (!getMessageFlag(0x22)) {
            flag = 0x28;
        }
        break;
    case 7:
        if (!getMessageFlag(0x24)) {
            flag = 0x2C;
        }
        break;
    case 8:
        if (!getMessageFlag(0x26)) {
            flag = 0x30;
        }
        break;
    case 9:
        if (!getMessageFlag(0x23)) {
            flag = 0x2A;
        }
        break;
    case 10:
        if (!getMessageFlag(0x25)) {
            flag = 0x2E;
        }
        break;
    case 11:
        if (!getMessageFlag(0x27)) {
            flag = 0x32;
        }
        break;
    }
    if (flag) {
        if (unknown) {
            flag++;
        }
        setMessageFlag(flag, true);
    }
}
#endif
