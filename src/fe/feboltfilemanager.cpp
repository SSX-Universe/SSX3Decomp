#include "common.h"
#include "fe/feboltfilemanager.h"
#include "bx/memman.h"
#include "realmem.h"

INCLUDE_ASM("fe/feboltfilemanager", func_0019C880__21cBoltFileIndexManager);
#ifdef SKIP_ASM
tUnknownBoltIndexNode* cBoltFileIndexManager::func_0019C880()
{
    tUnknownBoltIndexNode* node = mFreeList;
    mFreeList = func_0019C8F8(node);
    node->mNext = -1;
    if (mFreeList)
        mFreeList->mPrev = -1;
    return node;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019C8D0__21cBoltFileIndexManagerP21tUnknownBoltIndexNode);
#ifdef SKIP_ASM
tUnknownBoltIndexNode* cBoltFileIndexManager::func_0019C8D0(tUnknownBoltIndexNode* node)
{
    if (node && node->mPrev >= 0)
        return &mNodes[node->mPrev];
    return 0;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019C8F8__21cBoltFileIndexManagerP21tUnknownBoltIndexNode);
#ifdef SKIP_ASM
tUnknownBoltIndexNode* cBoltFileIndexManager::func_0019C8F8(tUnknownBoltIndexNode* node)
{
    if (node && node->mNext >= 0)
        return &mNodes[node->mNext];
    return 0;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019C920__21cBoltFileIndexManagerP21tUnknownBoltIndexNode);
#ifdef SKIP_ASM
int cBoltFileIndexManager::func_0019C920(tUnknownBoltIndexNode* node)
{
    if (node)
        return node - mNodes;
    return -1;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019C938__21cBoltFileIndexManageriib);
#ifdef SKIP_ASM
tUnknownBoltIndexNode* cBoltFileIndexManager::func_0019C938(int first, int second, bool create)
{
    int key = (first << 16) | second;
    int bucket = key % 400;
    tUnknownBoltIndexNode* prev = 0;
    tUnknownBoltIndexNode* node = mBuckets[bucket];
    while (mFreeList || node) {
        if (!node) {
            if (create) {
                node = func_0019C880();
                node->mPrev = func_0019C920(prev);
                if (prev) {
                    node->mPrev = func_0019C920(prev);
                    prev->mNext = func_0019C920(node);
                } else {
                    node->mPrev = -1;
                    mBuckets[bucket] = node;
                }
                node->mNext = -1;
            }
            break;
        }
        if (node->mKey == key)
            break;
        prev = node;
        node = func_0019C8F8(prev);
    }
    if (node)
        node->mKey = key;
    return node;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019CA70__21cBoltFileIndexManagerP21tUnknownBoltIndexNode);
