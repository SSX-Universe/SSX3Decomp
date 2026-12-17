#include "common.h"
#include "eamath.h"
#include "inseq/inseq.h"
#include "scripter/scriptentity.h"
#include "inseq/scriptplayermain.h"
#include "inseq/scriptplayerchannelblock.h"
#include "inseq/scriptplayerchannelobject.h"
#include "inseq/scriptplayerchannelevent.h"
#include "scripter/ssxscriptengine.h"

// The bytes kept in front of each block for its heap pointer (unnamed; see docs/unnamed_symbols.md).
int kScriptMemHeaderSize = 4;

INCLUDE_ASM("inseq/inseq", __11cScriptHeapPci);
#ifdef SKIP_ASM
cScriptHeap::cScriptHeap(char* pHeap, int heapSize)
{
    mpHeap = pHeap;
    mHeapSize = heapSize;
    mpTopFreeBlock = (tFreeBlock*)mpHeap;
    mpTopFreeBlock->pNext = 0;
    mpTopFreeBlock->size = heapSize - 8;
}
#endif

INCLUDE_ASM("inseq/inseq", AllocMem__11cScriptHeapUi);
#ifdef SKIP_ASM
// First fit: takes the first free block that is large enough, splitting off the rest when it is big enough.
char* cScriptHeap::AllocMem(unsigned int size)
{
    size = (size + 3) & ~3u;
    unsigned int splitSize = size + 0x10;
    tFreeBlock* prev = 0;
    tFreeBlock* block = mpTopFreeBlock;
    tFreeBlock* found = 0;
    if (block != 0) {
        do {
            if (block->size >= size) {
            if (block->size > splitSize) {
                tFreeBlock* rest = reinterpret_cast<tFreeBlock*>(&block->blockStart + size);
                rest->size = block->size - size - 8;
                rest->pNext = block->pNext;
                block->pNext = rest;
                block->size = size;
            }
            found = block;
            if (prev == 0) {
                mpTopFreeBlock = found->pNext;
            } else {
                prev->pNext = found->pNext;
            }
            block->pNext = 0;
            break;
            }
            prev = block;
            block = block->pNext;
        } while (block != 0);
    }
    return &found->blockStart;
}
#endif

INCLUDE_ASM("inseq/inseq", FreeMem__11cScriptHeapPc);
#ifdef SKIP_ASM
// Puts a block back in the address-ordered free list, joining it with the free blocks next to it.
void cScriptHeap::FreeMem(char* pMem)
{
    if (pMem == 0) {
        return;
    }
    tFreeBlock* freed = reinterpret_cast<tFreeBlock*>(pMem - 8);
    if (mpTopFreeBlock == 0) {
        mpTopFreeBlock = freed;
        return;
    }
    tFreeBlock* prev = 0;
    tFreeBlock* block = mpTopFreeBlock;
    while (block != 0) {
        if (freed < block) {
            if (&freed->blockStart + freed->size == reinterpret_cast<char*>(block)) {
                freed->pNext = block->pNext;
                freed->size += block->size + 8;
                if (prev == 0) {
                    mpTopFreeBlock = freed;
                } else {
                    prev->pNext = freed;
                }
            } else {
                if (prev == 0) {
                    freed->pNext = mpTopFreeBlock;
                    mpTopFreeBlock = freed;
                } else {
                    freed->pNext = prev->pNext;
                    prev->pNext = freed;
                }
            }
            return;
        }
        if (&block->blockStart + block->size == reinterpret_cast<char*>(freed)) {
            block->size += freed->size + 8;
            freed = block;
            block = freed->pNext;
            freed->pNext = 0;
            if (prev == 0) {
                mpTopFreeBlock = block;
            } else {
                prev->pNext = block;
            }
        } else {
            prev = block;
            block = block->pNext;
        }
    }
    if (prev == 0) {
        freed->pNext = mpTopFreeBlock;
        mpTopFreeBlock = freed;
    } else {
        freed->pNext = prev->pNext;
        prev->pNext = freed;
    }
}
#endif

INCLUDE_ASM("inseq/inseq", __nw__FUiR11cScriptHeap);
#ifdef SKIP_ASM
void* operator new(unsigned int size, cScriptHeap& heap)
{
    char* memory = heap.AllocMem(size + kScriptMemHeaderSize);
    *reinterpret_cast<cScriptHeap**>(memory) = &heap;
    return memory + kScriptMemHeaderSize;
}
#endif

INCLUDE_ASM("inseq/inseq", __vn__FUiR11cScriptHeap);
#ifdef SKIP_ASM
void* operator new[](unsigned int size, cScriptHeap& heap)
{
    return operator new(size, heap);
}
#endif

INCLUDE_ASM("inseq/inseq", __dl__12cScriptMemOpPv);
#ifdef SKIP_ASM
void cScriptMemOp::operator delete(void* memory)
{
    char* block = static_cast<char*>(memory) - kScriptMemHeaderSize;
    (*reinterpret_cast<cScriptHeap**>(block))->FreeMem(block);
}
#endif

INCLUDE_ASM("inseq/inseq", __vd__12cScriptMemOpPv);
#ifdef SKIP_ASM
void cScriptMemOp::operator delete[](void* memory)
{
    operator delete(memory);
}
#endif

INCLUDE_ASM("inseq/inseq", func_00272530__FPv);
#ifdef SKIP_ASM
void func_00272530(void* memory)
{
    cScriptMemOp::operator delete(memory);
}
#endif

INCLUDE_ASM("inseq/inseq", func_00272550__FPv);
#ifdef SKIP_ASM
void func_00272550(void* memory)
{
    cScriptMemOp::operator delete(memory);
}
#endif

INCLUDE_ASM("inseq/inseq", GetCubicSplineValue__FfPf);
#ifdef SKIP_ASM
// Evaluates the cubic coeffs[0]*t^3 + coeffs[1]*t^2 + coeffs[2]*t + coeffs[3].
float GetCubicSplineValue(float paramValue, float* pCoefficientArray)
{
    float splineValue;
    if (paramValue != 0.0f) {
        splineValue = pCoefficientArray[0];
        splineValue = splineValue * paramValue + pCoefficientArray[1];
        splineValue = splineValue * paramValue + pCoefficientArray[2];
        splineValue = splineValue * paramValue + pCoefficientArray[3];
    } else {
        splineValue = pCoefficientArray[3];
    }
    return splineValue;
}
#endif

INCLUDE_ASM("inseq/inseq", __26cScriptPlayerChannelSpline);
#ifdef SKIP_ASM
cScriptPlayerChannelSpline::cScriptPlayerChannelSpline()
{
    mpData = 0;
    mpOwner = 0;
    mpHeader = 0;
    mpCurrKey = 0;
    mCurrKeyIndex = 0;
    mCurrKeyValue = 0.0f;
    mpCurrKeyCustom = 0;
    mpNextKey = 0;
}
#endif

INCLUDE_ASM("inseq/inseq", Play__26cScriptPlayerChannelSplinePCcP19cScriptPlayerEntityRi);
#ifdef SKIP_ASM
// Starts at the first key; returns whether there is a second one.
bool cScriptPlayerChannelSpline::Play(const char* pScriptData, cScriptPlayerEntity* pOwner, int& events)
{
    mpData = pScriptData;
    mpOwner = pOwner;
    mpHeader = reinterpret_cast<tInSeqSplineChannelHeader*>(const_cast<char*>(mpData));
    mpCurrKey = reinterpret_cast<tInSeqSplineChannelKey*>(&mpHeader->keyStart);
    mCurrKeyIndex = 0;
    if (mpHeader->numKeys > 1) {
        mpNextKey = reinterpret_cast<tInSeqSplineChannelKey*>(reinterpret_cast<char*>(mpCurrKey)
                                                              + mpCurrKey->keySize);
    } else {
        mpNextKey = 0;
    }
    mCurrKeyValue = GetCubicSplineValue(0.0f, mpCurrKey->splineCoef);
    if (mpCurrKey->keySize > 0x14) {
        mpCurrKeyCustom = &mpCurrKey->customDataStart;
    } else {
        mpCurrKeyCustom = 0;
    }
    return mpNextKey != 0;
}
#endif

INCLUDE_ASM("inseq/inseq", Stop__26cScriptPlayerChannelSpline);
#ifdef SKIP_ASM
void cScriptPlayerChannelSpline::Stop()
{
    mpData = 0;
    mpOwner = 0;
    mpHeader = 0;
    mpCurrKey = 0;
    mCurrKeyIndex = 0;
    mCurrKeyValue = 0.0f;
    mpCurrKeyCustom = 0;
    mpNextKey = 0;
}
#endif

INCLUDE_ASM("inseq/inseq", Update__26cScriptPlayerChannelSplineffRi);
#ifdef SKIP_ASM
// Moves on to the next key once its frame is reached, then samples the current spline segment.
bool cScriptPlayerChannelSpline::Update(float currFrameNum, float frameDelta, int& events)
{
    if (mpNextKey == 0) {
        return false;
    }
    if (mpNextKey->frameNum <= currFrameNum) {
        mpCurrKey = mpNextKey;
        mCurrKeyIndex++;
        mpCurrKeyCustom = 0;
        if (mpCurrKey->keySize > 0x14) {
            mpCurrKeyCustom = &mpCurrKey->customDataStart;
        }
        if (mCurrKeyIndex == mpHeader->numKeys - 1) {
            mpNextKey = 0;
            mCurrKeyValue = GetCubicSplineValue(0.0f, mpCurrKey->splineCoef);
            return false;
        }
        mpNextKey = reinterpret_cast<tInSeqSplineChannelKey*>(reinterpret_cast<char*>(mpCurrKey)
                                                              + mpCurrKey->keySize);
    }
    mCurrKeyValue = GetCubicSplineValue(currFrameNum - mpCurrKey->frameNum, mpCurrKey->splineCoef);
    return true;
}
#endif

