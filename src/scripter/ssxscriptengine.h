#ifndef SCRIPTER_SSXSCRIPTENGINE_H
#define SCRIPTER_SSXSCRIPTENGINE_H

#pragma interface

#include "common.h"
#include "inseq/scriptplayerchannelblock.h"
#include "scripter/scanimmgr.h"
#include "scripter/scsndmgr.h"
#include "scripter/datamanager.h"
#include "scripter/scriptdbobject.h"
#include "scripter/scriptobjcammgr.h"
#include "scripter/scriptobjgs.h"
#include "scripter/scriptobjevent.h"
#include "be/belibrary.h"

// A loaded script data bank. Size 0x10 on PS2 (cSSXScriptEngine indexes mScriptDataBanks 0x10 apart); the PSP
// build also has bankMemSize and a 64-byte debug file name.
struct tSSXScriptBankInfo {
    void Clear();

    /* 0x00 */ void* dataBankHandle;
    /* 0x04 */ int dataIdentifier;  // -1 when unused
    /* 0x08 */ int asyncHandle;
    /* 0x0C */ bool dynamicMem;

    bool IsAvailable() { return asyncHandle == 0 && dataBankHandle == 0; }
};

// The base script engine. Only its size is known so far.
// One attached script (On Tour's tBXScriptState). 8 bytes.
struct tBXScriptState {
    /* 0x0 */ const char* pScriptData;
    /* 0x4 */ unsigned short numLocks;
};

class cScriptPlayerMain;
class cRider;
class cScriptPlayerEntity;
class cInSeqCommEntity;
class cInSeq;

// The data of an animation script request.
struct tScriptAnimRequestData {
    /* 0x0 */ int animScriptIndex;
};

union uScriptRequestData {
    tScriptAnimRequestData animFields;
};

// A request to load or play a script. Names from the PSP build. Size 0x24.
struct tScriptRequestInfo {
    /* 0x00 */ cScriptPlayerMain* pPlayer;
    /* 0x04 */ int state; // eScriptRequestState
    /* 0x08 */ uScriptRequestData data;
    /* 0x0C */ void* pUserData;
    /* 0x10 */ short purgeAfterPlay;
    /* 0x12 */ short loadPending;
    /* 0x14 */ int loadingScriptIndex;
    /* 0x18 */ float playSpeedRequest;
    /* 0x1C */ int requestHandle;
    /* 0x20 */ int requestType; // eScriptRequestType
};

enum eScriptRequestState {
    keScriptRequestState_Invalid = 0,
    keScriptRequestState_DataPending = 1,
    keScriptRequestState_Ready = 2,
    keScriptRequestState_PlayPending = 3,
    keScriptRequestState_Playing = 4,
    keScriptRequestState_Paused = 5,
    keScriptRequestState_Released = 6,
    keScriptRequestState_Reset = 7,
};

enum eScriptRequestType {
    keScriptRequestType_Unused = 0,
    keScriptRequestType_Animation = 1,
    keScriptRequestType_Num = 2,
};

// The in-game sequencer's callbacks into its owner. Only a vtable; only what decompiled code uses is declared.
class cInSeqComm {
public:
    virtual void OnInSeqPlay(cScriptPlayerMain* pPlayer);
    // Slots 2-4 in the PSP order; cScriptPlayerMain::Stop calls OnInSeqStop at its slot.
    virtual void OnInSeqUpdate(cScriptPlayerMain* pPlayer, float currFrame, float frameDelta);
    virtual void OnInSeqPlayStopping(cScriptPlayerMain* pPlayer);
    virtual void OnInSeqStop(cScriptPlayerMain* pPlayer);
    // Slots 5 and 6, from the PSP order; cScriptPlayerEntity::SetupPlay calls slot 6.
    virtual bool OnInSeqLoop(cScriptPlayerMain* pPlayer);
    virtual cInSeqCommEntity* OnInSeqRequestEntityCommInterface(cScriptPlayerEntity* pEntity, int type);
    // Slots 7-11 (PSP names, in the order of cBXScriptEngine's retail vtable).
    virtual void OnInSeqRemoteDisconnect();
    virtual void OnInSeqRemoteMessageSend(const char* message, int size);
    virtual void OnInSeqRemoteScriptPlayerReady(cScriptPlayerMain* pPlayer);
    virtual void OnInSeqRemoteScriptPlayerDiscard(cScriptPlayerMain* pPlayer);
    virtual bool IsInSeqReadyForRemotePlayCommands(int&);
};

