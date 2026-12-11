#include "common.h"
#include "be/beintreward.h"
#include "fe/messagecenter.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_001E2578", postAwardMessage38__Fv);
#ifdef SKIP_ASM
void postAwardMessage38()
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    if (!getMessageFlag(0x38)) {
        setMessageFlag(0x38, true);
        postMessage(0xFB, 0);
    }
}
#endif
