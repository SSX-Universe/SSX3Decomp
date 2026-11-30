#include "common.h"
#include "main/gamemodeman.h"
#include "sound/bankmanager.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "main/ssxapp.h"
#include "camera/camera.h"
#include "eamath.h"
#include "main/game.h"
#include "replay/replay.h"
#include "ai/ai.h"
#include "be/beintnewrace.h"
#include "sound/icepick/worldtriggermanager.h"
#include "be/beintstat.h"
#include "sound/musicsys.h"
#include "wscript/wscriptman.h"
#include "ai/rider.h"
#include "visualfx/renderstateman.h"

INCLUDE_ASM("sound/ssxAudio", StreamToDuckVolumeControl__Fi);
#ifdef SKIP_ASM
// The PSP build asserts on any stream other than 0.
int StreamToDuckVolumeControl(int stream)
{
    int volumeControl = 0;
    if (stream == 0) {
        volumeControl = 0x173; // the volume control id; no name known
    }
    return volumeControl;
}
#endif

INCLUDE_ASM("sound/ssxAudio", SSXAUDIO_Init__Fi);

INCLUDE_ASM("sound/ssxAudio", SSXAUDIO_DeInit__Fv);

INCLUDE_ASM("sound/ssxAudio", __9cSSXAudioii14eSOUNDDEF_MODE);

INCLUDE_ASM("sound/ssxAudio", func_00285210);

