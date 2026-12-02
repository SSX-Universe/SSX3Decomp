#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/bankmonitor.h"
#include "sound/audiointerface.h"
#include "ai/rider.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_00293018", HandleCarve__9cSSXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
// The carve loop, like HandleGlide with the second surface slot.
void cSSXAudio::HandleCarve(cBankMonitorInstance* instance, float value)
{
    cRider* rider = static_cast<cRider*>(instance->GetPtr());
    int vol = 0;
    int pitch = 0x40;
    int state = rider->getMotionState();
    if (state == MS_Air || state == MS_Handplant) {
        if (GetSurfaceProgramType(rider->LastSnowType[1], rider) == 2) {
            rider->LastSnowType[1] = 9;
        }
    } else {
        int surface = Surface(rider);
        if (surface != rider->LastSnowType[1]) {
            rider->LastSnowType[1] = surface;
            instance->Reset();
            BeginCarve(rider, Surface(rider));
        } else {
            CarveProgram(Surface(rider), rider, vol, pitch);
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