// The script engine: the script database (cScriptDatabaseObject, vtable at 0x2A8) and the sequencer's
// callbacks (cInSeqComm at 0x2AC) are its bases, as in the PSP build.
class cBXScriptEngine : public cScriptDatabaseObject, public cInSeqComm {
public:
    cBXScriptEngine();
    virtual ~cBXScriptEngine();
    void SetupBXEngine(int scriptDatabaseSize, int maxUniqueAnimPlayers, int heapSize);
    void PurgeBXEngine();
    void ResetInstVars();
    // The one engine (small data).
    static cBXScriptEngine* mpScriptEngine; // PSP name
    int GetScriptDatabaseSize();
    virtual void Update();
    virtual bool ForcePlayUpdate(int requestHandle);
    // Slots 7-11 of the script database vtable, in the PSP order.
    virtual bool OnDataUnavailable(int scriptDataIndex);
    virtual void OnPendingDataCancelled(int scriptDataIndex);
    virtual void OnScriptDataReleased(int scriptDataIndex);
    virtual void OnStartScript(cScriptPlayerMain* pPlayer, int scriptIndex, void* pUserData);
    virtual void OnStopScript(cScriptPlayerMain* pPlayer, int scriptIndex, void* pUserData);
    virtual void OnReleaseRequest(int requestHandle, void* pUserData); // slot 12
    void StopScriptAll();
    bool AttachScript(void* pScriptData, int scriptIndex);
    void* DetachScript(int scriptIndex);
    int GetRequestHandleFromPlayer(cScriptPlayerMain* pPlayer);
    void* GetRequestUserData(cScriptPlayerMain* pPlayer);
    int RequestAnimationScript(int scriptIndex, void* pUserData);
    void StopScript(int requestHandle);
    cScriptPlayerMain* GetRequestPlayerByReqHandle(int requestHandle);
    int GetRequestScriptIndex(int requestHandle);
    // PSP names (header inlines there).
    bool SetScriptPlayRate(int requestHandle, float rate);
    void* SetRequestUserData(cScriptPlayerMain* pPlayer, void* pUserData); // returns the old data
    void* SetRequestUserData(int requestHandle, void* pUserData);          // returns the old data
    void PauseAll();
    void ResumeAll();
    static cBXScriptEngine* GetScriptEngine();
    void* GetRequestUserData(int requestHandle);
    void OnInSeqPlay(cScriptPlayerMain* pPlayer);
    void OnInSeqStop(cScriptPlayerMain* pPlayer);
    // The sequencer callbacks this class leaves empty (PSP names; OnInSeqRemoteDisconnect and
    // OnInSeqRemoteMessageSend come between OnInSeqRequestEntityCommInterface and OnInSeqRemoteScriptPlayerReady in
    // the PSP order, as in the retail vtable).
    void OnInSeqUpdate(cScriptPlayerMain* pPlayer, float currFrame, float frameDelta);
    void OnInSeqPlayStopping(cScriptPlayerMain* pPlayer);
    bool OnInSeqLoop(cScriptPlayerMain* pPlayer);
    void OnInSeqRemoteDisconnect();
    void OnInSeqRemoteMessageSend(const char* pMessage, int messageSize);
    bool IsInSeqReadyForRemotePlayCommands(int&); // PSP name; always true
    void OnInSeqRemoteScriptPlayerReady(cScriptPlayerMain* pPlayer);
    void OnInSeqRemoteScriptPlayerDiscard(cScriptPlayerMain* pPlayer);
    tScriptRequestInfo* CreateNewRequest(eScriptRequestType requestType);
    cInSeqCommEntity* OnInSeqRequestEntityCommInterface(cScriptPlayerEntity* pEntity, int type);
    void ResetRequest(tScriptRequestInfo* pRequest);
    int GetRequestState(int requestHandle); // eScriptRequestState
    tScriptRequestInfo* GetRequest(int requestHandle);
    int PlayScript(int requestHandle, bool autoRecycle, bool loop); // eScriptRequestState
    bool IsRequestPlaybackEnding(int requestHandle);
    int ReleaseRequest(int requestHandle); // keScriptRequestState_Released
    void ReleaseRequestAll();
    void UpdatePendingRequestState(tScriptRequestInfo* pRequest);
    void PauseScript(int requestHandle);
    void ResumeScript(int requestHandle);
    cScriptPlayerMain* GetRequestPlayerByPlayerID(int playerID);

    /* 0x2B0 */ tBXScriptState* mpScriptDatabase;
    /* 0x2B4 */ int mScriptDatabaseSize;
    /* 0x2B8 */ cInSeq* mpInSeq;
    /* 0x2BC */ char* mpInSeqHeap;
    /* 0x2C0 */ tScriptRequestInfo mScriptRequests[16];
    /* 0x500 */ // end
};

// Video playback for scripted sequences (a base of cSSXScriptEngine at 0x500).
class cMoviePlayer;

class cVidEngine {
public:
    cVidEngine();
    virtual ~cVidEngine();
    bool ReadyVideo(const char* pVideoFileName);
    void RenderVideo();
    bool PlayVideo();
    void UpdateVideo();
    void ResetVideoEngine();
    void PauseVideo(bool doPause);
    bool IsVideoOnLastFrame();
    bool IsVideoEngineBusy();
    int IsVideoEnginePlaying(); // PSP name

    // The PSP build packs the bools into one word each of 1 byte; the PS2 ones are 4 bytes.
    /* 0x00 */ cMoviePlayer* mpPlayer;
    /* 0x04 */ int mIsPlaying;
    /* 0x08 */ bool mFrameUpdated;
    /* 0x0C */ int mNumPause;
    // Not in the PSP build: PlayVideo saves the graphics manager display mode here and ResetVideoEngine
    // restores it; the flag makes ResetVideoEngine switch back to cut-scene mode.
    /* 0x10 */ int mSavedDisplayMode;
    /* 0x14 */ int mRestoreCutSceneMode;
    /* 0x18 */ // vtable pointer (size 0x1C, 0xC more than the PSP build)
};

struct tSSXScriptSetupInfo {
    /* 0x00 */ int mainCharAIIndex;
    /* 0x04 */ int supportChar0AIIndex;
    /* 0x08 */ int supportChar1AIIndex;
    /* 0x0C */ int viewIndex;
};

// The header of a script's data. Size 0x20 in the PSP build. Only the members used by decompiled code are declared.
struct tSSXScriptHeader {
    /* 0x00 */ signed char isTransport;
    /* 0x01 */ signed char padding[3];
    /* 0x04 */ int track;
    /* 0x08 */ signed char startTransitionType;
    /* 0x09 */ signed char startTransitionColour;
    /* 0x0A */ short startFadeToTransitionFrames;
    /* 0x0C */ short startHoldTransitionFrames;
    /* 0x0E */ short startFadeFromTransitionFrames;
    /* 0x10 */ signed char endTransitionType;
    /* 0x11 */ signed char endTransitionColour;
    /* 0x12 */ short endFadeToTransitionFrames;
    /* 0x14 */ short endHoldTransitionFrames;
    /* 0x16 */ short endFadeFromTransitionFrames;
    /* 0x18 */ int scriptIndex;
    /* 0x1C */ int bankNum;
};

