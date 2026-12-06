#include "common.h"
#include "be/beintreward.h"
#include "fe/messagecenter.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_001E2578", func_001E2578__Fv);
#ifdef SKIP_ASM
void func_001E2578()
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    if (!func_001E3A30(0x38)) {
        func_001E3A78(0x38, true);
        func_001E2FE0(0xFB, 0);
    }
}
#endif