INCLUDE_ASM("inseq/inseq", __6cInSeqPcUiiP10cInSeqComm);
#ifdef SKIP_ASM
cInSeq::cInSeq(char* pHeap, unsigned int heapSize, int maxScripts, cInSeqComm* pCommInterface) : mHeap(pHeap, heapSize)
{
    mpCommInterface = pCommInterface;
    mMaxScripts = maxScripts;
    mpScriptHeap = 0;
    mpScriptUnused = 0;

    mpScriptHeap = new (mHeap) tScriptMainNode[mMaxScripts];

    for (unsigned int i = 0; i < mMaxScripts; i++) {
        mpScriptHeap[i].index = i;
        mpScriptHeap[i].pNext = &mpScriptHeap[i + 1];
        mpScriptHeap[i].pPrev = &mpScriptHeap[i - 1];
    }
    mpScriptHeap[0].pPrev = 0;
    mpScriptHeap[mMaxScripts - 1].pNext = 0;

    mpScriptUsed = 0;
    mpScriptUnused = mpScriptHeap;
}
#endif

INCLUDE_ASM("inseq/inseq", _$_6cInSeq);
#ifdef SKIP_ASM
cInSeq::~cInSeq()
{
}
#endif

INCLUDE_ASM("inseq/inseq", UpdateFrame__6cInSeq);
#ifdef SKIP_ASM
void cInSeq::UpdateFrame()
{
    for (tScriptMainNode* node = mpScriptUsed; node != 0; node = node->pNext) {
        node->script.UpdateFrame();
    }
}
#endif

INCLUDE_ASM("inseq/inseq", ReadyPlayer__6cInSeqPCc);
#ifdef SKIP_ASM
// Moves a free script slot to the used list and loads the script into it; returns the slot's ID.
int cInSeq::ReadyPlayer(const char* pScriptData)
{
    tScriptMainNode* node = mpScriptUnused;
    mpScriptUnused = node->pNext;
    node->pNext = 0;
    if (mpScriptUnused != 0) {
        mpScriptUnused->pPrev = 0;
    }

    node->script.Init(pScriptData, this, node->index);

    node->pNext = mpScriptUsed;
    if (mpScriptUsed != 0) {
        mpScriptUsed->pPrev = node;
    }
    mpScriptUsed = node;
    return node->index;
}
#endif

INCLUDE_ASM("inseq/inseq", RecyclePlayer__6cInSeqi);
#ifdef SKIP_ASM
// Stops a script slot and moves it from the used list back to the free list.
void cInSeq::RecyclePlayer(int playerID)
{
    Stop(playerID);
    tScriptMainNode* node = &mpScriptHeap[playerID];
    node->script.DeInit();

    if (node->pPrev == 0) {
        mpScriptUsed = node->pNext;
        node->pNext = 0;
        if (mpScriptUsed != 0) {
            mpScriptUsed->pPrev = 0;
        }
    } else {
        node->pPrev->pNext = node->pNext;
        if (node->pNext != 0) {
            node->pNext->pPrev = node->pPrev;
        }
        node->pNext = 0;
        node->pPrev = 0;
    }

    node->pNext = mpScriptUnused;
    if (mpScriptUnused != 0) {
        mpScriptUnused->pPrev = node;
    }
    mpScriptUnused = node;
}
#endif

INCLUDE_ASM("inseq/inseq", RecycleAll__6cInSeq);
#ifdef SKIP_ASM
// RecyclePlayer relinks the node, so the next one is taken first.
void cInSeq::RecycleAll()
{
    tScriptMainNode* node = mpScriptUsed;
    while (node != 0) {
        int playerID = node->index;
        node = node->pNext;
        RecyclePlayer(playerID);
    }
}
#endif

INCLUDE_ASM("inseq/inseq", Preview__6cInSeqiP10cInSeqComm);
#ifdef SKIP_ASM
void cInSeq::Preview(int playerID, cInSeqComm* comm)
{
    GetPlayer(playerID)->Preview(comm);
}
#endif

INCLUDE_ASM("inseq/inseq", Play__6cInSeqib);
#ifdef SKIP_ASM
void cInSeq::Play(int playerID, bool loopScript)
{
    GetPlayer(playerID)->Play(loopScript);
}
#endif

INCLUDE_ASM("inseq/inseq", PlayAll__6cInSeqb);
#ifdef SKIP_ASM
void cInSeq::PlayAll(bool loopScript)
{
    for (tScriptMainNode* node = mpScriptUsed; node != 0; node = node->pNext) {
        Play(node->index, loopScript);
    }
}
#endif

INCLUDE_ASM("inseq/inseq", Stop__6cInSeqi);
#ifdef SKIP_ASM
void cInSeq::Stop(int playerID)
{
    GetPlayer(playerID)->Stop();
}
#endif

INCLUDE_ASM("inseq/inseq", StopAll__6cInSeq);
#ifdef SKIP_ASM
void cInSeq::StopAll()
{
    for (tScriptMainNode* node = mpScriptUsed; node != 0; node = node->pNext) {
        Stop(node->index);
    }
}
#endif

INCLUDE_ASM("inseq/inseq", Pause__6cInSeqi);
#ifdef SKIP_ASM
void cInSeq::Pause(int playerID)
{
    GetPlayer(playerID)->Pause();
}
#endif

INCLUDE_ASM("inseq/inseq", PauseAll__6cInSeq);
#ifdef SKIP_ASM
void cInSeq::PauseAll()
{
    for (tScriptMainNode* node = mpScriptUsed; node != 0; node = node->pNext) {
        Pause(node->index);
    }
}
#endif

INCLUDE_ASM("inseq/inseq", Resume__6cInSeqi);
#ifdef SKIP_ASM
void cInSeq::Resume(int playerID)
{
    GetPlayer(playerID)->Resume();
}
#endif

INCLUDE_ASM("inseq/inseq", ResumeAll__6cInSeq);
#ifdef SKIP_ASM
void cInSeq::ResumeAll()
{
    for (tScriptMainNode* node = mpScriptUsed; node != 0; node = node->pNext) {
        Resume(node->index);
    }
}
#endif

INCLUDE_ASM("inseq/inseq", GetPlayer__6cInSeqi);
#ifdef SKIP_ASM
// A slot with no script data has no player.
cScriptPlayerMain* cInSeq::GetPlayer(int playerID)
{
    tScriptMainNode* pPlayerNodeForPlay = &mpScriptHeap[playerID];
    return pPlayerNodeForPlay->script.mpData != 0 ? &pPlayerNodeForPlay->script : 0;
}
#endif

INCLUDE_ASM("inseq/inseq", GetScriptDataProjectID__6cInSeqPCc);
#ifdef SKIP_ASM
unsigned int cInSeq::GetScriptDataProjectID(const char* pData)
{
    return cScriptPlayerMain::GetProjectID(pData);
}
#endif

INCLUDE_ASM("inseq/inseq", GetScriptDataSize__6cInSeqPCc);
#ifdef SKIP_ASM
unsigned int cInSeq::GetScriptDataSize(const char* pData)
{
    return cScriptPlayerMain::GetDataSize(pData);
}
#endif

INCLUDE_ASM("inseq/inseq", GetScriptDataNumEntities__6cInSeqPCc);
#ifdef SKIP_ASM
int cInSeq::GetScriptDataNumEntities(const char* pData)
{
    return cScriptPlayerMain::GetNumEntities(pData);
}
#endif

INCLUDE_ASM("inseq/inseq", GetScriptDataNumEntityVariations__6cInSeqPCci);
#ifdef SKIP_ASM
int cInSeq::GetScriptDataNumEntityVariations(const char* pData, int entity)
{
    return cScriptPlayerEntity::GetNumVariations(cScriptPlayerMain::GetEntityScriptData(pData, entity));
}
#endif

INCLUDE_ASM("inseq/inseq", __25cScriptPlayerChannelBlock);
#ifdef SKIP_ASM
cScriptPlayerChannelBlock::cScriptPlayerChannelBlock()
{
    mpData = 0;
    mpOwner = 0;
    mpHeader = 0;
    mpNextKey = 0;
    mNextKeyIndex = 0;
    mpBlockArray = 0;
    mpActiveBlockList = 0;
    mNumActiveBlocks = 0;
}
#endif

INCLUDE_ASM("inseq/inseq", _$_25cScriptPlayerChannelBlock);
#ifdef SKIP_ASM
cScriptPlayerChannelBlock::~cScriptPlayerChannelBlock()
{
    Stop();
}
#endif

