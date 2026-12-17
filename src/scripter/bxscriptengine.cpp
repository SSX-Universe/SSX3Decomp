#include "common.h"
#include "bx/memman.h"
#include "inseq/inseq.h"
#include "inseq/scriptplayermain.h"
#include "scripter/ssxscriptengine.h"
#include "scripter/scriptentity.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A34F0[] = "InSeq";
#endif

INCLUDE_ASM("scripter/bxscriptengine", __15cBXScriptEngine);
#ifdef SKIP_ASM
cBXScriptEngine::cBXScriptEngine()
{
    mpScriptEngine = this;
    mpScriptDatabase = 0;
    mScriptDatabaseSize = 0;
    ResetInstVars();
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", _$_15cBXScriptEngine);
#ifdef SKIP_ASM
cBXScriptEngine::~cBXScriptEngine()
{
    PurgeBXEngine();
    mpScriptEngine = 0;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", SetupBXEngine__15cBXScriptEngineiii);
#ifdef SKIP_ASM
// Creates the sequencer (with its script heap) and the script database.
void cBXScriptEngine::SetupBXEngine(int scriptDatabaseSize, int maxUniqueAnimPlayers, int heapSize)
{
    mpInSeqHeap = new ("InSeqHeap", 0, 0) char[heapSize];
    mpInSeq = new ("InSeq", 0, 0) cInSeq(mpInSeqHeap, heapSize, maxUniqueAnimPlayers, this);
    mScriptDatabaseSize = scriptDatabaseSize;
    mpScriptDatabase = new ("BXScriptDatabase", 0, 0) tBXScriptState[scriptDatabaseSize];
    for (int i = 0; i < mScriptDatabaseSize; i++) {
        mpScriptDatabase[i].pScriptData = 0;
        mpScriptDatabase[i].numLocks = 0;
    }
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", PurgeBXEngine__15cBXScriptEngine);
#ifdef SKIP_ASM
// Stops and releases everything and frees the script database and the InSeq player.
void cBXScriptEngine::PurgeBXEngine()
{
    if (mpScriptDatabase) {
        StopScriptAll();
        ReleaseRequestAll();
        RemoveObjectAll();
        delete[] mpScriptDatabase;
        mpScriptDatabase = 0;
        mScriptDatabaseSize = 0;
        delete mpInSeq;
        mpInSeq = 0;
        delete[] mpInSeqHeap;
        mpInSeqHeap = 0;
        ResetInstVars();
    }
}
#endif

INCLUDE_RODATA("scripter/bxscriptengine", D_00481F48);

INCLUDE_RODATA("scripter/bxscriptengine", D_00481F58);

INCLUDE_ASM("scripter/bxscriptengine", Update__15cBXScriptEngine);
#ifdef SKIP_ASM
// Advances the sequencer and the requests still waiting for their script data.
void cBXScriptEngine::Update()
{
    mpInSeq->UpdateFrame();
    for (int i = 0; i < 16; i++) {
        tScriptRequestInfo* request = &mScriptRequests[i];
        switch (request->requestType) {
        case keScriptRequestType_Unused:
            break;
        case keScriptRequestType_Animation:
            switch (request->state) {
            case keScriptRequestState_DataPending:
                UpdatePendingRequestState(request);
                break;
            case keScriptRequestState_Ready:
            case keScriptRequestState_Playing:
            case keScriptRequestState_Paused:
                // The PSP build asserts that no load is pending here. The assert compiles to nothing in retail,
                // but retail only keeps its jump table with the test in the source.
                if (request->loadPending != 0) {
                }
                break;
            // The PSP build rejects these two, like every other state.
            case keScriptRequestState_Invalid:
            case keScriptRequestState_PlayPending:
                break;
            default:
                break;
            }
            break;
        default:
            break;
        }
    }
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", AttachScript__15cBXScriptEnginePvi);
#ifdef SKIP_ASM
// Attaches script data to an empty slot of the script database. Returns false if the slot is in use.
bool cBXScriptEngine::AttachScript(void* pScriptData, int scriptIndex)
{
    if (mpScriptDatabase[scriptIndex].pScriptData != 0) {
        return false;
    }
    mpScriptDatabase[scriptIndex].pScriptData = (const char*)pScriptData;
    return true;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", DetachScript__15cBXScriptEnginei);
#ifdef SKIP_ASM
// Takes the script data out of a slot; returns it, or 0 if the slot was empty.
void* cBXScriptEngine::DetachScript(int scriptIndex)
{
    const char* data = mpScriptDatabase[scriptIndex].pScriptData;
    if (data == 0) {
        return 0;
    }
    mpScriptDatabase[scriptIndex].pScriptData = 0;
    return (void*)data;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", RequestAnimationScript__15cBXScriptEngineiPv);
#ifdef SKIP_ASM
// Creates an animation request for a script slot. If the script data isn't attached yet, the request waits for
// it. Returns the request handle, or -1 if the data can't be loaded.
int cBXScriptEngine::RequestAnimationScript(int scriptIndex, void* pUserData)
{
    tBXScriptState* pCurrDataState = &mpScriptDatabase[scriptIndex];
    tScriptRequestInfo* pNewRequest = CreateNewRequest(keScriptRequestType_Animation);
    if (pCurrDataState->pScriptData == 0) {
        pNewRequest->state = keScriptRequestState_DataPending;
        pNewRequest->loadPending = 1;
        pNewRequest->loadingScriptIndex = scriptIndex;
        if (!OnDataUnavailable(scriptIndex)) {
            pNewRequest->state = keScriptRequestState_Reset;
            ResetRequest(pNewRequest);
            return -1;
        }
    } else {
        pNewRequest->state = keScriptRequestState_Ready;
        pNewRequest->data.animFields.animScriptIndex = scriptIndex;
        pNewRequest->pPlayer = mpInSeq->GetPlayer(mpInSeq->ReadyPlayer(pCurrDataState->pScriptData));
        pNewRequest->pPlayer->SetUserData(pNewRequest);
        pCurrDataState->numLocks++;
    }
    pNewRequest->pUserData = pUserData;
    return pNewRequest->requestHandle;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", PlayScript__15cBXScriptEngineibT2);
#ifdef SKIP_ASM
// Starts a request that is ready. Returns the request's state, or keScriptRequestState_Invalid if there is no
// such request.
int cBXScriptEngine::PlayScript(int requestHandle, bool autoRecycle, bool loop)
{
    tScriptRequestInfo* pRequest = GetRequest(requestHandle);
    if (pRequest == 0) {
        return keScriptRequestState_Invalid;
    }
    if (pRequest->state != keScriptRequestState_Ready) {
        return pRequest->state;
    }
    pRequest->purgeAfterPlay = autoRecycle;
    if (pRequest->requestType == keScriptRequestType_Animation) {
        pRequest->state = keScriptRequestState_PlayPending;
        mpInSeq->Play(pRequest->pPlayer->GetID(), loop);
    }
    return pRequest->state;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", StopScript__15cBXScriptEnginei);
#ifdef SKIP_ASM
// Stops a playing script request through the in-game sequencer.
void cBXScriptEngine::StopScript(int requestHandle)
{
    tScriptRequestInfo* pRequest = GetRequest(requestHandle);
    cScriptPlayerMain* pCurrPlayer = pRequest->pPlayer;
    if (pCurrPlayer != 0 && pCurrPlayer->IsPlaying() && pRequest->requestType == keScriptRequestType_Animation) {
        mpInSeq->Stop(pCurrPlayer->GetID());
    }
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", StopScriptAll__15cBXScriptEngine);
#ifdef SKIP_ASM
void cBXScriptEngine::StopScriptAll()
{
    for (int i = 0; i < 16; i++) {
        tScriptRequestInfo* request = &mScriptRequests[i];
        if (request->pPlayer != 0) {
            StopScript(request->requestHandle);
        }
    }
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", ReleaseRequestAll__15cBXScriptEngine);
#ifdef SKIP_ASM
void cBXScriptEngine::ReleaseRequestAll()
{
    for (int i = 0; i < 16; i++) {
        tScriptRequestInfo* request = &mScriptRequests[i];
        if (request->requestType != keScriptRequestType_Unused) {
            ReleaseRequest(request->requestHandle);
        }
    }
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", ForcePlayUpdate__15cBXScriptEnginei);
#ifdef SKIP_ASM
// Steps a playing (or paused) request's player one frame; false if there is nothing to update.
bool cBXScriptEngine::ForcePlayUpdate(int requestHandle)
{
    tScriptRequestInfo* pRequest = GetRequest(requestHandle);
    if (pRequest == 0) {
        return false;
    }
    if (pRequest->state == 3 || pRequest->state == 4) {
        pRequest->pPlayer->UpdateFrame();
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", SetScriptPlayRate__15cBXScriptEngineif);
#ifdef SKIP_ASM
// Sets a request's play speed; a request still waiting for its data keeps it until the player is ready.
bool cBXScriptEngine::SetScriptPlayRate(int requestHandle, float rate)
{
    if (rate < 0.01f) {
        return false;
    }
    tScriptRequestInfo* request = GetRequest(requestHandle);
    if (request == 0) {
        return false;
    }
    if (request->state == keScriptRequestState_DataPending) {
        request->playSpeedRequest = rate;
        return true;
    }
    request->pPlayer->SetPlaySpeed(rate);
    return true;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", SetRequestUserData__15cBXScriptEngineP17cScriptPlayerMainPv);
#ifdef SKIP_ASM
void* cBXScriptEngine::SetRequestUserData(cScriptPlayerMain* pPlayer, void* pUserData)
{
    tScriptRequestInfo* request = static_cast<tScriptRequestInfo*>(pPlayer->GetUserData());
    void* old = request->pUserData;
    request->pUserData = pUserData;
    return old;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", SetRequestUserData__15cBXScriptEngineiPv);
#ifdef SKIP_ASM
void* cBXScriptEngine::SetRequestUserData(int requestHandle, void* pUserData)
{
    tScriptRequestInfo* request = GetRequest(requestHandle);
    void* old = request->pUserData;
    request->pUserData = pUserData;
    return old;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", ReleaseRequest__15cBXScriptEnginei);
#ifdef SKIP_ASM
// Stops a request and gives its script player and database slot back.
int cBXScriptEngine::ReleaseRequest(int requestHandle)
{
    tScriptRequestInfo* pRequest = GetRequest(requestHandle);
    if (pRequest != 0 && pRequest->requestType != keScriptRequestType_Unused) {
        pRequest->purgeAfterPlay = 0;
        switch (pRequest->state) {
        case keScriptRequestState_Invalid:
            break;
        case keScriptRequestState_DataPending: {
            tBXScriptState* pScriptState = &mpScriptDatabase[pRequest->loadingScriptIndex];
            if (pScriptState->pScriptData == 0) {
                OnPendingDataCancelled(pRequest->loadingScriptIndex);
            }
            break;
        }
        case keScriptRequestState_PlayPending:
        case keScriptRequestState_Playing:
        case keScriptRequestState_Paused:
            StopScript(requestHandle);
            break;
        case keScriptRequestState_Released:
            break;
        }
        OnReleaseRequest(requestHandle, pRequest->pUserData);
        if (pRequest->pPlayer != 0) {
            pRequest->pPlayer->SetUserData(0);
            mpInSeq->RecyclePlayer(pRequest->pPlayer->GetID());
        }
        if (pRequest->data.animFields.animScriptIndex >= 0) {
            tBXScriptState* pScriptState = &mpScriptDatabase[pRequest->data.animFields.animScriptIndex];
            if (--pScriptState->numLocks == 0) {
                OnScriptDataReleased(pRequest->data.animFields.animScriptIndex);
            }
        }
        pRequest->state = keScriptRequestState_Reset;
        ResetRequest(pRequest);
        return keScriptRequestState_Released;
    }
    return keScriptRequestState_Released;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", PauseAll__15cBXScriptEngine);
#ifdef SKIP_ASM
void cBXScriptEngine::PauseAll()
{
    mpInSeq->PauseAll();
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", ResumeAll__15cBXScriptEngine);
#ifdef SKIP_ASM
void cBXScriptEngine::ResumeAll()
{
    mpInSeq->ResumeAll();
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", PauseScript__15cBXScriptEnginei);
#ifdef SKIP_ASM
void cBXScriptEngine::PauseScript(int requestHandle)
{
    tScriptRequestInfo* pRequest = &mScriptRequests[requestHandle];
    pRequest->pPlayer->Pause();
    if (pRequest->pPlayer->IsPaused()) {
        pRequest->state = 5;
    }
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", ResumeScript__15cBXScriptEnginei);
#ifdef SKIP_ASM
void cBXScriptEngine::ResumeScript(int requestHandle)
{
    tScriptRequestInfo* pRequest = &mScriptRequests[requestHandle];
    pRequest->pPlayer->Resume();
    if (pRequest->state == keScriptRequestState_Paused && !pRequest->pPlayer->IsPaused()) {
        if (pRequest->pPlayer->IsFrameDataAvailable()) {
            pRequest->state = keScriptRequestState_Playing;
        } else {
            pRequest->state = keScriptRequestState_PlayPending;
        }
    }
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", GetScriptEngine__15cBXScriptEngine);
#ifdef SKIP_ASM
cBXScriptEngine* cBXScriptEngine::GetScriptEngine()
{
    return mpScriptEngine;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", GetRequestState__15cBXScriptEnginei);
#ifdef SKIP_ASM
int cBXScriptEngine::GetRequestState(int requestHandle)
{
    tScriptRequestInfo* pRequest = GetRequest(requestHandle);
    if (pRequest == 0) {
        return 0;
    }
    if (pRequest->state == 1) {
        UpdatePendingRequestState(pRequest);
    }
    return pRequest->state;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", GetRequestScriptIndex__15cBXScriptEnginei);
#ifdef SKIP_ASM
// While loading, the index being loaded; otherwise the animation script's.
int cBXScriptEngine::GetRequestScriptIndex(int requestHandle)
{
    tScriptRequestInfo* pRequest = GetRequest(requestHandle);
    if (pRequest == 0) {
        return -1;
    }
    if (pRequest->state == 1) {
        return pRequest->loadingScriptIndex;
    }
    return pRequest->data.animFields.animScriptIndex;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", IsRequestPlaybackEnding__15cBXScriptEnginei);
#ifdef SKIP_ASM
bool cBXScriptEngine::IsRequestPlaybackEnding(int requestHandle)
{
    tScriptRequestInfo* pRequest = GetRequest(requestHandle);
    if (pRequest != 0) {
        if (pRequest->state == keScriptRequestState_DataPending) {
            UpdatePendingRequestState(pRequest);
        }
        if (pRequest->state == keScriptRequestState_Playing || pRequest->state == keScriptRequestState_Paused) {
            return pRequest->pPlayer->IsStopping();
        }
        return false;
    }
    return false;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", ResetInstVars__15cBXScriptEngine);
#ifdef SKIP_ASM
void cBXScriptEngine::ResetInstVars()
{
    mpInSeq = 0;
    mpInSeqHeap = 0;
    for (int i = 0; i < 16; i++) {
        mScriptRequests[i].requestHandle = i;
        mScriptRequests[i].requestType = keScriptRequestType_Unused;
        mScriptRequests[i].pPlayer = 0;
        mScriptRequests[i].state = keScriptRequestState_Invalid;
        mScriptRequests[i].purgeAfterPlay = 0;
        mScriptRequests[i].loadPending = 0;
        mScriptRequests[i].playSpeedRequest = 0.0f;
        mScriptRequests[i].loadingScriptIndex = -1;
    }
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", UpdatePendingRequestState__15cBXScriptEngineP18tScriptRequestInfo);
#ifdef SKIP_ASM
// Once a waiting request's script data is there, readies a player for it and locks the script.
void cBXScriptEngine::UpdatePendingRequestState(tScriptRequestInfo* pRequest)
{
    tBXScriptState* script = &mpScriptDatabase[pRequest->loadingScriptIndex];
    if (script->pScriptData != 0) {
        pRequest->data.animFields.animScriptIndex = pRequest->loadingScriptIndex;
        pRequest->loadPending = 0;
        pRequest->loadingScriptIndex = -1;
        pRequest->state = keScriptRequestState_Ready;
        pRequest->pPlayer = mpInSeq->GetPlayer(mpInSeq->ReadyPlayer(script->pScriptData));
        pRequest->pPlayer->SetUserData(pRequest);
        if (pRequest->playSpeedRequest > 0.0f) {
            pRequest->pPlayer->SetPlaySpeed(pRequest->playSpeedRequest);
            pRequest->playSpeedRequest = 0.0f;
        }
        script->numLocks++;
    }
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", OnInSeqPlay__15cBXScriptEngineP17cScriptPlayerMain);
#ifdef SKIP_ASM
void cBXScriptEngine::OnInSeqPlay(cScriptPlayerMain* pPlayer)
{
    tScriptRequestInfo* request = static_cast<tScriptRequestInfo*>(pPlayer->GetUserData());
    OnStartScript(pPlayer, request->data.animFields.animScriptIndex, request->pUserData);
    request->state = keScriptRequestState_Playing;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", OnInSeqStop__15cBXScriptEngineP17cScriptPlayerMain);
#ifdef SKIP_ASM
void cBXScriptEngine::OnInSeqStop(cScriptPlayerMain* pPlayer)
{
    tScriptRequestInfo* request = static_cast<tScriptRequestInfo*>(pPlayer->GetUserData());
    OnStopScript(pPlayer, request->data.animFields.animScriptIndex, request->pUserData);
    request->state = keScriptRequestState_Ready;
    if (request->purgeAfterPlay) {
        ReleaseRequest(request->requestHandle);
    }
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", OnInSeqRequestEntityCommInterface__15cBXScriptEngineP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
// The first of the player's free entities that matches the scripted entity.
cInSeqCommEntity* cBXScriptEngine::OnInSeqRequestEntityCommInterface(cScriptPlayerEntity* pEntity, int type)
{
    cScriptEntity* entities[30];
    int numEntities = GetAvailableEntities(pEntity->GetOwner()->GetID(), entities, 30);
    cScriptEntity* found = 0;
    for (int i = 0; i < numEntities; i++) {
        cScriptEntity* entity = entities[i];
        if (entity->IsMatchingEntity(pEntity, type)) {
            found = entity;
            break;
        }
    }
    return found;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", OnInSeqRemoteScriptPlayerReady__15cBXScriptEngineP17cScriptPlayerMain);
#ifdef SKIP_ASM
// A player created by a remote machine gets an animation request that is ready to play.
void cBXScriptEngine::OnInSeqRemoteScriptPlayerReady(cScriptPlayerMain* pPlayer)
{
    tScriptRequestInfo* pNewRequest = CreateNewRequest(keScriptRequestType_Animation);
    pNewRequest->pPlayer = pPlayer;
    pNewRequest->state = keScriptRequestState_Ready;
    pNewRequest->data.animFields.animScriptIndex = -1;
    pPlayer->SetUserData(pNewRequest);
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", OnInSeqRemoteScriptPlayerDiscard__15cBXScriptEngineP17cScriptPlayerMain);
#ifdef SKIP_ASM
void cBXScriptEngine::OnInSeqRemoteScriptPlayerDiscard(cScriptPlayerMain* pPlayer)
{
    tScriptRequestInfo* request = (tScriptRequestInfo*)pPlayer->mpUserData;
    request->state = 7; // keScriptRequestState_Reset
    ResetRequest(request);
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", GetRequestUserData__15cBXScriptEngineP17cScriptPlayerMain);
#ifdef SKIP_ASM
void* cBXScriptEngine::GetRequestUserData(cScriptPlayerMain* pPlayer)
{
    tScriptRequestInfo* request = static_cast<tScriptRequestInfo*>(pPlayer->mpUserData);
    return request->pUserData;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", GetRequestUserData__15cBXScriptEnginei);
#ifdef SKIP_ASM
void* cBXScriptEngine::GetRequestUserData(int requestHandle)
{
    return GetRequest(requestHandle)->pUserData;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", GetRequestHandleFromPlayer__15cBXScriptEngineP17cScriptPlayerMain);
#ifdef SKIP_ASM
int cBXScriptEngine::GetRequestHandleFromPlayer(cScriptPlayerMain* pPlayer)
{
    tScriptRequestInfo* pRequest = (tScriptRequestInfo*)pPlayer->mpUserData;
    return pRequest->requestHandle;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", GetRequestPlayerByReqHandle__15cBXScriptEnginei);
#ifdef SKIP_ASM
cScriptPlayerMain* cBXScriptEngine::GetRequestPlayerByReqHandle(int requestHandle)
{
    tScriptRequestInfo* pRequest = GetRequest(requestHandle);
    if (pRequest == 0) {
        return 0;
    }
    return pRequest->pPlayer;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", GetRequestPlayerByPlayerID__15cBXScriptEnginei);
#ifdef SKIP_ASM
cScriptPlayerMain* cBXScriptEngine::GetRequestPlayerByPlayerID(int playerID)
{
    return mpInSeq->GetPlayer(playerID);
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", CreateNewRequest__15cBXScriptEngine18eScriptRequestType);
#ifdef SKIP_ASM
// Claims the first unused request, or returns 0 when all are in use.
tScriptRequestInfo* cBXScriptEngine::CreateNewRequest(eScriptRequestType requestType)
{
    for (int i = 0; i < 16; i++) {
        if (mScriptRequests[i].requestType == keScriptRequestType_Unused) {
            mScriptRequests[i].requestType = requestType;
            switch (requestType) {
            case keScriptRequestType_Animation:
                mScriptRequests[i].data.animFields.animScriptIndex = -1;
                break;
            }
            return &mScriptRequests[i];
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", ResetRequest__15cBXScriptEngineP18tScriptRequestInfo);
#ifdef SKIP_ASM
void cBXScriptEngine::ResetRequest(tScriptRequestInfo* pRequest)
{
    pRequest->pPlayer = 0;
    pRequest->state = keScriptRequestState_Invalid;
    pRequest->requestType = keScriptRequestType_Unused;
    pRequest->purgeAfterPlay = 0;
    pRequest->loadPending = 0;
    pRequest->playSpeedRequest = 0.0f;
    pRequest->loadingScriptIndex = -1;
    pRequest->pUserData = 0;
}
#endif

INCLUDE_ASM("scripter/bxscriptengine", GetRequest__15cBXScriptEnginei);
#ifdef SKIP_ASM
// The request for a handle, or 0 if that slot is unused.
tScriptRequestInfo* cBXScriptEngine::GetRequest(int requestHandle)
{
    tScriptRequestInfo* pRequest = &mScriptRequests[requestHandle];
    if (pRequest->requestType == keScriptRequestType_Unused) {
        return 0;
    }
    return pRequest;
}
#endif

INCLUDE_RODATA("scripter/bxscriptengine", D_00481FB0);

INCLUDE_RODATA("scripter/bxscriptengine", D_00481FC8);

INCLUDE_RODATA("scripter/bxscriptengine", _vt$15cScriptObjRider);

INCLUDE_RODATA("scripter/bxscriptengine", _vt$15cScriptObjRider$13cScriptObject);

