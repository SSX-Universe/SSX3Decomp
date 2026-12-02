#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/bankmonitor.h"
#include "sound/audiointerface.h"
#include "ai/rider.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_00292DA0", HandleGlide__9cSSXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
// The human riders' glide loop: restarts it when the surface changes, else runs the surface's program; in the
// air or a handplant a hard surface is remembered as 9. Silent in a wipeout and while the game is paused.
void cSSXAudio::HandleGlide(cBankMonitorInstance* instance, float value)
{
    cRider* rider = static_cast<cRider*>(instance->GetPtr());
    int state = rider->getMotionState();
    if (state != rider->LastMotionType[0]) {
        rider->LastMotionType[0] = state;
    }
    int vol = 0;
    int pitch = 0x40;
    if (state == MS_Air || state == MS_Handplant) {
        if (GetSurfaceProgramType(rider->LastSnowType[0], rider) == 2) {
            rider->LastSnowType[0] = 9;
        }
    } else {
        int surface = Surface(rider);
        if (surface != rider->LastSnowType[0]) {
            rider->LastSnowType[0] = surface;
            instance->Reset();
            BeginGlide(rider, surface);
        } else {
            GlideProgram(Surface(rider), rider, vol, pitch);
        }
    }
    if (rider->getMotionState() == MS_Wipeout) {
        vol = 0;
    }
    bool paused = cPauseState::isPaused(1) || cAudioInterface::getGame()->getReplay()->isPauseAI();
    if (paused) {
        vol = 0;
    }
    instance->UpdateVol(vol);
    instance->PitchUpdate(pitch);
}
#endif