class cScriptPlayerMain;
tSSXScriptHeader* GetSSXScriptHeader(cScriptPlayerMain* pPlayer);
const tSSXScriptHeader* GetSSXScriptHeader(const char* pScriptData);

// A video's record: the file and how to leave it (PSP layout). Size 0x1C.
struct tVideoDB {
    /* 0x00 */ const char* pFileName;
    /* 0x04 */ int transitionOut;    // eScriptTransition
    /* 0x08 */ int transitionColour; // eScriptTransitionColour
    /* 0x0C */ float transitionOutTime;
    /* 0x10 */ int musicEventStart;
    /* 0x14 */ int musicEventSkip;
    /* 0x18 */ int musicEventEnd;
};

class cSSXScriptEngine;

// PSP name; its values are not known yet, so callers use the numbers.
// PSP names.
enum eNISStartSituation {
    keNISStartSituation_InitEvent = 0,
    keNISStartSituation_RestartEvent = 1,
    keNISStartSituation_NextHeat = 2,
    keNISStartSituation_LastHeat = 3,
};

// Script categories (PSP values; the PS2 transport sequences use the same 12-14 and 18-20).
enum eSSXScriptCategory {
    keSSXScriptCategory_wcentryfirsttimearrive = 0,
    keSSXScriptCategory_wcentryfirsttimeunload = 1,
    keSSXScriptCategory_wcracestartestablish = 2,
    keSSXScriptCategory_wcracestartentrance = 3,
    keSSXScriptCategory_wcracestartgate = 4,
    keSSXScriptCategory_wcracestartframe = 5,
    keSSXScriptCategory_wcraceendpodiumplacenone = 6,
    keSSXScriptCategory_wcraceendpodiumplace2 = 7,
    keSSXScriptCategory_wcraceendpodiumplace3 = 8,
    keSSXScriptCategory_wcraceendpodiumchampion = 9,
    keSSXScriptCategory_wcraceendpodiumchampioncheat = 10,
    keSSXScriptCategory_wctransportstart = 11,
    keSSXScriptCategory_wctransporthelileave = 12,
    keSSXScriptCategory_wctransportheliintransitstart = 13,
    keSSXScriptCategory_wctransportheliintransitloop = 14,
    keSSXScriptCategory_wctransportheliintransitloopmp = 15,
    keSSXScriptCategory_wctransporthelibcarrive = 16,
    keSSXScriptCategory_wctransporthelibcunload = 17,
    keSSXScriptCategory_wctransportgondolaleave = 18,
    keSSXScriptCategory_wctransportgondolaintransitstart = 19,
    keSSXScriptCategory_wctransportgondolaintransitloop = 20,
    keSSXScriptCategory_wctransportgondolaintransitloopmp = 21,
    keSSXScriptCategory_wclodgearrive = 22,
    keSSXScriptCategory_wclodgeleave = 23,
    keSSXScriptCategory_wcriderchallengeoneventendintro = 24,
    keSSXScriptCategory_wcriderchallengeoneventendmain = 25,
    keSSXScriptCategory_wcriderchallengeonbc = 26,
    keSSXScriptCategory_wcfirsttimeintrobc = 27,
    keSSXScriptCategory_Num = 28,
};

// The PSP build has a third list (keNISList_TestScripts) and keNISList_Num = 3; the PS2 code uses 2 as "no list
// playing", so it has only these two.
enum eNISList {
    keNISList_Main = 0,
    keNISList_AuxTransition = 1,
    keNISList_Num = 2,
};

struct tResourceID;

// One queued scripted sequence. Size 0x1C.
struct tNISListEntry {
    /* 0x00 */ int category;
    /* 0x04 */ int scriptIndex;
    /* 0x08 */ int controlBits;
    /* 0x0C */ int scriptHandle;
    /* 0x10 */ int aiCharIndexMain;
    /* 0x14 */ int aiCharIndexSupport0;
    /* 0x18 */ int aiCharIndexSupport1;
};

// A fixed-size ring of entries (PSP template; layout from its debug info).
template <int N, class T>
class cCircularBuffer {
public:
    cCircularBuffer();
    void Reset();
    int GetNumEntries();
    T& operator[](int index);
    bool IsEmpty();
    bool IsFull();
    bool AddToTail(T& entry);
    bool RemoveFromHead(T* entry);
    int IncBufferIndex(int index);

    T mBuffer[N];
    int mHeadIndex;
    int mTailIndex;
    bool mIsFull;
};

// A NIS list's load state (PSP names and values): ReadyList moves an idle list to loading or ready, Play a ready
// list to playing.
enum eNISListState {
    keNISListState_Idle = 0,
    keNISListState_Loading = 1,
    keNISListState_Ready = 2,
    keNISListState_Playing = 3,
};

// A playing NIS list's state, from tNISList::GetPlayState (PSP names and values): PlayLoop while it holds on an
// entry with control bit 8, GoingToNext/GoingToStop while the current script ends with/without a next one pending.
enum eNISListStatePlay {
    keNISListStatePlay_Stopped = 0,
    keNISListStatePlay_PlayOnce = 1,
    keNISListStatePlay_PlayLoop = 2,
    keNISListStatePlay_Paused = 3,
    keNISListStatePlay_GoingToNext = 4,
    keNISListStatePlay_GoingToStop = 5,
};

