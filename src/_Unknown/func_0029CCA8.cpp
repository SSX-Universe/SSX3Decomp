#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "sound/monitor.h"
#include "sound/bankmonitor.h"
#include "sound/bankmanager.h"
#include "sound/banksys.h"
#include "main/ssxapp.h"
#include "main/gamemodeman.h"
#include "be/berules.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/func_0029CCA8", UpdateTimedEvent__9cSSXAudio);
#ifdef SKIP_ASM
// In a timed event (with checkpoints), beeps at 10, 8 and 6 seconds left and every second from 4.
void cSSXAudio::UpdateTimedEvent()
{
    if (ReplayMode()) {
        return;
    }
    cGameModeMan* gameMode = SSXApp->GameModeMan;
    if (gameMode == 0) {
        return;
    }
    bool timed = gameMode->isTimed() && !cBERules::getNoCheckPoints();
    if (!timed) {
        return;
    }
    int elapsed = cAudioInterface::getAI()->getRaceTimeElapsed();
    int left = (gameMode->getTimeLimitSec() - elapsed) % 3600;
    if (left <= 0) {
        return;
    }
    if (left != mLastTimeLeft && left < 11) {
        if (left == 10 || left == 8 || left == 6 || left < 5) {
            GetStreamSys()->MONITOR_Create(
                0x1C2,
                reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cBankSys::Play2DCallback),
                GetCurrAppliedVolumePtr(keVolumeControl_ArcadeSFX, 0), 0, 0x4E, 0x7F, 0);
        }
    }
    mLastTimeLeft = left;
}
#endif
