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
#include "sound/banksys.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "main/sectionman.h"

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
    cSSXAudio* pAudio = cAudioInterface::bxAudio();

    for (int i = 0; i < 4; i++) {
        tScriptObjEventSound& sound = mSounds[i];
        if (sound.soundHandle < 0) {
            continue;
        }
        if (sound.endSound) {
            pAudio->GetStreamSys()->BANKMONITOR_StopHandle(sound.soundHandle, 0.0f, MONITOR_BANK);
            sound.Reset();
        } else if (!pAudio->GetStreamSys()->BANKMONITOR_GetHandle(sound.soundHandle, MONITOR_BANK)) {
            sound.Reset();
        }
    }

    if (mCheckForStopOnSpeechEnd) {
        mCheckForStopOnSpeechEnd = false;
        if (pAudio->GetSpeechSys()->SPEECH_IsReady(0)) {
            ScriptEngine->SkipNISListScripts(static_cast<eNISList>(ScriptEngine->mPlayingNISList), 1, true);
        }
    }
}
#endif

INCLUDE_ASM("scripter/scriptobjevent", OnStartObjectUse__15cScriptObjEventi);
#ifdef SKIP_ASM
void cScriptObjEvent::OnStartObjectUse(int playerID)
{
    cScriptObject::OnStartObjectUse(playerID);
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
void cScriptObjEvent::OnEndObjectUse(int playerID)
{
    cScriptObject::OnEndObjectUse(playerID);
    for (int i = 0; i < mNumAbortWorldScripts; i++) {
        cWScriptMan::TheWScriptMan->runFunc(mAbortWorldScripts[i].worldSectionID, mAbortWorldScripts[i].hashID);
    }
    if (mHasTriggeredSpeechEvents) {
        cAudioInterface::bxAudio()->OnEndObjectUse();
    }
    for (int i = 0; i < 4; i++) {
        int handle = mSounds[i].soundHandle;
        if (handle >= 0) {
            cAudioInterface::bxAudio()->GetStreamSys()->BANKMONITOR_StopHandle(handle, 0.0f, MONITOR_BANK);
        }
        mSounds[i].Reset();
    }
    tSSXFrameGameEvent frameInfo;
    GetSSXGameEventFrame(GetPlayer(), &frameInfo);
    if (frameInfo.pEnviroStateList) {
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
bool cScriptObjEvent::IsMatchingEntity(cScriptPlayerEntity* pEntity, int type)
{
    if (type == 7) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("scripter/scriptobjevent", OnInSeqKeyEvent__15cScriptObjEventP19cScriptPlayerEntityifi);
#ifdef SKIP_ASM
// Runs the frame's game events: world scripts (keeping each one's abort script for OnEndObjectUse), the indoor
// render state (key bits 8 and 4), music and speech events, and the event sounds (bit 2 marks the playing ones to
// end unless the frame still has them; bit 1 starts the sounds that begin at or after time).
void cScriptObjEvent::OnInSeqKeyEvent(cScriptPlayerEntity* pEntity, int type, float currFrame, int eventBits)
{
    tSSXFrameGameEvent frameInfo;
    GetSSXGameEventFrame(pEntity, &frameInfo);
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    tSSXScriptHeader* header = GetSSXScriptHeader(pEntity->GetOwner());
    int worldSectionID;
    if (header->isTransport) {
        worldSectionID = ScriptEngine->GetTransportWorldSectionID();
    } else {
        worldSectionID = SSXApp->getGame()->getSectionMan()->getWorldSectionIDFromBELocationID(
            race->getLocation()->locationID);
    }

    int i;
    for (i = 0; i < frameInfo.numWorldScriptEvent; i++) {
        tWorldScriptEvent* event = &frameInfo.pWorldScriptEventArray[i];
        cWScriptMan::TheWScriptMan->runFunc(worldSectionID, event->eventID);
        unsigned int abortScript = event->pCustom->abortScript;
        if (abortScript != kNoScriptHashID) {
            bool found = false;
            for (int j = 0; j < mNumAbortWorldScripts; j++) {
                if (abortScript == mAbortWorldScripts[j].hashID &&
                    worldSectionID == mAbortWorldScripts[j].worldSectionID) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                mAbortWorldScripts[mNumAbortWorldScripts].hashID = abortScript;
                mAbortWorldScripts[mNumAbortWorldScripts].worldSectionID = worldSectionID;
                mNumAbortWorldScripts++;
            }
        }
    }

    if (eventBits & 8) {
        cRenderStateMan::setIndoor(false);
    }
    if (eventBits & 4) {
        cRenderStateMan::setIndoor(true);
    }

    cSSXAudio* audio = cAudioInterface::bxAudio();
    for (i = 0; i < frameInfo.numMusicEvent; i++) {
        tMusicEvent* music = &frameInfo.pMusicEventArray[i];
        if (music->eventID != 0xFF) {
            audio->OnScriptMusicEvent(music->eventID, 0);
        }
    }
    for (i = 0; i < frameInfo.numSpeechEvent; i++) {
        tSpeechEvent* speech = &frameInfo.pSpeechEventArray[i];
        if (speech->eventID != 0x11) {
            if (speech->eventID == 0x10) {
                mCheckForStopOnSpeechEnd = true;
            } else {
                audio->OnInSeqKeyEvent(speech->eventID);
                mHasTriggeredSpeechEvents = true;
            }
        }
    }

    if (eventBits & 2) {
        for (i = 0; i < 4; i++) {
            if (mSounds[i].soundHandle >= 0) {
                mSounds[i].endSound = true;
            }
        }
        for (tSound* sound = frameInfo.pSoundList; sound != 0; sound = sound->pNext) {
            mSounds[sound->data.trackIndex].endSound = false;
        }
    }

    if (eventBits & 1) {
        for (tSound* sound = frameInfo.pSoundList; sound != 0; sound = sound->pNext) {
            if (sound->data.scriptStartFrame < currFrame) {
                break;
            }
            int track = sound->data.trackIndex;
            bool start = true;
            if (mSounds[track].soundHandle >= 0) {
                start = false;
                if (mSounds[track].soundID != sound->data.objectID) {
                    audio->GetStreamSys()->BANKMONITOR_StopHandle(mSounds[track].soundHandle, 0.0f, MONITOR_BANK);
                    start = true;
                }
            }
            if (start) {
                int gameSound;
                int bankNum;
                ScriptSoundIDToGameSoundInfo(sound->data.objectID, gameSound, bankNum);
                static_cast<cBankSys*>(audio)->SFX_Begin(bankNum, gameSound);
                audio->GetStreamSys()->OPTS_Vol(sound->pCustom->volume);
                audio->GetStreamSys()->OPTS_VolControl(audio->GetCurrAppliedVolumePtr(keVolumeControl_Character, 0));
                audio->GetStreamSys()->OPTS_Viewport(0);
                mSounds[track].soundHandle = audio->SFX_End();
                mSounds[track].soundID = sound->data.objectID;
                mSounds[track].endSound = false;
            }
        }
    }
}
#endif

INCLUDE_ASM("scripter/scriptobjevent", ScriptSoundIDToGameSoundInfo__15cScriptObjEventiRiT2);
#ifdef SKIP_ASM
void cScriptObjEvent::ScriptSoundIDToGameSoundInfo(int scriptSoundID, int& gameSoundIndex, int& gameSoundBankID)
{
    gameSoundBankID = mpSoundBankInfo->bankNum;
    gameSoundIndex = scriptSoundID;
}
#endif