INCLUDE_ASM("inseq/inseq", Play__25cScriptPlayerChannelBlockPCcP19cScriptPlayerEntityRi);
#ifdef SKIP_ASM
// Starts the channel and activates the keys that begin at frame 0. False when there are no keys.
bool cScriptPlayerChannelBlock::Play(const char* pScriptData, cScriptPlayerEntity* pOwner, int& events)
{
    mpData = pScriptData;
    mpOwner = pOwner;
    mpHeader = reinterpret_cast<tInSeqBlockChannelHeader*>(const_cast<char*>(pScriptData));
    if (mpHeader->numKeys) {
        mpBlockArray = reinterpret_cast<tBlockEntry*>(
            pOwner->mpOwner->mpManager->mHeap.AllocMem(mpHeader->numTracks * sizeof(tBlockEntry)));
        mNextKeyIndex = 0;
        mpNextKey = reinterpret_cast<tInSeqBlockChannelKey*>(&mpHeader->keyStart);
        while (mpNextKey && mpNextKey->frameStart == 0) {
            events |= 4;
            AddActiveKey(mpNextKey);
            LoadNextScriptKey();
        }
    }
    return mpHeader->numKeys != 0;
}
#endif

INCLUDE_ASM("inseq/inseq", Stop__25cScriptPlayerChannelBlock);
#ifdef SKIP_ASM
void cScriptPlayerChannelBlock::Stop()
{
    if (mpOwner != 0) {
        if (mpBlockArray != 0) {
            mpOwner->mpOwner->mpManager->mHeap.FreeMem(reinterpret_cast<char*>(mpBlockArray));
        }
        mpData = 0;
        mpOwner = 0;
        mpHeader = 0;
        mpNextKey = 0;
        mNextKeyIndex = 0;
        mpBlockArray = 0;
        mpActiveBlockList = 0;
        mNumActiveBlocks = 0;
    }
}
#endif

