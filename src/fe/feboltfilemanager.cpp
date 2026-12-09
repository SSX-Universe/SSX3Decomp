#include "common.h"
#include "fe/feboltfilemanager.h"
#include "bx/memman.h"
#include "realmem.h"
#include "asyncfile.h"
#include "refpack.h"
#include "filesys.h"
#include "bx/bx.h"
#include <string.h>
#include <stdlib.h>

cBoltFileIndexManager* D_004A1968 = 0;
tUnknownBoltFileManager* D_004A196C = 0;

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
#ifdef SKIP_ASM
// Releases every slot and deletes the index.
void tUnknownBoltFileManager::func_0019CF40()
{
    for (int group = 0; group < 10; group++) {
        for (int i = 0; i < 256; i++)
            func_0019D4B8(group, i);
        UnknownB4008[group] = 1;
    }
    if (D_004A1968)
        operator delete(D_004A1968);
    D_004A1968 = 0;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019D000__23tUnknownBoltFileManageriP20tUnknownBoltFileSlot);
#ifdef SKIP_ASM
// Unpacks the slot's data into a new buffer.
void tUnknownBoltFileManager::func_0019D000(int group, tUnknownBoltFileSlot* slot)
{
    if (slot && slot->mData) {
        int size = unpacksizez(slot->mData);
        if (size > 0) {
            func_0019D578(group, size);
            char* buffer = new ("UncompressedData", 0x60000000, 0) char[size];
            while (!buffer) {
                MUTEX_lock(&cMemMan::m_mutex);
                MUTEX_unlock(&cMemMan::m_mutex);
                func_0019D738(group, size);
                buffer = new ("UncompressedData", 0x60000000, 0) char[size];
            }
            unpack(slot->mData, buffer);
            if (slot->mData)
                delete[] static_cast<char*>(slot->mData);
            slot->mData = buffer;
            mTotalSize += size - slot->mSize;
            slot->mSize = size;
        }
    }
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019D140__23tUnknownBoltFileManageri);
#ifdef SKIP_ASM
// Loads the least recently used waiting slot, from this group first. 92.57%: register allocation only;
// see docs/problematic_functions.md.
void tUnknownBoltFileManager::func_0019D140(int group)
{
    unsigned int bestUsed = 0;
    int best = -1;
    int bestGroup = group;
    {
        tUnknownBoltFileSlot* file = mSlots[group];
        for (int i = 0; i < 256; i++, file++) {
            if (file->mState == 3) {
                unsigned int used = file->mLastUsed;
                if (bestUsed == 0 || used < bestUsed) {
                    bestUsed = used;
                    best = i;
                }
            }
        }
    }
    if (best == -1) {
        for (int other = 0; other < 10; other++) {
            if (other != group) {
                tUnknownBoltFileSlot* file = mSlots[other];
                for (int i = 0; i < 256; i++, file++) {
                    if (file->mState == 3) {
                        unsigned int used = file->mLastUsed;
                        if (bestUsed == 0 || used < bestUsed) {
                            bestUsed = used;
                            bestGroup = other;
                            best = i;
                        }
                    }
                }
                if (best >= 0)
                    break;
            }
        }
    }
    if (best >= 0)
        func_0019D8B8(bestGroup, best);
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019D250__23tUnknownBoltFileManager);
#ifdef SKIP_ASM
// Finishes the background loads that are done and starts the next waiting one.
void tUnknownBoltFileManager::func_0019D250()
{
    for (int group = 0; group < 10; group++) {
        for (int i = 0; i < 256; i++) {
            tUnknownBoltFileSlot* slot = &mSlots[group][i];
            if (slot->Unknown10C && slot->mState == 2) {
                int status = ASYNCFILE_getstatus(slot->Unknown108);
                if (status == 1) {
                    int size;
                    ASYNCFILE_release(slot->Unknown108, 0, &size);
                    func_0019D000(group, slot);
                    if (!slot->Unknown114)
                        slot->mState = 0;
                    else
                        slot->mState = status;
                    slot->Unknown10C = 0;
                    if (--UnknownB4004 <= 0)
                        func_0019D140(group);
                }
            } else if (UnknownB4004 <= 0 && slot->mState == 3) {
                func_0019D8B8(group, i);
            }
        }
    }
}
#endif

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

