#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/bankmonitor.h"
#include "sound/audiointerface.h"
#include "ai/rider.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_00292EF8", HandleAIGlide__9cSSXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
// The computer riders' glide loop: only on the ground or a rail, with no wipeout check.
void cSSXAudio::HandleAIGlide(cBankMonitorInstance* instance, float value)
{
    cRider* rider = static_cast<cRider*>(instance->GetPtr());
    int state = rider->getMotionState();
    if (state != rider->LastMotionType[0]) {
        rider->LastMotionType[0] = state;
    }
    int vol = 0;
    int pitch = 0x40;
    if (state == MS_Ground || state == MS_Railslide) {
        int surface = Surface(rider);
        if (surface != rider->LastSnowType[0]) {
            rider->LastSnowType[0] = surface;
            instance->Reset();
            BeginGlide(rider, Surface(rider));
        }
        AIGlideProgram(Surface(rider), rider, vol, pitch);
    }
    bool paused = cPauseState::isPaused(1) || cAudioInterface::getGame()->getReplay()->isPauseAI();
    if (paused) {
        vol = 0;
    }
    instance->UpdateVol(vol);
    instance->PitchUpdate(pitch);
}
#endif
