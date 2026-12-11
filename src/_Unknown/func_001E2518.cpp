#include "common.h"
#include "be/beintreward.h"
#include "fe/messagecenter.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_001E2518", postAwardMessage3C__Fv);
#ifdef SKIP_ASM
void postAwardMessage3C()
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    if (!getMessageFlag(0x3C)) {
        setMessageFlag(0x3C, true);
        postMessage(0xFF, 0);
    }
}
#endif