#ifdef SKIP_ASM
void cBoltFileIndexManager::func_0019CA70(tUnknownBoltIndexNode* node)
{
    if (node) {
        int bucket = node->mKey % 400;
        if (node->mPrev < 0)
            mBuckets[bucket] = func_0019C8F8(node);
        else
            func_0019C8D0(node)->mNext = node->mNext;
        if (node->mNext >= 0)
            func_0019C8F8(node)->mPrev = node->mPrev;
        node->mKey = -1;
        node->mValueB = -1;
        node->mValueA = -1;
        node->mPrev = -1;
        node->mNext = func_0019C920(mFreeList);
        mFreeList = node;
    }
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", __21cBoltFileIndexManager);
#ifdef SKIP_ASM
cBoltFileIndexManager::cBoltFileIndexManager()
{
    func_0019CB60();
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019CB60__21cBoltFileIndexManager);
#ifdef SKIP_ASM
void cBoltFileIndexManager::func_0019CB60()
{
    MEM_fill(mNodes, 0xFFFFFFFF, sizeof(mNodes));
    MEM_fill(mBuckets, 0, sizeof(mBuckets));
    mFreeList = mNodes;
    for (int i = 0; i < 400; i++) {
        mNodes[i].mNext = i + 1;
        mNodes[i].mPrev = i - 1;
        mNodes[i].mMaskA = 0;
        mNodes[i].mMaskB = 0;
    }
    mNodes[399].mNext = -1;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019CBE0__21cBoltFileIndexManagerii);
#ifdef SKIP_ASM
int cBoltFileIndexManager::func_0019CBE0(int first, int second)
{
    tUnknownBoltIndexNode* node = func_0019C938(first, second, false);
    if (node && ((node->mMaskB >> first) & 1))
        return node->mValueB;
    return -1;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019CC30__21cBoltFileIndexManageriii);
#ifdef SKIP_ASM
void cBoltFileIndexManager::func_0019CC30(int first, int second, int value)
{
    tUnknownBoltIndexNode* node = func_0019C938(first, second, value != -1);
    if (node) {
        if (value < 0) {
            if ((node->mMaskB >> first) & 1) {
                node->mMaskB &= ~(1 << first);
                if (node->mMaskB == 0 && node->mValueA < 0)
                    func_0019CA70(node);
            }
        } else {
            node->mValueB = value;
            node->mMaskB |= 1 << first;
        }
    }
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019CCE8__21cBoltFileIndexManagerii);
#ifdef SKIP_ASM
int cBoltFileIndexManager::func_0019CCE8(int first, int second)
{
    tUnknownBoltIndexNode* node = func_0019C938(first, second, false);
    if (node && ((node->mMaskA >> first) & 1))
        return node->mValueA;
    return -1;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019CD38__21cBoltFileIndexManageriii);
#ifdef SKIP_ASM
void cBoltFileIndexManager::func_0019CD38(int first, int second, int value)
{
    tUnknownBoltIndexNode* node = func_0019C938(first, second, value != -1);
    if (node) {
        if (value < 0) {
            if ((node->mMaskA >> first) & 1) {
                node->mMaskA &= ~(1 << first);
                if (node->mMaskA == 0 && node->mValueB < 0)
                    func_0019CA70(node);
            }
        } else {
            node->mValueA = value;
            node->mMaskA |= 1 << first;
        }
    }
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", __23tUnknownBoltFileManager);
#ifdef SKIP_ASM
tUnknownBoltFileManager::tUnknownBoltFileManager()
{
    D_004A196C = this;
    func_0019CE68();
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", _$_23tUnknownBoltFileManager);
#ifdef SKIP_ASM
tUnknownBoltFileManager::~tUnknownBoltFileManager()
{
    D_004A196C = 0;
    func_0019CF40();
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019CE68__23tUnknownBoltFileManager);
#ifdef SKIP_ASM
void tUnknownBoltFileManager::func_0019CE68()
{
    for (int group = 0; group < 10; group++) {
        for (int i = 0; i < 256; i++) {
            tUnknownBoltFileSlot* slot = &mSlots[group][i];
            slot->mState = 0;
            slot->mName[0] = 0;
            slot->mData = 0;
            slot->mSize = 0;
            slot->Unknown108 = 0;
            slot->Unknown114 = 0;
            slot->Unknown110 = -1;
        }
        UnknownB4008[group] = 1;
    }
    UnknownB4004 = 0;
    mTotalSize = 0;
    if (!D_004A1968)
        D_004A1968 = new ("BoltFileIndexManager", 0, 0) cBoltFileIndexManager;
    else
        D_004A1968->func_0019CB60();
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019CF40__23tUnknownBoltFileManager);

INCLUDE_ASM("fe/feboltfilemanager", func_0019D000);

INCLUDE_ASM("fe/feboltfilemanager", func_0019D140);

INCLUDE_ASM("fe/feboltfilemanager", func_0019D250);

INCLUDE_ASM("fe/feboltfilemanager", func_0019D3B0__23tUnknownBoltFileManageri);
#ifdef SKIP_ASM
int tUnknownBoltFileManager::func_0019D3B0(int group)
{
    tUnknownBoltFileSlot* slots = mSlots[group];
    unsigned int bestUsed = 0;
    int best = -1;
    for (int i = 0; i < 256; i++) {
        if (slots[i].mState == 0) {
            if (!slots[i].mData)
                return i;
            if (best < 0 || slots[i].mLastUsed < bestUsed) {
                bestUsed = slots[i].mLastUsed;
                best = i;
            }
        }
    }
    return best;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019D428);

INCLUDE_ASM("fe/feboltfilemanager", func_0019D4B8);

INCLUDE_ASM("fe/feboltfilemanager", func_0019D578);

INCLUDE_ASM("fe/feboltfilemanager", func_0019D738);

INCLUDE_ASM("fe/feboltfilemanager", func_0019D8B8);

INCLUDE_ASM("fe/feboltfilemanager", func_0019DA10__23tUnknownBoltFileManageriPCciii);

INCLUDE_ASM("fe/feboltfilemanager", func_0019DC20__23tUnknownBoltFileManagerii);

INCLUDE_ASM("fe/feboltfilemanager", func_0019DD10);

INCLUDE_ASM("fe/feboltfilemanager", func_0019DE18);

INCLUDE_ASM("fe/feboltfilemanager", func_0019DF20);

INCLUDE_ASM("fe/feboltfilemanager", func_0019E070);

INCLUDE_ASM("fe/feboltfilemanager", func_0019E1C0__23tUnknownBoltFileManageri);
#ifdef SKIP_ASM
bool tUnknownBoltFileManager::func_0019E1C0(int group)
{
    for (int i = 0; i < 256; i++) {
        if (static_cast<unsigned int>(mSlots[group][i].mState) >= 2)
            return false;
    }
    return true;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019E208__23tUnknownBoltFileManagerii);
#ifdef SKIP_ASM
bool tUnknownBoltFileManager::func_0019E208(int group, int slot)
{
    return mSlots[group][slot].mState == 2;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019E238__23tUnknownBoltFileManagerii);
#ifdef SKIP_ASM
bool tUnknownBoltFileManager::func_0019E238(int group, int slot)
{
    return mSlots[group][slot].mState == 1;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019E268__23tUnknownBoltFileManagerii);
#ifdef SKIP_ASM
char* tUnknownBoltFileManager::func_0019E268(int group, int slot)
{
    if (mSlots[group][slot].mState == -1)
        return 0;
    return mSlots[group][slot].mName;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019E2B0__23tUnknownBoltFileManagerii);
#ifdef SKIP_ASM
void* tUnknownBoltFileManager::func_0019E2B0(int group, int slot)
{
    if (mSlots[group][slot].mState != 1)
        return 0;
    return mSlots[group][slot].mData;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019E2F0__23tUnknownBoltFileManagerii);
#ifdef SKIP_ASM
void* tUnknownBoltFileManager::func_0019E2F0(int group, int slot)
{
    if (mSlots[group][slot].mState != 1)
        return 0;
    return mSlots[group][slot].mData;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019E330__23tUnknownBoltFileManagerii);
#ifdef SKIP_ASM
void* tUnknownBoltFileManager::func_0019E330(int group, int slot)
{
    void* data = mSlots[group][slot].mData;
    mSlots[group][slot].mData = 0;
    mTotalSize -= mSlots[group][slot].mSize;
    mSlots[group][slot].mSize = 0;
    return data;
}
#endif

INCLUDE_RODATA("fe/feboltfilemanager", D_004609C0);

INCLUDE_RODATA("fe/feboltfilemanager", D_004609D8);

INCLUDE_RODATA("fe/feboltfilemanager", D_004609F0);
