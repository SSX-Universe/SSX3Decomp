#include "common.h"
#include "sound/ssxaudio.h"
#include "sound/bankmonitor.h"
#include "sound/audiointerface.h"
#include "ai/rider.h"
#include "main/game.h"
#include "replay/replay.h"

INCLUDE_ASM("_Unknown/func_00292CB8", HandleChatter__9cSSXAudioP20cBankMonitorInstancef);
#ifdef SKIP_ASM
// The board chatter loop: its program sets the volume and pitch on the ground; silent in a wipeout, past the
// finish line and while the game is paused.
void cSSXAudio::HandleChatter(cBankMonitorInstance* instance, float value)
{
    cRider* rider = static_cast<cRider*>(instance->GetPtr());
    int vol = 0;
    int pitch = 0x40;
    if (rider->getMotionState() == MS_Ground) {
        ChatterProgram(rider, vol, pitch);
    }
    if (rider->getMotionState() == MS_Wipeout) {
        vol = 0;
    }
    if (rider->isPastFinishLine()) {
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
