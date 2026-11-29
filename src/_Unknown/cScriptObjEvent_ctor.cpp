#include "common.h"
#include "scripter/scriptobjevent.h"

INCLUDE_ASM("_Unknown/cScriptObjEvent_ctor", __15cScriptObjEvent);
#ifdef SKIP_ASM
cScriptObjEvent::cScriptObjEvent() : cScriptObject(5)
{
    mNumAbortWorldScripts = 0;
    mHasTriggeredSpeechEvents = false;
    mCheckForStopOnSpeechEnd = false;
    mpSoundBankInfo = 0;
    for (int i = 0; i < 4; i++) {
        mSounds[i].Reset();
    }
}
#endif
