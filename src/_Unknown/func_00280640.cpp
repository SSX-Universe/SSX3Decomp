#include "common.h"
#include "scripter/scriptobjevent.h"
#include "scripter/ssxscriptengine.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "sound/bankmanager.h"
#include "sound/bankmonitor.h"
#include "sound/speechsys.h"

INCLUDE_ASM("_Unknown/func_00280640", Update__15cScriptObjEvent);
#ifdef SKIP_ASM
// Frees the sound slots whose sounds have finished (or stops the ones flagged to end), then skips the
// playing NIS scripts once speech has finished if that was requested.
void cScriptObjEvent::Update()
{
    cSSXAudio* audio = cAudioInterface::bxAudio();

    for (int i = 0; i < 4; i++) {
        tScriptObjEventSound& sound = mSounds[i];
        if (sound.soundHandle < 0) {
            continue;
        }
        if (sound.endSound) {
            audio->GetStreamSys()->BANKMONITOR_StopHandle(sound.soundHandle, 0.0f, MONITOR_BANK);
            sound.Reset();
        } else if (!audio->GetStreamSys()->BANKMONITOR_GetHandle(sound.soundHandle, MONITOR_BANK)) {
            sound.Reset();
        }
    }

    if (mCheckForStopOnSpeechEnd) {
        mCheckForStopOnSpeechEnd = false;
        if (audio->GetSpeechSys()->func_002B0E28(0)) {
            ScriptEngine->SkipNISListScripts(static_cast<eNISList>(ScriptEngine->mPlayingNISList), 1, true);
        }
    }
}
#endif
