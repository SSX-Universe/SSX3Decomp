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
#include "sound/speechsys.h"
#include "sound/crowdsys.h"
#include "filesys.h"
#include "bx/appman.h"
#include "ai/player.h"
#include "be/beintreward.h"
#include "be/beintplayer.h"
#include "world/world.h"
#include "worldpainter/worldpainterman.h"
#include <stdio.h>
#include "sound/streamsys.h"
#include "render/screentint.h"
#include "bx/memman.h"
#include <string.h>
#include "wscript/wscriptman.h"
#include "ai/rider.h"
#include "visualfx/renderstateman.h"
#include "worldpainter/worldpainterquery.h"
#include "confman/cmaudio.h"
#include "scripter/ssxscriptengine.h"

// The tuning scales the volume controls and the character channels are multiplied by (all 1.0; unnamed).
extern float gSFXScaling;
extern float gMusicScaling;
extern float gCharSpchScaling;
extern float gDJSpchScaling;
extern float gPASpchScaling;
extern float gBoardScaling;
extern float gCollisionScaling;
extern float gAmbientScaling;
extern float gArcadeSFXScaling;
extern float gArcadeSpeechScaling;
extern float gMobyScaling;
extern float gKaoriScaling;
extern float gAerielScaling;
extern float gMacScaling;
extern float gZoeScaling;
extern float gGrommetScaling;
extern float gEliseScaling;
extern float gRocoScaling;
extern float gPsymonScaling;
extern float gDeiterScaling;

extern const char D_00482820[];
cSSXAudio* gSSXAudio = 0;
float gSFXScaling = 1.0f;
float gMusicScaling = 1.0f;
float gCharSpchScaling = 1.0f;
float gDJSpchScaling = 1.0f;
float gPASpchScaling = 1.0f;
float gBoardScaling = 1.0f;
float gCollisionScaling = 1.0f;
float gAmbientScaling = 1.0f;
float gArcadeSFXScaling = 1.0f;
float gArcadeSpeechScaling = 1.0f;
float gMobyScaling = 1.0f;
float gKaoriScaling = 1.0f;
float gAerielScaling = 1.0f;
float gMacScaling = 1.0f;
float gZoeScaling = 1.0f;
float gGrommetScaling = 1.0f;
float gEliseScaling = 1.0f;
float gRocoScaling = 1.0f;
float gPsymonScaling = 1.0f;
float gDeiterScaling = 1.0f;
#ifdef SKIP_ASM
const char* kpSoundBankConfigFilename = "data/config/banks.inf";
const char* kpCrowdConfigFilename = "data/config/crowd.inf";
const char* kpPlaylistConfigFilename = "data/config/playlist.inf";
const char* kpAudioMixFilename = "data/config/mix.inf";
#else
// The asm build has the strings in the .rodata block D_00482820 (an INCLUDE_RODATA line below); literals here would
// put them in .rodata a second time.
const char* kpSoundBankConfigFilename = D_00482820 + 0x28;
const char* kpCrowdConfigFilename = D_00482820 + 0x40;
const char* kpPlaylistConfigFilename = D_00482820 + 0x58;
const char* kpAudioMixFilename = D_00482820 + 0x78;
#endif
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3568[] = "CHAR";
char D_004A3570[] = "GLOBAL";
char D_004A3578[] = "FE";
char D_004A3580[] = "MAIN";
char D_004A3588[] = "%s%s%s";
char D_004A3590[] = "data/";
char D_004A3598[] = "charsel";
char D_004A35A0[] = "WORLD";
char D_004A35A8[] = "";
char D_004A35B0[] = "BOARD";
char D_004A35B8[] = "CROWD";
char D_004A35C0[] = "AUX";
char D_004A35C8[] = "TRICKY";
char D_004A35D0[] = "LAND";
char D_004A35D8[] = "MUSIC";
char D_004A35E0[] = "DJ";
char D_004A35E8[] = "PA";
char D_004A35F0[] = "AMBIENT";
char D_004A35F8[] = "TIME";
#endif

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

// The file with the list of names (small data), and the key looked up in it (both unnamed).
extern const char* kpPlaylistConfigFilename;

// FrontEndLoad's config file (a name, small data), its section and key names, and the front end's music.
extern const char* kpSoundBankConfigFilename;
// InGameLoad's crowd config file, "data/config/crowd.inf" (small data, unnamed).
extern const char* kpCrowdConfigFilename;
// The world painter regions of the three per-view queries.
extern tWorldPainterRegionType D_004A5268;
extern tWorldPainterRegionType D_004A5270;
extern tWorldPainterRegionType D_004A5278;

// A cSSXAudio method as a monitor callback.
#define MUSIC_CALLBACK(method) \
    reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cSSXAudio::method)

INCLUDE_ASM("sound/ssxAudio", SSXAUDIO_Init__Fi);
#ifdef SKIP_ASM
void SSXAUDIO_Init(int mode)
{
    if (!gSSXAudio) {
        gSSXAudio = new ("SSXAudioSystem", 0x80000400, 0) cSSXAudio(0x1C, 3, static_cast<eSOUNDDEF_MODE>(mode));
    }
    gSSXAudio->GetStreamSys()->MONITOR_BeginMonitoring();
}
#endif

INCLUDE_ASM("sound/ssxAudio", SSXAUDIO_DeInit__Fv);
#ifdef SKIP_ASM
// Deletes the audio system (a virtual delete through cBankManager's cAsyncSys vtable at +0x1D4).
void SSXAUDIO_DeInit()
{
    delete gSSXAudio;
    gSSXAudio = 0;
}
#endif

