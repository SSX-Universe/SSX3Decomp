#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/crowdsys.h"
#include "ai/rider.h"
#include "ai/airpredictor.h"

INCLUDE_ASM("_Unknown/func_00294678", LiftWithAirTime__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// While the air prediction runs the rider needs a lift sound; once it is done, the long-air speech and, for the
// rider in focus after more than 2 seconds of air, the crowd's cheer.
void cSSXAudio::LiftWithAirTime(cRider* rider)
{
    bool simDone = rider->getAirPredictor()->isSimDone();
    if (!simDone) {
        SetNeedLift(rider->getAIIndex(), true);
        return;
    }
    int view = -1;
    SetNeedLift(rider->getAIIndex(), false);
    float airTime = rider->getAirPredictor()->TotalAirTime;
    func_0029FCC8(rider);
    if (ReplayMode()) {
        view = 0;
    } else if (rider->isLocalHuman()) {
        view = rider->ViewIndex;
    }
    if (GetFocusRider(view) == rider && 2.0f < airTime) {
        reinterpret_cast<cCrowdSys*>(this)->func_002A7408(view);
    }
}
#endif
