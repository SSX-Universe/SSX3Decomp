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

INCLUDE_ASM("_Unknown/func_001E2370", setPeakForeshadowFlags__Fi);
#ifdef SKIP_ASM
// Sets a peak's two foreshadowing flags (those postPeakForeshadowMessage checks).
void setPeakForeshadowFlags(int peak)
{
    if (SSXApp->getGame()->getReplay()->isPlayback()) {
        return;
    }
    switch (peak) {
    case 0:
        setMessageFlag(0x1C, true);
        setMessageFlag(0x1D, true);
        break;
    case 1:
        setMessageFlag(0x1E, true);
        setMessageFlag(0x1F, true);
        break;
    case 2:
        setMessageFlag(0x20, true);
        setMessageFlag(0x21, true);
        break;
    }
}
#endif