INCLUDE_ASM("sound/ssxAudio", __9cSSXAudioiii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
// "CHAR", the character speech stream's name (small data, unnamed).

cSSXAudio::cSSXAudio(int MaxBanks, int MaxStreams, eSOUNDDEF_MODE audioMode)
    : cSoundSys(audioMode), cBankManager(MaxBanks, audioMode), cStreamSys(MaxBanks, MaxStreams, audioMode),
      cController(MaxBanks, MaxStreams, audioMode), mSpeechBigHandle(0), mSpeechLanguage(-1), mFEDJVolume(1.0f),
      mGruntCycle(0), mPlayDJRadioBigOutro(0), mPlayRiderFinishLine(0), mPlayDJBanter(0), mPlayDJZoneBanter(0), mPlayDJNewLocationBanter(0), mPlayDJEventIntro(0),
      Unknown5764(-1), mPlayDJRadioBigIntro(0), mPlayDJFirstSpoke(0), mPlayDJFreeRideIntro(0), mPlayDJArtistIntro(0), mPlayDJTextMessage(0), mDJTextMessageState(1),
      mPlayDJBCIntro(0), mPlayRiderBCChallenge(0), Unknown578C(0), mFirstTimeOnPeak(1), Unknown5794(1), mNextDJBanter(-1), mSpeechCooldown(0),
      mLastUberState(-1), mLastUberView(0), mResetSpeechOnResume(0), mPlayHistory(200), mLastPatchRID(0xFFFFFFFF),
      mToneHandle(-1), mInBigChallenge(0), mBigChallengeStarting(0), mUberSpinHandle(-1), mAvalancheHitIndex(-1), mAvalancheInstanceCount(0),
      mRadioModeID(0), mLoadedRadioModeID(0), mRadioPlayList(0), Unknown6254(0), Unknown627C(1), mTransportTrack(23),
      mReplayMusicStarted(0), mReplayMusicWasPlaying(0), mLastEventSong(-1), mLoadScreenLoopHandle(-1), mArcadeSFX(0),
      mUseDJSpeech(0), mDucking(0), mDuckCurValue(1.0f), mDuckStream(3), mDuckScale(1.0f), mStreamIsDucked(0),
      mLastMix(-1), mAudioUpdateState(DEFAULT_UPDATE), mRMSDataFrameRate(60), mValidRMSData(0), mRMSStepFrame(1),
      mPlayIntroMovieWithDJ(1)
{
    mAudioMode = audioMode;
    Unknown6250 = 0;
    for (int i = 0; i < keVolumeControl_Num; i++) {
        mDuckLevel[i] = 1.0f;
        mMixLevel[i] = 1.0f;
    }
    SetCurrVolume(keVolumeControl_Master, 10.0f / 11.0f);
    mPreset = 0;
    SetPreset(0);
    LoadSongNames();
    SetActivePlayList(mPlayListNames[0]);
    LoadMixes();
    InitAttachedSounds();
    SNDSYS_adduserdataclient(HandleUserChunk);
    mSFXPaused = 0;
    mAudioPaused = 0;
    for (int j = 0; j < 2; j++) {
        mTrackBankLoaded[j] = 0;
        mTrackBankLoadedSection[j] = -1;
    }
    mBoostBarPreviousValue[0] = 0;
    mBoostBarPreviousValue[1] = 0;
    mUberSecPreviousValue[0] = 0;
    mUberSecPreviousValue[1] = 0;
    int none = -1;
    for (int k = 2; k >= 0; k--) {
        mAvalancheHitHandles[k] = none;
    }
    ResetLift();
    for (int l = 22; l >= 0; l--) {
        mFirstTimeOnTrack[l] = 0;
    }
    ResetResultsSpeech(1);
    OpenSpeechLanguage(0);
    SPEECH_Init();
    SPEECH_CreateChannel(0, 0, (int)"CHAR", (int)GetCurrAppliedVolumePtr(keVolumeControl_Character, 0), 1, -1);
    LoadTransitionBank();
}
#endif

INCLUDE_ASM("sound/ssxAudio", _$_9cSSXAudio);
#ifdef SKIP_ASM
// Unhooks the stream user-data callback, shuts down speech and frees the big file the constructor opened. The PSP
// destructor also stops EATrax; mPlayHistory's destructor is inlined here.
cSSXAudio::~cSSXAudio()
{
    MusicDeInit();
    SNDSYS_removeuserdataclient(HandleUserChunk);
    GetSpeechSys()->SPEECH_Deinit();
    if (mSpeechBigHandle) {
        FILESYS_delbigsync(mSpeechBigHandle, 100);
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", SetMode__9cSSXAudio14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
eSOUNDMANAGER_SETMODE cSSXAudio::SetMode(eSOUNDDEF_MODE mode)
{
    eSOUNDMANAGER_SETMODE retVal = GetStreamSys()->cSoundSys::SetMode(mode);
    if (retVal == keSOUNDMANAGER_SETMODE_SUCCESS) {
        mAudioMode = mode;
    }
    return retVal;
}
#endif

INCLUDE_ASM("sound/ssxAudio", PlayPositional__9cSSXAudioiPCciP8t4VectoriPvfii);
#ifdef SKIP_ASM
int cSSXAudio::PlayPositional(int stream, const char* name, int offset, t4Vector* position, int priority, void* ptr,
                             float radius, int pan, int side)
{
    int handle = GetStreamSys()->STREAM_Queue(stream, priority, name, offset);
    if (handle < 0) {
        return handle;
    }
    GetStreamSys()->OPTS_Open();
    if (radius <= 0.0f) {
        if (pan) {
            GetStreamSys()->OPTS_Radius(cfm_sav::Audio_Speech_kCharSpeechRadius, -1.0f);
        } else {
            GetStreamSys()->OPTS_Radius(100.0f, -1.0f);
        }
    } else {
        GetStreamSys()->OPTS_Radius(radius, -1.0f);
    }
    GetStreamSys()->OPTS_Ptr(ptr);
    if (position) {
        GetStreamSys()->OPTS_Position(position);
        GetStreamSys()->OPTS_Viewport(GetClosestCamera(position));
    }
    if (cBE::getBE()->getInterface(kInt_Newrace) && cBENewRaceInterface::newRace.cGamePath == kGAMEPATH_MULTIPLAYER && pan &&
        !ReplayMode()) {
        // The PSP build has no setters for these two (only OPTS_GetTwoPlayerPan/Side).
        GetStreamSys()->mTwoPlayerPan[GetStreamSys()->mInst] = true;
        GetStreamSys()->mTwoPlayerSide[GetStreamSys()->mInst] = side;
    }
    cBankMonitorInstance* instance = GetStreamSys()->BANKMONITOR_Create(handle, 0x7F, MONITOR_STREAM);
    if (instance) {
        // The stream instance pointer goes into SetStream's bank int.
        instance->SetStream(reinterpret_cast<int>(GetStreamSys()->STREAM_GetInstance(stream)), name, offset);
    }
    GetStreamSys()->OPTS_Close();
    return handle;
}
#endif

INCLUDE_ASM("sound/ssxAudio", Calc3DPos__9cSSXAudioPC20cBankMonitorInstanceP11SNDPLAYOPTS);
#ifdef SKIP_ASM
// Sets a sound's azimuth and elevation from where it is relative to its viewport's camera, and returns its
// squared distance in metres.
float cSSXAudio::Calc3DPos(const cBankMonitorInstance* Inst, SNDPLAYOPTS* Opts)
{
    if (!cAudioInterface::getApp()->InGame()) {
        return 1.0f;
    }
    cGame* game = cAudioInterface::getGame();
    const t4Vector* pos = Inst->mPosition;
    t3Vector rel(game->getGameView(Inst->mViewport)->CamMat * t4Vector(pos->Vector.X, pos->Vector.Y, pos->Vector.Z, 1.0f));
    rel.Vector.Z += -100.0f;
    rel.Vector.Y += 25.0f;
    rel.Vector.X *= 0.01f;
    rel.Vector.Y *= 0.01f;
    rel.Vector.Z *= 0.01f;
    if (mAudioMode == 0) {
        Opts->azimuth = 0;
        Opts->elevation = 0;
    } else {
        if (Inst->mTwoPlayerPan) {
            if (Inst->mTwoPlayerSide) {
                Opts->azimuth = 0x4000;
            } else {
                Opts->azimuth = 0xC000;
            }
        } else {
            Opts->azimuth = static_cast<int>(EA::Math::fATan2(rel.Vector.X, rel.Vector.Z) * (32768.0f / EA::Math::kPi));
        }
        Opts->elevation = static_cast<int>(
            EA::Math::fATan2(rel.Vector.Y, EA::Math::fSqrt(rel.Vector.X * rel.Vector.X + rel.Vector.Z * rel.Vector.Z)) * (32768.0f / EA::Math::kPi));
    }
    return rel.Vector.X * rel.Vector.X + rel.Vector.Y * rel.Vector.Y + rel.Vector.Z * rel.Vector.Z;
}
#endif

INCLUDE_ASM("sound/ssxAudio", SetAudioUpdateState__9cSSXAudio12eUpdateState);
#ifdef SKIP_ASM
void cSSXAudio::SetAudioUpdateState(eUpdateState State)
{
    if (mAudioUpdateState != State) {
        mAudioUpdateState = State;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", Update__9cSSXAudiofb);
#ifdef SKIP_ASM
void cSSXAudio::Update(float Time, bool inGame)
{
    // Retail's name for this one is doubtful: it reads two small data flags and answers once.
    if (cScreenTint::PlayThunder()) {
        cAudioInterface::bxAudio()->PlayThunder(0.0f);
    }
    cController::Update(Time);
    if (mDuckStream != 3) {
        if (!mDuckedStreamHasStarted) {
            if (GetStreamSys()->STREAM_Playing(mDuckStream)) {
                mDuckedStreamHasStarted = true;
            }
        } else if (!GetStreamSys()->STREAM_Playing(mDuckStream)) {
            DuckToStream(3, 0.5f, 1.0f);
        }
    }
    UpdateDuck();
    UpdateMix();
    if (cAudioInterface::getApp()->getGame()) {
        UpdateMusic();
        if (mAudioUpdateState == INGAME_UPDATE) {
            if (!mAudioPaused) {
                UpdateMusicFadeIn();
            }
            PlayHistoryUpdate();
            if (cAudioInterface::getGame()->mCurrentStateID == kGFSM_Riding) {
                UpdateLift();
            } else {
                ResetLift();
            }
            UpdateAttachedSounds();
            UpdateMusicRequest();
            UpdateTrackBanks();
            UpdateBoostBar();
            UpdateLandedUber();
            UpdateTimedEvent();
            UpdateTone();
            if (mAudioPaused && !cPauseState::isPaused(2)) {
                ResumeAudio();
            }
        }
    }
    ApplyRMSData();
}
#endif

INCLUDE_ASM("sound/ssxAudio", GetFocusRider__9cSSXAudioi);
#ifdef SKIP_ASM
// The rider the sounds follow. view -1: the local human with the best race ranking; -2: the first local
// human; otherwise the rider in that view.
cRider* cSSXAudio::GetFocusRider(int viewport)
{
    if (ReplayMode()) {
        return cAudioInterface::getAI()->getPlayer(0);
    }
    if (viewport == -1) {
        int focus = 0;
        int bestRanking = 30000;
        for (int i = 0; i < cAudioInterface::getAI()->getNumPlayers(); i++) {
            cRider* rider = cAudioInterface::getAI()->getRider(i);
            if (rider->isLocalHuman() && rider->RaceRanking < bestRanking) {
                bestRanking = rider->RaceRanking;
                focus = i;
            }
        }
        return cAudioInterface::getAI()->getRider(focus);
    }
    if (viewport == -2) {
        for (int i = 0; i < cAudioInterface::getAI()->getNumRiders(); i++) {
            cRider* rider = cAudioInterface::getAI()->getRider(i);
            if (rider->isLocalHuman()) {
                return rider;
            }
        }
    } else {
        for (int i = 0; i < cAudioInterface::getAI()->getNumRiders(); i++) {
            cRider* rider = cAudioInterface::getAI()->getRider(i);
            if (rider->ViewIndex == viewport) {
                return rider;
            }
        }
    }
    return cAudioInterface::getAI()->getRider(0);
}
#endif

INCLUDE_ASM("sound/ssxAudio", BANKMONITOR_DestroyAll__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::BANKMONITOR_DestroyAll()
{
    CROWD_StopAll();
    GetStreamSys()->cBankMonitor::BANKMONITOR_DestroyAll();
}
#endif

INCLUDE_ASM("sound/ssxAudio", BANKMONITOR_DestroyAll__9cSSXAudioPM11cControllerFP11cControllerP20cBankMonitorInstancef_v);
#ifdef SKIP_ASM
void cSSXAudio::BANKMONITOR_DestroyAll(tSndPlayCallback Callback)
{
    GetStreamSys()->cBankMonitor::BANKMONITOR_DestroyAll(Callback);
}
#endif

INCLUDE_ASM("sound/ssxAudio", FrontEndLoad__9cSSXAudio);
#ifdef SKIP_ASM
// Loads the front end's banks and starts its music.
void cSSXAudio::FrontEndLoad()
{
    InitSoundLevels(eGameAudioState_FE);
    SetAudioUpdateState(FE_UPDATE);
    FileParser file(kpSoundBankConfigFilename, 0x100);
    char basePath[0x80];
    file.rewind();
    if (file.FindSection("GLOBAL")) {
        while (!file.IsEOF()) {
            file.GetName();
            file.AssignString("BASEPATH", basePath);
        }
    }
    file.rewind();
    if (file.FindSection("FE")) {
        char path[0x80];
        strcpy(path, basePath);
        while (!file.IsEOF()) {
            const char* key = file.GetName();
            file.AssignString("BASEPATH", path);
            const char* mainKey = "MAIN";
            if (!strcasecmp(key, mainKey)) {
                char name[0x60];
                file.AssignString("MAIN", name);
                char bankFile[0x40];
                sprintf(bankFile, "%s%s%s", "data/", path, name);
                GetStreamSys()->BANK_SyncLoad(0, bankFile, 0);
            }
        }
    }
    DuckToStream(3, 0.5f, 1.0f);
    GetMusicSys()->MUSIC_Play("charsel", 12, GetCurrAppliedVolumePtr(keVolumeControl_Music, 0), 1);
    GetMusicSys()->SetStreamVolume(301);
    mFrontEndMusicState = 10;
    mLoadedRadioModeID = mRadioModeID;
    ResumeAudio();
}
#endif

INCLUDE_ASM("sound/ssxAudio", FrontEndFadeSong__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::FrontEndFadeSong()
{
    GetMusicSys()->MUSIC_EventIfChanged(1);
}
#endif

INCLUDE_ASM("sound/ssxAudio", FrontEndPurge__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::FrontEndPurge()
{
    if (mRadioModeID == 2 || mLoadedRadioModeID == 2) {
        GetMusicSys()->MUSIC_Stop();
    } else {
        GetMusicSys()->MUSIC_FadeOut(1.0f);
    }
    SetAudioUpdateState(DEFAULT_UPDATE);
    GetStreamSys()->MONITOR_DestroyAll();
    GetStreamSys()->BANKMONITOR_DestroyAll();
    GetStreamSys()->BANK_UnLoad(0);
}
#endif

INCLUDE_ASM("sound/ssxAudio", InGameLoad__9cSSXAudio);
#ifdef SKIP_ASM
// Loads the in-game banks: each WORLD section of the bank list names its banks by slot (MAIN, BOARD, ...).
void cSSXAudio::InGameLoad()
{
    char world[0x40];
    strcpy(world, "WORLD");
    InitSoundLevels(eGameAudioState_Mountain);
    GetStreamSys()->ASYNCSYS_Init(0, 0);
    strcpy(mUsedBank, "");
    mNextUsedBank = 0;
    char basePath[0x80];
    FileParser file(kpSoundBankConfigFilename, 0x100);
    file.rewind();
    if (file.FindSection("GLOBAL")) {
        while (!file.IsEOF()) {
            if (!strcasecmp(file.GetName(), "BASEPATH")) {
                file.AssignString("BASEPATH", basePath);
            }
        }
    }
    char path[0x80];
    char name[0x60];
    char bankFile[0x70];
    file.rewind();
    const char* section;
    while ((section = file.FindNextSection()) != 0) {
        if (strcmp(section, world)) {
            continue;
        }
        strcpy(path, basePath);
        strcpy(mSwapBasePath, path);
        while (!file.IsEOF()) {
            const char* key = file.GetName();
            file.AssignString("BASEPATH", path);
            if (!strcasecmp(key, "MAIN")) {
                file.AssignString("MAIN", name);
                sprintf(bankFile, "%s%s%s", "data/", path, name);
                GetStreamSys()->BANK_SyncLoad(0, bankFile, 0);
            } else if (!strcasecmp(key, "BOARD")) {
                file.AssignString("BOARD", name);
                sprintf(bankFile, "%s%s%s", "data/", path, name);
                GetStreamSys()->BANK_SyncLoad(1, bankFile, 0);
            } else if (!strcasecmp(key, "SPUBOARD")) {
                file.AssignString("SPUBOARD", name);
                sprintf(bankFile, "%s%s%s", "data/", path, name);
                GetStreamSys()->BANK_SyncLoad(16, bankFile, 0);
            } else if (!strcasecmp(key, "CROWD")) {
                file.AssignString("CROWD", name);
                sprintf(bankFile, "%s%s%s", "data/", path, name);
                GetStreamSys()->BANK_SyncLoad(5, bankFile, 0);
            } else if (!strcasecmp(key, "AUX")) {
                file.AssignString("AUX", name);
                sprintf(bankFile, "%s%s%s", "data/", path, name);
                GetStreamSys()->BANK_SyncLoad(6, bankFile, 0);
            } else if (!strcasecmp(key, "TRICKY")) {
                file.AssignString("TRICKY", name);
                sprintf(bankFile, "%s%s%s", "data/", path, name);
                GetStreamSys()->BANK_SyncLoad(7, bankFile, 0);
            } else if (!strcasecmp(key, "MOUNTAIN")) {
                file.AssignString("MOUNTAIN", name);
                sprintf(bankFile, "%s%s%s", "data/", path, name);
                GetStreamSys()->BANK_SyncLoad(2, bankFile, 0);
            } else if (!strcasecmp(key, "TRANSPORT")) {
                file.AssignString("TRANSPORT", name);
                sprintf(bankFile, "%s%s%s", "data/", path, name);
                GetStreamSys()->BANK_SyncLoad(4, bankFile, 0);
            } else if (!strcasecmp(key, "LAND")) {
                file.AssignString("LAND", name);
                sprintf(bankFile, "%s%s%s", "data/", path, name);
                GetStreamSys()->BANK_SyncLoad(10, bankFile, 0);
            }
        }
    }
    GetStreamSys()->BANK_AllocMem(3, 0x19000, 0, 0);
    GetStreamSys()->BANK_AllocMem(12, 0x6A400, 0, 0);
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    // One crowd instance per view: two in multiplayer. (cCrowdSys is one of cSSXAudio's bases, not modelled yet:
    // the cast stands in for the base call until they are.)
    if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
        reinterpret_cast<cCrowdSys*>(this)->CROWD_Init(kpCrowdConfigFilename, world, 2, 5);
    } else {
        reinterpret_cast<cCrowdSys*>(this)->CROWD_Init(kpCrowdConfigFilename, world, 1, 5);
    }
    LoadGruntBank(0);
    Unknown627C = 1;
}
#endif

INCLUDE_ASM("sound/ssxAudio", InGameInit__9cSSXAudio);
#ifdef SKIP_ASM
// Starts the event's music, makes the world painter queries and notes which tracks are new to the rider.
void cSSXAudio::InGameInit()
{
    cBERewardInterface* reward = static_cast<cBERewardInterface*>(cBE::getBE()->getInterface(kInt_Reward));
    int identity = cAudioInterface::getAI()->getRider(0)->getIdentity();
    unsigned long playList = reward->getPlayList(0, identity);
    int radioMode = reward->getRadioMode(0, identity);
    SetMusicMode(radioMode);
    SetPlaylist(playList);
    if (!mSongPlaying || GetMusicSys()->MUSIC_GetState() != 401) {
        PickRandomSong();
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        if (race->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
            StartEventMusic(0, 0, -1, 0);
        } else {
            StartEventMusic(0x24, 0, -1, 0);
        }
    }
    ResetLift();
    cWorldPainterMan* painter = SSXApp->getGame()->World->m_pWorldPainterMan;
    mpMusicQuery[0] = painter->getQuery(D_004A5268);
    mpMusicQuery[1] = painter->getQuery(D_004A5268);
    mpAmbienceQuery[0] = painter->getQuery(D_004A5278);
    mpAmbienceQuery[1] = painter->getQuery(D_004A5278);
    mpMixQuery[0] = painter->getQuery(D_004A5270);
    mpMixQuery[1] = painter->getQuery(D_004A5270);
    Unknown626C = 0;
    mMusicRequestPending = 0;
    mPlayingTone = 0;
    mLastWPMusicType = -1;
    mLastWPMusicValue = -1;
    Unknown6270 = 1;
    mLastPatchRID.m_bfRID.m_uiSectionID = 50;
    DuckToStream(3, 0.5f, 1.0f);
    Unknown6288 = 0;
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
        for (int location = 0; location < kMAX_LOCATIONS; location++) {
            cBENewPlayerInterface* player =
                static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
            mFirstTimeOnTrack[location] = player->isFirstTimeOnTrack(cAudioInterface::getAI()->getRider(0)->getAIIndex(),
                                                               static_cast<eBELocationID>(location));
        }
    }
    ResetMusicState();
    StartEvent();
    StartDJIntro();
}
#endif

INCLUDE_ASM("sound/ssxAudio", InGameDeInit__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::InGameDeInit()
{
    ResumeAudio();
    SetAudioUpdateState(DEFAULT_UPDATE);
    GetMusicSys()->MUSIC_Stop();
    StopTone(0.0f);
    ResetSpeechFlags();
    StopAllRiderSounds();
    delete mpMusicQuery[0];
    mpMusicQuery[0] = 0;
    delete mpMusicQuery[1];
    mpMusicQuery[1] = 0;
    delete mpAmbienceQuery[0];
    mpAmbienceQuery[0] = 0;
    delete mpAmbienceQuery[1];
    mpAmbienceQuery[1] = 0;
    delete mpMixQuery[0];
    mpMixQuery[0] = 0;
    delete mpMixQuery[1];
    mpMixQuery[1] = 0;
    ResetAttachedSounds();
    MixVolume(0);
    GetStreamSys()->MONITOR_DestroyAll();
    GetStreamSys()->BANKMONITOR_DestroyAll();
    SPEECH_Purge(GetSpeechSys(), 0);
}
#endif

INCLUDE_ASM("sound/ssxAudio", InGamePurge__9cSSXAudio);
#ifdef SKIP_ASM
// Cancels pending loads and unloads every bank but 13.
void cSSXAudio::InGamePurge()
{
    CROWD_Free();
    GetStreamSys()->ASYNCSYS_CancelAll();
    for (int i = 0; i < 17; i++) {
        if (i != 13) {
            GetStreamSys()->BANK_UnLoad(i);
        }
    }
    GetStreamSys()->BANK_DeallocMem(3);
    GetStreamSys()->BANK_DeallocMem(12);
    GetStreamSys()->ASYNCSYS_DeInit();
    UnloadGruntBanks();
}
#endif

INCLUDE_ASM("sound/ssxAudio", AttachAudioBank__9cSSXAudioG11tResourceIDPc);
#ifdef SKIP_ASM
// Banks 8 and 9 hold the sounds that come with a track section.
void cSSXAudio::AttachAudioBank(tResourceID RID, char* pData)
{
    int bank = RID.m_bfRID.m_uiUID;
    if (pData) {
        GetStreamSys()->BANK_Attach(bank + 8, pData, 0x20000);
        mTrackBankLoaded[bank] = 1;
        mTrackBankLoadedSection[bank] = RID.m_bfRID.m_uiSectionID;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", UnAttachAudioBank__9cSSXAudioG11tResourceIDPc);
#ifdef SKIP_ASM
// Stops the section's sounds and detaches its bank.
void cSSXAudio::UnAttachAudioBank(tResourceID RID, char* pData)
{
    int Bank = RID.m_bfRID.m_uiUID;
    if (mTrackBankLoadedSection[Bank] == RID.m_bfRID.m_uiSectionID) {
        switch (Bank) {
        case 0:
            GetStreamSys()->stopBankSounds(8, 0.0f);
            break;
        default:
            StopTone(0.0f);
            GetStreamSys()->stopBankSounds(9, 0.0f);
            break;
        }
        if (mTrackBankLoaded[Bank]) {
            GetStreamSys()->BANK_UnAttach(Bank + 8);
            mTrackBankLoaded[Bank] = 0;
            mTrackBankLoadedSection[Bank] = -1;
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", StartEvent__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::StartEvent()
{
    SetAudioUpdateState(INGAME_UPDATE);
    gWorldTriggerManager->ResetStates();
    BeginAllRiderSound();
    mEventStartTick = cAudioInterface::getGame()->getAI()->getAITick();
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race->getGamePath() == kGAMEPATH_SINGLEEVENT || race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
        PlayPAVenueIntro();
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", OnFinishEvent__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
// A rider finished: ends their sounds and, for the focus rider, starts the finish music and speech.
void cSSXAudio::OnFinishEvent(cRider* Rider)
{
    if (Rider == GetFocusRider(Rider->ViewIndex)) {
        // The cast is a stand-in, as in sound/crowdsys: cSSXAudio holds the crowd system's members at the same
        // offsets (probably its base class), and the cSSXAudio bases aren't declared yet.
        reinterpret_cast<cCrowdSys*>(gSSXAudio)->CROWD_PlayTrick(2, ReplayMode() ? 0 : Rider->ViewIndex);
        bool plainFinish = true;
        WipeoutSlideEnd(Rider);
        WipeoutTumbleEnd(Rider);
        EndUberSpin(Rider);
        int nextHeat = SSXApp->getGameManager()->iNextHeat;
        int heat = SSXApp->getGameManager()->iHeatNum;
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        if (static_cast<unsigned int>(race->getGameMode() - kGAMEMODE_BIGAIR) < 2 && heat < nextHeat) {
            if (IsMusicModeOn()) {
                GetMusicSys()->MUSIC_EventIfChanged(0x24);
                plainFinish = false;
                Unknown627C = 0;
            }
        }
        if (plainFinish) {
            if (IsMusicModeOn()) {
                GetMusicSys()->MUSIC_EventIfChanged(10);
            }
        }
        race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        if (!Rider->DidNotFinish) {
            if (IsRaceEvent()) {
                PlayPAFinishLine(Rider);
            } else if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
                if (cAudioInterface::getAI()->isRaceFinished()) {
                    PlayPAFinishLine(Rider);
                } else {
                    FinishPASpeech(Rider, false, -1);
                }
            } else if (heat < 3) {
                FinishPASpeech(Rider, false, -1);
            } else {
                PlayPAFinishLine(Rider);
            }
        }
        if (race->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
            OnFinishResultsSpeech();
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", RestartEvent__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::RestartEvent()
{
    ResetAudioVariables();
    if (!IsFreeride()) {
        if (!PlayHistoryExists(0, 0)) {
            PlayHistoryAdd(0, 0, -1, 0, 0);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", PartialRestart__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PartialRestart()
{
    ResetAudioVariables();
    if (IsBigAirEvent() || IsSuperpipeEvent()) {
        if (!IsFreeride() && mGateDropHeat >= SSXApp->getGameManager()->iNextHeat) {
            if (!PlayHistoryExists(0, 0)) {
                PlayHistoryAdd(0, 0, -1, 0, 0);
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
    mCurTrickPower[0] = 0.0f;
    mCurTrickPower[1] = 0.0f;
    if (mTurboRef > 0) {
        GetStreamSys()->BANKMONITOR_StopHandle(mTurboHandle, mCurTrickPower[0], MONITOR_BANK);
        mTurboRef = 0;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", StartChallengeMusic__9cSSXAudio);
#ifdef SKIP_ASM
// Called as an event starts: queues the free ride music and speech.
void cSSXAudio::StartChallengeMusic()
{
    mEventStartTick = cAudioInterface::getGame()->getAI()->getAITick();
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    int mode = race->getGameMode();
    if (mode == kGAMEMODE_TIMECHALLENGE || mode == kGAMEMODE_PNTSCHALLENGE) {
        cMusicSys* music = GetMusicSys();
        if (mSongPlaying) {
            music->MUSIC_EventIfChanged(0);
        } else {
            PickRandomSong();
            StartEventMusic(0, 0, -1, 0);
        }
        if (!PlayHistoryExists(0, 0)) {
            int event = race->getGameEvent();
            if (event == kGAMEEVENT_RIVALTIME || event == kGAMEEVENT_RIVALPOINTS) {
                if (race->getGamePath() != kGAMEPATH_MULTIPLAYER) {
                    mPlayRiderBCChallenge = 1;
                } else {
                    PlayDJRadioBigIntro(0, 0);
                    GetSpeechSys()->SPEECH_Choose(0);
                }
            }
            mPlayDJArtistIntro = 1;
            mArtistIntroSEDValue = music->MUSIC_GetSongSEDValue();
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", Volume2Float__9cSSXAudioi);
#ifdef SKIP_ASM
float cSSXAudio::Volume2Float(int v)
{
    return bracket(0.0f, v * (1.0f / 11.0f), 1.0f);
}
#endif

INCLUDE_ASM("sound/ssxAudio", SetMusicVolume__9cSSXAudioi);
#ifdef SKIP_ASM
// The music volume: ambience follows it, and so does the DJ while DJ speech is in use.
void cSSXAudio::SetMusicVolume(int volume)
{
    float level = Volume2Float(volume);
    SetCurrVolume(keVolumeControl_Music, level);
    SetCurrVolume(keVolumeControl_Ambient, level);
    if (mUseDJSpeech && mRadioModeID != 2) {
        SetCurrVolume(keVolumeControl_DJ, level);
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", SetSFXVolume__9cSSXAudioi);
#ifdef SKIP_ASM
// Applies a menu slider step to every effects control; the arcade ones only follow with arcade effects on.
void cSSXAudio::SetSFXVolume(int iVolume)
{
    float level = Volume2Float(iVolume);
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

INCLUDE_ASM("sound/ssxAudio", SetCharacterVolume__9cSSXAudioi);
#ifdef SKIP_ASM
// The character volume.
void cSSXAudio::SetCharacterVolume(int volume)
{
    SetCurrVolume(keVolumeControl_Character, Volume2Float(volume));
}
#endif

INCLUDE_ASM("sound/ssxAudio", SetUseDJSpeech__9cSSXAudiob);
#ifdef SKIP_ASM
void cSSXAudio::SetUseDJSpeech(bool useDJSpeech)
{
    if (useDJSpeech && mRadioModeID != 2 && mRadioModeID != 3) {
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
void cSSXAudio::SetArcadeSFX(bool bOn)
{
    if (bOn) {
        SetCurrVolume(keVolumeControl_ArcadeSFX, GetCurrSetVolume(keVolumeControl_SFX));
        SetCurrVolume(keVolumeControl_ArcadeSpeech, GetCurrSetVolume(keVolumeControl_SFX));
    } else {
        SetCurrVolume(keVolumeControl_ArcadeSFX, 0.0f);
        SetCurrVolume(keVolumeControl_ArcadeSpeech, 0.0f);
    }
    mArcadeSFX = bOn;
}
#endif

INCLUDE_ASM("sound/ssxAudio", GetMusicVolume__9cSSXAudio);
#ifdef SKIP_ASM
// The music volume as a menu slider step.
int cSSXAudio::GetMusicVolume()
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

INCLUDE_ASM("sound/ssxAudio", GetCharacterVolume__9cSSXAudio);
#ifdef SKIP_ASM
// The character volume as a menu slider step.
int cSSXAudio::GetCharacterVolume()
{
    return (int)(GetCurrSetVolume(keVolumeControl_Character) * 11.0f);
}
#endif

inline void cSSXAudio::ApplyDuck(int control, float level)
{
    tSoundVolume& info = mSoundVolume[control];
    mDuckLevel[control] = level;
    info.duckedVolume = info.curVolume * level;
    info.appliedVolume = info.duckedVolume * mMixLevel[control];
}

INCLUDE_RODATA("sound/ssxAudio", _vt$12cDataManager);

INCLUDE_RODATA("sound/ssxAudio", _vt$22cScriptAnimBankManager);

INCLUDE_RODATA("sound/ssxAudio", D_004825F8);

INCLUDE_RODATA("sound/ssxAudio", kRoleToFilterEnumMappingTable);
#ifdef SKIP_ASM
const int kRoleToFilterEnumMappingTable[22] = {-1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 0, 0, 0, 0, 0, 0};
#endif

INCLUDE_RODATA("sound/ssxAudio", kLocationToSectionConvTable);

INCLUDE_RODATA("sound/ssxAudio", D_004826C0);

INCLUDE_RODATA("sound/ssxAudio", D_004826D8);

INCLUDE_RODATA("sound/ssxAudio", D_004826F0);

INCLUDE_RODATA("sound/ssxAudio", D_00482760);

INCLUDE_RODATA("sound/ssxAudio", D_00482778);

INCLUDE_RODATA("sound/ssxAudio", D_00482790);

INCLUDE_RODATA("sound/ssxAudio", D_00482820);
#ifdef SKIP_ASM
// The cCircBuffer array name, shared by the inline constructor in sound/asyncsys.h (one copy in retail).
const char D_00482820[] = "CircFIFOBuff";
#endif

INCLUDE_RODATA("sound/ssxAudio", D_004828B0);

INCLUDE_RODATA("sound/ssxAudio", D_004828C0);

INCLUDE_RODATA("sound/ssxAudio", D_004828D0);

INCLUDE_RODATA("sound/ssxAudio", D_004828E0);

INCLUDE_RODATA("sound/ssxAudio", D_004828F0);

INCLUDE_ASM("sound/ssxAudio", SetCurrVolume__9cSSXAudio14eVolumeControlf);
#ifdef SKIP_ASM
// Sets a control's volume (0 to 1) and reapplies it.
void cSSXAudio::SetCurrVolume(eVolumeControl volumeControl, float v)
{
    v = (v <? 1.0f) >? 0.0f; // g++ min/max operators; fMin/fMax do not match here
    tSoundVolume& pCurrVolume = mSoundVolume[volumeControl];
    switch (volumeControl) {
    case keVolumeControl_Master:
        pCurrVolume.setVolume = v;
        pCurrVolume.curVolume = v;
        break;
    case keVolumeControl_Music:
        pCurrVolume.setVolume = v;
        pCurrVolume.curVolume = v * gMusicScaling;
        GetMusicSys()->MUSIC_Update();
        break;
    case keVolumeControl_DJ:
        pCurrVolume.setVolume = v;
        pCurrVolume.curVolume = v * gDJSpchScaling;
        break;
    case keVolumeControl_PA:
        pCurrVolume.setVolume = v;
        pCurrVolume.curVolume = v * gPASpchScaling;
        break;
    case keVolumeControl_Character:
        pCurrVolume.setVolume = v;
        pCurrVolume.curVolume = v * gCharSpchScaling;
        break;
    case keVolumeControl_SFX:
        pCurrVolume.setVolume = v;
        pCurrVolume.curVolume = v * gSFXScaling;
        break;
    case keVolumeControl_Board:
        pCurrVolume.setVolume = v;
        pCurrVolume.curVolume = v * gBoardScaling;
        break;
    case keVolumeControl_Collision:
        pCurrVolume.setVolume = v;
        pCurrVolume.curVolume = v * gCollisionScaling;
        break;
    case keVolumeControl_Ambient:
        pCurrVolume.setVolume = v;
        pCurrVolume.curVolume = v * gAmbientScaling;
        break;
    case keVolumeControl_ArcadeSFX:
        pCurrVolume.setVolume = v;
        pCurrVolume.curVolume = v * gArcadeSFXScaling;
        break;
    case keVolumeControl_ArcadeSpeech:
        pCurrVolume.setVolume = v;
        pCurrVolume.curVolume = v * gArcadeSpeechScaling;
        break;
    }
    pCurrVolume.duckedVolume = pCurrVolume.curVolume * mDuckLevel[volumeControl];
    pCurrVolume.appliedVolume = pCurrVolume.duckedVolume * mMixLevel[volumeControl];
    switch (volumeControl) {
    case keVolumeControl_Master:
        SNDmastervol(static_cast<char>(pCurrVolume.appliedVolume * 127.0f));
        break;
    case keVolumeControl_Music:
        GetMusicSys()->MUSIC_Update();
        break;
    case keVolumeControl_Character:
        mCharacterAppliedVolume[0] = pCurrVolume.appliedVolume * gMobyScaling;
        mCharacterAppliedVolume[1] = pCurrVolume.appliedVolume * gKaoriScaling;
        mCharacterAppliedVolume[2] = pCurrVolume.appliedVolume * gAerielScaling;
        mCharacterAppliedVolume[3] = pCurrVolume.appliedVolume * gMacScaling;
        mCharacterAppliedVolume[4] = pCurrVolume.appliedVolume * gZoeScaling;
        mCharacterAppliedVolume[5] = pCurrVolume.appliedVolume * gGrommetScaling;
        mCharacterAppliedVolume[6] = pCurrVolume.appliedVolume * gEliseScaling;
        mCharacterAppliedVolume[7] = pCurrVolume.appliedVolume * gRocoScaling;
        mCharacterAppliedVolume[8] = pCurrVolume.appliedVolume * gPsymonScaling;
        mCharacterAppliedVolume[9] = pCurrVolume.appliedVolume * gDeiterScaling;
        break;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", GetCurrSetVolume__9cSSXAudio14eVolumeControl);
#ifdef SKIP_ASM
float cSSXAudio::GetCurrSetVolume(eVolumeControl volumeControl)
{
    return mSoundVolume[volumeControl].setVolume;
}
#endif

INCLUDE_ASM("sound/ssxAudio", GetCurrAppliedVolume__9cSSXAudio14eVolumeControli);
#ifdef SKIP_ASM
float cSSXAudio::GetCurrAppliedVolume(eVolumeControl control, int channel)
{
    if (control != keVolumeControl_Character || channel >= 10) {
        return mSoundVolume[control].appliedVolume;
    }
    return mCharacterAppliedVolume[channel];
}
#endif

INCLUDE_ASM("sound/ssxAudio", GetCurrAppliedVolumePtr__9cSSXAudio14eVolumeControli);
#ifdef SKIP_ASM
// The applied volume a sound should follow; the first ten character channels have their own.
float* cSSXAudio::GetCurrAppliedVolumePtr(eVolumeControl volumeControl, int character)
{
    if (volumeControl != keVolumeControl_Character || character >= 10) {
        return &mSoundVolume[volumeControl].appliedVolume;
    }
    return &mCharacterAppliedVolume[character];
}
#endif

INCLUDE_ASM("sound/ssxAudio", GetCurrSetVolumePtr__9cSSXAudio14eVolumeControl);
#ifdef SKIP_ASM
float* cSSXAudio::GetCurrSetVolumePtr(eVolumeControl control)
{
    return &mSoundVolume[control].setVolume;
}
#endif

INCLUDE_ASM("sound/ssxAudio", IncCurrVolume__9cSSXAudio14eVolumeControl);
#ifdef SKIP_ASM
void cSSXAudio::IncCurrVolume(eVolumeControl control)
{
    SetCurrVolume(control, mSoundVolume[control].setVolume + 1.0f / 11.0f);
}
#endif

INCLUDE_ASM("sound/ssxAudio", DecCurrVolume__9cSSXAudio14eVolumeControl);
#ifdef SKIP_ASM
void cSSXAudio::DecCurrVolume(eVolumeControl control)
{
    SetCurrVolume(control, mSoundVolume[control].setVolume - 1.0f / 11.0f);
}
#endif

INCLUDE_ASM("sound/ssxAudio", DuckVolume__9cSSXAudioUiff);
#ifdef SKIP_ASM
// Ducks the controls named by duck's bits to level, at once or over time seconds.
void cSSXAudio::DuckVolume(unsigned int duck, float finalLevel, float time)
{
    if (time == 0.0f) {
        if (duck & 0x1) {
            ApplyDuck(keVolumeControl_Music, finalLevel);
        }
        if (duck & 0x2) {
            ApplyDuck(keVolumeControl_SFX, finalLevel);
        }
        if (duck & 0x4) {
            tSoundVolume& info = mSoundVolume[keVolumeControl_Character];
            mDuckLevel[keVolumeControl_Character] = finalLevel;
            info.duckedVolume = info.curVolume * finalLevel;
            info.appliedVolume = info.duckedVolume * mMixLevel[keVolumeControl_Character];
            mCharacterAppliedVolume[0] = info.appliedVolume * gMobyScaling;
            mCharacterAppliedVolume[1] = info.appliedVolume * gKaoriScaling;
            mCharacterAppliedVolume[2] = info.appliedVolume * gAerielScaling;
            mCharacterAppliedVolume[3] = info.appliedVolume * gMacScaling;
            mCharacterAppliedVolume[4] = info.appliedVolume * gZoeScaling;
            mCharacterAppliedVolume[5] = info.appliedVolume * gGrommetScaling;
            mCharacterAppliedVolume[6] = info.appliedVolume * gEliseScaling;
            mCharacterAppliedVolume[7] = info.appliedVolume * gRocoScaling;
            mCharacterAppliedVolume[8] = info.appliedVolume * gPsymonScaling;
            mCharacterAppliedVolume[9] = info.appliedVolume * gDeiterScaling;
        }
        if (duck & 0x8) {
            ApplyDuck(keVolumeControl_DJ, finalLevel);
        }
        if (duck & 0x80) {
            ApplyDuck(keVolumeControl_PA, finalLevel);
        }
        if (duck & 0x20) {
            ApplyDuck(keVolumeControl_Board, finalLevel);
        }
        if (duck & 0x40) {
            ApplyDuck(keVolumeControl_Collision, finalLevel);
        }
        if (duck & 0x10) {
            ApplyDuck(keVolumeControl_Ambient, finalLevel);
        }
        if (duck & 0x100) {
            ApplyDuck(keVolumeControl_ArcadeSFX, finalLevel);
        }
        if (duck & 0x200) {
            ApplyDuck(keVolumeControl_ArcadeSpeech, finalLevel);
        }
    } else {
        mCurDuck = duck;
        mDuckFinalValue = finalLevel;
        mDuckStep = (finalLevel - mDuckCurValue) / time * (1.0f / 60.0f);
        if (mDuckStep != 0.0f) {
            mDucking = true;
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", UpdateDuck__9cSSXAudio);
#ifdef SKIP_ASM
// Steps the duck level towards its target and applies it to the ducked controls.
void cSSXAudio::UpdateDuck()
{
    if (mDucking) {
        mDuckCurValue += mDuckStep;
        if (mDuckStep < 0.0f) {
            if (mDuckCurValue < mDuckFinalValue) {
                mDuckCurValue = mDuckFinalValue;
                mDucking = false;
            }
        } else {
            if (mDuckFinalValue < mDuckCurValue) {
                mDuckCurValue = mDuckFinalValue;
                mDucking = false;
            }
        }
        if (mCurDuck & 0x1) {
            ApplyDuck(keVolumeControl_Music, mDuckCurValue);
        }
        if (mCurDuck & 0x2) {
            ApplyDuck(keVolumeControl_SFX, mDuckCurValue);
        }
        if (mCurDuck & 0x4) {
            tSoundVolume& info = mSoundVolume[keVolumeControl_Character];
            mDuckLevel[keVolumeControl_Character] = mDuckCurValue;
            info.duckedVolume = info.curVolume * mDuckCurValue;
            info.appliedVolume = info.duckedVolume * mMixLevel[keVolumeControl_Character];
            mCharacterAppliedVolume[0] = info.appliedVolume * gMobyScaling;
            mCharacterAppliedVolume[1] = info.appliedVolume * gKaoriScaling;
            mCharacterAppliedVolume[2] = info.appliedVolume * gAerielScaling;
            mCharacterAppliedVolume[3] = info.appliedVolume * gMacScaling;
            mCharacterAppliedVolume[4] = info.appliedVolume * gZoeScaling;
            mCharacterAppliedVolume[5] = info.appliedVolume * gGrommetScaling;
            mCharacterAppliedVolume[6] = info.appliedVolume * gEliseScaling;
            mCharacterAppliedVolume[7] = info.appliedVolume * gRocoScaling;
            mCharacterAppliedVolume[8] = info.appliedVolume * gPsymonScaling;
            mCharacterAppliedVolume[9] = info.appliedVolume * gDeiterScaling;
        }
        if (mCurDuck & 0x8) {
            ApplyDuck(keVolumeControl_DJ, mDuckCurValue);
        }
        if (mCurDuck & 0x80) {
            ApplyDuck(keVolumeControl_PA, mDuckCurValue);
        }
        if (mCurDuck & 0x20) {
            ApplyDuck(keVolumeControl_Board, mDuckCurValue);
        }
        if (mCurDuck & 0x40) {
            ApplyDuck(keVolumeControl_Collision, mDuckCurValue);
        }
        if (mCurDuck & 0x10) {
            ApplyDuck(keVolumeControl_Ambient, mDuckCurValue);
        }
        if (mCurDuck & 0x100) {
            ApplyDuck(keVolumeControl_ArcadeSFX, mDuckCurValue);
        }
        if (mCurDuck & 0x200) {
            ApplyDuck(keVolumeControl_ArcadeSpeech, mDuckCurValue);
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", DuckToStream__9cSSXAudioiff);
#ifdef SKIP_ASM
// Ducks the other volumes under a stream, or (stream 3, none) brings them back up.
void cSSXAudio::DuckToStream(int stream, float duckTime, float duckScale)
{
    if (stream == 3) {
        if (mStreamIsDucked) {
            DuckVolume(StreamToDuckVolumeControl(mDuckStream), 1.0f, duckTime);
            mDuckScale = duckScale;
            mDuckStream = stream;
            mStreamIsDucked = false;
        }
    } else if (!mStreamIsDucked) {
        DuckVolume(StreamToDuckVolumeControl(stream), duckScale, duckTime);
        mDuckStream = stream;
        mStreamIsDucked = true;
        mDuckScale = duckScale;
        mDuckedStreamHasStarted = false;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", LoadMixes__9cSSXAudio);
#ifdef SKIP_ASM
// 96.68%: same code; the hoisted field addresses and the stores take other scratch registers
// (see docs/problematic_functions.md). Reads up to 25 mix presets: every level defaults to 100 and the time to 0.
void cSSXAudio::LoadMixes()
{
    int value;
    mNumAudioMixes = 0;
    FileParser file(kpAudioMixFilename, 0x100);
    file.rewind();
    for (int i = 0; i < 25; i++) {
        mAudioMixes[i].musicLevel = 100;
        mAudioMixes[i].djLevel = 100;
        mAudioMixes[i].paLevel = 100;
        mAudioMixes[i].characterLevel = 100;
        mAudioMixes[i].boardLevel = 100;
        mAudioMixes[i].collisionLevel = 100;
        mAudioMixes[i].ambientLevel = 100;
        mAudioMixes[i].arcadeSFXLevel = 100;
        mAudioMixes[i].arcadeSpeechLevel = 100;
        mAudioMixes[i].time = 0.0f;
    }
    while (mNumAudioMixes < 25 && file.FindNextSection()) {
        while (!file.IsEOF()) {
            char* name = file.GetName();
            if (strcasecmp(name, "MUSIC") == 0) {
                file.AssignInt("MUSIC", &value);
                mAudioMixes[mNumAudioMixes].musicLevel = value;
            } else if (strcasecmp(name, "DJ") == 0) {
                file.AssignInt("DJ", &value);
                mAudioMixes[mNumAudioMixes].djLevel = value;
            } else if (strcasecmp(name, "PA") == 0) {
                file.AssignInt("PA", &value);
                mAudioMixes[mNumAudioMixes].paLevel = value;
            } else if (strcasecmp(name, "CHARACTER") == 0) {
                file.AssignInt("CHARACTER", &value);
                mAudioMixes[mNumAudioMixes].characterLevel = value;
            } else if (strcasecmp(name, "BOARD") == 0) {
                file.AssignInt("BOARD", &value);
                mAudioMixes[mNumAudioMixes].boardLevel = value;
            } else if (strcasecmp(name, "COLLISION") == 0) {
                file.AssignInt("COLLISION", &value);
                mAudioMixes[mNumAudioMixes].collisionLevel = value;
            } else if (strcasecmp(name, "AMBIENT") == 0) {
                file.AssignInt("AMBIENT", &value);
                mAudioMixes[mNumAudioMixes].ambientLevel = value;
            } else if (strcasecmp(name, "ARCADESFX") == 0) {
                file.AssignInt("ARCADESFX", &value);
                mAudioMixes[mNumAudioMixes].arcadeSFXLevel = value;
            } else if (strcasecmp(name, "ARCADESPEECH") == 0) {
                file.AssignInt("ARCADESPEECH", &value);
                mAudioMixes[mNumAudioMixes].arcadeSpeechLevel = value;
            } else if (strcasecmp(name, "TIME") == 0) {
                file.AssignInt("TIME", &value);
                mAudioMixes[mNumAudioMixes].time = value * 0.001f; // milliseconds
            }
        }
        mNumAudioMixes++;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", MixIntToFloat__9cSSXAudioii);
#ifdef SKIP_ASM
float cSSXAudio::MixIntToFloat(int MixControl, int MixValue)
{
    if (MixValue >= 0) {
        return MixValue * 0.01f;
    }
    if (mMixing) {
        return mMixFinalValue[MixControl];
    }
    return mMixLevel[MixControl];
}
#endif

INCLUDE_ASM("sound/ssxAudio", MixVolume__9cSSXAudioi);
#ifdef SKIP_ASM
// Moves the mix levels to audio mix preset `mix`: at once when its time is 0, else stepped over that time.
void cSSXAudio::MixVolume(int Parm)
{
    if (Parm < 0) {
        Parm = 0;
    }
    if (Parm == mLastMix) {
        return;
    }
    mLastMix = Parm;
    float music = MixIntToFloat(keVolumeControl_Music, mAudioMixes[Parm].musicLevel);
    float dj = MixIntToFloat(keVolumeControl_DJ, mAudioMixes[Parm].djLevel);
    float pa = MixIntToFloat(keVolumeControl_PA, mAudioMixes[Parm].paLevel);
    float character = MixIntToFloat(keVolumeControl_Character, mAudioMixes[Parm].characterLevel);
    float board = MixIntToFloat(keVolumeControl_Board, mAudioMixes[Parm].boardLevel);
    float collision = MixIntToFloat(keVolumeControl_Collision, mAudioMixes[Parm].collisionLevel);
    float ambient = MixIntToFloat(keVolumeControl_Ambient, mAudioMixes[Parm].ambientLevel);
    float arcadeSFX = MixIntToFloat(keVolumeControl_ArcadeSFX, mAudioMixes[Parm].arcadeSFXLevel);
    float arcadeSpeech = MixIntToFloat(keVolumeControl_ArcadeSpeech, mAudioMixes[Parm].arcadeSpeechLevel);
    float time = mAudioMixes[Parm].time;
    if (time == 0.0f) {
        mMixLevel[keVolumeControl_Music] = music;
        mMixLevel[keVolumeControl_DJ] = dj;
        mMixLevel[keVolumeControl_PA] = pa;
        mMixLevel[keVolumeControl_Character] = character;
        mMixLevel[keVolumeControl_Board] = board;
        mMixLevel[keVolumeControl_Collision] = collision;
        mMixLevel[keVolumeControl_Ambient] = ambient;
        mMixLevel[keVolumeControl_ArcadeSFX] = arcadeSFX;
        mMixLevel[keVolumeControl_ArcadeSpeech] = arcadeSpeech;
        for (int i = 0; i < keVolumeControl_Num; i++) {
            mSoundVolume[i].appliedVolume = mSoundVolume[i].duckedVolume * mMixLevel[i];
        }
        float applied = mSoundVolume[keVolumeControl_Character].appliedVolume;
        mCharacterAppliedVolume[0] = applied * gMobyScaling;
        mCharacterAppliedVolume[1] = applied * gKaoriScaling;
        mCharacterAppliedVolume[2] = applied * gAerielScaling;
        mCharacterAppliedVolume[3] = applied * gMacScaling;
        mCharacterAppliedVolume[4] = applied * gZoeScaling;
        mCharacterAppliedVolume[5] = applied * gGrommetScaling;
        mCharacterAppliedVolume[6] = applied * gEliseScaling;
        mCharacterAppliedVolume[7] = applied * gRocoScaling;
        mCharacterAppliedVolume[8] = applied * gPsymonScaling;
        mCharacterAppliedVolume[9] = applied * gDeiterScaling;
    } else {
        // A level of -1 means "leave this control alone": it is stepped without a final value.
        ChangeMixFinalAndStepValues(keVolumeControl_Music, music, time, mAudioMixes[Parm].musicLevel != -1);
        ChangeMixFinalAndStepValues(keVolumeControl_DJ, dj, time, mAudioMixes[Parm].djLevel != -1);
        ChangeMixFinalAndStepValues(keVolumeControl_PA, pa, time, mAudioMixes[Parm].paLevel != -1);
        ChangeMixFinalAndStepValues(keVolumeControl_Character, character, time, mAudioMixes[Parm].characterLevel != -1);
        ChangeMixFinalAndStepValues(keVolumeControl_Board, board, time, mAudioMixes[Parm].boardLevel != -1);
        ChangeMixFinalAndStepValues(keVolumeControl_Collision, collision, time, mAudioMixes[Parm].collisionLevel != -1);
        ChangeMixFinalAndStepValues(keVolumeControl_Ambient, ambient, time, mAudioMixes[Parm].ambientLevel != -1);
        ChangeMixFinalAndStepValues(keVolumeControl_ArcadeSFX, arcadeSFX, time, mAudioMixes[Parm].arcadeSFXLevel != -1);
        ChangeMixFinalAndStepValues(keVolumeControl_ArcadeSpeech, arcadeSpeech, time,
                                    mAudioMixes[Parm].arcadeSpeechLevel != -1);
        mMixing = true;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", ChangeMixFinalAndStepValues__9cSSXAudioiffb);
#ifdef SKIP_ASM
void cSSXAudio::ChangeMixFinalAndStepValues(int MixControl, float MixValue, float time, bool ChangeStep)
{
    mMixFinalValue[MixControl] = MixValue;
    if (mMixFinalValue[MixControl] != mMixLevel[MixControl]) {
        if (ChangeStep) {
            mMixStep[MixControl] = (mMixFinalValue[MixControl] - mMixLevel[MixControl]) / time * (1.0f / 60.0f);
        }
    } else {
        mMixStep[MixControl] = 0.0f;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", UpdateMix__9cSSXAudio);
#ifdef SKIP_ASM
// Moves the mix levels a step towards their targets and reapplies the ones that moved (as the PSP build: a level
// with no step keeps its applied volume).
void cSSXAudio::UpdateMix()
{
    if (mMixing) {
        mMixing = false;
        for (int i = 0; i < keVolumeControl_Num; i++) {
            if (mMixStep[i] != 0.0f) {
                mMixLevel[i] += mMixStep[i];
                if (mMixStep[i] < 0.0f) {
                    if (mMixLevel[i] <= mMixFinalValue[i]) {
                        mMixLevel[i] = mMixFinalValue[i];
                        mMixStep[i] = 0.0f;
                    } else {
                        mMixing = true;
                    }
                } else {
                    if (mMixFinalValue[i] <= mMixLevel[i]) {
                        mMixLevel[i] = mMixFinalValue[i];
                        mMixStep[i] = 0.0f;
                    } else {
                        mMixing = true;
                    }
                }
                mSoundVolume[i].appliedVolume = mSoundVolume[i].duckedVolume * mMixLevel[i];
            }
        }
        mCharacterAppliedVolume[0] = mSoundVolume[keVolumeControl_Character].appliedVolume * gMobyScaling;
        mCharacterAppliedVolume[1] = mSoundVolume[keVolumeControl_Character].appliedVolume * gKaoriScaling;
        mCharacterAppliedVolume[2] = mSoundVolume[keVolumeControl_Character].appliedVolume * gAerielScaling;
        mCharacterAppliedVolume[3] = mSoundVolume[keVolumeControl_Character].appliedVolume * gMacScaling;
        mCharacterAppliedVolume[4] = mSoundVolume[keVolumeControl_Character].appliedVolume * gZoeScaling;
        mCharacterAppliedVolume[5] = mSoundVolume[keVolumeControl_Character].appliedVolume * gGrommetScaling;
        mCharacterAppliedVolume[6] = mSoundVolume[keVolumeControl_Character].appliedVolume * gEliseScaling;
        mCharacterAppliedVolume[7] = mSoundVolume[keVolumeControl_Character].appliedVolume * gRocoScaling;
        mCharacterAppliedVolume[8] = mSoundVolume[keVolumeControl_Character].appliedVolume * gPsymonScaling;
        mCharacterAppliedVolume[9] = mSoundVolume[keVolumeControl_Character].appliedVolume * gDeiterScaling;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", GetClosestCamera__9cSSXAudioP8t4Vector);
#ifdef SKIP_ASM
// The view whose camera is nearer to position.
int cSSXAudio::GetClosestCamera(t4Vector* Pos)
{
    if (GetNumViews() >= 2) {
        t4Vector toFirst = GetCameraPos(0) - *Pos;
        t4Vector toSecond = GetCameraPos(1) - *Pos;
        if (toFirst * toFirst < toSecond * toSecond) {
            return 0;
        }
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxAudio", GetClosestCamera__9cSSXAudioPC6cRider);
#ifdef SKIP_ASM
// A local human rider's own view, else the camera closest to the rider. The casts: the PSP signature takes a
// const rider, but cBeing's getters aren't const.
int cSSXAudio::GetClosestCamera(const cRider* Rider)
{
    if (cAudioInterface::isInGame()) {
        bool localHuman = Rider->Human && Rider->Local;
        if (localHuman) {
            return Rider->ViewIndex;
        }
        if (GetNumViews() != 1) {
            return GetClosestCamera(const_cast<t4Vector*>(&const_cast<cRider*>(Rider)->getPosition()));
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/ssxAudio", GetCameraPos__9cSSXAudioi);
#ifdef SKIP_ASM
const t4Vector& cSSXAudio::GetCameraPos(int viewport)
{
    return cAudioInterface::getGameView(viewport)->getPosition();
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
int cSSXAudio::CameraInRange(const t4Vector& Pos, float Dist)
{
    float rangeSq = Dist * 100.0f;
    rangeSq *= rangeSq;
    for (int view = 0; view < GetNumViews(); view++) {
        t4Vector offset = GetCameraPos(view) - Pos;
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
bool cSSXAudio::InCameraView(const t4Vector& Pos, float Dist)
{
    float rangeSq = Dist * 100.0f;
    rangeSq *= rangeSq;
    for (int view = 0; view < GetNumViews(); view++) {
        t4Vector offset = GetCameraPos(view) - Pos;
        if (offset * offset < rangeSq && offset.Vector.Z > 0.0f) {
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
#ifdef SKIP_ASM
// Sets the tuning scales for a state (0 or 1; PSP percentages), then reapplies every control's volume.
void cSSXAudio::InitSoundLevels(eGameAudioStates state)
{
    if (state == 0) {
        gSFXScaling = 1.0f;
        gMusicScaling = 1.0f;
        gCharSpchScaling = 60 * 0.01f;
        gDJSpchScaling = 1.0f;
        gPASpchScaling = 1.0f;
        gBoardScaling = 1.0f;
        gCollisionScaling = 1.0f;
        gAmbientScaling = 1.0f;
        gArcadeSFXScaling = 1.0f;
        gArcadeSpeechScaling = 1.0f;
        gMobyScaling = 1.0f;
        gKaoriScaling = 1.0f;
        gAerielScaling = 1.0f;
        gMacScaling = 1.0f;
        gZoeScaling = 1.0f;
        gGrommetScaling = 1.0f;
        gEliseScaling = 1.0f;
        gRocoScaling = 1.0f;
        gPsymonScaling = 1.0f;
        gDeiterScaling = 1.0f;
    } else if (state == 1) {
        gSFXScaling = 80 * 0.01f;
        gMusicScaling = 1.0f;
        gCharSpchScaling = 80 * 0.01f;
        gDJSpchScaling = 55 * 0.01f;
        gPASpchScaling = 43 * 0.01f;
        gBoardScaling = 75 * 0.01f;
        gCollisionScaling = 80 * 0.01f;
        gAmbientScaling = 50 * 0.01f;
        gArcadeSFXScaling = 75 * 0.01f;
        gArcadeSpeechScaling = 75 * 0.01f;
        gMobyScaling = 90 * 0.01f;
        gKaoriScaling = 90 * 0.01f;
        gAerielScaling = 90 * 0.01f;
        gMacScaling = 90 * 0.01f;
        gZoeScaling = 80 * 0.01f;
        gGrommetScaling = 85 * 0.01f;
        gEliseScaling = 90 * 0.01f;
        gRocoScaling = 1.0f;
        gPsymonScaling = 1.0f;
        gDeiterScaling = 95 * 0.01f;
    }
    SetCurrVolume(keVolumeControl_Master, GetCurrSetVolume(keVolumeControl_Master));
    SetCurrVolume(keVolumeControl_Music, GetCurrSetVolume(keVolumeControl_Music));
    SetCurrVolume(keVolumeControl_DJ, GetCurrSetVolume(keVolumeControl_DJ));
    SetCurrVolume(keVolumeControl_PA, GetCurrSetVolume(keVolumeControl_PA));
    SetCurrVolume(keVolumeControl_Character, GetCurrSetVolume(keVolumeControl_Character));
    SetCurrVolume(keVolumeControl_SFX, GetCurrSetVolume(keVolumeControl_SFX));
    SetCurrVolume(keVolumeControl_Board, GetCurrSetVolume(keVolumeControl_Board));
    SetCurrVolume(keVolumeControl_Collision, GetCurrSetVolume(keVolumeControl_Collision));
    SetCurrVolume(keVolumeControl_Ambient, GetCurrSetVolume(keVolumeControl_Ambient));
    SetCurrVolume(keVolumeControl_ArcadeSFX, GetCurrSetVolume(keVolumeControl_ArcadeSFX));
    SetCurrVolume(keVolumeControl_ArcadeSpeech, GetCurrSetVolume(keVolumeControl_ArcadeSpeech));
}
#endif

INCLUDE_RODATA("sound/ssxAudio", D_00482930);

INCLUDE_RODATA("sound/ssxAudio", D_00482940);

INCLUDE_RODATA("sound/ssxAudio", D_00482950);

INCLUDE_RODATA("sound/ssxAudio", D_00482960);

INCLUDE_ASM("sound/ssxAudio", SetPreset__9cSSXAudioi);
#ifdef SKIP_ASM
// Applies one of the six fixed volume presets (each control at 10/11 or off) and remembers it.
void cSSXAudio::SetPreset(int Preset)
{
    const float kLevel = 10.0f / 11.0f;
    mPreset = Preset;
    switch (Preset) {
    case 0:
        SetCurrVolume(keVolumeControl_Music, kLevel);
        SetCurrVolume(keVolumeControl_SFX, kLevel);
        SetCurrVolume(keVolumeControl_DJ, kLevel);
        SetCurrVolume(keVolumeControl_PA, kLevel);
        SetCurrVolume(keVolumeControl_Character, kLevel);
        SetCurrVolume(keVolumeControl_Board, kLevel);
        SetCurrVolume(keVolumeControl_Collision, kLevel);
        SetCurrVolume(keVolumeControl_Ambient, kLevel);
        SetCurrVolume(keVolumeControl_ArcadeSFX, kLevel);
        SetCurrVolume(keVolumeControl_ArcadeSpeech, kLevel);
        SetArcadeSFX(true);
        break;
    case 1:
        SetCurrVolume(keVolumeControl_Music, kLevel);
        SetCurrVolume(keVolumeControl_SFX, kLevel);
        SetCurrVolume(keVolumeControl_DJ, 0.0f);
        SetCurrVolume(keVolumeControl_PA, 0.0f);
        SetCurrVolume(keVolumeControl_Character, 0.0f);
        SetCurrVolume(keVolumeControl_Board, kLevel);
        SetCurrVolume(keVolumeControl_Collision, kLevel);
        SetCurrVolume(keVolumeControl_Ambient, kLevel);
        SetCurrVolume(keVolumeControl_ArcadeSFX, 0.0f);
        SetCurrVolume(keVolumeControl_ArcadeSpeech, 0.0f);
        SetArcadeSFX(true);
        break;
    case 2:
        SetCurrVolume(keVolumeControl_Music, 0.0f);
        SetCurrVolume(keVolumeControl_SFX, kLevel);
        SetCurrVolume(keVolumeControl_DJ, kLevel);
        SetCurrVolume(keVolumeControl_PA, kLevel);
        SetCurrVolume(keVolumeControl_Character, kLevel);
        SetCurrVolume(keVolumeControl_Board, kLevel);
        SetCurrVolume(keVolumeControl_Collision, kLevel);
        SetCurrVolume(keVolumeControl_Ambient, kLevel);
        SetCurrVolume(keVolumeControl_ArcadeSFX, kLevel);
        SetCurrVolume(keVolumeControl_ArcadeSpeech, kLevel);
        SetArcadeSFX(true);
        break;
    case 3:
        SetCurrVolume(keVolumeControl_Music, 0.0f);
        SetCurrVolume(keVolumeControl_SFX, kLevel);
        SetCurrVolume(keVolumeControl_DJ, 0.0f);
        SetCurrVolume(keVolumeControl_PA, 0.0f);
        SetCurrVolume(keVolumeControl_Character, 0.0f);
        SetCurrVolume(keVolumeControl_Board, kLevel);
        SetCurrVolume(keVolumeControl_Collision, kLevel);
        SetCurrVolume(keVolumeControl_Ambient, kLevel);
        SetCurrVolume(keVolumeControl_ArcadeSFX, 0.0f);
        SetCurrVolume(keVolumeControl_ArcadeSpeech, 0.0f);
        SetArcadeSFX(true);
        break;
    case 4:
        SetCurrVolume(keVolumeControl_Music, kLevel);
        SetCurrVolume(keVolumeControl_SFX, 0.0f);
        SetCurrVolume(keVolumeControl_DJ, 0.0f);
        SetCurrVolume(keVolumeControl_PA, 0.0f);
        SetCurrVolume(keVolumeControl_Character, 0.0f);
        SetCurrVolume(keVolumeControl_Board, 0.0f);
        SetCurrVolume(keVolumeControl_Collision, 0.0f);
        SetCurrVolume(keVolumeControl_Ambient, 0.0f);
        SetCurrVolume(keVolumeControl_ArcadeSFX, 0.0f);
        SetCurrVolume(keVolumeControl_ArcadeSpeech, 0.0f);
        SetArcadeSFX(false);
        break;
    case 5:
        SetCurrVolume(keVolumeControl_Music, 0.0f);
        SetCurrVolume(keVolumeControl_SFX, 0.0f);
        SetCurrVolume(keVolumeControl_DJ, 0.0f);
        SetCurrVolume(keVolumeControl_PA, 0.0f);
        SetCurrVolume(keVolumeControl_Character, 0.0f);
        SetCurrVolume(keVolumeControl_Board, 0.0f);
        SetCurrVolume(keVolumeControl_Collision, 0.0f);
        SetCurrVolume(keVolumeControl_Ambient, 0.0f);
        SetCurrVolume(keVolumeControl_ArcadeSFX, 0.0f);
        SetCurrVolume(keVolumeControl_ArcadeSpeech, 0.0f);
        SetArcadeSFX(false);
        break;
    }
}
#endif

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

INCLUDE_ASM("sound/ssxAudio", DelayMonitorTriggers__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::DelayMonitorTriggers()
{
    return GetStreamSys()->MONITOR_Create(0xFA, MUSIC_CALLBACK(HandleDelayMonitorTriggers), 0, 0, 0, 0, 0);
}
#endif

INCLUDE_ASM("sound/ssxAudio", HandleDelayMonitorTriggers__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::HandleDelayMonitorTriggers()
{
    gWorldTriggerManager->MonitorTriggers(true, false);
    return 1;
}
#endif

INCLUDE_ASM("sound/ssxAudio", LoadSongNames__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::LoadSongNames()
{
    if (BXFILE_exists(kpPlaylistConfigFilename)) {
        FileParser file(kpPlaylistConfigFilename, 0x100);
        char* name;
        for (mNumPlayLists = 0; mNumPlayLists < 20 && (name = file.FindNextSection()); mNumPlayLists++) {
            strcpy(mPlayListNames[mNumPlayLists], name);
        }
    } else {
        mNumPlayLists = 0;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", SetActivePlayList__9cSSXAudioPCc);
#ifdef SKIP_ASM
void cSSXAudio::SetActivePlayList(const char* name)
{
    GetMusicSys()->MUSIC_ClearActiveSongs();
    FileParser file(kpPlaylistConfigFilename, 0x100);
    if (file.FindPartialSection(name)) {
        file.SkipSectionNames();
        while (!file.IsEOF()) {
            const char* key = file.GetName();
            if (!strcasecmp("SONG", key)) {
                char song[0x40];
                file.AssignString("SONG", song);
                GetMusicSys()->MUSIC_AddActiveSongByName(song);
            }
        }
    }
    mPlayListIndex = 20;
    for (int i = 0; i < 20; i++) {
        if (!strcmp(mPlayListNames[i], name)) {
            mPlayListIndex = i;
            break;
        }
    }
    GetMusicSys()->func_002B4060();
    GetMusicSys()->mDefaultActiveMap = GetMusicSys()->PlayedSongMask;
}
#endif

INCLUDE_ASM("sound/ssxAudio", HandleUserChunk__9cSSXAudioP17SNDUSERDATACBINFO);
#ifdef SKIP_ASM
void cSSXAudio::HandleUserChunk(SNDUSERDATACBINFO* info)
{
    if (info->type == 3) {
        gSSXAudio->HandleStreamChunk(info);
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", HandleStreamChunk__9cSSXAudioP17SNDUSERDATACBINFO);
#ifdef SKIP_ASM
void cSSXAudio::HandleStreamChunk(SNDUSERDATACBINFO* userchunk)
{
}
#endif

INCLUDE_ASM("sound/ssxAudio", ApplyRMSData__9cSSXAudio);
#ifdef SKIP_ASM
// Every other frame, picks a duck level from the voice's RMS data, then ramps towards it.
void cSSXAudio::ApplyRMSData()
{
    if (mValidRMSData) {
        if (mRMSFrameTick == mRMSFrameTick / 2 * 2) {
            int frame = mRMSFrameTick * mRMSDataFrameRate;
            mRMSStepFrame = 0;
            mRMSCurValue = mRMSFinalValue;
            int index = (int)((float)frame / cAppMan::TheAppMan->FrameRate);
            if (index < mRMSSize) {
                int level = mRMSData[index];
                if (level > 0) {
                    int low;
                    int middle;
                    int high;
                    float middleDuck;
                    float highDuck;
                    // Cases 3 and the default are the same code: retail still has the dead `li v0, 3` of the
                    // case 3 compare, which only goes away when the two arms are merged late.
                    switch (GetSpeechInstanceBank(0)) {
                    case 2:
                        low = 0;
                        middle = 0;
                        high = 30;
                        middleDuck = 1.0f;
                        highDuck = 0.0f;
                        break;
                    case 3:
                        low = 30;
                        middle = 40;
                        high = 50;
                        middleDuck = 1.0f;
                        highDuck = 1.0f;
                        break;
                    default:
                        low = 30;
                        middle = 40;
                        high = 50;
                        middleDuck = 1.0f;
                        highDuck = 1.0f;
                        break;
                    }
                    if (level < low) {
                        mRMSFinalValue = 1.0f;
                    } else if (level < middle) {
                        mRMSFinalValue = middleDuck;
                    } else if (level < high) {
                        mRMSFinalValue = middleDuck;
                    } else {
                        mRMSFinalValue = highDuck;
                    }
                } else {
                    mRMSFinalValue = 1.0f;
                }
            } else {
                mValidRMSData = false;
                mRMSFinalValue = 1.0f;
            }
            mRMSStepValue = mRMSFinalValue - mRMSCurValue;
        }
        mRMSFrameTick++;
    }
    if (mRMSStepFrame <= 0) {
        if (mRMSStepFrame == 0) {
            DuckByRMS(mRMSFinalValue);
            mRMSStepFrame++;
        } else {
            DuckByRMS(mRMSCurValue += mRMSStepValue);
            mRMSStepFrame++;
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", DuckByRMS__9cSSXAudiof);
#ifdef SKIP_ASM
// Ducks by the level read from the voice's RMS data, when it changes.
void cSSXAudio::DuckByRMS(float value)
{
    if (mLastRMSDuckLevel != value) {
        DuckVolume(1, value, 0.0f);
        mLastRMSDuckLevel = value;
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
#ifdef SKIP_ASM
void cSSXAudio::UpdateAudioWorldPainter(cRider* pRider)
{
    unsigned int view = pRider->getViewIndex();
    if (view < 2) {
        t4Vector position = pRider->getPosition();
        if (IsMusicModeOn()) {
            float travel = -99999.0f;
            ReactToWPMusicEvent(pRider, mpMusicQuery[view]->queryPosition(position.Vector.X, position.Vector.Y, travel));
            ReactToWPMixEvent(pRider, mpMixQuery[view]->queryPosition(position.Vector.X, position.Vector.Y, travel));
        }
        if (NeedWPAmbience()) {
            ReactToWPAmbienceEvent(pRider, mpAmbienceQuery[view]->queryPosition(position.Vector.X, position.Vector.Y, -99999.0f));
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", NeedWPAmbience__9cSSXAudio);
#ifdef SKIP_ASM
bool cSSXAudio::NeedWPAmbience()
{
    return mRadioModeID == 2;
}
#endif

INCLUDE_ASM("sound/ssxAudio", ReactToWPAmbienceEvent__9cSSXAudioP6cRiderPC13tWPInGameData);
#ifdef SKIP_ASM
void cSSXAudio::ReactToWPAmbienceEvent(cRider* pRider, const tWPInGameData* wpdata)
{
    if (pRider == GetFocusRider(-1) && wpdata) {
        int event = const_cast<tWPInGameData*>(wpdata)->BankID();
        if (event != -1) {
            if (event == 31) {
                if (GetMusicSys()->MUSIC_GetState() != 101) {
                    StartEventMusic(0, 0, 1, 0);
                }
            } else if (event == 32) {
                if (GetMusicSys()->MUSIC_GetState() != 102) {
                    StartEventMusic(0, 0, 2, 0);
                }
            } else if (event != 33) {
                GetMusicSys()->MUSIC_EventIfChanged(event);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", RiderCreated__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::RiderCreated(cRider* pRider)
{
}
#endif

INCLUDE_ASM("sound/ssxAudio", RiderDeleted__9cSSXAudioP6cRider);
#ifdef SKIP_ASM
void cSSXAudio::RiderDeleted(cRider* pRider)
{
    StopRiderSound(pRider);
}
#endif

INCLUDE_ASM("sound/ssxAudio", PlayAniTag__9cSSXAudioP6cRideri);
#ifdef SKIP_ASM
// The sounds that animation tags 80-82 ask for.
void cSSXAudio::PlayAniTag(cRider* Rider, int Patch)
{
    if (Patch == 80) {
        BindingsOff(Rider);
    } else if (Patch == 81) {
        BindingsOn(Rider);
    } else if (Patch == 82) {
        UndoBindings(Rider);
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", PauseAudio__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::PauseAudio()
{
    if (!mAudioPaused) {
        PauseSFX();
        GetMusicSys()->MUSIC_Pause();
        mAudioPaused = true;
    }
}
#endif

INCLUDE_ASM("sound/ssxAudio", ResumeAudio__9cSSXAudio);
#ifdef SKIP_ASM
void cSSXAudio::ResumeAudio()
{
    if (mAudioPaused) {
        MUSIC_Resume(GetMusicSys());
        ResumeSFX();
        mAudioPaused = false;
        if (mResetSpeechOnResume) {
            SPEECH_Purge(GetSpeechSys(), 0);
            ResetSpeechFlags();
            mResetSpeechOnResume = 0;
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
int cSSXAudio::BEAudioModeToAudioMode(unsigned char value)
{
    int audioMode = 1;
    switch (value)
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

INCLUDE_ASM("sound/ssxAudio", AudioModeToBEAudioMode__9cSSXAudioi);
#ifdef SKIP_ASM
int cSSXAudio::AudioModeToBEAudioMode(int mode)
{
    int entry = 0;
    switch (mode) {
    case 1:
        entry = 0;
        break;
    case 2:
        entry = 1;
        break;
    case 0:
        entry = 2;
        break;
    case 3:
        entry = 3;
        break;
    }
    return entry;
}
#endif

INCLUDE_ASM("sound/ssxAudio", GetCurrentSoundMode__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::GetCurrentSoundMode()
{
    return AudioModeToBEAudioMode(mAudioMode);
}
#endif

INCLUDE_ASM("sound/ssxAudio", TakeFEMovieRequest__9cSSXAudio);
#ifdef SKIP_ASM
int cSSXAudio::TakeFEMovieRequest()
{
    int value = mPlayIntroMovieWithDJ;
    mPlayIntroMovieWithDJ = 0;
    return value;
}
#endif

#ifdef SKIP_ASM
// An empty string that sound/musicsys reads as an array (it copies its first byte). The asm build has it in the
// small data block at the top of the file.
char D_004A35A8[] = "";
#endif
