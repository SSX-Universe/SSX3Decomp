#ifndef INSEQ_INSEQ_H
#define INSEQ_INSEQ_H

#include "common.h"
#include "inseq/scriptplayermain.h"

class cInSeqComm;
// A free span of the script heap. The block's memory starts at blockStart.
struct tFreeBlock {
    /* 0x0 */ unsigned int size;
    /* 0x4 */ tFreeBlock* pNext;
    /* 0x8 */ char blockStart;
    /* 0x9 */ char padding[3];
};

// Script memory, carved into free blocks.
class cScriptHeap {
public:
    cScriptHeap(char* heap, int heapSize);
    char* AllocMem(unsigned int size);
    void FreeMem(char* memory);

    /* 0x0 */ char* mpHeap;
    /* 0x4 */ int mHeapSize;
    /* 0x8 */ tFreeBlock* mpTopFreeBlock;
};

// The bytes in front of a heap allocation, which hold its heap (unnamed; see docs/unnamed_symbols.md).
extern int D_004A3488;
// Allocates from a sequencer heap (unnamed; see docs/unnamed_symbols.md).
void* func_00272488(unsigned int size, cScriptHeap& heap);
// Single objects allocated from a sequencer heap.
inline void* operator new(unsigned int size, cScriptHeap& heap) { return func_00272488(size, heap); }

// Arrays allocated from a sequencer heap.
void* operator new[](unsigned int size, cScriptHeap& heap);

// Allocated with the script heap.
class cScriptMemOp {
public:
    static void operator delete(void* memory);
    static void operator delete[](void* memory);
};

// One script slot. The empty base takes 4 bytes on the PS2 (the PSP lays index at 0x0, the player at 0x4).
struct tScriptMainNode : public cScriptMemOp {
    ~tScriptMainNode() {} // retail keeps the element count in front of the array, so it has a destructor

    /* 0x04 */ int index;
    /* 0x08 */ cScriptPlayerMain script;
    /* 0x50 */ tScriptMainNode* pNext;
    /* 0x54 */ tScriptMainNode* pPrev;
};

// The in-game sequencer that runs script players. Only what decompiled code uses is declared.
class cInSeq {
public:
    cInSeq(char* heap, unsigned int heapSize, int maxScripts, cInSeqComm* comm);
    ~cInSeq();
    int ReadyPlayer(const char* script);
    void RecyclePlayer(int playerID);
    void UpdateFrame();
    void Play(int playerID, bool loopScript);
    void Stop(int playerID);
    cScriptPlayerMain* GetPlayer(int playerID);
    // The "All" forms run on every script in use.
    void RecycleAll();
    void Preview(int playerID, cInSeqComm* comm);
    void PlayAll(bool loopScript);
    void StopAll();
    void Pause(int playerID);
    void PauseAll();
    void Resume(int playerID);
    void ResumeAll();
    // These read raw script data.
    static unsigned int GetScriptDataProjectID(const char* pData);
    static unsigned int GetScriptDataSize(const char* pData);
    static int GetScriptDataNumEntities(const char* pData);
    static int GetScriptDataNumEntityVariations(const char* pData, int entity);
    cInSeqComm* GetInSeqCommInterface() { return mpCommInterface; }

    /* 0x00 */ cInSeqComm* mpCommInterface;
    /* 0x04 */ unsigned int mMaxScripts;
    /* 0x08 */ cScriptHeap mHeap;
    /* 0x14 */ tScriptMainNode* mpScriptHeap;
    /* 0x18 */ tScriptMainNode* mpScriptUnused;
    /* 0x1C */ tScriptMainNode* mpScriptUsed;
};

// Two more out-of-line forms of cScriptMemOp::operator delete with no caller (see docs/unnamed_symbols.md).
void func_00272530(void* memory);
void func_00272550(void* memory);

// Raw script data helpers (unnamed; see docs/unnamed_symbols.md).
int func_002743C0(const char* record);
const char* func_00274318(const char* entity, int variation);
const char* func_00274D90(const char* data, int index);

#endif /* INSEQ_INSEQ_H */
