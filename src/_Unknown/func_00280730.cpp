#include "common.h"
#include "scripter/scriptobjevent.h"
#include "scripter/scriptentity.h"
#include "scripter/ssxscriptengine.h"

INCLUDE_ASM("_Unknown/func_00280730", OnStartObjectUse__15cScriptObjEventi);
#ifdef SKIP_ASM
void cScriptObjEvent::OnStartObjectUse(int playerId)
{
    cScriptObject::OnStartObjectUse(playerId);
    mNumAbortWorldScripts = 0;
    mHasTriggeredSpeechEvents = false;
    mCheckForStopOnSpeechEnd = false;
    mpSoundBankInfo = ScriptEngine->GetSoundBankInfo(GetSSXScriptHeader(GetPlayer()->GetOwner())->bankNum);
    for (int i = 0; i < 4; i++) {
        mSounds[i].Reset();
    }
}
#endif