// A queue of scripted sequences (NIS). Size 0xCC; the PSP layout up to mState.
struct tNISList {
    enum ePlayOnReady {
        kePlayOnReady_No = 0,
        kePlayOnReady_YesWithTransitionIn = 1,
        kePlayOnReady_YesWithNoTransition = 2,
    };

    tNISList();
    ~tNISList();
    int AddByScriptCategory(eSSXScriptCategory scriptCategory, int scriptControlBits, bool selectScriptNow, int aiCharIndexMain, int aiCharIndexSupport0, int aiCharIndexSupport1);
    int AddByScriptIndex(int scriptIndex, int scriptControlBits, int aiCharIndexMain, int aiCharIndexSupport0, int aiCharIndexSupport1);
    int AddByVideoCategory(int category, int controlBits);
    int TransferFromNISList(tNISList* from);
    int ReadyList(ePlayOnReady playOnReady); // eNISListState
    int Play(bool arg0, bool arg1);
    int SkipForward(int numScriptsToSkip, bool doTransition); // returns the list state
    bool IsPauseMenuAllowed();
    bool IsListFull();
    void Pause(bool pauseList);
    void DoPause(bool pauseList, bool isPauseOnLoading);
    int GetLength();
    bool IsInTransition();
    int GetState();
    bool IsSkipAllowed();
    int GetScriptCategory(int listIndex);
    int GetVideoCategory(int listIndex);
    bool IsVideo(tNISListEntry* pEntry);
    cScriptPlayerMain* GetScriptPlayer(int listIndex);
    int GetScriptIndex(int listIndex);
    void CheckOnLoading();
    void WaitOnPendingNextScript();
    void PlayNextScript();
    void PlayNextScriptOnAvailable();
    int SetupNextScript(int startSearchIndex, bool ignoreSkipInheritScripts);
    void DoSkip();
    void Reset(bool resetTransition);
    void RemoveFromHead(int numToRemove);
    void OnScriptStop(int requestHandle, cScriptPlayerMain* pPlayer);
    void OnScriptStopping(int requestHandle, cScriptPlayerMain* pPlayer);
    void OnScriptUpdate(int requestHandle, cScriptPlayerMain* pPlayer, float currFrame, float frameDelta);
    bool DoTransitionToNext();
    void Update();
    const tVideoDB* GetVideoDBRecord(tNISListEntry* pEntry);
    bool IsPlayingScriptOwner(cScriptPlayerMain* pPlayer);
    void OnScriptPlay(int requestHandle, cScriptPlayerMain* pPlayer);
    int GetPlayState();
    bool IsPausedPendingNextScript();
    // Unnamed (see docs/unnamed_symbols.md).
    bool IsPendingScriptReady();
    int IsPlayingVideo();

    /* 0x00 */ cSSXScriptEngine* mpNISEngine;
    /* 0x04 */ bool mIsCutSceneHandler;
    /* 0x08 */ int mViewIndex;
    /* 0x0C */ cCircularBuffer<5, tNISListEntry> mList;
    /* 0xA4 */ int mState; // eNISListState
    /* 0xA8 */ int mPausedOnNextScriptLoading; // bool in the PSP build; PS2 code tests it as an int
    /* 0xAC */ bool mIsStartTransition;
    /* 0xB0 */ bool mInScriptTransition;
    /* 0xB4 */ int mPlayOnReady; // ePlayOnReady
    /* 0xB8 */ int mTransitionWaitFrames;
    /* 0xBC */ int mNextPendingScriptIndex;
    /* 0xC0 */ int mNumScriptsToSkipInProgress;
    /* 0xC4 */ int mNumPause;
    /* 0xC8 */ int mDoSkip;
};

// The script filter table loaded with a track (layout from the PSP build).
// One filtered script entry: the script's index and its character filters. Size 0x30.
struct tSSXHiveScriptFilter {
    /* 0x00 */ int scriptIndex;
    /* 0x04 */ short charFilters[21];
};

// A category's filters: an offset from the table until AsyncLoadTrack resolves it (PSP names; July 17 asserts
// "mpCategoryFilterTable[ currCategoryFilter ].scriptFilterPtr.scriptFilterOffset > 0").
union tSSXHiveScriptFilterPtr {
    tSSXHiveScriptFilter* pScriptFilter;
    unsigned int scriptFilterOffset;
};

struct tSSXHiveScriptFilterCategory {
    /* 0x0 */ int numScripts;
    /* 0x4 */ tSSXHiveScriptFilterPtr scriptFilterPtr;
};

struct tSSXHiveScriptFilterTableHeader {
    /* 0x0 */ int numScriptCategories;
    /* 0x4 */ tSSXHiveScriptFilterCategory scriptFilterCategoryStart;
};

// One script in the master table. Size 0xC.
struct tSSXHiveScriptMaster {
    /* 0x0 */ int numTimesPlayed;
    /* 0x4 */ unsigned int hashID;
    /* 0x8 */ int debugNamePtr; // tSSXHiveScriptNameDebug in the PSP build
};

struct tSSXHiveScriptMasterTableHeader {
    /* 0x0 */ int numScripts;
    /* 0x4 */ tSSXHiveScriptMaster masterTableStart;
};

struct tSSXScriptSetupInfoLinked : public tSSXScriptSetupInfo {
    /* 0x10 */ tSSXScriptSetupInfoLinked* pNext;
};

// SSX's script engine. Bases as in the PSP build: cBXScriptEngine at 0x0, cVidEngine at 0x500, cDataManager
// at 0x51C. PS2 members sit 0xC later than the PSP ones (cVidEngine is 0xC bigger). Only the members used by
// decompiled code are declared.
class cTransitionObj;

