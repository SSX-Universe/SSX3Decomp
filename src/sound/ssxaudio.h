#ifndef SOUND_SSXAUDIO_H
#define SOUND_SSXAUDIO_H
#pragma interface

#include "common.h"
#include "snd.h" // SNDUSERDATACBINFO
#include "sound/soundsys.h"
#include "sound/sndplayopts.h"
#include "sound/asyncsys.h"
#include "vector.h"
#include "wscript/wscriptman.h"
#include "sound/crowdsys.h"
#include "sound/musicsys.h"
#include "sound/speechsys.h"
#include "sound/controller.h"
#include "visualfx/avalanche.h"

struct t4Vector;

class cRider;
class cWipeoutControl;
class tWPInGameData;
class cWorldPainterQuery;
struct tResourceID;
class cBankMonitorInstance;

enum eVolumeControl {
    keVolumeControl_All = -1,
    keVolumeControl_Master = 0,
    keVolumeControl_Music = 1,
    keVolumeControl_DJ = 2,
    keVolumeControl_PA = 3,
    keVolumeControl_Character = 4,
    keVolumeControl_SFX = 5,
    keVolumeControl_Board = 6,
    keVolumeControl_Collision = 7,
    keVolumeControl_Ambient = 8,
    keVolumeControl_ArcadeSFX = 9,
    keVolumeControl_ArcadeSpeech = 10,
    keVolumeControl_Num = 11,
};

// One volume control's levels (PSP names and layout). Size 0x10.
struct tSoundVolume {
    /* 0x0 */ float setVolume;
    /* 0x4 */ float curVolume;
    /* 0x8 */ float duckedVolume;
    /* 0xC */ float appliedVolume;
};

// Which set of volume scales InitSoundLevels applies (PSP name; its values are not known).
// The front-end (FE) and in-game (IG) menu sounds (PSP names; PS2 MenuSound takes the same 16 values).
enum eMenuSoundType {
    keMenuSoundType_FEForward = 0,
    keMenuSoundType_FEBack = 1,
    keMenuSoundType_FELeftRight = 2,
    keMenuSoundType_FEUpDown = 3,
    keMenuSoundType_FEError = 4,
    keMenuSoundType_FEScrollText = 5,
    keMenuSoundType_FESelectText = 6,
    keMenuSoundType_FEChallenge = 7,
    keMenuSoundType_FEMail = 8,
    keMenuSoundType_IGForward = 9,
    keMenuSoundType_IGBack = 10,
    keMenuSoundType_IGLeftRight = 11,
    keMenuSoundType_IGUpDown = 12,
    keMenuSoundType_IGError = 13,
    keMenuSoundType_IGOverlayPopup = 14,
    keMenuSoundType_SnowSwoosh = 15,
    keMenuSoundType_Num = 16
};

// PSP names: FrontEndLoad sets FE, InGameLoad sets Mountain.
enum eGameAudioStates {
    eGameAudioState_FE = 0,
    eGameAudioState_Mountain = 1,
};

// The audio update mode (PSP name; its values are not known yet).
// PSP names: FrontEndLoad sets FE_UPDATE, InGameDeInit DEFAULT_UPDATE and StartEvent INGAME_UPDATE.
enum eUpdateState {
    DEFAULT_UPDATE = 0,
    FE_UPDATE = 1,
    MUSIC_UPDATE = 2,
    PREGAME_UPDATE = 3,
    PRERACE_UPDATE = 4,
    PRECOUNT_UPDATE = 5,
    INGAME_UPDATE = 6,
};

// Unnamed (sound/musicsys, sound/speechsys); see docs/unnamed_symbols.md.
void MUSIC_Resume(void* music); // descriptive name
// Called with &cSSXAudio::Unknown118 and a song; see docs/unnamed_symbols.md.
void MUSIC_PlayPreview(void* music, int song); // descriptive name
void SPEECH_Purge(void* speech, int index); // descriptive name
// A rider's speech identity bit (sound/ssxSpeech).
int GetRiderSpeakerBit(cRider* rider);
// Passed to cSSXAudio::SetResultsSpeech after each race (unnamed).
void SSXAUDIO_DeInit();
// Brings the sound system up in a speaker mode (eSOUNDDEF_MODE).
void SSXAUDIO_Init(int mode);
// Called before every sound is destroyed (unnamed).
// A bit for a rider identity, or 0 (sound/ssxSpeech); see docs/unnamed_symbols.md.
int GetSpeakerBit(int identity, int flag);

// The in-game reward icons (PSP names).
enum eIconType {
    keIcon_SpeedBoost = 0,
    keIcon_TrickBoost = 1,
    keIcon_TrickMultiplier = 2,
    keIcon_Points = 3,
    keIcon_Mission = 4,
    keIcon_Collectable = 5,
};

// One mix preset from data/config/mix.inf (PSP names and layout). Size 0x28.
struct tAudioMix {
    /* 0x00 */ int musicLevel;
    /* 0x04 */ int djLevel;
    /* 0x08 */ int paLevel;
    /* 0x0C */ int characterLevel;
    /* 0x10 */ int boardLevel;
    /* 0x14 */ int collisionLevel;
    /* 0x18 */ int ambientLevel;
    /* 0x1C */ int arcadeSFXLevel;
    /* 0x20 */ int arcadeSpeechLevel;
    /* 0x24 */ float time;
};

// The mix preset file's name, "data/config/mix.inf" (unnamed).
extern const char* kpAudioMixFilename;

class tInstanceRecord;

// A curve of five points for scaling a sound by a 0-1 value (PSP name and layout).
struct AudioTable {
    /* 0x00 */ float x[5];
    /* 0x14 */ float y[5];
};
float TABLE_Scale(AudioTable* table, float input); // PSP name
float TABLE_Scale(int tableIndex, float input);         // PSP name: one of the numbered curves

// A sound attached to a world instance (PSP layout; bool is a word here). Size 0x30.
struct tAttachSoundStruct {
    /* 0x00 */ bool used;
    /* 0x04 */ tInstanceRecord* inst;
    /* 0x08 */ int mesh;
    /* 0x0C */ char Unknown0C[0x4];
    /* 0x10 */ t4Vector pos;
    /* 0x20 */ int patch;
    /* 0x24 */ int handle;
    /* 0x28 */ char Unknown28[0x8];
};

