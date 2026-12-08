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

INCLUDE_ASM("_Unknown/func_001E2370", func_001E2370__Fi);
#ifdef SKIP_ASM
// Sets a peak's two foreshadowing flags (those func_001E1C10 checks).
void func_001E2370(int peak)
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    switch (peak) {
    case 0:
        func_001E3A78(0x1C, true);
        func_001E3A78(0x1D, true);
        break;
    case 1:
        func_001E3A78(0x1E, true);
        func_001E3A78(0x1F, true);
        break;
    case 2:
        func_001E3A78(0x20, true);
        func_001E3A78(0x21, true);
        break;
    }
}
#endif