class cSSXScriptEngine : public cBXScriptEngine, public cVidEngine, public cDataManager {
public:
    static cSSXScriptEngine* mpScriptEngine; // PSP name (set by the constructor, cleared by the destructor)
    // Base position and rotation of a rider's start point or of the rider itself (roll is always 0).
    void FillOrientationFromStartPointInfo(cRider* pRider, t4Vector& basePos, float& baseRotX, float& baseRotY, float& baseRotZ);
    void FillOrientationFromRiderOrientationInfo(cRider* pRider, t4Vector& basePos, float& baseRotX, float& baseRotY, float& baseRotZ);
    cSSXScriptEngine();
    virtual ~cSSXScriptEngine();
    void Init();
    void Render();
    void Restart();
    void ForceEndScriptsAll();
    void ResetNISListAll();
    void ResetIdleListAll();
    bool IsPauseMenuAllowed();
    void OnScriptDataReleased(int scriptDataIndex);
    int GetBankNumberByDataIdentifier(int dataIdentifier, int startBankNum);
    void PurgeScriptBank(int bankNum);
    bool IsObjInUseByPlayer(int objID, int playerID);
    bool ForcePlayUpdate(int requestHandle);
    void OnDetachData(void* pData, int dataSize, void* pUserData1, void* pUserData2);
    const tSSXHiveScriptFilter* GetScriptFromCategory(eSSXScriptCategory category, int mainCharAIIndex, int supportChar0AIIndex, int supportChar1AIIndex);
    int SelectScriptFromCategory(eSSXScriptCategory category, int mainCharAIIndex, int supportChar0AIIndex, int supportChar1AIIndex);
    int RequestScriptByCategory(eSSXScriptCategory category, int mainCharAIIndex, int supportChar0AIIndex,
                                int supportChar1AIIndex);
    int RequestScriptByIndex(int scriptIndex, int mainCharAIIndex, int supportChar0AIIndex, int supportChar1AIIndex);
    tSSXScriptSetupInfo* AllocScriptSetupInfo();
    void ReleaseScriptSetupInfo(tSSXScriptSetupInfo* pSetupInfo);
    tSSXScriptSetupInfo* GetScriptSetupInfo(cScriptPlayerMain* pPlayer);
    void OnReleaseRequest(int requestHandle, void* pUserData);
    int AddObject(cScriptObject* pObject);
    bool RemoveObject(int objID);
    void DeInit();
    void ResetNISList(eNISList nisList);
    void AddToNISListByScriptCategory(eNISList nisList, eSSXScriptCategory scriptCategory, int scriptControlBits, bool selectScriptNow, int mainCharAIIndex, int supportChar0AIIndex, int supportChar1AIIndex);
    void AddToNISListByScriptIndex(eNISList nisList, int scriptIndex, int scriptControlBits, int mainCharAIIndex, int supportChar0AIIndex, int supportChar1AIIndex);
    int ReadyNISList(eNISList nisList); // eNISListState (the PSP return type)
    void PauseNISList(eNISList nisList, bool isPaused);
    void SkipNISListScripts(eNISList nisList, int numScriptsToSkip, bool doTransition);
    int GetNISListScriptCategory(eNISList nisList, int listIndex);
    int GetNISListVideoCategory(eNISList nisList, int listIndex);
    int GetNISListScriptIndex(eNISList nisList, int listIndex);
    int GetTransportWorldSectionID();
    int GetNISListState(eNISList nisList);
    bool IsActiveNISInTransition();
    bool IsPlayingNISListPlayer(cScriptPlayerMain* pScriptPlayerMain);
    int GetNISListPlayState(eNISList nisList);
    int GetNISListLength(eNISList nisList);
    void ClearNISPlayListState();
    int GetNextAvailableAsyncBankID();
    void UpdateLoad();
    void ProcessAsyncLoadTrackTableComplete(int asyncHandle);
    void ProcessAsyncLoadScriptBankComplete(int asyncHandle);
    int IsBankLoading(int bankNum);
    void AttachAnchorDataTable(int worldSectionID, const char* pData);
    void DetachAnchorDataTable(int worldSectionID);
    bool IsLoadTrackComplete();
    void CancelAsyncLoadScriptBank(int bankNum, int dataIdentifier);
    void OnInSeqPlay(cScriptPlayerMain* pPlayer);
    void OnInSeqUpdate(cScriptPlayerMain* pPlayer, float currFrame, float frameDelta);
    void OnInSeqPlayStopping(cScriptPlayerMain* pPlayer);
    void OnInSeqStop(cScriptPlayerMain* pPlayer);
    int PlayNISList(eNISList nisList, bool startWithTransitionIn, bool forceUpdate);
    bool IsNISActive() { return mPlayingNISList != keNISList_Num; } // PSP name; inline on the PS2
    int GetActiveNIS(); // PSP name; the eNISList playing
    bool IsBankAvailable(int bankNum); // PSP name
    bool IsActiveNISSkippable();
    bool IsInTransportSequence();
    bool EndTransportSequence();
    void DeInitOnce();
    cRider* GetSubjectRider(int subjectType, cScriptPlayerMain* pPlayer);
    void AppendStartSequence(eNISStartSituation situation);
    void AppendEndEventSequence();
    void InitOnce();
    void SyncLoadScriptBank(int bankNum, const char* pFilename, int memFlags, int dataIdentifier, char* pMem, int memSize);
    void OnAttachData(const char* pName, void* pData, int dataSize, void*& pUserData1, void*& pUserData2);
    void BuildCharacterBitRoleArray(int* pCharBitRoleArray, int mainCharAIIndex, int supportChar0AIIndex, int supportChar1AIIndex);
    void AddToNISListByScriptHashID(eNISList nisList, unsigned int scriptHashID, int scriptControlBits, int mainCharAIIndex, int supportChar0AIIndex, int supportChar1AIIndex);
    bool OnDataUnavailable(int scriptDataIndex);
    void AsyncLoadScriptBank(int bankNum, const char* pFilename, int memFlags, int dataIdentifier, char* pMem, int memSize);
    void OnPendingDataCancelled(int scriptDataIndex);
    int PlayRequestScript(int viewIndex, int requestHandle, bool autoRecycle, bool loop); // eScriptRequestState
    void PurgeTrack();
    void AsyncLoadTrack();
    void Load();
    void Purge();
    void Update();
    void OnStartScript(cScriptPlayerMain* pPlayer, int scriptIndex, void* pUserData);
    void PlayTransportSequence(bool isGondolaSequence, bool doLeave);
    // The position and rotation of a script anchor: a subject rider, a rider's start point or an anchor object.
    void GetAnchorOrientation(int anchorType, cScriptPlayerMain* pPlayer, t4Vector& basePos, float& baseRotX, float& baseRotY,
                              float& baseRotZ);
    // The world position and rotation of an anchor object of a section's anchor table (section 50: the race
    // location's own section), optionally moved by an offset in the object's frame.
    void FillOrientationFromObjectOrientationInfo(int objectType, t4Vector& basePos, float& baseRotX, float& baseRotY,
                                                  float& baseRotZ, eBESectionID overrideSectionID, t4Vector* pBaseOffset);
    void DisallowNISListSkip(int numFrames);
    cTransitionObj* MakeTransitionObject(int transitionType, int transitionColour);
    tScriptAnimBankInfo* GetAnimationBankInfo(int scriptBankNum);
    tScriptSoundBankInfo* GetSoundBankInfo(int scriptBankNum);
    // Unnamed NIS list helpers (see docs/unnamed_symbols.md).
    void SetNISListViewIndex(int viewIndex);
    int AddToNISListByVideoCategory(eNISList list, int category, int controlBits);
    int TransferNISList(eNISList to, eNISList from);
    bool IsNISListNextScriptReady(eNISList list);
    int AddToIdleListByScriptCategory(eNISList list, eSSXScriptCategory category, bool flag, int arg0, int arg1, int arg2);
    int ReadyIdleList(eNISList list, bool noTransition);
    int PlayIdleList(eNISList list);
    void ResetIdleList(eNISList list);
    int GetIdleListState(eNISList list);
    int RequestScriptByHashID(unsigned int hashID, int mainCharAIIndex, int supportChar0AIIndex, int supportChar1AIIndex);

