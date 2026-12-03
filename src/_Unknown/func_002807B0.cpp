#include "common.h"
#include "scripter/scriptobjevent.h"
#include "scripter/ssxscriptengine.h"
#include "wscript/wscriptman.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("_Unknown/func_002807B0", OnEndObjectUse__15cScriptObjEventi);
#ifdef SKIP_ASM
// Cleared when the event frame has an environment state list, where the PSP calls cRenderStateMan::setIndoor(false);
// on the PS2 it is a flag of its own (small data, see docs/unnamed_symbols.md).
extern int D_004A087C;

void cScriptObjEvent::OnEndObjectUse(int playerId)
{
    cScriptObject::OnEndObjectUse(playerId);
    for (int i = 0; i < mNumAbortWorldScripts; i++) {
        cWScriptMan::TheWScriptMan->runFunc(mAbortWorldScripts[i].worldSectionID, mAbortWorldScripts[i].hashID);
    }
    if (mHasTriggeredSpeechEvents) {
        cAudioInterface::bxAudio()->func_002A1BD0();
    }
    for (int i = 0; i < 4; i++) {
        int handle = mSounds[i].soundHandle;
        if (handle >= 0) {
            cAudioInterface::bxAudio()->GetStreamSys()->BANKMONITOR_StopHandle(handle, 0.0f, MONITOR_BANK);
        }
        mSounds[i].Reset();
    }
    tSSXFrameGameEvent frame;
    GetSSXGameEventFrame(GetPlayer(), &frame);
    if (frame.pEnviroStateList) {
        D_004A087C = 0;
    }
    mNumAbortWorldScripts = 0;
    mHasTriggeredSpeechEvents = false;
    mCheckForStopOnSpeechEnd = false;
    mpSoundBankInfo = 0;
}
#endif
