#include "common.h"
#include "scripter/scriptobjevent.h"
#include "scripter/ssxscriptengine.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "sound/bankmanager.h"
#include "sound/bankmonitor.h"
#include "sound/speechsys.h"
#include "scripter/scriptentity.h"
#include "scripter/scsndmgr.h"
#include "wscript/wscriptman.h"
#include "visualfx/renderstateman.h"

INCLUDE_ASM("scripter/scriptobjevent", __15cScriptObjEvent);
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

INCLUDE_ASM("scripter/scriptobjevent", Update__15cScriptObjEvent);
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

INCLUDE_ASM("scripter/scriptobjevent", OnStartObjectUse__15cScriptObjEventi);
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

INCLUDE_ASM("scripter/scriptobjevent", OnEndObjectUse__15cScriptObjEventi);
#ifdef SKIP_ASM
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
        cRenderStateMan::setIndoor(false);
    }
    mNumAbortWorldScripts = 0;
    mHasTriggeredSpeechEvents = false;
    mCheckForStopOnSpeechEnd = false;
    mpSoundBankInfo = 0;
}
#endif

INCLUDE_ASM("scripter/scriptobjevent", IsMatchingEntity__15cScriptObjEventP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
// PSP: the entity argument is unused; only type 7 matches.
bool cScriptObjEvent::IsMatchingEntity(cScriptPlayerEntity* entity, int type)
{
    if (type == 7) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("scripter/scriptobjevent", OnInSeqKeyEvent__15cScriptObjEventP19cScriptPlayerEntityifi);

INCLUDE_ASM("scripter/scriptobjevent", ScriptSoundIDToGameSoundInfo__15cScriptObjEventiRiT2);
#ifdef SKIP_ASM
void cScriptObjEvent::ScriptSoundIDToGameSoundInfo(int scriptSound, int& sound, int& bankNum)
{
    bankNum = mpSoundBankInfo->bankNum;
    sound = scriptSound;
}
#endif