    /* 0x52C */ tSSXHiveScriptMasterTableHeader* mpMasterTableHeader;
    /* 0x530 */ tSSXHiveScriptMaster* mpMasterTable;
    /* 0x534 */ const char* mpMasterTableDebug;
    /* 0x538 */ int mFilterTableAsyncHandle;
    /* 0x53C */ tSSXHiveScriptFilterTableHeader* mpFilterTableHeader;
    /* 0x540 */ tSSXHiveScriptFilterCategory* mpCategoryFilterTable;
    /* 0x544 */ tSSXScriptSetupInfoLinked* mpSetupInfoHeap;
    /* 0x548 */ tSSXScriptSetupInfoLinked* mpSetupInfoUnused; // PSP 0x53C
    /* 0x54C */ tNISList* mpNISLists;
    /* 0x550 */ int mPlayingNISList; // eNISList
    /* 0x554 */ int mNumFramesNoSkip;
    /* 0x558 */ tResourceID* mpAnchorTableDB[50];
    /* 0x620 */ int mNumAsyncs;
    /* 0x624 */ tNISList* mpIdleLists;
    /* 0x628 */ tSSXScriptBankInfo mScriptDataBanks[10];
    /* 0x6C8 */ char Unknown6C8[0x8];
    /* 0x6D0 */ cScriptObjCameraManager mObjectCameraManager[2]; // one per view (4 in the PSP build)
    /* 0x910 */ cScriptObjGS mObjectGameState;
    /* 0x92C */ cScriptObjEvent mObjectEvent;
    /* 0xA28 */ cScriptAnimBankManager mAnimationBankManager; // PSP 0xF24
    /* 0xA38 */ cScriptSoundBankManager mSoundBankManager;
    /* 0xA48 */ int mCurrAttachingBankNum; // the bank slot being attached, else 10 (keSSXScriptDataBanks_Num); July 17 name ("mCurrAttachingBankNum >= 0 && mCurrAttachingBankNum < keSSXScriptDataBanks_Num", read at 0xA48 there)
};

// The master script table's file name and its debug names' file name (small data, unnamed).
extern const char* kpScriptMasterTableFilename;
extern const char* kpScriptMasterTableDebugFilename;
// The main script bank's file name (small data, unnamed).
extern const char* kScriptMainDataBankFilename;

// The world section of each race location (unnamed table in .rodata).
extern const eBESectionID kLocationToSectionConvTable[23];

// The AI index of the rider in each place of the last race (unnamed; cGameModeMan::iCharRank in the PSP build).

// The roleBits index of each actor role, or -1 for none (unnamed table in .rodata).
extern const int kRoleToFilterEnumMappingTable[22];

// One bit per character identity (unnamed table in .rodata).
extern const int kCharacterMappingTable[];

// The script engine (small data, PSP name).
extern cSSXScriptEngine* ScriptEngine;
// The hash that means no script (PSP name).
extern const unsigned int kNoScriptHashID;

struct tGameState;
class cScriptPlayerEntity;