// The game's audio system. cController at 0x0; the virtual bases follow cSSXAudio's own members:
// cSoundSys at 0x6C90, cBankManager at 0x6C98, cStreamSys at 0x7768.
// The kind of a mission's audio (PSP names; getAudioType gives one, mCurBigChallengeType keeps it).
enum eBEAudioType {
    kAT_None = 0,
    kAT_Stunt = 1,
    kAT_Trick = 2,
    kAT_Race = 3,
    kAT_Bonus = 4,
};

// How long a rider's grunt is (PSP names; PlayGrunt's second argument).
enum eCharGruntLength {
    keCharGruntLength_Short = 0,
    keCharGruntLength_Long = 1,
    keCharGruntLength_Cycle = 2,
};

class cSSXAudio : public cController {
public:
    cSSXAudio(int MaxBanks, int MaxStreams, eSOUNDDEF_MODE audioMode);
    ~cSSXAudio();
    // cSpeechSys's four slots, all overridden (_vt$9cSSXAudio$10cSpeechSys; the constructor sets it at 0x571C).
    // PlayPositional starts the stream and its monitor instance with the given position, radius and two-player
    // pan; returns the stream handle (negative when it fails).
    virtual int PlayPositional(int stream, const char* name, int offset, t4Vector* position, int priority, void* ptr, float radius, int pan, int side);
    virtual int GetSpeechVolumeIdentifier(int channel, char* name);
    virtual float* UpdateSpeechVolume(int channel, int identifier, int unknown2);
    virtual void UpdateQueuedSpeech(); // runs one queued speech event
    // cMusicSys's four slots, all overridden (_vt$9cSSXAudio$9cMusicSys, 0x483688).
    virtual int MusicBeatCallback(class cMonitorInstance* cue);
    virtual void MUSIC_Play(const char* name, int bank, float* volControl, int load);
    virtual void MUSIC_Event(int value);
    virtual int MUSIC_EventIfChanged(int value); // descriptive name

