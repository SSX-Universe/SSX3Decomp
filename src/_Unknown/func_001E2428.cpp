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

INCLUDE_ASM("_Unknown/func_001E2428", postPeakCompleteMessage__Fi);
#ifdef SKIP_ASM
// Posts a peak's message 0xFC-0xFE once, flagged by 0x39-0x3B. Peak 1 tests flag 0x3A but sets 0x39 (as
// retail does).
void postPeakCompleteMessage(int peak)
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    switch (peak) {
    case 0:
        if (!getMessageFlag(0x39)) {
            setMessageFlag(0x39, true);
            postMessage(0xFC, 0);
        }
        break;
    case 1:
        if (!getMessageFlag(0x3A)) {
            setMessageFlag(0x39, true);
            postMessage(0xFD, 0);
        }
        break;
    case 2:
        if (!getMessageFlag(0x3B)) {
            setMessageFlag(0x3B, true);
            postMessage(0xFE, 0);
        }
        break;
    }
}
#endif