INCLUDE_ASM("fe/feboltfilemanager", func_0019D428__23tUnknownBoltFileManageriPCc);
#ifdef SKIP_ASM
// The index of the named file in the group, or -1.
int tUnknownBoltFileManager::func_0019D428(int group, const char* fileName)
{
    for (int i = 0; i < 256; i++) {
        tUnknownBoltFileSlot* file = &mSlots[group][i];
        if (file->mName[0] && strcmp(file->mName, fileName) == 0)
            return i;
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019D4B8__23tUnknownBoltFileManagerii);
#ifdef SKIP_ASM
// Frees a slot.
void tUnknownBoltFileManager::func_0019D4B8(int group, int slot)
{
    tUnknownBoltFileSlot* file = &mSlots[group][slot];
    if (file->mState == 2 && file->Unknown10C) {
        int size;
        ASYNCFILE_release(file->Unknown108, 0, &size);
    }
    mTotalSize -= file->mSize;
    if (file->mData)
        delete[] static_cast<char*>(file->mData);
    file->Unknown110 = -1;
    file->mSize = 0;
    file->mState = 0;
    file->mName[0] = 0;
    file->Unknown108 = 0;
    file->Unknown10C = 0;
    file->Unknown114 = 0;
    file->mData = 0;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019D578__23tUnknownBoltFileManagerii);
#ifdef SKIP_ASM
// Frees idle slots until size more bytes fit, from the other groups first.
void tUnknownBoltFileManager::func_0019D578(int group, int size)
{
    if (mTotalSize + size > 9999999) {
        for (int other = 0; other < 10; other++) {
            if (other != group) {
                for (int i = 0; i < 256; i++) {
                    tUnknownBoltFileSlot* file = &mSlots[other][i];
                    if (file->mData && file->Unknown114 == 0 && file->mState == 0) {
                        func_0019D4B8(other, i);
                        if (mTotalSize + size <= 9999999)
                            return;
                    }
                }
            }
        }
        do {
            int best = -1;
            unsigned int bestUsed = 0;
            for (int i = 0; i < 256; i++) {
                tUnknownBoltFileSlot* file = &mSlots[group][i];
                if (file->mData && file->mState == 0 && file->Unknown114 == 0) {
                    if (best < 0 || file->mLastUsed < bestUsed) {
                        bestUsed = file->mLastUsed;
                        best = i;
                    }
                }
            }
            if (best < 0)
                break;
            func_0019D4B8(group, best);
        } while (mTotalSize + size > 9999999);
    }
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019D738__23tUnknownBoltFileManagerii);
#ifdef SKIP_ASM
// Frees idle slots until size bytes have been released, from the other groups first.
void tUnknownBoltFileManager::func_0019D738(int group, int size)
{
    for (int other = 0; other < 10; other++) {
        if (other != group) {
            for (int i = 0; i < 256; i++) {
                tUnknownBoltFileSlot* file = &mSlots[other][i];
                if (file->mData && file->Unknown114 == 0 && file->mState == 0) {
                    size -= file->mSize;
                    func_0019D4B8(other, i);
                    if (size <= 0)
                        return;
                }
            }
        }
    }
    do {
        int best = -1;
        unsigned int bestUsed = 0;
        for (int i = 0; i < 256; i++) {
            tUnknownBoltFileSlot* file = &mSlots[group][i];
            if (file->mData && file->mState == 0 && file->Unknown114 == 0) {
                if (best < 0 || file->mLastUsed < bestUsed) {
                    bestUsed = file->mLastUsed;
                    best = i;
                }
            }
        }
        if (best < 0)
            break;
        size -= mSlots[group][best].mSize;
        func_0019D4B8(group, best);
    } while (size > 0);
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019D8B8__23tUnknownBoltFileManagerii);
#ifdef SKIP_ASM
// Loads a slot's file, in the background if the slot asks for it.
void tUnknownBoltFileManager::func_0019D8B8(int group, int slot)
{
    tUnknownBoltFileSlot* file = &mSlots[group][slot];
    int size = BXFILE_sizez(file->mName);
    func_0019D578(group, size);
    file->mData = new ("Bolt FileData", 0x60000000, 0) char[size];
    while (!file->mData) {
        MUTEX_lock(&cMemMan::m_mutex);
        MUTEX_unlock(&cMemMan::m_mutex);
        func_0019D738(group, size);
        file->mData = new ("Bolt FileData", 0x60000000, 0) char[size];
    }
    mTotalSize += size;
    if (file->Unknown10C) {
        file->mSize = size;
        file->mState = 2;
        file->Unknown108 = ASYNCFILE_loadat(file->mName, file->mData, size);
        UnknownB4004++;
    } else {
        file->mSize = size;
        FILE_loadatz(file->mName, file->mData, size);
        file->mState = 1;
    }
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019DA10__23tUnknownBoltFileManageriPCciii);
#ifdef SKIP_ASM
// Requests a file for a group; returns its slot index.
int tUnknownBoltFileManager::func_0019DA10(int group, const char* fileName, int arg3, int arg4, int arg5)
{
    int index = func_0019D428(group, fileName);
    if (index >= 0) {
        tUnknownBoltFileSlot* file = &mSlots[group][index];
        if (arg5)
            file->mLastUsed = 0;
        else
            file->mLastUsed = UnknownB4008[group]++;
        if (arg4) {
            if (file->mState == 0)
                file->mState = 1;
        } else {
            file->Unknown10C = 0;
            if (file->mState == 2) {
                int size;
                ASYNCFILE_release(file->Unknown108, 0, &size);
            } else if (file->mState == 3) {
                func_0019D8B8(group, index);
            }
            file->mState = 1;
            file->Unknown108 = -1;
        }
        file->Unknown114++;
    } else {
        index = func_0019D3B0(group);
        tUnknownBoltFileSlot* file = &mSlots[group][index];
        func_0019D4B8(group, index);
        if (arg5)
            file->mLastUsed = 0;
        else
            file->mLastUsed = UnknownB4008[group]++;
        strcpy(file->mName, fileName);
        file->Unknown110 = arg3;
        file->Unknown114++;
        file->Unknown10C = arg4;
        if (!arg5 && (!arg4 || UnknownB4004 <= 0))
            func_0019D8B8(group, index);
        else
            file->mState = 3;
    }
    return index;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019DC20__23tUnknownBoltFileManagerii);
#ifdef SKIP_ASM
// Releases a request for a slot.
void tUnknownBoltFileManager::func_0019DC20(int group, int slot)
{
    tUnknownBoltFileSlot* file = &mSlots[group][slot];
    if (--file->Unknown114 <= 0) {
        if (file->mState == 2) {
            if (ASYNCFILE_getstatus(file->Unknown108) != 1)
                return;
            int size;
            ASYNCFILE_release(file->Unknown108, 0, &size);
            func_0019D000(group, file);
            file->Unknown10C = 0;
            file->mState = 0;
            UnknownB4004--;
        }
        if (!file->mData)
            func_0019D4B8(group, slot);
        else
            file->mState = 0;
    }
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019DD10__FPCvT0);
#ifdef SKIP_ASM
// qsort order over (group << 16) | slot keys: waiting type 8 files not yet stamped come first, by name.
int func_0019DD10(const void* a, const void* b)
{
    int key = *static_cast<const int*>(a);
    tUnknownBoltFileSlot* bank = D_004A196C->mSlots[key >> 16];
    tUnknownBoltFileSlot* first = &bank[key & 0xFFFF];
    tUnknownBoltFileSlot* second = &bank[*static_cast<const int*>(b) & 0xFFFF];
    if (first->mState == 3 && first->Unknown110 == 8 && first->mLastUsed == 0) {
        if (second->mState == first->mState && second->Unknown110 == first->Unknown110 && second->mLastUsed == 0)
            return strcasecmp(first->mName, second->mName);
        return -1;
    }
    if (second->mState == 3 && second->Unknown110 == 8 && second->mLastUsed == 0) {
        if (first->mState == second->mState && first->Unknown110 == second->Unknown110 && first->mLastUsed == 0)
            return strcasecmp(first->mName, second->mName);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019DE18__FPCvT0);
#ifdef SKIP_ASM
// qsort order over (group << 16) | slot keys: waiting type 0xB files not yet stamped come first, by name.
int func_0019DE18(const void* a, const void* b)
{
    int key = *static_cast<const int*>(a);
    tUnknownBoltFileSlot* first = &D_004A196C->mSlots[key >> 16][key & 0xFFFF];
    tUnknownBoltFileSlot* second = &D_004A196C->mSlots[0][*static_cast<const unsigned short*>(b)];
    if (first->mState == 3 && first->Unknown110 == 0xB && first->mLastUsed == 0) {
        if (second->mState == first->mState && second->Unknown110 == first->Unknown110 && second->mLastUsed == 0)
            return strcasecmp(first->mName, second->mName);
        return -1;
    }
    if (second->mState == 3 && second->Unknown110 == 0xB && second->mLastUsed == 0) {
        if (first->mState == second->mState && first->Unknown110 == second->Unknown110 && first->mLastUsed == 0)
            return strcasecmp(first->mName, second->mName);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019DF20__23tUnknownBoltFileManageri);
#ifdef SKIP_ASM
// Stamps the group's waiting type 8 files in name order, starting a load if none is running.
void tUnknownBoltFileManager::func_0019DF20(int group)
{
    int keys[256];
    for (int i = 0; i < 256; i++)
        keys[i] = (group << 16) | i;
    qsort(keys, 256, sizeof(int), func_0019DD10);
    for (int n = 0; n < 256; n++) {
        int index = *reinterpret_cast<unsigned short*>(&keys[n]);
        tUnknownBoltFileSlot* slots = mSlots[group];
        if (slots[index].mLastUsed != 0 || slots[index].Unknown110 != 8)
            break;
        slots[index].mLastUsed = UnknownB4008[group]++;
        if (UnknownB4004 <= 0 && slots[index].mState == 3)
            func_0019D8B8(group, index);
    }
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019E070__23tUnknownBoltFileManageri);
#ifdef SKIP_ASM
// Stamps the group's waiting type 0xB files in name order, starting a load if none is running.
void tUnknownBoltFileManager::func_0019E070(int group)
{
    int keys[256];
    for (int i = 0; i < 256; i++)
        keys[i] = (group << 16) | i;
    qsort(keys, 256, sizeof(int), func_0019DE18);
    for (int n = 0; n < 256; n++) {
        int index = *reinterpret_cast<unsigned short*>(&keys[n]);
        tUnknownBoltFileSlot* slots = mSlots[group];
        if (slots[index].mLastUsed != 0 || slots[index].Unknown110 != 0xB)
            break;
        slots[index].mLastUsed = UnknownB4008[group]++;
        if (UnknownB4004 <= 0 && slots[index].mState == 3)
            func_0019D8B8(group, index);
    }
}
#endif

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

INCLUDE_ASM("fe/feboltfilemanager", func_0019E380__23tUnknownBoltFileManagerii);
#ifdef SKIP_ASM
int tUnknownBoltFileManager::func_0019E380(int group, int slot)
{
    return mSlots[group][slot].Unknown110;
}
#endif

INCLUDE_ASM("fe/feboltfilemanager", func_0019E3A8__23tUnknownBoltFileManagerii);
#ifdef SKIP_ASM
int tUnknownBoltFileManager::func_0019E3A8(int group, int slot)
{
    return mSlots[group][slot].Unknown114;
}
#endif