    // Instance sounds, for the script functions (unnamed; see docs/unnamed_symbols.md).
    void WorldSound(struct tInstanceRecord* pInst, int Patch); // PSP names
    void AttachSound(struct tInstanceRecord* pInst, int Patch, int Mesh);
    void DetachSound(struct tInstanceRecord* pInst, int Patch, int Mesh);
    // Unnamed (see docs/unnamed_symbols.md); the world map calls them as it opens and closes.
    void PlayIconSound(eIconType icon, cRider* pRider, float multiplier);
    void Lift(cRider* Rider);
    void WallCollision(cRider* Rider); // PSP name
    void CollisionSound(const cRider* Rider, tInstanceRecord* pInst, int CollisionHull); // PSP name
    void OnFinishEvent(cRider* Rider); // PSP name
    void UpdateAudioWorldPainter(cRider* pRider); // PSP name
    void BoostBar(cRider* pRider, float PreviousValue, float AddingValue);
    // A rider reaction sound (sound/ssxSpeech; see docs/unnamed_symbols.md). cRider::checkForReaction calls it.
    void StopMusic(); // unnamed
    void RestartFrontEndMusic(); // unnamed
    void BigAirSpeech(cRider* rider);             // long-air speech (unnamed)
    void PlayReactionSpeech(cRider* rider, int unknown);
    int GetGruntVol(cRider* pRider); // PSP name (by order); the volume of a rider's grunts
    // A rider finish sound (sound/ssxSpeech; see docs/unnamed_symbols.md). cRider::updateFinishTest calls it with 2.
    void PlayFinishSpeech(cRider* rider, int unknown);
    void BigChallengeBegin(unsigned int MissionId); // PSP name
    void BigChallengeFailed(bool Quit);        // PSP name
    // Empty on the PS2.
    void HandleWipeoutTumble(cBankMonitorInstance* Inst, float Time);
    // Monitor callbacks (PSP names; StopAllRiderSounds passes them in the PSP order).
    void HandleWind(cBankMonitorInstance* Inst, float Time); // empty on the PS2
    void HandleChatter(cBankMonitorInstance* Inst, float Time);
    void ChatterProgram(class cRider* Rider, int& Volume, int& Bend); // PSP name
    void GlideProgram(int Surface, class cRider* Rider, int& Volume, int& Bend); // PSP name
    void AIGlideProgram(int Surface, class cRider* Rider, int& Volume, int& Bend); // PSP name
    void CarveProgram(int Surface, class cRider* Rider, int& Volume, int& Bend); // PSP name
    // The surface programs (PSP names): GetSurfaceProgramType picks hard, soft or rail.
    void HardGlideProgram(class cRider* Rider, int& Volume, int& Bend);
    void SoftGlideProgram(class cRider* Rider, int& Volume, int& Bend);
    void RailGlideProgram(class cRider* Rider, int& Volume, int& Bend);
    void AIHardGlideProgram(class cRider* Rider, int& Volume, int& Bend);
    void AISoftGlideProgram(class cRider* Rider, int& Volume, int& Bend);
    void AIRailGlideProgram(class cRider* Rider, int& Volume, int& Bend);
    void HardCarveProgram(class cRider* Rider, int& Volume, int& Bend);
    void SoftCarveProgram(class cRider* Rider, int& Volume, int& Bend);
    void RailCarveProgram(class cRider* Rider, int& Volume, int& Bend);
    void HandleGlide(cBankMonitorInstance* Inst, float Time);
    void HandleAIGlide(cBankMonitorInstance* Inst, float Time);
    void HandleCarve(cBankMonitorInstance* Inst, float Time);
    // Which glide/carve program a surface uses: 0 none, 1 soft, 2 hard (3 is hard only on a rail).
    int GetSurfaceProgramType(int Surface, class cRider* pRider); // PSP name
    int TurboUseCheck(class cMonitorInstance* Inst);
    void EndWind(); // PSP name
    void BeginWind(); // PSP name
    int SFX_Play2D(int Bank, int Patch); // PSP name; in the primary vtable on the PS2
    void HandleWipeoutSlide(cBankMonitorInstance* Inst, float Time);
    void Avalanche(bool bStart);
    // Empty in retail (PSP name; the PSP tActiveAvalanche::update calls it).
    void AvalancheGroundHit(const t4Vector& pPos);
    void AvalancheObjectHit(const t4Vector& pos); // PSP name; empty
    void BonusSFX(); // PSP name; empty
    bool GetSFXPaused() const { return mSFXPaused; }
    void SwapBankStopped(char* SwapBank); // does nothing on the PS2
    void Land(cRider* Rider, float PowerupGained);
    bool ReplayMode();
    void StartEvent();
    void BeginAllRiderSound(); // name from the PSP call order in StartEvent
    void StopAllRiderSounds();
    void BeginRiderSound(cRider* Rider);
    int Surface(cRider* Rider);
    // Unnamed: the bank of a surface's board sounds, 16 for surfaces 0 to 3 and 1 for the others.
    int GetBoardBank(int Snow);
    void BeginChatter(cRider* Rider);
    void BeginGlide(cRider* Rider, int Snow);
    void BeginCarve(cRider* Rider, int Snow);
    void PlayPAVenueIntro(); // see docs/unnamed_symbols.md
    void RestartEvent();
    void PartialRestart();
    void ResetAudioVariables();
    void ResetLift();
    void LiftWithAirTime(class cRider* Rider);   // PSP name
    bool GetNeedLift(int index); // PSP name
    void SetNeedLift(int index, bool value); // PSP name
    void WipeoutSlideEnd(cRider* Rider);
    void WipeoutTumbleEnd(cRider* Rider);
    // Unnamed; see docs/unnamed_symbols.md.
    int IsFreeride();
    int IsBigAirEvent(); // game mode tests used by PartialRestart; see docs/unnamed_symbols.md
    bool IsBigAirLocation(int location); // true for locations 8 to 10; see docs/unnamed_symbols.md
    int IsSuperpipeEvent();
    bool IsSuperpipeLocation(int location); // true for locations 11 to 13; see docs/unnamed_symbols.md
    void BigChallengeComplete(); // PSP name
    void CountdownGateDrop(); // PSP name (by order); cGFGateState::update calls it when the start gate opens
    // The body of cMusicSys slot 1 for cSSXAudio: plays one beat of a loop (SetMusicMode, in sound/ssxMusic).
    void func_0028C8C0(int value); // sets the member at 0x6250
    void SetMusicMode(int mode); // sets the radio mode (the value at 0x608C); see docs/unnamed_symbols.md
    void SetPlaylist(unsigned long playlist); // takes the request line playlist (one bit per song)
    void ReplayMusicStart(); // see docs/unnamed_symbols.md
    void ReplayMusicStop();
    void PlayWipeoutEndSpeech(cRider* rider); // called by cWipeoutControl::loseFocus
    void ResetWipeoutRecoverHit(cRider* pRider);
    void WipeoutHit(cRider* Rider);
    void WipeoutSlideStart(cWipeoutControl* Rider);
    void WipeoutTumbleStart(cWipeoutControl* Rider);
    void PlayWipeoutRecoverHit(cRider* pRider, float percent);
    void PlayWipeoutRecoverFull(cRider* pRider);
    void UberRailDeny(cRider* Rider);
    void PlayerResetEvent(cRider* pRider);
    void Tweak(cRider* Rider); // PSP name
    void RiderCollision(cRider* Rider, cRider* Opponent);
    void Punch(cRider* Rider, cRider* Opponent);
    void KnockdownSFX(cRider* pRider);
    // A bump reaction in sound/ssxSpeech (no PSP counterpart; see docs/unnamed_symbols.md).
    void PlayBumpSpeech(cRider* attacker, cRider* victim, int arg3, int knockdown);
    int PlayHistoryExists(int Ptr, int Hull);
    void PlayHistoryAdd(int Ptr, int Handle, int Time, int Looping, int Hull);
    void ResumeSFX();
    void PauseAudio();
    void ResumeAudio();
    void ResetSpeechFlags(); // clears the speech state at 0x5740-0x5788; see docs/unnamed_symbols.md
    void PauseSFX();
    void SetBigChallengeStarting(); // PSP name
    void SetRailSurface(int Type) { mRailType = Type; } // PSP name
    bool GetArcadeSFX() { return mArcadeSFX; } // PSP name
    // Descriptive names (the PSP has only the setters).
    int GetAudioMode() { return mAudioMode; }
    bool GetUseDJSpeech() { return mUseDJSpeech; }
    int GetPreset() { return mPreset; }
    eUpdateState GetAudioUpdateState() { return mAudioUpdateState; }
    // July 17 names (.gnu.linkonce.t sections).
    // Unnamed: marks a first time on the peak as over and sets the flag the next one reads.
    void func_002BAD30()
    {
        mFirstTimeOnPeak = 0;
        Unknown578C = 1;
        Unknown6254 = 1;
    }
    int func_002BAD48() { return Unknown578C; }
    int GetFirstTimeOnPeak() { return mFirstTimeOnPeak; }
    int GetRadioModeID() { return mRadioModeID; }
    unsigned long GetRadioPlayList() { return mRadioPlayList; }
    int GetNumPlayLists() { return mNumPlayLists; }
    char* GetPlayListName(int index) { return mPlayListNames[index]; }
    int GetPlayListIndex() { return mPlayListIndex; }
    int PathfinderCanChangeVolume() { return mPathfinderCanChangeVolume; }
    void LandedMonsterCombo(class cRider* pRider); // PSP name (same call in the PSP's cRiderMetrix::earnName)
    void ArcadeUberSpeech(class cRider* rider, int unknown); // see docs/unnamed_symbols.md
    void PlayCheckpointSpeech(class cRider* rider, int unknown); // plays checkpoint speech; see docs/unnamed_symbols.md
    void SetFrontEndMusicState(int state); // changes the music state (value at 0x6290); see docs/unnamed_symbols.md
    // The music (0x118) and speech (0x5560) bases, as pointers for calls that take them (no source names).
    cMusicSys* GetMusicSys() { return this; }
    cSpeechSys* GetSpeechSys() { return this; }
    // Music helpers (sound/ssxMusic, unnamed).
    int GetMusicZone();
    bool IsMusicModeOn();
    bool SetMusicState(int value);
    void ResetMusicState();
    int StartRandomSong(int unknown);
    bool TryStartRandomSong();
    void RestartMusic();
    void PlayPeakSong(int index);
    void ExitMusicZone(int code, cRider* rider);
    bool ReleaseMusicZone(cRider* rider);
    void StopMapMusic();
    void SetMapLocation(int location);
    void EnterMap();
    void ExitMap(bool restart);
    void LoadTransitionBank();
    void MusicDeInit();
    void StopLoadScreenLoop(float fadeTime);
    float Calc3DPos(const cBankMonitorInstance* Inst, SNDPLAYOPTS* Opts); // PSP name
    void LoadMixes(); // PSP name
    void InitAttachedSounds(); // PSP name
    void SetAudioUpdateState(eUpdateState State);
    void CountdownStart();
    void CountdownBeep(int beep);
    void InGameInit();
    void func_0028E888(); // see docs/unnamed_symbols.md
    void OnScriptMusicEvent(int code, int unknown); // music code handler; see docs/unnamed_symbols.md
    void StartEventMusic(int unknown1, int unknown2, int unknown3, int unknown4); // see docs/unnamed_symbols.md
    // Unnamed; see docs/unnamed_symbols.md.
    bool FinishPASpeech(cRider* rider, bool flag, int viewPort);
    void NextMapSong(); // called when a session point on the map is confirmed
    void StartLoadScreenLoop(); // starts the load screen's looping sound
    void MenuSound(eMenuSoundType type); // PSP name
    void TurboOn(cRider* Rider, bool JustOn); // PSP name
    void TurboDeny(cRider* Rider); // PSP name
    void Wipeout(cRider* Rider, float PowerupLost); // PSP name
    void WipeoutStart(cRider* rider); // PSP name; empty
    void WipeoutEnd(cRider* rider); // PSP name; empty
    void ChangePosition(cRider* Rider, cRider* pPrevPosRider, cRider* pNextPosRider, int OldPos, int NewPos); // PSP name
    // A level from 0 to 100 as a fraction. A negative value gives the current (or target) level of the control.
    float MixIntToFloat(int MixControl, int MixValue);
    // Sets the target level of a control; with step set, the level moves there over time seconds.
    void ChangeMixFinalAndStepValues(int MixControl, float MixValue, float time, bool ChangeStep);
    void RiderCreated(cRider* pRider);
    void HandPlantSound(cRider* pRider);
    void RiderDeleted(cRider* pRider);
    void StopRiderSound(cRider* Rider);
    void PlayAniTag(cRider* Rider, int Patch);
    void BindingsOn(cRider* Rider);
    void BindingsOff(cRider* Rider);
    void UndoBindings(cRider* Rider);
    int BEAudioModeToAudioMode(unsigned char value);
    // A volume setting from 0 to 11 as a level from 0 to 1.
    float Volume2Float(int v);
    float GetCurrSetVolume(eVolumeControl volumeControl);
    void SetArcadeSFX(bool bOn);
    int GetSFXVolume();
    void SetSFXVolume(int iVolume);
    // Unnamed volume setters; see docs/unnamed_symbols.md.
    void SetMusicVolume(int volume); // descriptive name
    void SetCharacterVolume(int volume); // descriptive name
    void SetUseDJSpeech(bool useDJSpeech);
    int GetMusicVolume(); // the music volume as a slider step
    int GetCharacterVolume(); // the character volume as a slider step
    int GetCurrentSoundMode(); // the speaker list entry of the current mode (unnamed)
    int AudioModeToBEAudioMode(int mode); // the speaker list entry of a mode (unnamed; doesn't use this)
    void OpenSpeechLanguage(int unknown); // called when the language changes (unnamed)
    // PSP names.
    void BANKMONITOR_DestroyAll();
    void BANKMONITOR_DestroyAll(tSndPlayCallback Callback);
    void FrontEndFadeSong();
    float GetCurrAppliedVolume(eVolumeControl control, int channel);
    float* GetCurrSetVolumePtr(eVolumeControl control);
    void IncCurrVolume(eVolumeControl control);
    void DecCurrVolume(eVolumeControl control);
    void SetPreset(int Preset);
    void PrevPreset();
    void NextPreset();
    int GetClosestCamera(t4Vector* Pos);
    int GetClosestCamera(const cRider* Rider);
    static void HandleUserChunk(SNDUSERDATACBINFO* info);
    void HandleStreamChunk(SNDUSERDATACBINFO* userchunk);
    void CancelRMSData();
    void Update(float Time, bool inGame); // PSP name
    // PSP name: Update's thunder step (an empty stub in the PSP build).
    void PlayThunder(float distance);
    void UpdateMusic();
    void PlayHistoryUpdate(); // PSP names (by order)
    void PlayHistoryTimeout(int instance); // PSP name (by order)
    // Unnamed: CountdownGateDrop calls it with (0, counter + 50, 0).
    void PlayHistoryUpdateTime(int instance, int time, int mesh); // PSP name (by order)
    void UpdateLift();
    // PSP names; the avalanche loop's monitor callback and the volume it sets.
    void HandleAvalanche(cBankMonitorInstance* Inst, float Time);
    int GetAvalancheVolume(tAvalanchePositionalData* avalancheData);
    void UpdateAttachedSounds();
    void UpdateMusicRequest();
    void UpdateTrackBanks(); // PSP name (by order)
    void UpdateBoostBar();
    void UpdateLandedUber();
    void UpdateTimedEvent();
    void UpdateTone();
    void StartTone(); // PSP name (by order)
    void InitSoundLevels(eGameAudioStates state);
    void ApplyRMSData();
    void UnAttachAudioBank(tResourceID RID, char* pData); // PSP name
    // Attaches the named swap bank; sets bank to the bank slot it uses (3) and returns 1 once it is loaded.
    // PS2 only (formerly named AttachAudioBank, the PSP's (tResourceID, char*) one, which this is not).
    int LoadTriggerBank(char* name, int& bank);
    int GetSpeechInstanceBank(int unknown); // sound/ssxSpeech (unnamed)
    int GetCharacterLevel(cRider* rider); // eCharacterLevel in the PSP build
    void ReactToWPMixEvent(cRider* rider, tWPInGameData* data);
    eSOUNDMANAGER_SETMODE SetMode(eSOUNDDEF_MODE mode);
    void MixVolume(int Parm);
    // Attaches a track section's bank. PSP name; the PSP builds the path itself (through cBENewRaceInterface)
    // and BANK_SyncLoads it, the PS2 attaches the given one.
    void AttachAudioBank(tResourceID RID, char* pData);
    void FrontEndPurge();
    int TakeFEMovieRequest(); // unnamed; picks the front end's last movie (cRealFE::update)
    void FrontEndLoad();
    void InGameLoad(); // PSP name (cGame::load; it sits between FrontEndPurge and InGameInit)
    void ReactToWPAmbienceEvent(cRider* pRider, const tWPInGameData* wpdata);
    void SetCurrVolume(eVolumeControl volumeControl, float v);
    float* GetCurrAppliedVolumePtr(eVolumeControl volumeControl, int character);
    bool NeedWPAmbience();
    void DuckVolume(unsigned int duck, float finalLevel, float time);
    void DuckToStream(int stream, float duckTime, float duckScale);
    void DuckByRMS(float value);
    void ApplyDuck(int control, float level); // sets one control's duck level (inline; no PSP name)
    void UpdateDuck();
    int GetNumViews();
    const t4Vector& GetCameraPos(int viewport);
    int CameraInRange(const t4Vector& Pos, float Dist);
    bool InCameraView(const t4Vector& Pos, float Dist);