// A camera block's own data (PSP layout). Size 0x8.
struct tTagCustomActiveCamera {
    /* 0x0 */ signed char transitionIn;
    /* 0x1 */ signed char transitionColour;
    /* 0x2 */ short transitionHoldFrames;
    /* 0x4 */ short transitionOutFrames;
    /* 0x6 */ signed char padding[2];
};

// A camera block that is active in the frame (PSP layout). Size 0x1C.
struct tActiveCamera {
    /* 0x00 */ tInSeqBlock data;
    /* 0x14 */ tTagCustomActiveCamera* pCustom;
    /* 0x18 */ tActiveCamera* pNext;
};

// One frame of a scripted camera manager (PSP layout). Size 0x8.
struct tSSXFrameCameraManager {
    /* 0x0 */ int numActiveCamera;
    /* 0x4 */ tActiveCamera* pActiveCameraList;
};

void GetSSXCameraManagerFrame(cScriptPlayerEntity* pPlayer, tSSXFrameCameraManager* pFrame);

// An object playing on a script track (PSP layout). Size 0x1C.
struct tInSeqObject {
    /* 0x00 */ int objectID;
    /* 0x04 */ int scriptStartFrame;
    /* 0x08 */ int scriptEndFrame;
    /* 0x0C */ int trackIndex;
    /* 0x10 */ float currObjectFrame;
    /* 0x14 */ float playRate;
    /* 0x18 */ unsigned int blendInFrames;
};

// A main animation's extra data (PSP layout). Size 0x4.
struct tTagCustomMainAnim {
    /* 0x0 */ signed char isFlipped;
    /* 0x1 */ signed char alignBody;
    /* 0x2 */ signed char applySGOffsets;
    /* 0x3 */ signed char padding;
};

// One main animation of an actor's frame (PSP layout). Size 0x24.
struct tMainAnim {
    /* 0x00 */ tInSeqObject data;
    /* 0x1C */ tTagCustomMainAnim* pCustom;
    /* 0x20 */ tMainAnim* pNext;
};

// A sound's extra data (PSP layout). Size 0x4.
struct tTagCustomSound {
    /* 0x0 */ signed char volume;
    /* 0x1 */ signed char padding[3];
};

// One sound of an actor's frame (PSP layout). Size 0x24.
struct tSound {
    /* 0x00 */ tInSeqObject data;
    /* 0x1C */ tTagCustomSound* pCustom;
    /* 0x20 */ tSound* pNext;
};

// A custom speech event's extra data (PSP layout). Size 0x4.
struct tTagCustomSpeechEvent {
    /* 0x0 */ signed char subject; // the subject rider's role
    /* 0x1 */ signed char padding[3];
};

// One speech event of an actor's frame (PSP layout). Size 0x8.
struct tSpeechEvent {
    /* 0x0 */ int eventID;
    /* 0x4 */ tTagCustomSpeechEvent* pCustom;
};

// An actor's frame data (PSP layout). Size 0x30.
struct tSSXFrameActor {
    /* 0x00 */ int numMainAnim;
    /* 0x04 */ tMainAnim* pMainAnimList;
    /* 0x08 */ int numSound;
    /* 0x0C */ tSound* pSoundList;
    /* 0x10 */ int numSpeechEvent;
    /* 0x14 */ tSpeechEvent* pSpeechEventArray;
    /* 0x18 */ float posX;
    /* 0x1C */ float posY;
    /* 0x20 */ float posZ;
    /* 0x24 */ float rotX;
    /* 0x28 */ float rotY;
    /* 0x2C */ float rotZ;
};

void GetSSXActorFrame(cScriptPlayerEntity* pPlayer, tSSXFrameActor* pFrame);

// A world script event's extra data (PSP layout). Size 0x4.
struct tTagCustomWorldScriptEvent {
    /* 0x0 */ unsigned int abortScript; // the hash of the script to run when the object's use ends
};

// One world script event of a frame (PSP layout). Size 0x8.
struct tWorldScriptEvent {
    /* 0x0 */ unsigned int eventID; // the hash of the script to run
    /* 0x4 */ tTagCustomWorldScriptEvent* pCustom;
};

// One music event of a frame (PSP layout). Size 0x8.
struct tMusicEvent {
    /* 0x0 */ int eventID; // 0xFF is none
    /* 0x4 */ void* pIgnore;
};

struct tEnviroState;

// The game event manager's frame data (PSP layout). Size 0x28.
struct tSSXFrameGameEvent {
    /* 0x00 */ int numWorldScriptEvent;
    /* 0x04 */ tWorldScriptEvent* pWorldScriptEventArray;
    /* 0x08 */ int numMusicEvent;
    /* 0x0C */ tMusicEvent* pMusicEventArray;
    /* 0x10 */ int numSpeechEvent;
    /* 0x14 */ tSpeechEvent* pSpeechEventArray;
    /* 0x18 */ int numSound;
    /* 0x1C */ tSound* pSoundList;
    /* 0x20 */ int numEnviroState;
    /* 0x24 */ tEnviroState* pEnviroStateList;
};

void GetSSXGameEventFrame(cScriptPlayerEntity* pPlayer, tSSXFrameGameEvent* pFrame);

// The game state manager's frame data (PSP debug info).
struct tSSXFrameGameStateManager {
    /* 0x0 */ int numGameState;
    /* 0x4 */ tGameState* pGameStateList;
};

