#include "common.h"
#include "be/beintreward.h"
#include "fe/messagecenter.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_001E2518", func_001E2518__Fv);
#ifdef SKIP_ASM
void func_001E2518()
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    if (!func_001E3A30(0x3C)) {
        func_001E3A78(0x3C, true);
        func_001E2FE0(0xFF, 0);
    }
}
#endif