    // cController up to 0x5728.
    /* 0x5728 */ int mSpeechBigHandle; // descriptive name
    /* 0x572C */ int mSpeechLanguage; // descriptive name
    /* 0x5730 */ float mFEDJVolume; // descriptive name
    /* 0x5734 */ int mGruntCycle; // PSP name (unused there): the next patch of the in-turn grunts (PlayGrunt)
    /* 0x5738 */ int mSpeechVolumeID; // GetSpeechInstanceBank(0) returns it; descriptive name
    /* 0x573C */ int mDJBanterPlayedMask; // a bit per announcement already played in this rotation (PlayDJBanter); descriptive name
    // The speech state, which ResetSpeechFlags clears. Only cSSXAudio's own code uses it, not cSpeechSys's.
    /* 0x5740 */ int mPlayDJRadioBigOutro; // descriptive name
    /* 0x5744 */ int mPlayRiderFinishLine; // descriptive name
    /* 0x5748 */ int mFinishLineRider; // an AI index; descriptive name
    /* 0x574C */ int mPlayDJBanter; // descriptive name
    /* 0x5750 */ int mPlayDJZoneBanter; // descriptive name
    /* 0x5754 */ int mPlayDJNewLocationBanter; // descriptive name
    /* 0x5758 */ int mPlayDJEventIntro; // descriptive name
    /* 0x575C */ int mDJEventIntroCode; // descriptive name
    /* 0x5760 */ int Unknown5760;
    /* 0x5764 */ int Unknown5764;
    /* 0x5768 */ int mPlayDJRadioBigIntro; // descriptive name
    /* 0x576C */ int mPlayDJFirstSpoke; // descriptive name
    /* 0x5770 */ int mPlayDJFreeRideIntro; // descriptive name
    /* 0x5774 */ int mPlayDJArtistIntro; // descriptive name
    /* 0x5778 */ int mArtistIntroSEDValue; // descriptive name
    /* 0x577C */ int mPlayDJTextMessage; // descriptive name
    /* 0x5780 */ int mDJTextMessageState; // set once PlayDJTextMessage has run; descriptive name
    /* 0x5784 */ int mPlayDJBCIntro; // descriptive name
    /* 0x5788 */ int mPlayRiderBCChallenge; // descriptive name
    /* 0x578C */ int Unknown578C;
    /* 0x5790 */ int mFirstTimeOnPeak; // descriptive name from the July 17 accessor GetFirstTimeOnPeak
    /* 0x5794 */ int Unknown5794; // cleared by PlayDJRadioBigIntro
    /* 0x5798 */ int mNextDJBanter; // the announcement to play next, or -1; descriptive name
    /* 0x579C */ int mFirstTimeOnTrack[23]; // per location: isFirstTimeOnTrack, filled by InGameInit; descriptive name
    /* 0x57F8 */ int mPlayResults; // descriptive name
    /* 0x57FC */ int mResultsFinishedLastHeat; // descriptive name
    /* 0x5800 */ int mResultsRanking; // descriptive name
    /* 0x5804 */ int mResultsFrags; // descriptive name
    /* 0x5808 */ int mResultsUbers; // descriptive name
    /* 0x580C */ int mLastResultsChoice; // descriptive name
    /* 0x5810 */ int mResultsLocation; // descriptive name
    /* 0x5814 */ int mLastLocation; // descriptive name
    /* 0x5818 */ int mSpeechCooldown; // descriptive name
    /* 0x581C */ int mLastUberState; // descriptive names: what UpdateLandedUber saw last frame
    /* 0x5820 */ int mLastUberView;
    /* 0x5824 */ int mGateDropHeat; // compared with the game mode manager's next heat; descriptive name
    /* 0x5828 */ int mResetSpeechOnResume; // while set, resuming audio also resets the speech state; descriptive name
    /* 0x582C */ int mEventStartTick; // the AI tick at the start of the event; descriptive name
    /* 0x5830 */ float mWindVolume; // PSP name: the volume the wind loop plays at
    /* 0x5834 */ bool mWindPlaying; // PSP name: set by BeginWind, cleared by EndWind
    // PSP names from here to mpMixQuery (cSSXAudio's PSP layout plus 0x5818, plus 0x5820 after mLastPatchRID),
    // unless marked otherwise.
    /* 0x5838 */ char mUsedBank[0x40]; // the swap bank's name (LoadTriggerBank); emptied by InGameLoad
    /* 0x5878 */ int mNextUsedBank;
    /* 0x587C */ char mSwapBasePath[0x80]; // the WORLD banks' base path (InGameLoad, LoadTriggerBank)
    /* 0x58FC */ char mAemsSysName[0x80]; // unused on the PS2 (PSP layout)
    // Recently played one-shot sounds, five entries each: the instance, the handle, when it may play again,
    // one more value and the mesh (PSP name).
    /* 0x597C */ cCircBuffer mPlayHistory;
    /* 0x598C */ int mRailType; // the surface Surface() uses in motion state 4 (SetRailSurface)
    /* 0x5990 */ float mLastCarveEdging[10]; // each rider's smoothed edging + braking (by AI index)
    /* 0x59B8 */ float mLastGlide[10]; // the smoothed pressure of each rider's glide (by AI index)
    /* 0x59E0 */ int mTurboHandle; // the looping turbo sound (PSP name)
    /* 0x59E4 */ int mTurboRef; // how many local humans have turbo on (PSP name)
    /* 0x59E8 */ bool mNeedLift[6]; // PSP 0x1D0
    /* 0x5A00 */ tAttachSoundStruct AttachedSounds[30]; // PSP 0x1E0
    /* 0x5FA0 */ cWorldPainterQuery* mpAmbienceQuery[2]; // PSP name; per view
    /* 0x5FA8 */ int mPointsLastValue;   // the last trick points, modulo 100 (PSP name, PSP 0x788)
    /* 0x5FAC */ int mPointsEventHandle; // PSP name
    /* 0x5FB0 */ bool mSFXPaused;
    /* 0x5FB4 */ bool mAudioPaused;
    /* 0x5FB8 */ int mCharLandHandle; // the last landing sound (PSP name, PSP 0x794)
    /* 0x5FBC */ int mCharLiftHandle; // the last takeoff sound (PSP name, PSP 0x798)
    /* 0x5FC0 */ tResourceID mLastPatchRID; // PSP name (PSP 0x7A0); InGameInit sets its section to 50
    /* 0x5FC4 */ int mPlayingTone; // PSP name: the tone UpdateTone and StopTone look after
    /* 0x5FC8 */ int mToneHandle;  // its bank handle, or -1
    /* 0x5FCC */ int mThunderHandle; // the bank handle of the sound PlayThunder plays
    /* 0x5FD0 */ int mCurBigChallengeType; // eBEAudioType of the mission (PSP name)
    /* 0x5FD4 */ int mInBigChallenge; // PSP name; while this or the next is set, EnterMusicZone ignores music codes
    /* 0x5FD8 */ int mBigChallengeStarting; // PSP name
    /* 0x5FDC */ int mUberSpinHandle; // PSP 0x7B8
    /* 0x5FE0 */ int mBoostBarPreviousValue[2]; // PSP 0x7BC; per rider, the boost bar in tenths
    /* 0x5FE8 */ unsigned short mBoostBarPitchMult[2]; // PSP 0x7C4; per view, set to 0x1000 by BoostBar for a local human rider
    /* 0x5FEC */ int mUberSecPreviousValue[2]; // PSP 0x7C8; per rider, the uber time in half seconds
    /* 0x5FF4 */ int mAvalancheLoopHandle; // PSP 0x7D0
    /* 0x5FF8 */ char Unknown5FF8[0x8];
    /* 0x6000 */ t4Vector mAvalancheHitPositions[3]; // PSP name (PSP 0x7E0); makes cSSXAudio 16-byte aligned (size 0x7780)
    /* 0x6030 */ int mAvalancheHitHandles[3]; // PSP 0x810
    /* 0x603C */ int mAvalancheHitIndex;      // PSP 0x81C
    /* 0x6040 */ int mAvalancheInstanceCount; // PSP 0x820
    /* 0x6044 */ char Unknown6044[0xC];
    /* 0x6050 */ tAvalanchePositionalData mAvalancheData; // PSP 0x830
    /* 0x6070 */ int mpAvalancheRiderIndex;               // PSP 0x850
    /* 0x6074 */ float mCurTrickPower[2]; // per view (SetCurTrickPower); ResetAudioVariables also stops a sound
                                          // with view 0's as the fade time
    /* 0x607C */ int mLastTime; // the seconds left UpdateTimedEvent saw last (PSP 0x85C)
    /* 0x6080 */ float mLastWipeoutRecoverPercent[2]; // PSP 0x860
    /* 0x6088 */ int mPausedSFXForMapScreen; // set while EnterMap has paused the sound effects (PSP 0x868)
    // The radio members to 0x62AC are PS2 only. Descriptive names taken from the July 17 accessors (GetRadioModeID,
    // GetRadioPlayList, GetPlayListName, GetNumPlayLists, PathfinderCanChangeVolume, SetTransportTrack);
    // mPlayListIndex is named by a July 17 assert.
    /* 0x608C */ int mRadioModeID; // world painter ambience is needed when this is 2 (the PSP build never needs it)
    /* 0x6090 */ int mLoadedRadioModeID; // descriptive name
    /* 0x6094 */ char Unknown6094[0x4];
    /* 0x6098 */ unsigned long mRadioPlayList;
    /* 0x60A0 */ float mOverlayLevel; // descriptive name: the music volume, lowered during long jumps (UpdateMusic);
                                   // the volume control of the loop beats (MusicBeatCallback)
    /* 0x60A4 */ char mPlayListNames[20][20]; // the names LoadSongNames reads from its file
    /* 0x6234 */ int mNumPlayLists;            // how many were read
    /* 0x6238 */ int mPlayListIndex;           // the index of the one SetActivePlayList was given, or 20 (MAXPLAYLISTS)
    /* 0x623C */ int mMusicZone; // descriptive name
    /* 0x6240 */ int mLastExitedMusicZone; // descriptive name
    /* 0x6244 */ float mPredictedAirTime; // the current jump's predicted air time (UpdateMusic); descriptive name
    /* 0x6248 */ float mMaxAirTime; // the longest air time seen in the jump; descriptive name
    /* 0x624C */ float mAirRampEndTime; // the air time the volume ramp ends at; descriptive name
    /* 0x6250 */ int Unknown6250;
    /* 0x6254 */ int Unknown6254; // while set, func_0028E888 sends music code 19
    /* 0x6258 */ int Unknown6258;
    /* 0x625C */ cWorldPainterQuery* mpMusicQuery[2]; // per view; its data goes to ReactToWPMusicEvent; descriptive name
    /* 0x6264 */ int mLastWPMusicType; // InGameInit sets -1, -1, 0 and 1 here; descriptive name
    /* 0x6268 */ int mLastWPMusicValue; // descriptive name
    /* 0x626C */ int Unknown626C;
    /* 0x6270 */ int Unknown6270;
    /* 0x6274 */ int mMusicRequestPending; // set by the MusicRequestCallback monitor callback,
    /* 0x6278 */ int mMusicRequestCode; // with its monitor's first data word (both descriptive names)
    /* 0x627C */ int Unknown627C; // cleared when the finish music starts
    /* 0x6280 */ int mPathfinderCanChangeVolume; // set while a world painter ambience song plays (StartEventMusic)
    /* 0x6284 */ int mTransportTrack; // the location whose music is set up
    /* 0x6288 */ int Unknown6288;
    /* 0x628C */ int mMusicFadeInTick; // counts up to the length of UpdateMusicFadeIn's volume ramp; descriptive name
    /* 0x6290 */ int mFrontEndMusicState; // the music state (SetFrontEndMusicState); descriptive name
    /* 0x6294 */ int mReplayMusicStarted; // descriptive name
    /* 0x6298 */ int mReplayMusicWasPlaying; // descriptive name
    /* 0x629C */ int mMusicState; // descriptive name
    /* 0x62A0 */ int mMusicZoneOwner; // an AI index, or -1; descriptive name
    /* 0x62A4 */ int mLastEventSong; // the song PickRandomSong tries not to pick again; descriptive name
    /* 0x62A8 */ int mLoadScreenLoopHandle; // a bank sound's handle, or -1; descriptive name
    /* 0x62AC */ int mSongBeforePodium; // a song number; descriptive name
    /* 0x62B0 */ int mAudioMode; // PSP name
    /* 0x62B4 */ bool mArcadeSFX;
    /* 0x62B8 */ bool mUseDJSpeech;
    /* 0x62BC */ tSoundVolume mSoundVolume[keVolumeControl_Num]; // PSP name
    /* 0x636C */ float mCharacterAppliedVolume[10]; // PS2 only: one per character channel
    /* 0x6394 */ float mDuckLevel[11]; // PSP 0x924 (the duck block is PSP + 0x5A70)
    /* 0x63C0 */ bool mDucking;
    /* 0x63C4 */ unsigned int mCurDuck;
    /* 0x63C8 */ float mDuckStep;
    /* 0x63CC */ float mDuckFinalValue;
    /* 0x63D0 */ float mDuckCurValue;
    /* 0x63D4 */ int mDuckStream;
    /* 0x63D8 */ float mDuckScale;
    /* 0x63DC */ bool mStreamIsDucked;
    /* 0x63E0 */ bool mDuckedStreamHasStarted;
    /* 0x63E4 */ float mMixLevel[11];
    /* 0x6410 */ bool mMixing;
    /* 0x6414 */ float mMixStep[11];
    /* 0x6440 */ float mMixFinalValue[11];
    /* 0x646C */ int mLastMix; // PSP name
    /* 0x6470 */ int mPreset; // PSP name
    /* 0x6474 */ eUpdateState mAudioUpdateState; // PSP name
    /* 0x6478 */ int mNumAudioMixes; // PSP names
    /* 0x647C */ tAudioMix mAudioMixes[25];
    /* 0x6864 */ int mRMSFrameTick; // PSP names for the RMS members
    /* 0x6868 */ signed char mRMSData[1000];
    /* 0x6C50 */ int mRMSSize;
    /* 0x6C54 */ int mRMSDataFrameRate;
    /* 0x6C58 */ bool mValidRMSData;
    /* 0x6C5C */ float mLastRMSDuckLevel;
    /* 0x6C60 */ int mRMSStepFrame;
    /* 0x6C64 */ float mRMSStepValue;
    /* 0x6C68 */ float mRMSCurValue;
    /* 0x6C6C */ float mRMSFinalValue;
    /* 0x6C70 */ int mTrackBankLoaded[2]; // the two attachable banks (slots 8 and 9); PSP bools
    /* 0x6C78 */ int mTrackBankLoadedSection[2]; // the section each one came from, or -1
    /* 0x6C80 */ cWorldPainterQuery* mpMixQuery[2]; // PSP name; per view
    /* 0x6C88 */ int mPlayIntroMovieWithDJ; // PSP 0x1218; TakeFEMovieRequest reads and clears it
    /* 0x6C8C */ char Unknown6C8C[0x4];
    void SetCurTrickPower(class cRider* pRider, float value); // see docs/unnamed_symbols.md
    void LandedUberTrick(class cRider* pRider, int iNum, int iPrevious); // PSP name
    void PointsEvent(class cRider* pRider, int Points); // PSP name
    void StartUberSpin(class cRider* pRider); // PSP name
    void EndUberSpin(class cRider* pRider); // PSP name (same call in the PSP's caller)
    void MaxPowerEvent(class cRider* Rider); // PSP name: the rider reached an uber state
    void InGameDeInit(); // PSP name
    void PlayPauseSound(); // PSP name (after PauseAudio in cGame::updateUI)
    // Unnamed (see docs/unnamed_symbols.md): ends the riders' wipeout, uber and monitor sounds; played when the
    // network error overlay opens.
    void StopRiderSounds();
    void InGamePurge();
    void UpdateMix();
    void StartChallengeMusic();
    void LoadSongNames(); // reads the list of names at 0x60A4
    void SetActivePlayList(const char* name);
    int DelayMonitorTriggers();
    int HandleDelayMonitorTriggers(); // the monitor callback DelayMonitorTriggers posts
    void StopTone(float FadeTime); // sound/ssxSFX
    void ResetAttachedSounds();
    void TurboOff(class cRider* Rider); // PSP name
    void ReactToWPMusicEvent(cRider* rider, tWPInGameData* data); // sound/ssxMusic
    // Unnamed speech tests and state (sound/ssxSpeech); see docs/unnamed_symbols.md.
    int IsCharacterSpeechOn();
    int IsDJSpeechOn();
    int IsPASpeechOn();
    int IsArcadeSpeechOn();
    int OnInSeqKeyEvent(int event, cRider* rider);
    int OnInSeqKeyEvent(int event, int arg1, int arg2);
    int OnEndObjectUse();
    int GetSubjectBit(int identity, int flag);
    int GetLocationPeak(int index);
    int IsInHub();
    bool IsHubLocation(int location);
    int IsInBackcountry();
    bool IsBackcountryLocation(int location);
    int IsRaceEvent();
    bool IsRaceLocation(int location);
    int IsSlopestyleEvent();
    bool IsSlopestyleLocation(int location);
    int IsRivalEvent();
    int IsRivalTimeEvent();
    int IsPeakChallengeEvent();
    int IsTimeChallengeEvent();
    int IsPointsChallengeEvent();
    void ResetResultsSpeech(int resetAll);
    int IsNewLocation();
    int IsSpeechCooldownActive();
    int SpeechCooldownCallback();
    void PlayRiderFinishLine(cRider* rider);
    void PlayRiderBCChallenge(cRider* rider, cRider* other); // null riders default to AI riders 1 and 0
    void PlayRiderHey(cRider* rider, cRider* other);
    int GetGruntBank(cRider* rider);
    int RiderSpeechCallback(class cMonitorInstance* instance); // monitor callback
    void PlayBoardPressWipeoutSpeech(cRider* rider);
    void StartGateDropSpeech();
    int CrowdTrickCallback(class cMonitorInstance* instance); // monitor callback
    void StartSpeechCooldown();
    void StartDJIntro();
    void StopTrackStartSpeech(); // unnamed: stops speech slot 0 when the music is in state 0x191
    int GetRiderPlaceBit(cRider* rider); // a bit for the rider's race placing
    void PlayPAFinishLine(cRider* rider);
    void PlayPAMedals();
    int GetRiderRelationship(cRider* rider, cRider* other);
    int OnInSeqKeyEvent(int event);
    void LoadGruntBank(int unused); // loads the two grunt banks (InGameLoad passes 0; the body ignores it)
    void PlayBumpGrunt(cRider* rider, int local);
    void PlayGrunt(cRider* rider, int length, int allowAI);
    int PlayResultsSpeech();
    void PlayDJBanter(int unknown);
    void PickRandomSong(); // sound/ssxMusic
    void PlayPeakTransition(); // sound/ssxMusic, as are the next seven
    void PlayPodiumTheme();
    void EnterMusicZone(int code, class cRider* rider);
    int GetSongGroup();
    int MusicTransitionCallback(class cMonitorInstance* instance);
    void UpdateMusicFadeIn();
    void ResetMusicLevel(class cRider* rider);
    int MusicRequestCallback(class cMonitorInstance* instance); // sound/ssxMusic
    int DJIntroCallback(class cMonitorInstance* instance); // sound/ssxMusic
    int IsSpeechPlaying(int arg);
    // Unnamed (sound/crowdsys, sound/ssxSpeech); see docs/unnamed_symbols.md.
    void UnloadGruntBanks();
    void LoseMaxPowerEvent(class cRider* Rider); // PSP name: the uber state ran out
    // Speech events (sound/ssxSpeech, unnamed: neither the PSP build nor July 17 names them). Each queues a request
    // in the speech system and, if it is taken, sends the event to the speech library.
    int GetSpeechLanguageMask(); // the speaker bit for the announcer option
    int GetGruntIdentity(cRider* rider);
    cRider* GetFocusRider(int viewport); // PSP name
    int GetCrowdTrickLevel(int view, int* pitch, int* volume); // unnamed: how far a trick is charged, for the air sounds
    int PurgeSpeechIfPlaying(int value); // ends the current speech stream if its monitor holds value
    void PlayRiderPostSelection(int identity);
    void PlayRiderCustomize(int identity);
    void PlayPreEventSpeech();
    void PlayPAMedalRunIntro();
    void PlayBoostSpeech(cRider* rider, int value);
    void OnFinishResultsSpeech();
    void SetResultsSpeech(int value, int frags, int ubers, bool unknown);
    int GetLocationBit(int value, int unknown);
    void PositionChangeSpeech(cRider* rider, cRider* other); // a close pass (unnamed)
    int GetRiderSubjectBit(cRider* rider); // the rider's identity bit
    int GetRiderGender(cRider* rider);
    void PlayDJHubWeather();
    void PlayDJHubMtnHistory();
    void PlayDJHubCharStories();
    void PlayDJHubGoingOns();
    void PlayDJHubLocalStories();
    void PlayDJHubTerrainInfo(int location);
    void PlayDJResultsEventIntro(int value);
    void PlayDJEventIntro(int value);
    void PlayDJFirstSpoke();
    void PlayDJRadioBigIntro(int arg1, int arg2);
    void PlayDJRadioBigOutro();
    void PlayDJArtistIntro(int index);
    void PlayDJHubCharProgress();
    void PlayDJPeakBoss();
    void PlayDJBCIntro();
    void PlayDJTextMessage();
    void PlayDJFreeRideIntro();
    void PlayDJAggression(int value);
    void PlayDJHighTrickScore(int value);
    void PlayPARiderIntro();
    void PlayPARiderRaceIntro();
    void ArcadeIconSpeech(cRider* rider, int value);
};

extern cSSXAudio* gSSXAudio;
// The music volume scale (sound/ssxAudio).
extern float gMusicScaling;
// "" (sound/ssxAudio): declared as an array without a size, so its users load its first byte instead of folding it.
extern char D_004A35A8[];

#endif /* SOUND_SSXAUDIO_H */
