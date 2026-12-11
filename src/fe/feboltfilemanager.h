#ifndef FE_FEBOLTFILEMANAGER_H
#define FE_FEBOLTFILEMANAGER_H

#include "common.h"

// One entry of the bolt file index (no source name). Size 0x10.
struct tUnknownBoltIndexNode {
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
    tUnknownBoltIndexNode* allocNode(); // takes the first free entry
    tUnknownBoltIndexNode* getPrevNode(tUnknownBoltIndexNode* node); // the previous entry in the chain
    tUnknownBoltIndexNode* getNextNode(tUnknownBoltIndexNode* node); // the next one
    int getNodeIndex(tUnknownBoltIndexNode* node);                    // the entry's index, or -1
    tUnknownBoltIndexNode* findNode(int first, int second, bool create); // looks a key up
    void freeNode(tUnknownBoltIndexNode* node);                          // returns an entry to the free list
    void reset();                                                     // empties the table
    int getIndexB(int first, int second);             // value B for the key, or -1
    void setIndexB(int first, int second, int value); // sets value B; -1 clears it
    int getIndexA(int first, int second);             // value A
    void setIndexA(int first, int second, int value);

    /* 0x0000 */ tUnknownBoltIndexNode mNodes[400];
    /* 0x1900 */ tUnknownBoltIndexNode* mBuckets[400];
    /* 0x1F40 */ tUnknownBoltIndexNode* mFreeList;
};

// One file slot of the bolt file manager (no source name). Size 0x120; only what decompiled code uses is
// declared.
struct tUnknownBoltFileSlot {
    /* 0x000 */ int mState; // -1, 0, 1 or 2
    /* 0x004 */ char mName[0x100];
    /* 0x104 */ void* mData;
    /* 0x108 */ int Unknown108; // the ASYNCFILE request of a background load
    /* 0x10C */ int Unknown10C; // non-zero to load in the background
    /* 0x110 */ int Unknown110;
    /* 0x114 */ int Unknown114;
    /* 0x118 */ int mSize;
    /* 0x11C */ unsigned int mLastUsed;
};

// The front end's bolt file cache: ten groups of 256 slots (no source name). Only what decompiled code uses
// is declared.
class tUnknownBoltFileManager {
public:
    tUnknownBoltFileManager();
    ~tUnknownBoltFileManager();
    void init(); // empties the slots and the index
    void purge(); // descriptive name
    void unpackSlot(int group, tUnknownBoltFileSlot* slot);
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
    int func_0019E3A8(int group, int slot); // the slot's Unknown114
    bool isLoading(int group, int slot); // descriptive name
    bool isLoaded(int group, int slot); // descriptive name
    char* getFileName(int group, int slot); // the slot's name
    void* getData(int group, int slot); // the slot's data while in state 1
    void* getSlotData(int group, int slot);
    void* takeData(int group, int slot); // takes the slot's data

    /* 0x00000 */ tUnknownBoltFileSlot mSlots[10][256];
    /* 0xB4000 */ int mTotalSize;
    /* 0xB4004 */ int UnknownB4004;
    /* 0xB4008 */ int UnknownB4008[10];
};

// qsort comparators for queueModelFiles and queueTextureFiles.
int compareModelFiles(const void* a, const void* b);
int compareTextureFiles(const void* a, const void* b);

// The index (small data), and the manager (set while it exists).
extern cBoltFileIndexManager* gpBoltFileIndexManager;
extern tUnknownBoltFileManager* gpBoltFileManager;

#endif /* FE_FEBOLTFILEMANAGER_H */