// An actor's script header (PSP name). The PS2 layout differs from the PSP's: its character mask is 16-bit.
struct tSSXHeaderActor {
    /* 0x0 */ signed char role;
    /* 0x1 */ signed char anchorPos;
    /* 0x2 */ short character; // one bit per character identity (kCharacterMappingTable); 0 for anyone
    /* 0x4 */ signed char hidden; // PSP name: cRider::OnStartObjectUse sets mHiddenNIS from it
    /* 0x5 */ signed char scriptEndLocation; // PSP name: where cRider::GetNISEndPosition puts the rider
    /* 0x6 */ signed char hideIllegalBoltOn; // PSP name: cRider::OnStartObjectUse hides the illegal bolts
    /* 0x7 */ signed char isRidingBoard; // PSP name: cRider::OnStartObjectUse sets mNISShowBoardVisualFX
    /* 0x08 */ float basePosX;
    /* 0x0C */ float basePosY;
    /* 0x10 */ float basePosZ;
    /* 0x14 */ float baseRotZ;
    /* 0x18 */ float baseRotY;
    /* 0x1C */ float baseRotX;
};
// The actor script header at the start of the entity's header data.
const tSSXHeaderActor* GetSSXActorHeader(cScriptPlayerEntity* pPlayer);
// The actor header of one variation (cScriptPlayerEntity::GetHeader(int)).
tSSXHeaderActor* GetSSXActorHeader(cScriptPlayerEntity* entity, int variation);

void GetSSXGameStateManagerFrame(cScriptPlayerEntity* pPlayer, tSSXFrameGameStateManager* pFrame);


// Out-of-line copies in inline/ssxscriptengine_2847E8 (#pragma implementation).

inline void cBXScriptEngine::OnInSeqUpdate(cScriptPlayerMain* pPlayer, float currFrame, float frameDelta) {}

inline void cBXScriptEngine::OnInSeqPlayStopping(cScriptPlayerMain* pPlayer) {}

inline bool cBXScriptEngine::OnInSeqLoop(cScriptPlayerMain* pPlayer)
{
    return true;
}

inline void cBXScriptEngine::OnInSeqRemoteDisconnect() {}

inline void cBXScriptEngine::OnInSeqRemoteMessageSend(const char* pMessage, int messageSize) {}

inline bool cBXScriptEngine::IsInSeqReadyForRemotePlayCommands(int&)
{
    return true;
}

inline int cBXScriptEngine::GetScriptDatabaseSize()
{
    return mScriptDatabaseSize;
}

// The base class has no data to fetch.
inline bool cBXScriptEngine::OnDataUnavailable(int scriptDataIndex)
{
    return false;
}

inline void cBXScriptEngine::OnPendingDataCancelled(int scriptDataIndex) {}

inline void cBXScriptEngine::OnScriptDataReleased(int scriptDataIndex) {}

inline void cBXScriptEngine::OnStartScript(cScriptPlayerMain* pPlayer, int scriptIndex, void* pUserData) {}

inline void cBXScriptEngine::OnStopScript(cScriptPlayerMain* pPlayer, int scriptIndex, void* pUserData) {}

inline void cBXScriptEngine::OnReleaseRequest(int requestHandle, void* pUserData) {}


// Out-of-line copies in inline/ssxscriptengine_2849C8 (#pragma implementation).

inline bool cVidEngine::IsVideoEngineBusy()
{
    return mpPlayer != 0;
}

inline int cVidEngine::IsVideoEnginePlaying()
{
    return mIsPlaying;
}

inline int cSSXScriptEngine::GetActiveNIS()
{
    return mPlayingNISList;
}

inline bool cSSXScriptEngine::IsBankAvailable(int bankNum)
{
    return mScriptDataBanks[bankNum].asyncHandle == 0 && mScriptDataBanks[bankNum].dataBankHandle == 0;
}


// Template members; inline/ssxscriptengine_283C20 instantiates the copies.

template <int N, class T>
void cCircularBuffer<N, T>::Reset()
{
    mHeadIndex = 0;
    mTailIndex = 0;
    mIsFull = false;
}

template <int N, class T>
cCircularBuffer<N, T>::cCircularBuffer()
{
    Reset();
}

template <int N, class T>
bool cCircularBuffer<N, T>::IsFull()
{
    return mIsFull;
}

template <int N, class T>
int cCircularBuffer<N, T>::IncBufferIndex(int index)
{
    if (index == N - 1) {
        return 0;
    }
    return index + 1;
}

template <int N, class T>
bool cCircularBuffer<N, T>::AddToTail(T& entry)
{
    if (IsFull()) {
        return false;
    }
    mBuffer[mTailIndex] = entry;
    mTailIndex = IncBufferIndex(mTailIndex);
    if (mTailIndex == mHeadIndex) {
        mIsFull = true;
    }
    return true;
}

template <int N, class T>
int cCircularBuffer<N, T>::GetNumEntries()
{
    if (IsFull()) {
        return N;
    }
    int count = mTailIndex - mHeadIndex;
    if (count < 0) {
        count += N;
    }
    return count;
}


// Template members; inline/ssxscriptengine_283C20 instantiates the copies.

template <int N, class T>
bool cCircularBuffer<N, T>::IsEmpty()
{
    return mTailIndex == mHeadIndex && !mIsFull;
}

template <int N, class T>
bool cCircularBuffer<N, T>::RemoveFromHead(T* entry)
{
    if (IsEmpty()) {
        return false;
    }
    mIsFull = false;
    if (entry) {
        *entry = mBuffer[mHeadIndex];
    }
    mHeadIndex = IncBufferIndex(mHeadIndex);
    return true;
}


// Template members; inline/ssxscriptengine_283C20 instantiates the copies.

template <int N, class T>
T& cCircularBuffer<N, T>::operator[](int index)
{
    return mBuffer[(mHeadIndex + index) % N];
}

#endif /* SCRIPTER_SSXSCRIPTENGINE_H */