INCLUDE_ASM("inseq/inseq", Update__25cScriptPlayerChannelBlockffRi);
#ifdef SKIP_ASM
// Drops the blocks that have ended and activates the keys that have started. False when nothing is left.
bool cScriptPlayerChannelBlock::Update(float currFrameNum, float frameDelta, int& events)
{
    tBlockEntry* prev = 0;
    tBlockEntry* entry = mpActiveBlockList;
    while (entry != 0) {
        if (entry->data.scriptEndFrame <= currFrameNum) {
            events |= 8;
            if (prev == 0) {
                mpActiveBlockList = entry->pNext;
                entry = mpActiveBlockList;
            } else {
                entry = entry->pNext;
                prev->pNext = entry;
            }
            mNumActiveBlocks--;
        } else {
            prev = entry;
            entry = entry->pNext;
        }
    }
    do {
        if (mpNextKey == 0 || !(currFrameNum - mpNextKey->frameStart >= 0.0f)) {
            break;
        }
        events |= 4;
        AddActiveKey(mpNextKey);
        LoadNextScriptKey();
    } while (true);
    if (mpActiveBlockList == 0 && mpNextKey == 0) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("inseq/inseq", GetNextKeyFrame__25cScriptPlayerChannelBlock);
#ifdef SKIP_ASM
// The next frame where a block ends or the next one starts, or -1 when there is none.
int cScriptPlayerChannelBlock::GetNextKeyFrame()
{
    if (mpData == 0) {
        return -1;
    }
    if (mpHeader->numKeys == 0) {
        return -1;
    }
    int next = -1;
    for (tBlockEntry* entry = mpActiveBlockList; entry != 0; entry = entry->pNext) {
        if (next < 0 || entry->data.scriptEndFrame < next) {
            next = entry->data.scriptEndFrame;
        }
    }
    if (mpNextKey != 0 && (next < 0 || mpNextKey->frameStart < next)) {
        next = mpNextKey->frameStart;
    }
    return next;
}
#endif

INCLUDE_ASM("inseq/inseq", AddActiveKey__25cScriptPlayerChannelBlockP21tInSeqBlockChannelKey);
#ifdef SKIP_ASM
tBlockEntry* cScriptPlayerChannelBlock::AddActiveKey(tInSeqBlockChannelKey* pKey)
{
    tBlockEntry* entry = &mpBlockArray[pKey->track];
    entry->data.value = pKey->enumVal;
    entry->data.track = pKey->track;
    entry->data.overlapInFrames = pKey->numOverlapFrames;
    entry->data.scriptStartFrame = pKey->frameStart;
    entry->data.scriptEndFrame = pKey->frameEnd;
    entry->pCustom = 0;
    if (pKey->keySize > 16) {
        entry->pCustom = &pKey->customDataStart;
    }
    entry->pNext = mpActiveBlockList;
    mpActiveBlockList = entry;
    mNumActiveBlocks++;
    return entry;
}
#endif

INCLUDE_ASM("inseq/inseq", LoadNextScriptKey__25cScriptPlayerChannelBlock);
#ifdef SKIP_ASM
// Moves on to the next key; there is none after the last.
void cScriptPlayerChannelBlock::LoadNextScriptKey()
{
    if (mNextKeyIndex == mpHeader->numKeys - 1) {
        mpNextKey = 0;
    } else {
        mpNextKey = reinterpret_cast<tInSeqBlockChannelKey*>(reinterpret_cast<char*>(mpNextKey) + mpNextKey->keySize);
        mNextKeyIndex++;
    }
}
#endif

INCLUDE_ASM("inseq/inseq", __25cScriptPlayerChannelEvent);
#ifdef SKIP_ASM
cScriptPlayerChannelEvent::cScriptPlayerChannelEvent()
{
    mpData = 0;
    mpOwner = 0;
    mpHeader = 0;
    mpNextKey = 0;
    mNextKeyIndex = 0;
    mpEventArray = 0;
    mNumActiveEvents = 0;
    mEventFrame = 0.0f;
}
#endif

INCLUDE_ASM("inseq/inseq", _$_25cScriptPlayerChannelEvent);
#ifdef SKIP_ASM
cScriptPlayerChannelEvent::~cScriptPlayerChannelEvent()
{
    Stop();
}
#endif

INCLUDE_ASM("inseq/inseq", Play__25cScriptPlayerChannelEventPCcP19cScriptPlayerEntityRi);
#ifdef SKIP_ASM
// Starts the channel on its data, firing the keys at frame 0; returns whether keys are left.
bool cScriptPlayerChannelEvent::Play(const char* pScriptData, cScriptPlayerEntity* pOwner, int& events)
{
    mpData = pScriptData;
    mpOwner = pOwner;
    mpHeader = reinterpret_cast<tInSeqEventChannelHeader*>(const_cast<char*>(pScriptData));
    if (mpHeader->numKeys != 0) {
        mpEventArray = reinterpret_cast<tEventEntry*>(pOwner->mpOwner->mpManager->mHeap.AllocMem(
            mpHeader->maxSimultaneousEvents * sizeof(tEventEntry)));
        mNextKeyIndex = 0;
        mpNextKey = reinterpret_cast<tInSeqEventChannelKey*>(&mpHeader->keyStart);
        while (mpNextKey && mpNextKey->frameNum == 0) {
            events |= 0x10;
            AddActiveKey(mpNextKey);
            LoadNextScriptKey();
            mEventFrame = 0.0f;
        }
    }
    return mpNextKey != 0;
}
#endif

INCLUDE_ASM("inseq/inseq", Stop__25cScriptPlayerChannelEvent);
#ifdef SKIP_ASM
void cScriptPlayerChannelEvent::Stop()
{
    if (mpOwner != 0) {
        if (mpEventArray != 0) {
            mpOwner->mpOwner->mpManager->mHeap.FreeMem(reinterpret_cast<char*>(mpEventArray));
        }
        mpData = 0;
        mpOwner = 0;
        mpHeader = 0;
        mpNextKey = 0;
        mNextKeyIndex = 0;
        mpEventArray = 0;
        mNumActiveEvents = 0;
        mEventFrame = 0.0f;
    }
}
#endif

INCLUDE_ASM("inseq/inseq", Update__25cScriptPlayerChannelEventffRi);
#ifdef SKIP_ASM
bool cScriptPlayerChannelEvent::Update(float currFrameNum, float frameDelta, int& events)
{
    if (mEventFrame != currFrameNum) {
        mNumActiveEvents = 0;
    }
    while (mpNextKey) {
        float keyFrame = mpNextKey->frameNum;
        if (currFrameNum < keyFrame) {
            break;
        }
        events |= 0x10;
        AddActiveKey(mpNextKey);
        mEventFrame = keyFrame;
        LoadNextScriptKey();
    }
    return mpNextKey != 0;
}
#endif

INCLUDE_ASM("inseq/inseq", GetNextKeyFrame__25cScriptPlayerChannelEvent);
#ifdef SKIP_ASM
// The frame of the next key, or -1 when there is none.
int cScriptPlayerChannelEvent::GetNextKeyFrame()
{
    if (mpData == 0) {
        return -1;
    }
    if (mpHeader->numKeys == 0) {
        return -1;
    }
    if (mpNextKey == 0) {
        return -1;
    }
    return mpNextKey->frameNum;
}
#endif

INCLUDE_ASM("inseq/inseq", AddActiveKey__25cScriptPlayerChannelEventP21tInSeqEventChannelKey);
#ifdef SKIP_ASM
tEventEntry* cScriptPlayerChannelEvent::AddActiveKey(tInSeqEventChannelKey* pKey)
{
    tEventEntry* pNewKey = &mpEventArray[mNumActiveEvents];
    pNewKey->eventID = pKey->enumVal;
    pNewKey->pCustom = 0;
    if (pKey->keySize > 8) {
        pNewKey->pCustom = &pKey->customDataStart;
    }
    mNumActiveEvents++;
    return pNewKey;
}
#endif

INCLUDE_ASM("inseq/inseq", LoadNextScriptKey__25cScriptPlayerChannelEvent);
#ifdef SKIP_ASM
void cScriptPlayerChannelEvent::LoadNextScriptKey()
{
    if (mNextKeyIndex == mpHeader->numKeys - 1) {
        mpNextKey = 0;
    } else {
        mpNextKey = reinterpret_cast<tInSeqEventChannelKey*>(reinterpret_cast<char*>(mpNextKey) + mpNextKey->keySize);
        mNextKeyIndex++;
    }
}
#endif

INCLUDE_ASM("inseq/inseq", __26cScriptPlayerChannelObject);
#ifdef SKIP_ASM
cScriptPlayerChannelObject::cScriptPlayerChannelObject()
{
    mpData = 0;
    mpOwner = 0;
    mpHeader = 0;
    mpNextKey = 0;
    mNextKeyIndex = 0;
    mpObjectArray = 0;
    mpActiveObjectList = 0;
    mNumActiveObjects = 0;
}
#endif

INCLUDE_ASM("inseq/inseq", _$_26cScriptPlayerChannelObject);
#ifdef SKIP_ASM
cScriptPlayerChannelObject::~cScriptPlayerChannelObject()
{
    Stop();
}
#endif

INCLUDE_ASM("inseq/inseq", Play__26cScriptPlayerChannelObjectPCcP19cScriptPlayerEntityRi);
#ifdef SKIP_ASM
// Starts the channel on its data, activating the keys at frame 0; false when there are no keys.
bool cScriptPlayerChannelObject::Play(const char* pScriptData, cScriptPlayerEntity* pOwner, int& events)
{
    mpData = pScriptData;
    mpOwner = pOwner;
    mpHeader = reinterpret_cast<tInSeqObjectChannelHeader*>(const_cast<char*>(pScriptData));
    if (mpHeader->numKeys != 0) {
        mpObjectArray = reinterpret_cast<tObjectEntry*>(
            pOwner->mpOwner->mpManager->mHeap.AllocMem(mpHeader->numTracks * sizeof(tObjectEntry)));
        for (int i = 0; i < mpHeader->numTracks; i++) {
            // The PSP build clears each entry here; nothing is left of it on the PS2.
        }
        mNextKeyIndex = 0;
        mpNextKey = reinterpret_cast<tInSeqObjectChannelKey*>(&mpHeader->keyStart);
        while (mpNextKey && mpNextKey->frameStart == 0) {
            events |= 1;
            AddActiveKey(mpNextKey);
            LoadNextScriptKey();
        }
    }
    return mpHeader->numKeys != 0;
}
#endif

INCLUDE_ASM("inseq/inseq", Stop__26cScriptPlayerChannelObject);
#ifdef SKIP_ASM
void cScriptPlayerChannelObject::Stop()
{
    if (mpOwner != 0) {
        if (mpObjectArray != 0) {
            mpOwner->GetOwner()->mpManager->mHeap.FreeMem(reinterpret_cast<char*>(mpObjectArray));
        }
        mpData = 0;
        mpOwner = 0;
        mpHeader = 0;
        mpNextKey = 0;
        mNextKeyIndex = 0;
        mpObjectArray = 0;
        mpActiveObjectList = 0;
        mNumActiveObjects = 0;
    }
}
#endif

INCLUDE_ASM("inseq/inseq", Update__26cScriptPlayerChannelObjectffRi);
#ifdef SKIP_ASM
// Drops the objects that have ended, advances the rest and activates the keys that have started. False when
// nothing is left.
bool cScriptPlayerChannelObject::Update(float currFrameNum, float frameDelta, int& events)
{
    tObjectEntry* prev = 0;
    tObjectEntry* entry = mpActiveObjectList;
    while (entry != 0) {
        if (entry->frameEnd <= currFrameNum) {
            events |= 2;
            if (prev == 0) {
                mpActiveObjectList = entry->pNext;
                entry = mpActiveObjectList;
            } else {
                entry = entry->pNext;
                prev->pNext = entry;
            }
            mNumActiveObjects--;
        } else {
            prev = entry;
            entry->objectFrameStart += entry->playRate * frameDelta;
            entry = entry->pNext;
        }
    }
    for (;;) {
        float framesPast;
        if (mpNextKey != 0 && (framesPast = currFrameNum - mpNextKey->frameStart) >= 0.0f) {
            events |= 1;
        tObjectEntry* added = AddActiveKey(mpNextKey);
        added->objectFrameStart += framesPast * added->playRate;
        LoadNextScriptKey();
    } else {
            break;
        }
    }
    if (mpActiveObjectList == 0 && mpNextKey == 0) {
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("inseq/inseq", GetNextKeyFrame__26cScriptPlayerChannelObject);
#ifdef SKIP_ASM
int cScriptPlayerChannelObject::GetNextKeyFrame()
{
    if (mpData == 0) {
        return -1;
    }
    if (mpHeader->numKeys == 0) {
        return -1;
    }
    int frame = -1;
    for (tObjectEntry* entry = mpActiveObjectList; entry != 0; entry = entry->pNext) {
        if (frame < 0 || entry->frameEnd < frame) {
            frame = entry->frameEnd;
        }
    }
    if (mpNextKey != 0) {
        if (frame < 0 || mpNextKey->frameStart < frame) {
            frame = mpNextKey->frameStart;
        }
    }
    return frame;
}
#endif

INCLUDE_ASM("inseq/inseq", AddActiveKey__26cScriptPlayerChannelObjectP22tInSeqObjectChannelKey);
#ifdef SKIP_ASM
tObjectEntry* cScriptPlayerChannelObject::AddActiveKey(tInSeqObjectChannelKey* pKey)
{
    tObjectEntry* entry = &mpObjectArray[pKey->track];
    entry->objectID = pKey->objectID;
    entry->blendInFrames = pKey->blendInFrames;
    entry->objectFrameStart = pKey->objectFrameStart;
    entry->playRate = pKey->playRate;
    entry->track = pKey->track;
    entry->frameStart = pKey->frameStart;
    entry->frameEnd = pKey->frameEnd;
    entry->pCustom = 0;
    if (pKey->keySize > 0x18) {
        entry->pCustom = &pKey->customDataStart;
    }
    entry->pNext = mpActiveObjectList;
    mpActiveObjectList = entry;
    mNumActiveObjects++;
    return entry;
}
#endif

INCLUDE_ASM("inseq/inseq", LoadNextScriptKey__26cScriptPlayerChannelObject);
#ifdef SKIP_ASM
void cScriptPlayerChannelObject::LoadNextScriptKey()
{
    if (mNextKeyIndex == mpHeader->numKeys - 1) {
        mpNextKey = 0;
    } else {
        mpNextKey = reinterpret_cast<tInSeqObjectChannelKey*>(reinterpret_cast<char*>(mpNextKey) + mpNextKey->keySize);
        mNextKeyIndex++;
    }
}
#endif

INCLUDE_ASM("inseq/inseq", __19cScriptPlayerEntity);
#ifdef SKIP_ASM
cScriptPlayerEntity::cScriptPlayerEntity()
{
    mpData = 0;
    mpOwner = 0;
    mpUserData = 0;
    mpBlockHeader = 0;
    mpVariationTable = 0;
    mCurrVariation = 0;
    mpSystemHeader = 0;
    mpHeader = 0;
    mpChannelPlayers = 0;
    mIsPlaying = false;
    mpEntityComm = 0;
}
#endif

INCLUDE_ASM("inseq/inseq", _$_19cScriptPlayerEntity);
#ifdef SKIP_ASM
cScriptPlayerEntity::~cScriptPlayerEntity()
{
    DeInit();
}
#endif

INCLUDE_ASM("inseq/inseq", Init__19cScriptPlayerEntityPCcP17cScriptPlayerMain);
#ifdef SKIP_ASM
unsigned int cScriptPlayerEntity::Init(const char* pScriptData, cScriptPlayerMain* pOwner)
{
    mpOwner = pOwner;
    mpData = pScriptData;
    mpBlockHeader = reinterpret_cast<tInSeqScriptEntityBlockHeader*>(const_cast<char*>(pScriptData));
    mpVariationTable = &mpBlockHeader->varOffsetTableStart;
    mCurrVariation = 0;
    mpSystemHeader = reinterpret_cast<tInSeqEntityHeader*>(const_cast<char*>(mpData) + mpVariationTable[mCurrVariation]);
    if (mpSystemHeader->headerSize >= 9) {
        mpHeader = &mpSystemHeader->nextSectionStart;
    } else {
        mpHeader = 0;
    }
    return mpBlockHeader->blockSize;
}
#endif

INCLUDE_ASM("inseq/inseq", DeInit__19cScriptPlayerEntity);
#ifdef SKIP_ASM
void cScriptPlayerEntity::DeInit()
{
    if (mpData) {
        Stop();
        mpData = 0;
        mpOwner = 0;
        mpUserData = 0;
        mpBlockHeader = 0;
        mpVariationTable = 0;
        mCurrVariation = 0;
        mpSystemHeader = 0;
        mpHeader = 0;
        mSetupScriptHasKeysLeft = false;
        mSetupScriptInitialEventBits = 0;
        mWaitingPlayExec = false;
    }
}
#endif

INCLUDE_ASM("inseq/inseq", SetEntityVariation__19cScriptPlayerEntityi);
#ifdef SKIP_ASM
// Selects a variation; its header data follows the system header when the header is bigger than 8 bytes.
void cScriptPlayerEntity::SetEntityVariation(int varIndex)
{
    mCurrVariation = varIndex;
    mpSystemHeader = reinterpret_cast<tInSeqEntityHeader*>(const_cast<char*>(mpData) + mpVariationTable[varIndex]);
    if (mpSystemHeader->headerSize > 8) {
        mpHeader = &mpSystemHeader->nextSectionStart;
    } else {
        mpHeader = 0;
    }
}
#endif

INCLUDE_ASM("inseq/inseq", SetupPlay__19cScriptPlayerEntity);
#ifdef SKIP_ASM
// Creates a player for each channel and starts it, then asks the sequencer's owner for a comm object.
bool cScriptPlayerEntity::SetupPlay()
{
    mSetupScriptHasKeysLeft = false;
    mSetupScriptInitialEventBits = 0;
    if (mpSystemHeader->numChannels != 0) {
        cScriptHeap& heap = mpOwner->mpManager->mHeap;
        mpChannelPlayers = reinterpret_cast<cScriptPlayerChannel**>(
            heap.AllocMem(mpSystemHeader->numChannels * sizeof(cScriptPlayerChannel*)));
        const char* pData = reinterpret_cast<const char*>(mpSystemHeader) + mpSystemHeader->headerSize;
        for (int i = 0; i < mpSystemHeader->numChannels; i++) {
            const tInSeqChannelBlock* block = reinterpret_cast<const tInSeqChannelBlock*>(pData);
            pData += sizeof(tInSeqChannelBlock);
            switch (block->type) {
            case 0:
                mpChannelPlayers[i] = new (heap) cScriptPlayerChannelSpline;
                break;
            case 1:
                mpChannelPlayers[i] = new (heap) cScriptPlayerChannelObject;
                break;
            case 2:
                mpChannelPlayers[i] = new (heap) cScriptPlayerChannelBlock;
                break;
            case 3:
                mpChannelPlayers[i] = new (heap) cScriptPlayerChannelEvent;
                break;
            }
            int events = 0;
            mSetupScriptHasKeysLeft =
                mpChannelPlayers[i]->Play(pData, this, events) || mSetupScriptHasKeysLeft;
            mSetupScriptInitialEventBits |= events;
            pData += block->size;
        }
    }
    mIsPlaying = true;
    cInSeqComm* comm = mpOwner->GetInSeqCommInterface();
    if (comm != 0) {
        mpEntityComm = comm->OnInSeqRequestEntityCommInterface(this, mpSystemHeader->type);
    }
    if (mpEntityComm != 0) {
        mpEntityComm->OnInSeqLock(this, mpSystemHeader->type);
    }
    mWaitingPlayExec = true;
    return mIsPlaying;
}
#endif

INCLUDE_ASM("inseq/inseq", ExecutePlay__19cScriptPlayerEntity);
#ifdef SKIP_ASM
// Hands the comm object what SetupPlay prepared: the first key events and an update at frame 0. Returns
// whether the script has keys left.
bool cScriptPlayerEntity::ExecutePlay()
{
    bool hasKeysLeft = mSetupScriptHasKeysLeft;
    if (mpEntityComm != 0) {
        if (mSetupScriptInitialEventBits != 0) {
            mpEntityComm->OnInSeqKeyEvent(this, mpSystemHeader->type, 0.0f, mSetupScriptInitialEventBits);
        }
        mpEntityComm->OnInSeqUpdate(this, mpSystemHeader->type, 0.0f, 0.0f, mSetupScriptInitialEventBits);
    }
    mSetupScriptHasKeysLeft = false;
    mSetupScriptInitialEventBits = 0;
    mWaitingPlayExec = false;
    return hasKeysLeft;
}
#endif

INCLUDE_ASM("inseq/inseq", Stop__19cScriptPlayerEntity);
#ifdef SKIP_ASM
// Releases the comm object, then stops and deletes every channel player.
void cScriptPlayerEntity::Stop()
{
    if (!mIsPlaying) {
        return;
    }
    if (mpEntityComm != 0) {
        mpEntityComm->OnInSeqRelease(this, mpSystemHeader->type);
    }
    mpEntityComm = 0;
    if (mpSystemHeader->numChannels != 0) {
        for (int i = 0; i < mpSystemHeader->numChannels; i++) {
            mpChannelPlayers[i]->Stop();
            switch (mpChannelPlayers[i]->GetType()) {
            case 0:
                delete static_cast<cScriptPlayerChannelSpline*>(mpChannelPlayers[i]);
                break;
            case 1:
                delete static_cast<cScriptPlayerChannelObject*>(mpChannelPlayers[i]);
                break;
            case 2:
                delete static_cast<cScriptPlayerChannelEvent*>(mpChannelPlayers[i]);
                break;
            case 3:
                delete static_cast<cScriptPlayerChannelBlock*>(mpChannelPlayers[i]);
                break;
            }
        }
        mpOwner->mpManager->mHeap.FreeMem(reinterpret_cast<char*>(mpChannelPlayers));
        mpChannelPlayers = 0;
    }
    mIsPlaying = false;
}
#endif

INCLUDE_ASM("inseq/inseq", Restart__19cScriptPlayerEntity);
#ifdef SKIP_ASM
bool cScriptPlayerEntity::Restart()
{
    if (!mIsPlaying) {
        return false;
    }
    int eventBits = 0;
    bool scriptHasKeysLeft = false;
    const char* pChannelDataStart = reinterpret_cast<const char*>(mpSystemHeader) + mpSystemHeader->headerSize;
    for (int i = 0; i < mpSystemHeader->numChannels; i++) {
        const tInSeqChannelBlock* block = reinterpret_cast<const tInSeqChannelBlock*>(pChannelDataStart);
        pChannelDataStart += sizeof(tInSeqChannelBlock);
        mpChannelPlayers[i]->Stop();
        int channelEvents = 0;
        scriptHasKeysLeft = mpChannelPlayers[i]->Play(pChannelDataStart, this, channelEvents) || scriptHasKeysLeft;
        eventBits |= channelEvents;
        pChannelDataStart += block->size;
    }
    if (mpEntityComm != 0) {
        if (eventBits != 0) {
            mpEntityComm->OnInSeqKeyEvent(this, mpSystemHeader->type, 0.0f, eventBits);
        }
        mpEntityComm->OnInSeqUpdate(this, mpSystemHeader->type, 0.0f, 0.0f, eventBits);
    }
    return scriptHasKeysLeft;
}
#endif

INCLUDE_ASM("inseq/inseq", Update__19cScriptPlayerEntityfffb);
#ifdef SKIP_ASM
bool cScriptPlayerEntity::Update(float prevFrameNum, float currFrameNum, float frameDelta, bool checkForKeyFrameBreaks)
{
    if (!mIsPlaying) {
        return true;
    }

    if (checkForKeyFrameBreaks) {
        while (true) {
            float nextFrame = currFrameNum;
            for (int i = 0; i < mpSystemHeader->numChannels; i++) {
                float keyFrame = mpChannelPlayers[i]->GetNextKeyFrame();
                if (keyFrame >= 0.0f && keyFrame < nextFrame) {
                    nextFrame = keyFrame;
                }
            }
            if (nextFrame == currFrameNum) {
                return DoFrameUpdate(currFrameNum, currFrameNum - prevFrameNum);
            }
            float step = nextFrame - prevFrameNum;
            prevFrameNum = nextFrame;
            if (!DoFrameUpdate(prevFrameNum, step)) {
                return false;
            }
        }
    }
    return DoFrameUpdate(currFrameNum, frameDelta);
}
#endif

INCLUDE_ASM("inseq/inseq", SetUserData__19cScriptPlayerEntityPv);
#ifdef SKIP_ASM
void* cScriptPlayerEntity::SetUserData(void* userData)
{
    void* old = mpUserData;
    mpUserData = userData;
    return old;
}
#endif

INCLUDE_ASM("inseq/inseq", SetEntityComm__19cScriptPlayerEntityP16cInSeqCommEntity);
#ifdef SKIP_ASM
// Hands the entity to a new comm object: the old one is released, the new one locked. Returns the old one.
cInSeqCommEntity* cScriptPlayerEntity::SetEntityComm(cInSeqCommEntity* pEntityComm)
{
    cInSeqCommEntity* old = mpEntityComm;
    if (old) {
        old->OnInSeqRelease(this, mpSystemHeader->type);
    }
    mpEntityComm = pEntityComm;
    if (pEntityComm) {
        pEntityComm->OnInSeqLock(this, mpSystemHeader->type);
    }
    return old;
}
#endif

INCLUDE_ASM("inseq/inseq", GetChannel__19cScriptPlayerEntityi);
#ifdef SKIP_ASM
cScriptPlayerChannel* cScriptPlayerEntity::GetChannel(int channelIndex)
{
    return mpChannelPlayers[channelIndex];
}
#endif

INCLUDE_ASM("inseq/inseq", GetHeader__19cScriptPlayerEntityi);
#ifdef SKIP_ASM
// The script's own header after this variation's entity header (headerSize above 8).
const char* cScriptPlayerEntity::GetHeader(int variation)
{
    const tInSeqEntityHeader* header =
        reinterpret_cast<const tInSeqEntityHeader*>(mpData + mpVariationTable[variation]);
    if (header->headerSize > 8) {
        return &header->nextSectionStart;
    }
    return 0;
}
#endif

INCLUDE_ASM("inseq/inseq", GetHeader__19cScriptPlayerEntityPCci);
#ifdef SKIP_ASM
// cScriptPlayerEntity::GetHeader(int) on an entity's raw data: the script header after the variation's entity
// header (headerSize above 8), or 0.
const char* cScriptPlayerEntity::GetHeader(const char* entity, int variation)
{
    const int* table = reinterpret_cast<const int*>(entity + 8);
    const tInSeqEntityHeader* header = reinterpret_cast<const tInSeqEntityHeader*>(entity + table[variation]);
    if (header->headerSize > 8) {
        return &header->nextSectionStart;
    }
    return 0;
}
#endif

INCLUDE_ASM("inseq/inseq", GetScriptLength__19cScriptPlayerEntity);
#ifdef SKIP_ASM
int cScriptPlayerEntity::GetScriptLength()
{
    return mpSystemHeader->numFrames;
}
#endif

INCLUDE_ASM("inseq/inseq", GetNumFrames__19cScriptPlayerEntity);
#ifdef SKIP_ASM
// The current variation's length in frames, read from the data rather than mpSystemHeader.
int cScriptPlayerEntity::GetNumFrames()
{
    return reinterpret_cast<const tInSeqEntityHeader*>(mpData + mpVariationTable[mCurrVariation])->numFrames;
}
#endif

INCLUDE_ASM("inseq/inseq", GetCurrVariation__19cScriptPlayerEntity);
#ifdef SKIP_ASM
int cScriptPlayerEntity::GetCurrVariation()
{
    return mCurrVariation;
}
#endif

INCLUDE_ASM("inseq/inseq", GetNumVariations__19cScriptPlayerEntity);
#ifdef SKIP_ASM
int cScriptPlayerEntity::GetNumVariations()
{
    return mpBlockHeader->numVariations;
}
#endif

INCLUDE_ASM("inseq/inseq", GetNumVariations__19cScriptPlayerEntityPCc);
#ifdef SKIP_ASM
int cScriptPlayerEntity::GetNumVariations(const char* pData)
{
    return reinterpret_cast<const tInSeqScriptEntityBlockHeader*>(pData)->numVariations;
}
#endif

INCLUDE_ASM("inseq/inseq", GetProjectID__19cScriptPlayerEntity);
#ifdef SKIP_ASM
unsigned int cScriptPlayerEntity::GetProjectID()
{
    return mpOwner->mpSystemHeader->projectID;
}
#endif

INCLUDE_ASM("inseq/inseq", GetDataSize__19cScriptPlayerEntity);
#ifdef SKIP_ASM
unsigned int cScriptPlayerEntity::GetDataSize()
{
    return mpBlockHeader->blockSize;
}
#endif

INCLUDE_ASM("inseq/inseq", GetDataSize__19cScriptPlayerEntityPCc);
#ifdef SKIP_ASM
// An entity block's size: its first word.
unsigned int cScriptPlayerEntity::GetDataSize(const char* record)
{
    return *reinterpret_cast<const int*>(record);
}
#endif

INCLUDE_ASM("inseq/inseq", GetType__19cScriptPlayerEntity);
#ifdef SKIP_ASM
int cScriptPlayerEntity::GetType()
{
    return mpSystemHeader->type;
}
#endif

INCLUDE_ASM("inseq/inseq", GetType__19cScriptPlayerEntityPCc);
#ifdef SKIP_ASM
// The type in the first variation's header of raw entity data.
int cScriptPlayerEntity::GetType(const char* pData)
{
    const tInSeqScriptEntityBlockHeader* block = reinterpret_cast<const tInSeqScriptEntityBlockHeader*>(pData);
    return reinterpret_cast<const tInSeqEntityHeader*>(pData + block->varOffsetTableStart)->type;
}
#endif

INCLUDE_ASM("inseq/inseq", DoFrameUpdate__19cScriptPlayerEntityff);
#ifdef SKIP_ASM
bool cScriptPlayerEntity::DoFrameUpdate(float currFrameNum, float frameDelta)
{
    bool scriptHasKeysLeft = false;
    int eventBits = 0;

    for (int i = 0; i < mpSystemHeader->numChannels; i++) {
        int channelEventBits = 0;
        scriptHasKeysLeft = mpChannelPlayers[i]->Update(currFrameNum, frameDelta, channelEventBits) | scriptHasKeysLeft;
        eventBits |= channelEventBits;
    }

    if (mpEntityComm) {
        if (eventBits) {
            mpEntityComm->OnInSeqKeyEvent(this, mpSystemHeader->type, currFrameNum, eventBits);
        }
        mpEntityComm->OnInSeqUpdate(this, mpSystemHeader->type, currFrameNum, frameDelta, eventBits);
    }
    return scriptHasKeysLeft;
}
#endif

INCLUDE_ASM("inseq/inseq", __17cScriptPlayerMain);
#ifdef SKIP_ASM
cScriptPlayerMain::cScriptPlayerMain()
{
    mID = -1;
    mpData = 0;
    mpManager = 0;
    mpUserData = 0;
    mpSystemHeader = 0;
    mpDataHeader = 0;
    mpEntityPlayers = 0;
    mLoopScript = false;
    mPlayState = keScriptPlayState_Stopped;
    mPlaySpeed = 1.0f;
    mCurrFrame = 0.0f;
    mNumPaused = 0;
    mScriptLength = -1;
    mJumpFrame = -1;
    mNumSteps = 0;
    mEntityUpdateInProgress = false;
    mDoStopInEntityUpdate = false;
    mpPreviewCommInterface = 0;
}
#endif

INCLUDE_ASM("inseq/inseq", _$_17cScriptPlayerMain);
#ifdef SKIP_ASM
cScriptPlayerMain::~cScriptPlayerMain()
{
    DeInit();
}
#endif

INCLUDE_ASM("inseq/inseq", Init__17cScriptPlayerMainPCcP6cInSeqi);
#ifdef SKIP_ASM
unsigned int cScriptPlayerMain::Init(const char* pScriptData, cInSeq* pManager, int ID)
{
    mID = ID;
    mpManager = pManager;
    mpData = pScriptData;
    mpSystemHeader = reinterpret_cast<tInSeqScriptHeader*>(const_cast<char*>(pScriptData));
    mJumpFrame = -1;
    mNumSteps = 0;
    mLoopScript = false;
    if (mpSystemHeader->headerSize >= 13) {
        mpDataHeader = &mpSystemHeader->nextSectionStart;
    }
    const char* data = pScriptData + mpSystemHeader->headerSize;
    if (mpSystemHeader->numEntities != 0) {
        mpEntityPlayers = new (pManager->mHeap) cScriptPlayerEntity[mpSystemHeader->numEntities];
        for (int i = 0; i < mpSystemHeader->numEntities; i++) {
            data += mpEntityPlayers[i].Init(data, this);
        }
    }
    return mpSystemHeader->size;
}
#endif

INCLUDE_ASM("inseq/inseq", DeInit__17cScriptPlayerMain);
#ifdef SKIP_ASM
void cScriptPlayerMain::DeInit()
{
    if (mpData != 0) {
        Stop();
        for (int i = 0; i < mpSystemHeader->numEntities; i++) {
            mpEntityPlayers[i].DeInit();
        }
        delete[] mpEntityPlayers;
        mID = -1;
        mpData = 0;
        mpManager = 0;
        mpUserData = 0;
        mpSystemHeader = 0;
        mpDataHeader = 0;
        mpEntityPlayers = 0;
        mLoopScript = false;
        mPlayState = keScriptPlayState_Stopped;
        mPlaySpeed = 1.0f;
        mCurrFrame = 0.0f;
        mNumPaused = 0;
        mScriptLength = -1;
        mJumpFrame = -1;
        mNumSteps = 0;
    }
}
#endif

INCLUDE_ASM("inseq/inseq", SetPlaySpeed__17cScriptPlayerMainf);
#ifdef SKIP_ASM
void cScriptPlayerMain::SetPlaySpeed(float playSpeed)
{
    mPlaySpeed = playSpeed;
}
#endif

INCLUDE_ASM("inseq/inseq", Play__17cScriptPlayerMain);
#ifdef SKIP_ASM
void cScriptPlayerMain::Play()
{
    Play(mLoopScript);
}
#endif

INCLUDE_ASM("inseq/inseq", Play__17cScriptPlayerMainb);
#ifdef SKIP_ASM
void cScriptPlayerMain::Play(bool loopScript)
{
    if (IsPlaying()) {
        if (mEntityUpdateInProgress) {
            mDoStopInEntityUpdate = false;
        }
        return;
    }
    mPlayState = keScriptPlayState_PlayPending;
    mLoopScript = loopScript;
}
#endif

INCLUDE_ASM("inseq/inseq", SetLoop__17cScriptPlayerMainb);
#ifdef SKIP_ASM
void cScriptPlayerMain::SetLoop(bool loopScript)
{
    mLoopScript = loopScript;
}
#endif

INCLUDE_ASM("inseq/inseq", Preview__17cScriptPlayerMainP10cInSeqComm);
#ifdef SKIP_ASM
void cScriptPlayerMain::Preview(cInSeqComm* comm)
{
    float speed = mPlaySpeed;
    mpPreviewCommInterface = comm;
    mPlaySpeed = 1.0f;
    bool loopScript = mLoopScript;
    Play(false);
    while (mPlayState != keScriptPlayState_Stopped) {
        mPlaySpeed = 1.0f;
        UpdateFrame();
    }
    mPlaySpeed = speed;
    mLoopScript = loopScript;
    mpPreviewCommInterface = 0;
}
#endif

INCLUDE_ASM("inseq/inseq", GoToFrame__17cScriptPlayerMaini);
#ifdef SKIP_ASM
void cScriptPlayerMain::GoToFrame(int frame)
{
    mJumpFrame = frame;
    mNumSteps = 0;
}
#endif

INCLUDE_ASM("inseq/inseq", StepNextFrame__17cScriptPlayerMain);
#ifdef SKIP_ASM
void cScriptPlayerMain::StepNextFrame()
{
    mNumSteps++;
}
#endif

INCLUDE_ASM("inseq/inseq", Stop__17cScriptPlayerMain);
#ifdef SKIP_ASM
// Stops the entities and rewinds. During an entity update the stop is only noted, to be done afterwards.
void cScriptPlayerMain::Stop()
{
    if (!IsPlaying()) {
        return;
    }
    if (mEntityUpdateInProgress) {
        mDoStopInEntityUpdate = true;
        return;
    }
    for (int i = 0; i < mpSystemHeader->numEntities; i++) {
        mpEntityPlayers[i].Stop();
    }
    mPlayState = keScriptPlayState_Stopped;
    mCurrFrame = 0.0f;
    mNumPaused = 0;
    mScriptLength = -1;
    mJumpFrame = -1;
    mNumSteps = 0;
    cInSeqComm* comm = GetInSeqCommInterface();
    if (comm != 0) {
        comm->OnInSeqStop(this);
    }
}
#endif

INCLUDE_ASM("inseq/inseq", Pause__17cScriptPlayerMain);
#ifdef SKIP_ASM
// Pauses are counted, so each Pause needs a matching Resume.
void cScriptPlayerMain::Pause()
{
    if (mPlayState != keScriptPlayState_Stopped) {
        mNumPaused++;
    }
}
#endif

INCLUDE_ASM("inseq/inseq", Resume__17cScriptPlayerMain);
#ifdef SKIP_ASM
void cScriptPlayerMain::Resume()
{
    if (mPlayState != keScriptPlayState_Stopped) {
        mNumPaused--;
        if (mNumPaused < 0) {
            mNumPaused = 0;
        }
    }
}
#endif

INCLUDE_ASM("inseq/inseq", UpdateFrame__17cScriptPlayerMain);
#ifdef SKIP_ASM
// Advances one frame, or carries out a pending jump to a frame or a pending number of single steps.
void cScriptPlayerMain::UpdateFrame()
{
    bool doNormalUpdate = true;
    if (mJumpFrame >= 0) {
        int target = mJumpFrame;
        mJumpFrame = -1;
        int length = GetScriptLength();
        int numPaused = mNumPaused;
        mNumPaused = 0;
        if (mLoopScript) {
            target = target % length;
        }
        float targetFrame = target;
        if (mPlayState == keScriptPlayState_PlayPending) {
            DoUpdateFrame();
        }
        if (targetFrame != mCurrFrame) {
            if (targetFrame < mCurrFrame) {
                Stop();
                Play();
                DoUpdateFrame();
            }
            float one = 1.0f;
            float frame = mCurrFrame;
            float fraction = static_cast<int>(frame) + 1 - frame;
            float speed = mPlaySpeed;
            if (fraction < one) {
                mPlaySpeed = fraction;
                DoUpdateFrame();
            }
            mPlaySpeed = one;
            while (IsPlaying() && mCurrFrame < targetFrame) {
                DoUpdateFrame();
            }
            mPlaySpeed = speed;
        }
        if (IsPlaying()) {
            mNumPaused = numPaused;
        }
        doNormalUpdate = false;
    }
    if (mNumSteps != 0) {
        int steps = mNumSteps;
        int numPaused = mNumPaused;
        mNumSteps = 0;
        mNumPaused = 0;
        if (IsPlaying()) {
            bool playing;
            do {
                DoUpdateFrame();
                steps--;
                playing = IsPlaying();
            } while (playing && steps != 0);
            if (playing) {
                mNumPaused = numPaused;
            }
        }
        if (!IsPaused()) {
            Pause();
        }
        doNormalUpdate = false;
    }
    if (doNormalUpdate) {
        DoUpdateFrame();
    }
}
#endif

INCLUDE_ASM("inseq/inseq", SetUserData__17cScriptPlayerMainPv);
#ifdef SKIP_ASM
void* cScriptPlayerMain::SetUserData(void* pUserData)
{
    void* previous = mpUserData;
    mpUserData = pUserData;
    return previous;
}
#endif

INCLUDE_ASM("inseq/inseq", GetEntity__17cScriptPlayerMaini);
#ifdef SKIP_ASM
cScriptPlayerEntity* cScriptPlayerMain::GetEntity(int entityIndex)
{
    return &mpEntityPlayers[entityIndex];
}
#endif

INCLUDE_ASM("inseq/inseq", GetHeader__17cScriptPlayerMainPCc);
#ifdef SKIP_ASM
const char* cScriptPlayerMain::GetHeader(const char* pData)
{
    const tInSeqScriptHeader* header = reinterpret_cast<const tInSeqScriptHeader*>(pData);
    if (header->headerSize >= 13) {
        return &header->nextSectionStart;
    }
    return 0;
}
#endif

INCLUDE_ASM("inseq/inseq", GetProjectID__17cScriptPlayerMainPCc);
#ifdef SKIP_ASM
unsigned int cScriptPlayerMain::GetProjectID(const char* pData)
{
    return reinterpret_cast<const tInSeqScriptHeader*>(pData)->projectID;
}
#endif

INCLUDE_ASM("inseq/inseq", GetDataSize__17cScriptPlayerMainPCc);
#ifdef SKIP_ASM
unsigned int cScriptPlayerMain::GetDataSize(const char* pData)
{
    return reinterpret_cast<const tInSeqScriptHeader*>(pData)->size;
}
#endif

INCLUDE_ASM("inseq/inseq", GetNumEntities__17cScriptPlayerMainPCc);
#ifdef SKIP_ASM
int cScriptPlayerMain::GetNumEntities(const char* pData)
{
    return reinterpret_cast<const tInSeqScriptHeader*>(pData)->numEntities;
}
#endif

INCLUDE_ASM("inseq/inseq", GetScriptLength__17cScriptPlayerMain);
#ifdef SKIP_ASM
// The longest of the entities' scripts, in frames; remembered once the script is playing.
int cScriptPlayerMain::GetScriptLength()
{
    if (mScriptLength >= 0) {
        return mScriptLength;
    }
    int scriptLength = 0;
    for (int i = 0; i < mpSystemHeader->numEntities; i++) {
        int entityLength = mpEntityPlayers[i].GetScriptLength();
        if (scriptLength < entityLength) {
            scriptLength = entityLength;
        }
    }
    if (IsPlaying()) {
        mScriptLength = scriptLength;
    }
    return scriptLength;
}
#endif

INCLUDE_ASM("inseq/inseq", GetNumUpdatesToEndLeft__17cScriptPlayerMain);
#ifdef SKIP_ASM
// The updates left before the script's last frame, at the current play speed (rounded up).
int cScriptPlayerMain::GetNumUpdatesToEndLeft()
{
    return (int)EA::Math::fCeil((GetScriptLength() - mCurrFrame) / mPlaySpeed);
}
#endif

INCLUDE_ASM("inseq/inseq", GetInSeqCommInterface__17cScriptPlayerMain);
#ifdef SKIP_ASM
cInSeqComm* cScriptPlayerMain::GetInSeqCommInterface()
{
    if (mpPreviewCommInterface) {
        return mpPreviewCommInterface;
    }
    return mpManager->GetInSeqCommInterface();
}
#endif

INCLUDE_ASM("inseq/inseq", GetEntityScriptData__17cScriptPlayerMainPCci);
#ifdef SKIP_ASM
// The raw data of entity index in a script block: past the block header (its size is the halfword at +2), then
// past index entities.
const char* cScriptPlayerMain::GetEntityScriptData(const char* data, int index)
{
    const char* entity = data + *reinterpret_cast<const unsigned short*>(data + 2);
    while (index != 0) {
        index--;
        entity += cScriptPlayerEntity::GetDataSize(entity);
    }
    return entity;
}
#endif

INCLUDE_ASM("inseq/inseq", DoUpdateFrame__17cScriptPlayerMain);
#ifdef SKIP_ASM
// Runs one frame: starts a new script, advances a playing one, and loops or stops it at its end.
void cScriptPlayerMain::DoUpdateFrame()
{
    if (!IsPlaying() || IsPaused()) {
        return;
    }
    cInSeqComm* comm = GetInSeqCommInterface();
    if (mPlayState == keScriptPlayState_PlayPending) {
        mPlayState = keScriptPlayState_PlayExecuting;
        if (comm != 0) {
            comm->OnInSeqPlay(this);
        }
    }
    if (IsPaused() || !IsPlaying()) {
        return;
    }
    int changed = 0; // the tracks' changed results, collected but never read (as in DoUpdate)
    float length = GetScriptLength();
    bool reachedEnd = false;
    float leftover = 0.0f;
    if (mPlayState == keScriptPlayState_PlayEnding && mCurrFrame >= length) {
        Stop();
        return;
    }
    if (IsFrameDataAvailable()) {
        float speed = mPlaySpeed;
        float delta = speed;
        float prevFrame = mCurrFrame;
        float nextFrame = prevFrame + delta;
        if (mPlayState == keScriptPlayState_PlayEnding) {
            nextFrame = length;
        }
        if (nextFrame >= length) {
            delta = nextFrame - prevFrame;
            reachedEnd = true;
            nextFrame = length;
            leftover = speed - delta;
        }
        mEntityUpdateInProgress = true;
        changed = DoUpdate(nextFrame, prevFrame, delta);
        mEntityUpdateInProgress = false;
    } else {
        if (length == 0.0f) {
            reachedEnd = true;
        }
        mEntityUpdateInProgress = true;
        for (int i = 0; i < GetNumEntities(); i++) {
            mpEntityPlayers[i].SetupPlay();
        }
        for (int j = 0; j < GetNumEntities(); j++) {
            int anyChanged = 0;
            if (mpEntityPlayers[j].ExecutePlay() || changed) {
                anyChanged = 1;
            }
            changed = anyChanged;
        }
        mEntityUpdateInProgress = false;
        mPlayState = keScriptPlayState_Playing;
        if (comm != 0) {
            comm->OnInSeqUpdate(this, 0.0f, 0.0f);
        }
    }
    if (mDoStopInEntityUpdate || mPlayState == keScriptPlayState_PlayEnding) {
        Stop();
        return;
    }
    if (reachedEnd && IsLoopingScript()) {
        int restarted = 0;
        for (int i = 0; i < GetNumEntities(); i++) {
            int anyChanged = 0;
            if (mpEntityPlayers[i].Restart() || restarted) {
                anyChanged = 1;
            }
            restarted = anyChanged;
        }
        mCurrFrame = 0.0f;
        while (leftover > length) {
            leftover -= length;
        }
        if (leftover != 0.0f) {
            mEntityUpdateInProgress = true;
            restarted = DoUpdate(mCurrFrame + leftover, mCurrFrame, leftover);
            mEntityUpdateInProgress = false;
        }
        if (mDoStopInEntityUpdate) {
            Stop();
        }
        return;
    }
    if (mCurrFrame + mPlaySpeed >= length) {
        bool loop = IsLoopingScript();
        if (loop) {
            if (comm != 0) {
                loop = comm->OnInSeqLoop(this);
            }
            if (!IsPlaying() || loop) {
                return;
            }
        }
        mPlayState = keScriptPlayState_PlayEnding;
        if (comm != 0) {
            comm->OnInSeqPlayStopping(this);
        }
    }
}
#endif

INCLUDE_ASM("inseq/inseq", DoUpdate__17cScriptPlayerMainfff);
#ifdef SKIP_ASM
bool cScriptPlayerMain::DoUpdate(float currFrame, float prevFrame, float frameDelta)
{
    mCurrFrame = currFrame;
    bool playing = false;
    bool newFrame = false;
    if (frameDelta > 1.0f) {
        newFrame = true;
    } else {
        int curr = static_cast<int>(currFrame);
        int prev = static_cast<int>(prevFrame);
        if (curr != currFrame) {
            newFrame = prev != curr;
        }
    }
    for (int i = 0; i < mpSystemHeader->numEntities; i++) {
        bool stillPlaying = false;
        if (mpEntityPlayers[i].Update(prevFrame, mCurrFrame, frameDelta, newFrame) || playing) {
            stillPlaying = true;
        }
        playing = stillPlaying;
    }
    cInSeqComm* comm = GetInSeqCommInterface();
    if (comm != 0) {
        comm->OnInSeqUpdate(this, mCurrFrame, frameDelta);
    }
    return playing;
}
#endif

INCLUDE_RODATA("inseq/inseq", _vt$26cScriptPlayerChannelObject);

INCLUDE_RODATA("inseq/inseq", _vt$25cScriptPlayerChannelEvent);

INCLUDE_RODATA("inseq/inseq", _vt$25cScriptPlayerChannelBlock);

INCLUDE_RODATA("inseq/inseq", _vt$26cScriptPlayerChannelSpline);

INCLUDE_ASM("inseq/inseq", GetValue__26cScriptPlayerChannelSpline);
#ifdef SKIP_ASM
void* cScriptPlayerChannelSpline::GetValue()
{
    return &mCurrKeyValue;
}
#endif

INCLUDE_ASM("inseq/inseq", GetCustom__26cScriptPlayerChannelSpline);
#ifdef SKIP_ASM
void* cScriptPlayerChannelSpline::GetCustom()
{
    return (void*)mpCurrKeyCustom;
}
#endif

INCLUDE_ASM("inseq/inseq", GetNextKeyFrame__26cScriptPlayerChannelSpline);
#ifdef SKIP_ASM
int cScriptPlayerChannelSpline::GetNextKeyFrame()
{
    return -1;
}
#endif

INCLUDE_ASM("inseq/inseq", GetType__26cScriptPlayerChannelSpline);
#ifdef SKIP_ASM
int cScriptPlayerChannelSpline::GetType()
{
    return 0;
}
#endif

INCLUDE_ASM("inseq/inseq", GetOwner__26cScriptPlayerChannelSpline);
#ifdef SKIP_ASM
cScriptPlayerEntity* cScriptPlayerChannelSpline::GetOwner()
{
    return mpOwner;
}
#endif

INCLUDE_ASM("inseq/inseq", IsPlaying__26cScriptPlayerChannelSpline);
#ifdef SKIP_ASM
bool cScriptPlayerChannelSpline::IsPlaying()
{
    return mpData != 0;
}
#endif

INCLUDE_ASM("inseq/inseq", GetValue__25cScriptPlayerChannelBlock);
#ifdef SKIP_ASM
void* cScriptPlayerChannelBlock::GetValue()
{
    return &mNumActiveBlocks;
}
#endif

INCLUDE_ASM("inseq/inseq", GetCustom__25cScriptPlayerChannelBlock);
#ifdef SKIP_ASM
void* cScriptPlayerChannelBlock::GetCustom()
{
    return mpActiveBlockList;
}
#endif

INCLUDE_ASM("inseq/inseq", GetType__25cScriptPlayerChannelBlock);
#ifdef SKIP_ASM
int cScriptPlayerChannelBlock::GetType()
{
    return 2;
}
#endif

INCLUDE_ASM("inseq/inseq", GetOwner__25cScriptPlayerChannelBlock);
#ifdef SKIP_ASM
cScriptPlayerEntity* cScriptPlayerChannelBlock::GetOwner()
{
    return mpOwner;
}
#endif

INCLUDE_ASM("inseq/inseq", IsPlaying__25cScriptPlayerChannelBlock);
#ifdef SKIP_ASM
bool cScriptPlayerChannelBlock::IsPlaying()
{
    return mpData != 0;
}
#endif

INCLUDE_ASM("inseq/inseq", GetValue__25cScriptPlayerChannelEvent);
#ifdef SKIP_ASM
void* cScriptPlayerChannelEvent::GetValue()
{
    return &mNumActiveEvents;
}
#endif

INCLUDE_ASM("inseq/inseq", GetCustom__25cScriptPlayerChannelEvent);
#ifdef SKIP_ASM
void* cScriptPlayerChannelEvent::GetCustom()
{
    return mpEventArray;
}
#endif

INCLUDE_ASM("inseq/inseq", GetType__25cScriptPlayerChannelEvent);
#ifdef SKIP_ASM
int cScriptPlayerChannelEvent::GetType()
{
    return 3;
}
#endif

INCLUDE_ASM("inseq/inseq", GetOwner__25cScriptPlayerChannelEvent);
#ifdef SKIP_ASM
cScriptPlayerEntity* cScriptPlayerChannelEvent::GetOwner()
{
    return mpOwner;
}
#endif

INCLUDE_ASM("inseq/inseq", IsPlaying__25cScriptPlayerChannelEvent);
#ifdef SKIP_ASM
bool cScriptPlayerChannelEvent::IsPlaying()
{
    return mpData != 0;
}
#endif

INCLUDE_ASM("inseq/inseq", GetValue__26cScriptPlayerChannelObject);
#ifdef SKIP_ASM
void* cScriptPlayerChannelObject::GetValue()
{
    return &mNumActiveObjects;
}
#endif

INCLUDE_ASM("inseq/inseq", GetCustom__26cScriptPlayerChannelObject);
#ifdef SKIP_ASM
void* cScriptPlayerChannelObject::GetCustom()
{
    return mpActiveObjectList;
}
#endif

INCLUDE_ASM("inseq/inseq", GetType__26cScriptPlayerChannelObject);
#ifdef SKIP_ASM
int cScriptPlayerChannelObject::GetType()
{
    return 1;
}
#endif

INCLUDE_ASM("inseq/inseq", GetOwner__26cScriptPlayerChannelObject);
#ifdef SKIP_ASM
cScriptPlayerEntity* cScriptPlayerChannelObject::GetOwner()
{
    return mpOwner;
}
#endif

INCLUDE_ASM("inseq/inseq", IsPlaying__26cScriptPlayerChannelObject);
#ifdef SKIP_ASM
bool cScriptPlayerChannelObject::IsPlaying()
{
    return mpData != 0;
}
#endif
