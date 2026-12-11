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

INCLUDE_ASM("_Unknown/func_001E1EB8", postFlaggedPeakMessages__Fv);
#ifdef SKIP_ASM
// Posts the peak messages that flagPeakEventMessage flagged (first or second record) and clears the flags.
void postFlaggedPeakMessages()
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    if (getMessageFlag(0x28)) {
        postPeakMessage2(0, 0);
        setMessageFlag(0x28, false);
    } else if (getMessageFlag(0x29)) {
        postPeakMessage2(0, 1);
        setMessageFlag(0x29, false);
    }
    if (getMessageFlag(0x2C)) {
        postPeakMessage2(1, 0);
        setMessageFlag(0x2C, false);
    } else if (getMessageFlag(0x2D)) {
        postPeakMessage2(1, 1);
        setMessageFlag(0x2D, false);
    }
    if (getMessageFlag(0x30)) {
        postPeakMessage2(2, 0);
        setMessageFlag(0x30, false);
    } else if (getMessageFlag(0x31)) {
        postPeakMessage2(2, 1);
        setMessageFlag(0x31, false);
    }
    if (getMessageFlag(0x2A)) {
        postPeakMessage(0, 0);
        setMessageFlag(0x2A, false);
    } else if (getMessageFlag(0x2B)) {
        postPeakMessage(0, 1);
        setMessageFlag(0x2B, false);
    }
    if (getMessageFlag(0x2E)) {
        postPeakMessage(1, 0);
        setMessageFlag(0x2E, false);
    } else if (getMessageFlag(0x2F)) {
        postPeakMessage(1, 1);
        setMessageFlag(0x2F, false);
    }
    if (getMessageFlag(0x32)) {
        postPeakMessage(2, 0);
        setMessageFlag(0x32, false);
    } else if (getMessageFlag(0x33)) {
        postPeakMessage(2, 1);
        setMessageFlag(0x33, false);
    }
}
#endif
