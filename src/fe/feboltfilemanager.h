#ifndef FE_FEBOLTFILEMANAGER_H
#define FE_FEBOLTFILEMANAGER_H

#include "common.h"

// One entry of the bolt file index (no source name). Size 0x10.
struct tBoltIndexNode {
    /* 0x0 */ int mKey; // (first << 16) | second; -1 when free
    /* 0x4 */ short mMaskA; // bit n: mValueA is set for n
    /* 0x6 */ short mMaskB;
    /* 0x8 */ short mValueA;
    /* 0xA */ short mValueB;
    /* 0xC */ short mPrev; // entry index, or -1
    /* 0xE */ short mNext;
};

// A hash table of 400 entries chained by index. The name is the retail allocation tag "BoltFileIndexManager".
// Size 0x1F44.
class cBoltFileIndexManager {
public:
    cBoltFileIndexManager();
    tBoltIndexNode* allocNode(); // takes the first free entry
    tBoltIndexNode* getPrevNode(tBoltIndexNode* node); // the previous entry in the chain
    tBoltIndexNode* getNextNode(tBoltIndexNode* node); // the next one
    int getNodeIndex(tBoltIndexNode* node);                    // the entry's index, or -1
    tBoltIndexNode* findNode(int first, int second, bool create); // looks a key up
    void freeNode(tBoltIndexNode* node);                          // returns an entry to the free list
    void reset();                                                     // empties the table
    int getIndexB(int first, int second);             // value B for the key, or -1
    void setIndexB(int first, int second, int value); // sets value B; -1 clears it
    int getIndexA(int first, int second);             // value A
    void setIndexA(int first, int second, int value);

    /* 0x0000 */ tBoltIndexNode mNodes[400];
    /* 0x1900 */ tBoltIndexNode* mBuckets[400];
    /* 0x1F40 */ tBoltIndexNode* mFreeList;
};

// One file slot of the bolt file manager (no type name known). Size 0x120; only what decompiled code uses is
// declared. flags, dataPtr and refCount are the July 17 asserts' names ("mFiles[charID][fileIndex].flags ==
// kBoltFileFlag_Done", "pFile->dataPtr == NULL", "mFiles[charID][fileIndex].refCount == 0"), at the same offsets there.
struct tBoltFileSlot {
    /* 0x000 */ int flags; // -1, 0, 1, 2 or 3
    /* 0x004 */ char mName[0x100];
    /* 0x104 */ void* dataPtr;
    /* 0x108 */ int mRequest; // descriptive name: the ASYNCFILE request of a background load
    /* 0x10C */ int mAsync; // descriptive name: non-zero to load in the background
    /* 0x110 */ int Unknown110;
    /* 0x114 */ int refCount; // requests minus releases; the slot is only freed at 0
    /* 0x118 */ int mSize;
    /* 0x11C */ unsigned int mLastUsed;
};

// The front end's bolt file cache: ten groups of 256 slots (no source name). Only what decompiled code uses
// is declared.
class cFEBoltFileManager {
public:
    cFEBoltFileManager();
    ~cFEBoltFileManager();
    void init(); // empties the slots and the index
    void purge(); // descriptive name
    void unpackSlot(int group, tBoltFileSlot* slot);
    void loadNextSlot(int group);
    void update(); // descriptive name
    int findSlot(int group, const char* fileName); // descriptive name
    void freeSlot(int group, int slot); // descriptive name
    void makeRoom(int group, int size);
    void freeBytes(int group, int size);
    void loadSlot(int group, int slot); // descriptive name
    // Requests a file; returns its slot index.
    int requestFile(int group, const char* fileName, int arg3, int arg4, int arg5); // descriptive name
    void releaseFile(int group, int slot); // descriptive name
    void queueModelFiles(int group);
    void queueTextureFiles(int group);
    int findFreeSlot(int group); // a free slot, else the least recently used idle one, else -1
    bool isGroupIdle(int group); // no slot of the group is in state 2 or -1
    int func_0019E380(int group, int slot); // the slot's Unknown110
    int func_0019E3A8(int group, int slot); // the slot's refCount
    bool isLoading(int group, int slot); // descriptive name
    bool isLoaded(int group, int slot); // descriptive name
    char* getFileName(int group, int slot); // the slot's name
    void* getData(int group, int slot); // the slot's data while in state 1
    void* getSlotData(int group, int slot);
    void* takeData(int group, int slot); // takes the slot's data

    // mFiles, mMemUsed and mNumLoadThreads are the July 17 asserts' names ("mMemUsed + memSize < kMaxMemUsed",
    // "mNumLoadThreads < kMaxLoadThreads"); there they follow the files too.
    /* 0x00000 */ tBoltFileSlot mFiles[10][256];
    /* 0xB4000 */ int mMemUsed;
    /* 0xB4004 */ int mNumLoadThreads; // background loads in flight
    /* 0xB4008 */ int mUseCounter[10]; // descriptive name: per group, the next mLastUsed stamp
};

// qsort comparators for queueModelFiles and queueTextureFiles.
int compareModelFiles(const void* a, const void* b);
int compareTextureFiles(const void* a, const void* b);

// The index (small data), and the manager (set while it exists).
extern cBoltFileIndexManager* gpBoltFileIndexManager;
extern cFEBoltFileManager* gpBoltFileManager;

#endif /* FE_FEBOLTFILEMANAGER_H */