INCLUDE_ASM("sound/ssxAudio", SetMode__9cSSXAudio14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
eSOUNDMANAGER_SETMODE cSSXAudio::SetMode(eSOUNDDEF_MODE mode)
{
    eSOUNDMANAGER_SETMODE result = (*Unknown118)->cSoundSys::SetMode(mode);
    if (result == keSOUNDMANAGER_SETMODE_SUCCESS) {
        mAudioMode = mode;
    }
    return result;
}
#endif

INCLUDE_ASM("sound/ssxAudio", func_002854F8);

INCLUDE_ASM("sound/ssxAudio", Calc3DPos__9cSSXAudioPC20cBankMonitorInstanceP11SNDPLAYOPTS);

INCLUDE_ASM("sound/ssxAudio", SetAudioUpdateState__9cSSXAudio12eUpdateState);
#ifdef SKIP_ASM
void cSSXAudio::SetAudioUpdateState(eUpdateState state)
{
    if (mUpdateState != state) {
        mUpdateState = state;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", Update__9cSSXAudiofb);

INCLUDE_ASM("sound/ssxAudio", GetFocusRider__9cSSXAudioi);

INCLUDE_ASM("sound/ssxAudio", BANKMONITOR_DestroyAll__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::BANKMONITOR_DestroyAll()
{
    func_002A7718(this);
    (*Unknown118)->BANKMONITOR_DestroyAll();
}
#endif

INCLUDE_ASM("sound/ssxAudio", BANKMONITOR_DestroyAll__9cSSXAudioPM11cControllerFP11cControllerP20cBankMonitorInstancef_v);
#ifdef SKIP_ASM
void cSSXAudio::BANKMONITOR_DestroyAll(tSndPlayCallback callback)
{
    (*Unknown118)->BANKMONITOR_DestroyAll(callback);
}
#endif

INCLUDE_ASM("sound/ssxAudio", FrontEndLoad__9cSSXAudio);

INCLUDE_ASM("sound/ssxAudio", FrontEndFadeSong__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::FrontEndFadeSong()
{
    GetMusicSys()->unknownSlot4(1);
}
#endif

INCLUDE_ASM("sound/ssxAudio", FrontEndPurge__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::FrontEndPurge()
{
    if (Unknown608C == 2 || Unknown6090 == 2) {
        GetMusicSys()->func_002B3AC0();
    } else {
        GetMusicSys()->func_002B3D48(1.0f);
    }
    SetAudioUpdateState(static_cast<eUpdateState>(0));
    (*Unknown118)->func_002ADDA0();
    (*Unknown118)->UnknownSlot2();
    (*Unknown118)->BANK_UnLoad(0);
}
#endif

INCLUDE_ASM("sound/ssxAudio", cSSXAudio_FrontEndLoad);

INCLUDE_ASM("sound/ssxAudio", InGameInit__9cSSXAudio);

INCLUDE_ASM("sound/ssxAudio", InGameDeInit__9cSSXAudio);

INCLUDE_ASM("sound/ssxAudio", InGamePurge__9cSSXAudio);
#ifdef SKIP_ASM
// Cancels pending loads and unloads every bank but 13.
void cSSXAudio::InGamePurge()
{
    func_002A6F38();
    (*Unknown118)->ASYNCSYS_CancelAll();
    for (int i = 0; i < 17; i++) {
        if (i != 13) {
            (*Unknown118)->BANK_UnLoad(i);
        }
    }
    (*Unknown118)->BANK_DeallocMem(3);
    (*Unknown118)->BANK_DeallocMem(12);
    (*Unknown118)->ASYNCSYS_DeInit();
    func_0029F5E0();
}
#endif

INCLUDE_ASM("sound/ssxAudio", func_00286CA8__9cSSXAudioG11tResourceIDPc);
#ifdef SKIP_ASM
// Banks 8 and 9 hold the sounds that come with a track section.
void cSSXAudio::func_00286CA8(tResourceID rid, char* data)
{
    int bank = rid.m_Index;
    if (data) {
        (*Unknown118)->BANK_Attach(bank + 8, data, 0x20000);
        mBankAttached[bank] = 1;
        mAttachedSection[bank] = rid.m_Section;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", UnAttachAudioBank__9cSSXAudioG11tResourceIDPc);

INCLUDE_ASM("sound/ssxAudio", StartEvent__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::StartEvent()
{
    SetAudioUpdateState(static_cast<eUpdateState>(6));
    gWorldTriggerManager->ResetStates();
    BeginAllRiderSound();
    Unknown582C = cAudioInterface::getGame()->getAI()->getAITick();
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race->getGamePath() == kGAMEPATH_SINGLEEVENT || race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
        func_002A39E0();
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", OnFinishEvent__9cSSXAudioP6cRider);

INCLUDE_ASM("sound/ssxAudio", RestartEvent__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::RestartEvent()
{
    ResetAudioVariables();
    if (!func_002A4040()) {
        if (!func_00295028(0, 0)) {
            func_00295628(0, 0, -1, 0, 0);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", PartialRestart__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PartialRestart()
{
    ResetAudioVariables();
    if (func_002A4168() || func_002A41D8()) {
        if (!func_002A4040() && Unknown5824 >= SSXApp->getGameManager()->iNextHeat) {
            if (!func_00295028(0, 0)) {
                func_00295628(0, 0, -1, 0, 0);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", ResetAudioVariables__9cSSXAudio);
#ifdef SKIP_ASM
// Stops the lift, the uber spin and every rider's wipeout sounds, and restarts the world triggers.
void cSSXAudio::ResetAudioVariables()
{
    ResetLift();
    EndUberSpin(0);
    DuckToStream(3, 0.5f, 1.0f);
    gWorldTriggerManager->ResetStates();
    int numRiders = cAudioInterface::getAI()->getNumRiders();
    for (int i = 0; i < numRiders; i++) {
        WipeoutSlideEnd(cAudioInterface::getAI()->getRider(i));
        WipeoutTumbleEnd(cAudioInterface::getAI()->getRider(i));
    }
    Unknown6074 = 0.0f;
    Unknown6078 = 0;
    if (Unknown59E4 > 0) {
        (*Unknown118)->BANKMONITOR_StopHandle(Unknown59E0, Unknown6074, MONITOR_BANK);
        Unknown59E4 = 0;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", func_002872A8);

INCLUDE_ASM("sound/ssxAudio", Volume2Float__9cSSXAudioi);
#ifdef SKIP_ASM
float cSSXAudio::Volume2Float(int volume)
{
    return bracket(0.0f, volume * (1.0f / 11.0f), 1.0f);
}
#endif

INCLUDE_ASM("sound/ssxAudio", func_00287410__9cSSXAudioi);
#ifdef SKIP_ASM
// The music volume: ambience follows it, and so does the DJ while DJ speech is in use.
void cSSXAudio::func_00287410(int volume)
{
    float level = Volume2Float(volume);
    SetCurrVolume(keVolumeControl_Music, level);
    SetCurrVolume(keVolumeControl_Ambient, level);
    if (mUseDJSpeech && Unknown608C != 2) {
        SetCurrVolume(keVolumeControl_DJ, level);
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", SetSFXVolume__9cSSXAudioi);
#ifdef SKIP_ASM
// Applies a menu slider step to every effects control; the arcade ones only follow with arcade effects on.
void cSSXAudio::SetSFXVolume(int volume)
{
    float level = Volume2Float(volume);
    SetCurrVolume(keVolumeControl_SFX, level);
    SetCurrVolume(keVolumeControl_PA, level);
    SetCurrVolume(keVolumeControl_Board, level);
    SetCurrVolume(keVolumeControl_Collision, level);
    if (mArcadeSFX) {
        SetCurrVolume(keVolumeControl_ArcadeSFX, level);
        SetCurrVolume(keVolumeControl_ArcadeSpeech, level);
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", func_00287520__9cSSXAudioi);
#ifdef SKIP_ASM
// The character volume.
void cSSXAudio::func_00287520(int volume)
{
    SetCurrVolume(keVolumeControl_Character, Volume2Float(volume));
}
#endif

INCLUDE_ASM("sound/ssxAudio", func_00287558__9cSSXAudiob);
#ifdef SKIP_ASM
void cSSXAudio::func_00287558(bool useDJSpeech)
{
    if (useDJSpeech && Unknown608C != 2 && Unknown608C != 3) {
        SetCurrVolume(keVolumeControl_DJ, GetCurrSetVolume(keVolumeControl_Music));
        mUseDJSpeech = true;
    } else {
        SetCurrVolume(keVolumeControl_DJ, 0.0f);
        mUseDJSpeech = false;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", SetArcadeSFX__9cSSXAudiob);
#ifdef SKIP_ASM
// With arcade effects on, the arcade controls follow the effects volume; otherwise they are muted.
void cSSXAudio::SetArcadeSFX(bool arcade)
{
    if (arcade) {
        SetCurrVolume(keVolumeControl_ArcadeSFX, GetCurrSetVolume(keVolumeControl_SFX));
        SetCurrVolume(keVolumeControl_ArcadeSpeech, GetCurrSetVolume(keVolumeControl_SFX));
    } else {
        SetCurrVolume(keVolumeControl_ArcadeSFX, 0.0f);
        SetCurrVolume(keVolumeControl_ArcadeSpeech, 0.0f);
    }
    mArcadeSFX = arcade;
}
#endif

INCLUDE_ASM("sound/ssxAudio", func_00287670__9cSSXAudio);
#ifdef SKIP_ASM
// The music volume as a menu slider step.
int cSSXAudio::func_00287670()
{
    return (int)(GetCurrSetVolume(keVolumeControl_Music) * 11.0f);
}
#endif

INCLUDE_ASM("sound/ssxAudio", GetSFXVolume__9cSSXAudio);
#ifdef SKIP_ASM
// The sound effects volume as a menu slider step (0..11).
int cSSXAudio::GetSFXVolume()
{
    return (int)(GetCurrSetVolume(keVolumeControl_SFX) * 11.0f);
}
#endif

INCLUDE_ASM("sound/ssxAudio", func_002876D0__9cSSXAudio);
#ifdef SKIP_ASM
// The character volume as a menu slider step.
int cSSXAudio::func_002876D0()
{
    return (int)(GetCurrSetVolume(keVolumeControl_Character) * 11.0f);
}
#endif

INCLUDE_ASM("sound/ssxAudio", SetCurrVolume__9cSSXAudio14eVolumeControlf);

INCLUDE_ASM("sound/ssxAudio", GetCurrSetVolume__9cSSXAudio14eVolumeControl);
#ifdef SKIP_ASM
float cSSXAudio::GetCurrSetVolume(eVolumeControl control)
{
    return mVolumeControl[control].mSetVolume;
}
#endif

INCLUDE_ASM("sound/ssxAudio", GetCurrAppliedVolume__9cSSXAudio14eVolumeControli);
#ifdef SKIP_ASM
float cSSXAudio::GetCurrAppliedVolume(eVolumeControl control, int channel)
{
    if (control != keVolumeControl_Character || channel >= 10) {
        return mVolumeControl[control].mAppliedVolume;
    }
    return mCharacterAppliedVolume[channel];
}
#endif

INCLUDE_ASM("sound/ssxAudio", GetCurrAppliedVolumePtr__9cSSXAudio14eVolumeControli);
#ifdef SKIP_ASM
// The applied volume a sound should follow; the first ten character channels have their own.
float* cSSXAudio::GetCurrAppliedVolumePtr(eVolumeControl control, int channel)
{
    if (control != keVolumeControl_Character || channel >= 10) {
        return &mVolumeControl[control].mAppliedVolume;
    }
    return &mCharacterAppliedVolume[channel];
}
#endif

INCLUDE_ASM("sound/ssxAudio", GetCurrSetVolumePtr__9cSSXAudio14eVolumeControl);
#ifdef SKIP_ASM
float* cSSXAudio::GetCurrSetVolumePtr(eVolumeControl control)
{
    return &mVolumeControl[control].mSetVolume;
}
#endif

INCLUDE_ASM("sound/ssxAudio", IncCurrVolume__9cSSXAudio14eVolumeControl);
#ifdef SKIP_ASM
void cSSXAudio::IncCurrVolume(eVolumeControl control)
{
    SetCurrVolume(control, mVolumeControl[control].mSetVolume + 1.0f / 11.0f);
}
#endif

INCLUDE_ASM("sound/ssxAudio", DecCurrVolume__9cSSXAudio14eVolumeControl);
#ifdef SKIP_ASM
void cSSXAudio::DecCurrVolume(eVolumeControl control)
{
    SetCurrVolume(control, mVolumeControl[control].mSetVolume - 1.0f / 11.0f);
}
#endif

INCLUDE_ASM("sound/ssxAudio", DuckVolume__9cSSXAudioUiff);

INCLUDE_ASM("sound/ssxAudio", UpdateDuck__9cSSXAudio);

INCLUDE_ASM("sound/ssxAudio", DuckToStream__9cSSXAudioiff);
#ifdef SKIP_ASM
// Ducks the other volumes under a stream, or (stream 3, none) brings them back up.
void cSSXAudio::DuckToStream(int stream, float time, float scale)
{
    if (stream == 3) {
        if (mStreamIsDucked) {
            DuckVolume(StreamToDuckVolumeControl(mDuckStream), 1.0f, time);
            mDuckScale = scale;
            mDuckStream = stream;
            mStreamIsDucked = false;
        }
    } else if (!mStreamIsDucked) {
        DuckVolume(StreamToDuckVolumeControl(stream), scale, time);
        mDuckStream = stream;
        mStreamIsDucked = true;
        mDuckScale = scale;
        mDuckedStreamHasStarted = false;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", LoadMixes__9cSSXAudio);

INCLUDE_ASM("sound/ssxAudio", MixIntToFloat__9cSSXAudioii);
#ifdef SKIP_ASM
float cSSXAudio::MixIntToFloat(int control, int value)
{
    if (value >= 0) {
        return value * 0.01f;
    }
    if (mMixing) {
        return mMixFinalValue[control];
    }
    return mMixLevel[control];
}
#endif

INCLUDE_ASM("sound/ssxAudio", MixVolume__9cSSXAudioi);

INCLUDE_ASM("sound/ssxAudio", ChangeMixFinalAndStepValues__9cSSXAudioiffb);
#ifdef SKIP_ASM
void cSSXAudio::ChangeMixFinalAndStepValues(int control, float value, float time, bool step)
{
    mMixFinalValue[control] = value;
    if (mMixFinalValue[control] != mMixLevel[control]) {
        if (step) {
            mMixStep[control] = (mMixFinalValue[control] - mMixLevel[control]) / time * (1.0f / 60.0f);
        }
    } else {
        mMixStep[control] = 0.0f;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", UpdateMix__9cSSXAudio);

INCLUDE_ASM("sound/ssxAudio", GetClosestCamera__9cSSXAudioP8t4Vector);

INCLUDE_ASM("sound/ssxAudio", GetClosestCamera__9cSSXAudioPC6cRider);
#ifdef SKIP_ASM
// A local human rider's own view, else the camera closest to the rider. The casts: the PSP signature takes a
// const rider, but cBeing's getters aren't const.
int cSSXAudio::GetClosestCamera(const cRider* rider)
{
    if (cAudioInterface::isInGame()) {
        bool localHuman = rider->Human && rider->Local;
        if (localHuman) {
            return rider->ViewIndex;
        }
        if (GetNumViews() != 1) {
            return GetClosestCamera(const_cast<t4Vector*>(&const_cast<cRider*>(rider)->getPosition()));
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxAudio", GetCameraPos__9cSSXAudioi);
#ifdef SKIP_ASM
const t4Vector& cSSXAudio::GetCameraPos(int view)
{
    return cAudioInterface::getGameView(view)->getPosition();
}
#endif

INCLUDE_ASM("sound/ssxAudio", ReplayMode__9cSSXAudio);
#ifdef SKIP_ASM
bool cSSXAudio::ReplayMode()
{
    if (cAudioInterface::isInGame() && cAudioInterface::getGame()->Replay &&
        cAudioInterface::getGame()->Replay->isPlayback()) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("sound/ssxAudio", CameraInRange__9cSSXAudioRC8t4Vectorf);
#ifdef SKIP_ASM
// The first view whose camera is within range (in metres) of position, or -1.
int cSSXAudio::CameraInRange(const t4Vector& position, float range)
{
    float rangeSq = range * 100.0f;
    rangeSq *= rangeSq;
    for (int view = 0; view < GetNumViews(); view++) {
        t4Vector offset = GetCameraPos(view) - position;
        if (offset * offset < rangeSq) {
            return view;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/ssxAudio", InCameraView__9cSSXAudioRC8t4Vectorf);
#ifdef SKIP_ASM
// Whether some view's camera is within range (in metres) of position with position below it.
bool cSSXAudio::InCameraView(const t4Vector& position, float range)
{
    float rangeSq = range * 100.0f;
    rangeSq *= rangeSq;
    for (int view = 0; view < GetNumViews(); view++) {
        t4Vector offset = GetCameraPos(view) - position;
        if (offset * offset < rangeSq && offset.z > 0.0f) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("sound/ssxAudio", GetNumViews__9cSSXAudio);
#ifdef SKIP_ASM
// One view outside the game.
int cSSXAudio::GetNumViews()
{
    if (cAudioInterface::getApp()->getGame()) {
        return cAudioInterface::getNumGameView();
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxAudio", InitSoundLevels__9cSSXAudio16eGameAudioStates);

INCLUDE_ASM("sound/ssxAudio", SetPreset__9cSSXAudioi);

INCLUDE_ASM("sound/ssxAudio", PrevPreset__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PrevPreset()
{
    if (mPreset == 0) {
        mPreset = 5;
    } else {
        mPreset--;
    }
    SetPreset(mPreset);
}
#endif

INCLUDE_ASM("sound/ssxAudio", NextPreset__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::NextPreset()
{
    if (++mPreset == 6) {
        mPreset = 0;
    }
    SetPreset(mPreset);
}
#endif

INCLUDE_ASM("sound/ssxAudio", func_00289400);

INCLUDE_ASM("sound/ssxAudio", func_00289448);

INCLUDE_ASM("sound/ssxAudio", func_00289470);

INCLUDE_ASM("sound/ssxAudio", func_00289520);

INCLUDE_ASM("sound/ssxAudio", HandleUserChunk__9cSSXAudioP17SNDUSERDATACBINFO);
#ifdef SKIP_ASM
void cSSXAudio::HandleUserChunk(SNDUSERDATACBINFO* info)
{
    if (info->Type == 3) {
        gSSXAudio->HandleStreamChunk(info);
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", HandleStreamChunk__9cSSXAudioP17SNDUSERDATACBINFO);
#ifdef SKIP_ASM
void cSSXAudio::HandleStreamChunk(SNDUSERDATACBINFO* info)
{
}
#endif

INCLUDE_ASM("sound/ssxAudio", ApplyRMSData__9cSSXAudio);

INCLUDE_ASM("sound/ssxAudio", DuckByRMS__9cSSXAudiof);
#ifdef SKIP_ASM
// Ducks by the level read from the voice's RMS data, when it changes.
void cSSXAudio::DuckByRMS(float level)
{
    if (mLastRMSDuckLevel != level) {
        DuckVolume(1, level, 0.0f);
        mLastRMSDuckLevel = level;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", CancelRMSData__9cSSXAudio);
#ifdef SKIP_ASM
// Fades the RMS duck level back to full.
void cSSXAudio::CancelRMSData()
{
    mValidRMSData = false;
    mRMSFinalValue = 1.0f;
    mRMSStepFrame = 0;
    mRMSStepValue = 1.0f - mRMSCurValue;
}
#endif

INCLUDE_ASM("sound/ssxAudio", UpdateAudioWorldPainter__9cSSXAudioP6cRider);

INCLUDE_ASM("sound/ssxAudio", NeedWPAmbience__9cSSXAudio);
#ifdef SKIP_ASM
bool cSSXAudio::NeedWPAmbience()
{
    return Unknown608C == 2;
}
#endif

INCLUDE_ASM("sound/ssxAudio", ReactToWPAmbienceEvent__9cSSXAudioP6cRiderPC13tWPInGameData);
#ifdef SKIP_ASM
void cSSXAudio::ReactToWPAmbienceEvent(cRider* rider, const tWPInGameData* data)
{
    if (rider == GetFocusRider(-1) && data) {
        int event = const_cast<tWPInGameData*>(data)->BankID();
        if (event != -1) {
            if (event == 31) {
                if (GetMusicSys()->func_002B49E0() != 101) {
                    func_0028CF98(0, 0, 1, 0);
                }
            } else if (event == 32) {
                if (GetMusicSys()->func_002B49E0() != 102) {
                    func_0028CF98(0, 0, 2, 0);
                }
            } else if (event != 33) {
                GetMusicSys()->unknownSlot4(event);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", RiderCreated__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::RiderCreated(cRider* rider)
{
}
#endif

INCLUDE_ASM("sound/ssxAudio", RiderDeleted__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::RiderDeleted(cRider* rider)
{
    StopRiderSound(rider);
}
#endif

INCLUDE_ASM("sound/ssxAudio", PlayAniTag__9cSSXAudioP6cRideri);
#ifdef SKIP_ASM
// The sounds that animation tags 80-82 ask for.
void cSSXAudio::PlayAniTag(cRider* rider, int tag)
{
    if (tag == 80) {
        BindingsOff(rider);
    } else if (tag == 81) {
        BindingsOn(rider);
    } else if (tag == 82) {
        UndoBindings(rider);
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", PauseAudio__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PauseAudio()
{
    if (!mAudioPaused) {
        PauseSFX();
        GetMusicSys()->func_002B3A70();
        mAudioPaused = true;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", ResumeAudio__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::ResumeAudio()
{
    if (mAudioPaused) {
        func_002B3A98(&Unknown118);
        ResumeSFX();
        mAudioPaused = false;
        if (Unknown5828) {
            func_002B11B0(Unknown5560, 0);
            func_002A4550();
            Unknown5828 = 0;
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", GetCharacterLevel__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// 0 for a stat level under 4, 1 under 8, else 2.
int cSSXAudio::GetCharacterLevel(cRider* rider)
{
    cBEStatInterface* stats = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat));
    int statLevel = stats->getStatLevel(rider->getAIIndex());
    if (statLevel < 4) {
        return 0;
    } else if (statLevel < 8) {
        return 1;
    } else {
        return 2;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", ReactToWPMixEvent__9cSSXAudioP6cRiderP13tWPInGameData);
#ifdef SKIP_ASM
void cSSXAudio::ReactToWPMixEvent(cRider* rider, tWPInGameData* data)
{
    if (rider == GetFocusRider(-1) && data) {
        MixVolume(data->MixPreset());
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", BEAudioModeToAudioMode__9cSSXAudioUc);
#ifdef SKIP_ASM
// Maps the back end's audio option to the sound library's speaker mode.
int cSSXAudio::BEAudioModeToAudioMode(unsigned char mode)
{
    int audioMode = 1;
    switch (mode)
    {
    case 0:
        break;
    case 1:
        audioMode = 2;
        break;
    case 2:
        audioMode = 0;
        break;
    case 3:
        audioMode = 3;
        break;
    }
    return audioMode;
}
#endif

