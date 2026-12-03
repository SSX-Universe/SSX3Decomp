#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "ai/rider.h"
#include "main/game.h"
#include "main/gamestate.h"

INCLUDE_ASM("_Unknown/func_0029B738", UpdateLandedUber__9cSSXAudio);
#ifdef SKIP_ASM
// Plays speech 2 when the focus rider reaches the top uber level while riding (not right after the focus moved
// to another view).
void cSSXAudio::UpdateLandedUber()
{
    if (ReplayMode()) {
        return;
    }
    cRider* rider = GetFocusRider(-1);
    if (rider->ViewIndex == mLastUberView) {
        if (rider->UberState == eUS_SuperUberMax && mLastUberState != eUS_SuperUberMax
            && cAudioInterface::getGame()->getCurrentState() == kGFSM_Riding) {
            func_002A3DE0(rider, 2);
        }
    } else {
        mLastUberView = rider->ViewIndex;
    }
    mLastUberState = rider->UberState;
}
#endif
