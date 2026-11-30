#include "common.h"
#include "bx/memman.h"
#include "render/bxps2tex.h"
#include "realmem.h"
#include "eekernel.h"
#include "eamath.h"

// A texture memory DMA packet (0x22 quadwords).
extern char D_0044B200[];

INCLUDE_ASM("render/bxps2tex", func_00365E40__17tUnknownTexMemManiiP11tPS2TexSlot);
#ifdef SKIP_ASM
void tUnknownTexMemMan::func_00365E40(int base, int size, tPS2TexSlot* slots)
{
    mSize = size;
    mBlocks[0].mFlags = base;
    mBlocks[0].mSize = size;
    mBlocks[0].mPrev = -1;
    mBlocks[0].mNext = -1;
    mBlocks[0].mId = -1;
    for (int i = 1; i < 291; i++) {
        mBlocks[i].mFlags &= ~1;
        mBlocks[i].mNext = i + 1;
    }
    mBlocks[291].mNext = -1;
    for (int j = 0; j < 17; j++) {
        mBucketHeads[j].mNextFree = -1;
        mBucketHeads[j].mPrevFree = -1;
        mFreeHeads[j].mNextFree = -1;
        mFreeHeads[j].mPrevFree = -1;
    }
    mListHead.mNext = 0;
    mListHead.mPrev = -1;
    mListHead.mPrevFree = -1;
    mListHead.mNextFree = -1;
    func_003660A8(0);
    mUnusedHead.mPrev = -1;
    mUnusedHead.mNext = 1;
    mUnusedHead.mPrevFree = -1;
    mUnusedHead.mNextFree = -1;
    mSlots = slots;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00365F68__17tUnknownTexMemMan);
#ifdef SKIP_ASM
void tUnknownTexMemMan::func_00365F68()
{
    SyncDCache(this, reinterpret_cast<char*>(this) + sizeof(mBlockData) - 1);
    mBlocks = static_cast<tUnknownTexBlock*>(func_0038F708(this, sizeof(mBlockData), 2));
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00365FA8__17tUnknownTexMemMan);
#ifdef SKIP_ASM
void tUnknownTexMemMan::func_00365FA8()
{
    InvalidDCache(this, reinterpret_cast<char*>(this) + sizeof(mBlockData) - 1);
    func_0038F738(this, sizeof(mBlockData), 2);
    mBlocks = mBlockData;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00365FE8__17tUnknownTexMemMan);
#ifdef SKIP_ASM
int tUnknownTexMemMan::func_00365FE8()
{
    int block = mUnusedHead.mNext;
    mUnusedHead.mNext = mBlocks[block].mNext;
    return block;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00366008__17tUnknownTexMemMani);
#ifdef SKIP_ASM
void tUnknownTexMemMan::func_00366008(int block)
{
    tUnknownTexBlock* entry = &mBlocks[block];
    int prev = entry->mPrev;
    tUnknownTexBlock* before;
    if (prev < 0) {
        if ((prev & 0x70000000) == 0x10000000)
            before = &mBucketHeads[prev & 0xFFFFFFF];
        else
            before = &mFreeHeads[prev & 0xFFFFFFF];
    } else {
        before = &mBlocks[prev];
    }
    before->mNext = entry->mNext;
    if (entry->mNext >= 0)
        mBlocks[entry->mNext].mPrev = entry->mPrev;
    entry->mNext = mUnusedHead.mNext;
    mUnusedHead.mNext = block;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_003660A8__17tUnknownTexMemMani);
#ifdef SKIP_ASM
// Used blocks are kept in address order, free ones in size order. A head's link holds its bucket with a tag in the
// top bits (0x9 used, 0xA free).
void tUnknownTexMemMan::func_003660A8(int block)
{
    tUnknownTexBlock* entry = &mBlocks[block];
    tUnknownTexBlock* heads;
    int tag;
    if (entry->mFlags & 1) {
        heads = mBucketHeads;
        tag = 0x90000000;
    } else {
        heads = mFreeHeads;
        tag = 0xA0000000;
    }
    int bucket = INLINE_intlog2(entry->mSize) - 6;
    tUnknownTexBlock* head = &heads[bucket];
    int first = head->mNextFree;
    if (first == -1) {
        head->mNextFree = block;
        entry->mPrevFree = bucket | tag;
        entry->mNextFree = first;
        return;
    }
    for (int i = first; i >= 0; i = mBlocks[i].mNextFree) {
        tUnknownTexBlock* cur = &mBlocks[i];
        int next = cur->mNextFree;
        if (next == -1) {
            cur->mNextFree = block;
            entry->mPrevFree = i;
            entry->mNextFree = next;
            return;
        }
        if ((heads == mBucketHeads && cur->mFlags > entry->mFlags) || (heads == mFreeHeads && cur->mSize >= entry->mSize)) {
            int prev = cur->mPrevFree;
            entry->mNextFree = i;
            entry->mPrevFree = prev;
            tUnknownTexBlock* before;
            if (prev < 0) {
                if ((prev & 0x70000000) == 0x10000000)
                    before = &mBucketHeads[prev & 0xFFFFFFF];
                else
                    before = &mFreeHeads[prev & 0xFFFFFFF];
            } else {
                before = &mBlocks[prev];
            }
            before->mNextFree = block;
            mBlocks[entry->mNextFree].mPrevFree = block;
            return;
        }
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00366238__17tUnknownTexMemMani);
#ifdef SKIP_ASM
void tUnknownTexMemMan::func_00366238(int block)
{
    tUnknownTexBlock* entry = &mBlocks[block];
    int prev = entry->mPrevFree;
    tUnknownTexBlock* before;
    if (prev < 0) {
        if ((prev & 0x70000000) == 0x10000000)
            before = &mBucketHeads[prev & 0xFFFFFFF];
        else
            before = &mFreeHeads[prev & 0xFFFFFFF];
    } else {
        before = &mBlocks[prev];
    }
    before->mNextFree = entry->mNextFree;
    if (entry->mNextFree >= 0)
        mBlocks[entry->mNextFree].mPrevFree = entry->mPrevFree;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_003662D0__17tUnknownTexMemManii);
#ifdef SKIP_ASM
void tUnknownTexMemMan::func_003662D0(int block, int size)
{
    tUnknownTexBlock* entry = &mBlocks[block];
    func_00366238(block);
    if (size == entry->mSize || mUnusedHead.mNext == -1) {
        entry->mFlags |= 1;
    } else {
        int rest = func_00365FE8();
        tUnknownTexBlock* split = &mBlocks[rest];
        split->mFlags = entry->mFlags + size;
        split->mSize = entry->mSize - size;
        split->mId = -1;
        split->mPrev = block;
        split->mNext = entry->mNext;
        if (split->mNext >= 0)
            mBlocks[split->mNext].mPrev = rest;
        entry->mNext = rest;
        func_003660A8(rest);
        entry->mSize = size;
        entry->mFlags |= 1;
    }
    func_003660A8(block);
}
#endif

INCLUDE_ASM("render/bxps2tex", func_003663D8__17tUnknownTexMemMani);
#ifdef SKIP_ASM
void tUnknownTexMemMan::func_003663D8(int block)
{
    tUnknownTexBlock* entry = &mBlocks[block];
    int id = entry->mId;
    if (id != 0x7FFFFFFF) {
        tPS2TexInfo* info = mSlots[id].Info;
        if ((entry->mFlags >> 2) & 1) {
            info->Unknown28[1] = -1;
            info->mBlock[1] = -1;
        } else {
            info->Unknown28[0] = -1;
            info->mBlock[0] = -1;
        }
    }
    entry->mFlags &= ~0x3F;
    func_00366238(block);
    func_003660A8(block);
    // Merge with the free neighbours.
    while (true) {
        int prev = entry->mPrev;
        if (prev >= 0 && (mBlocks[prev].mFlags & 1) == 0) {
            block = prev;
            entry = &mBlocks[prev];
        } else if (entry->mNext < 0 || (mBlocks[entry->mNext].mFlags & 1)) {
            break;
        }
        func_00366238(block);
        func_00366238(entry->mNext);
        int next = entry->mNext;
        entry->mSize += mBlocks[next].mSize;
        func_00366008(next);
        func_003660A8(block);
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00366548__17tUnknownTexMemMan);
#ifdef SKIP_ASM
void tUnknownTexMemMan::func_00366548()
{
    int i = mListHead.mNext;
    while (i >= 0) {
        tUnknownTexBlock* entry = &mBlocks[i];
        int next;
        for (next = entry->mNext; next >= 0; next = mBlocks[next].mNext) {
            if (mBlocks[next].mFlags & 1)
                break;
        }
        if (entry->mFlags & 1) {
            if (((entry->mFlags >> 1) & 1) == 0)
                func_003663D8(i);
        }
        i = next;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00366618__17tUnknownTexMemMan);
#ifdef SKIP_ASM
void tUnknownTexMemMan::func_00366618()
{
    int i = mListHead.mNext;
    while (i >= 0) {
        tUnknownTexBlock* entry = &mBlocks[i];
        int next;
        for (next = entry->mNext; next >= 0; next = mBlocks[next].mNext) {
            if (mBlocks[next].mFlags & 1)
                break;
        }
        if (entry->mFlags & 1) {
            if ((entry->mFlags >> 1) & 1)
                entry->mFlags &= ~2;
            func_003663D8(i);
        }
        i = next;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", func_003666F8);

INCLUDE_ASM("render/bxps2tex", func_003667F8__17tUnknownTexMemMani);
#ifdef SKIP_ASM
int tUnknownTexMemMan::func_003667F8(int size)
{
    for (int bucket = INLINE_intlog2(size) - 6; bucket < 17; bucket++) {
        for (int i = mFreeHeads[bucket].mNextFree; i >= 0; i = mBlocks[i].mNextFree) {
            if (mBlocks[i].mSize >= size)
                return i;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00366888__17tUnknownTexMemMan);
#ifdef SKIP_ASM
int tUnknownTexMemMan::func_00366888()
{
    int bestSize = 0;
    int best = -1;
    for (int i = mListHead.mNext; i >= 0; i = mBlocks[i].mNext) {
        if (!(mBlocks[i].mFlags & 1) && mBlocks[i].mSize >= bestSize) {
            bestSize = mBlocks[i].mSize;
            best = i;
        }
    }
    return best;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_003668F8__17tUnknownTexMemManiiii);
#ifdef SKIP_ASM
bool tUnknownTexMemMan::func_003668F8(int size, int id, int id2, int frame)
{
    int bucket = INLINE_intlog2(size) - 6;
    int best = -1;
    int bestCost = 0x7FFFFFFF;
    for (int i = mBucketHeads[bucket].mNextFree; i >= 0; i = mBlocks[i].mNextFree) {
        tUnknownTexBlock* entry = &mBlocks[i];
        int blockSize = entry->mSize;
        if (blockSize < size || ((entry->mFlags >> 1) & 1) || entry->mId == id || entry->mId == id2)
            continue;
        tUnknownTexUsage* usage = &D_0053AB80[entry->mId];
        int cost = frame < usage->Frame ? blockSize * usage->Count : 0;
        if (cost < bestCost) {
            bestCost = cost;
            best = i;
        }
    }
    if (best >= 0) {
        func_003663D8(best);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_003669F0__17tUnknownTexMemManiiii);
#ifdef SKIP_ASM
void tUnknownTexMemMan::func_003669F0(int size, int id, int id2, int frame)
{
    int best = -1;
    int bestCost = 0x7FFFFFFF;
    // The run is [start, end); blocks that are locked or hold id or id2 can't be part of one.
    int start = mListHead.mNext;
    tUnknownTexBlock* first = &mBlocks[start];
    int flags;
    if (start >= 0 && ((flags = first->mFlags) & 1)) {
        do {
            if (((flags >> 1) & 1) == 0 && first->mId != id && first->mId != id2)
                break;
            start = first->mNext;
            first = &mBlocks[start];
        } while (start >= 0 && ((flags = first->mFlags) & 1));
    }
    int end = start;
    tUnknownTexBlock* last = first;
    int total = 0;
    int cost = 0;
    while (end >= 0 && bestCost > 0) {
        if (total >= size) {
            if (cost < bestCost) {
                best = start;
                bestCost = cost;
            }
            total -= first->mSize;
            tUnknownTexUsage* usage = &D_0053AB80[first->mId];
            if ((first->mFlags & 1) && frame < usage->Frame)
                cost -= first->mSize * usage->Count;
            start = first->mNext;
            first = &mBlocks[start];
        } else if ((last->mFlags & 1) && (((last->mFlags >> 1) & 1) || last->mId == id || last->mId == id2)) {
            start = last->mNext;
            first = &mBlocks[start];
            if (start >= 0 && ((flags = first->mFlags) & 1)) {
                do {
                    if (((flags >> 1) & 1) == 0 && first->mId != id && first->mId != id2)
                        break;
                    start = first->mNext;
                    first = &mBlocks[start];
                } while (start >= 0 && ((flags = first->mFlags) & 1));
            }
            end = start;
            last = first;
            total = 0;
            cost = 0;
        } else {
            total += last->mSize;
            tUnknownTexUsage* usage = &D_0053AB80[last->mId];
            if ((last->mFlags & 1) && frame < usage->Frame)
                cost += last->mSize * usage->Count;
            end = last->mNext;
            last = &mBlocks[end];
        }
    }
    if (total >= size && cost < bestCost) {
        best = start;
        bestCost = cost;
    }

    int blocks[292];
    int count = 0;
    int freed = 0;
    for (int i = best; freed < size; i = mBlocks[i].mNext) {
        if (mBlocks[i].mFlags & 1)
            blocks[count++] = i;
        freed += mBlocks[i].mSize;
    }
    for (int j = 0; j < count; j++)
        func_003663D8(blocks[j]);
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00366CE0__17tUnknownTexMemManiiiib);
#ifdef SKIP_ASM
int tUnknownTexMemMan::func_00366CE0(int size, int id, int unknown1, int unknown2, bool align)
{
    if (align)
        size += -size & 0x1FFF;
    if (size <= 0xFF)
        size = 0x100;
    while (true) {
        int block = func_003667F8(size);
        if (block >= 0) {
            func_003662D0(block, size);
            mBlocks[block].mId = id;
            return block;
        }
        if (!func_003668F8(size, id, unknown1, unknown2))
            func_003669F0(size, id, unknown1, unknown2);
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00366DD8__17tUnknownTexMemMani);
#ifdef SKIP_ASM
int tUnknownTexMemMan::func_00366DD8(int id)
{
    for (int i = mListHead.mNext; i >= 0; i = mBlocks[i].mNext) {
        if ((mBlocks[i].mFlags & 1) && mBlocks[i].mId == id)
            return i;
    }
    return -1;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00366E30__17tUnknownTexMemMani);
#ifdef SKIP_ASM
void tUnknownTexMemMan::func_00366E30(int id)
{
    tPS2TexInfo* info = mSlots[id].Info;
    if (info->mBlock[0] >= 0)
        func_003663D8(info->mBlock[0]);
    if (info->mBlock[1] >= 0)
        func_003663D8(info->mBlock[1]);
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00366E90__10cPS2TexManP11tPS2TexInfo);
#ifdef SKIP_ASM
// Uploads each mip level through a temporary buffer.
void cPS2TexMan::func_00366E90(tPS2TexInfo* info)
{
    char* buffer = new ("TempTex", Unknown1F58 ^ 0x100, 0) char[info->mDataSize];
    int width = 1 << info->mTex0.TW;
    int height = 1 << info->mTex0.TH;
    int bits = info->mClutBits;
    char* data = static_cast<char*>(info->mData);
    for (int level = 0; level <= info->Unknown24; level++) {
        int size = width * height * bits / 8;
        if (size <= 0xFF)
            size = 0x100;
        MEM_copy(buffer, data, size);
        func_00390198(width, height, buffer, data);
        data += size;
        width >>= 1;
        height >>= 1;
    }
    delete[] buffer;
    info->Unknown0C = 10;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00366FE0__10cPS2TexMani);
#ifdef SKIP_ASM
void cPS2TexMan::func_00366FE0(int value)
{
    Unknown1F58 = value;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00366FE8__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::func_00366FE8()
{
    Unknown1F58 = 0;
    InitTexInfo();
    for (int i = 1; i >= 0; i--)
        Unknown1F4C[i] = -1;
    Unknown1F54 = -1;
    mTexMem.func_00365E40(0, 0x400000, TexSlots);
    mTexMem2.func_00365E40(0, 0x1000, TexSlots);
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00367078__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::func_00367078()
{
    mTexMem2.func_00366618();
    mTexMem.func_00366618();
    for (int i = 1; i >= 0; i--)
        Unknown1F4C[i] = -1;
    Unknown1F54 = -1;
}
#endif

INCLUDE_ASM("render/bxps2tex", InitTexInfo__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::InitTexInfo()
{
    NumBindTextures = 0;
    NumNonBindTextures = 0;
    MEM_fill(TexSlots, 0, sizeof(TexSlots));
    FreeNonBindSlot = &TexSlots[1500];
    for (int i = 0; i < 499; i++)
        FreeNonBindSlot[i].NextFree = &FreeNonBindSlot[i + 1];
}
#endif

INCLUDE_ASM("render/bxps2tex", NewNonBindTexID__10cPS2TexMan);
#ifdef SKIP_ASM
// Takes a slot off the free list and gives it a new texture record. Returns the slot index.
int cPS2TexMan::NewNonBindTexID()
{
    tPS2TexSlot* slot = FreeNonBindSlot;
    int id = slot - TexSlots;
    FreeNonBindSlot = slot->NextFree;
    NumNonBindTextures++;
    TexSlots[id].Info = new ("NBTexInfo", 0x21000000, 0) tPS2TexInfo;
    return id;
}
#endif

INCLUDE_ASM("render/bxps2tex", DeleteNonBindTexID__10cPS2TexMani);
#ifdef SKIP_ASM
void cPS2TexMan::DeleteNonBindTexID(int id)
{
    delete TexSlots[id].Info;
    TexSlots[id].NextFree = FreeNonBindSlot;
    FreeNonBindSlot = &TexSlots[id];
    NumNonBindTextures--;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00367230__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::func_00367230()
{
    // An empty loop over the 500 non-bind slots; retail keeps it (the body was compiled out).
    for (int i = 499; i >= 0; i--) {
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", NewBindTexID__10cPS2TexMani);
#ifdef SKIP_ASM
void cPS2TexMan::NewBindTexID(int id)
{
    TexSlots[id].Info = new ("BTexInfo", 0x21000000, 0) tPS2TexInfo;
    NumBindTextures++;
}
#endif

INCLUDE_ASM("render/bxps2tex", DeleteBindTexID__10cPS2TexMani);
#ifdef SKIP_ASM
void cPS2TexMan::DeleteBindTexID(int id)
{
    delete TexSlots[id].Info;
    TexSlots[id].Info = 0;
    NumBindTextures--;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00367310__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::func_00367310()
{
    // As func_00367230, over the 1500 bind slots.
    for (int i = 1499; i >= 0; i--) {
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00367340__10cPS2TexManii);
#ifdef SKIP_ASM
void cPS2TexMan::func_00367340(int base, int size)
{
    mTexMem2.func_00365E40(base, size, TexSlots);
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00367360__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::func_00367360()
{
    func_00367230();
    func_00367310();
    mTexMem.func_00366548();
    mTexMem2.func_00366548();
    for (int i = 1; i >= 0; i--)
        Unknown1F4C[i] = -1;
    Unknown1F54 = -1;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_003673D0__Fv);
#ifdef SKIP_ASM
void func_003673D0() {}
#endif

INCLUDE_ASM("render/bxps2tex", func_003673D8__10cPS2TexMani);
#ifdef SKIP_ASM
int cPS2TexMan::func_003673D8(int size)
{
    int block = mTexMem.func_00366CE0(size, -1, -1, -1, true);
    tUnknownTexBlock* entry = &mTexMem.mBlocks[block];
    entry->mFlags |= 0x22;
    entry->mId = 0x7FFFFFFF;
    return entry->mFlags >> 13;
}
#endif

INCLUDE_RODATA("render/bxps2tex", D_00492068);

INCLUDE_RODATA("render/bxps2tex", D_00492078);

INCLUDE_ASM("render/bxps2tex", AddTexture__10cPS2TexManPCcT1UiUiUi14eGMTexelFormat13eGMClutFormatT114eGMTexLockTypebi);

INCLUDE_ASM("render/bxps2tex", func_00367B60__10cPS2TexMani);
#ifdef SKIP_ASM
void cPS2TexMan::func_00367B60(int id)
{
    tPS2TexInfo* info = TexSlots[id].Info;
    if (info->Unknown28[0] != -1) {
        tUnknownTexMemMan* memory = info->Unknown0C != 9 ? &mTexMem : &mTexMem2;
        memory->GetBlock(info->mBlock[0])->mFlags &= ~2;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00367BC0__10cPS2TexMani);
#ifdef SKIP_ASM
void cPS2TexMan::func_00367BC0(int id)
{
    tPS2TexInfo* info = TexSlots[id].Info;
    if (info->Unknown28[0] != -1) {
        tUnknownTexMemMan* memory = info->Unknown0C != 9 ? &mTexMem : &mTexMem2;
        memory->func_003663D8(info->mBlock[0]);
    }
    if (info->Unknown28[1] != -1)
        mTexMem.func_003663D8(info->mBlock[1]);
    if (info->Unknown00) {
        if (info->mData)
            delete[] static_cast<char*>(info->mData);
        if (info->mClut)
            delete[] static_cast<char*>(info->mClut);
    }
    if (id < 1500)
        DeleteBindTexID(id);
    else
        DeleteNonBindTexID(id);
    int none = -1;
    for (int i = 1; i >= 0; i--)
        Unknown1F4C[i] = none;
    Unknown1F54 = -1;
}
#endif

INCLUDE_ASM("render/bxps2tex", AddLockedFrameTexture__10cPS2TexManii14eGMTexelFormat);
#ifdef SKIP_ASM
int cPS2TexMan::AddLockedFrameTexture(int width, int height, eGMTexelFormat texelFormat)
{
    return AddTexture(0, "LockTex", width, height, 0, texelFormat, static_cast<eGMClutFormat>(0), 0,
                      GM_TEXTYPE_WINDOW, false, -1);
}
#endif

INCLUDE_ASM("render/bxps2tex", SetNewTextureData__10cPS2TexManiPCcUiUiUi14eGMTexelFormat13eGMClutFormatT2b);
#ifdef SKIP_ASM
void cPS2TexMan::SetNewTextureData(int id, const char* data, unsigned int width, unsigned int height,
                                   unsigned int depth, eGMTexelFormat texelFormat, eGMClutFormat clutFormat,
                                   const char* clut, bool copy)
{
    tPS2TexInfo* info = TexSlots[id].Info;
    if (copy) {
        if (data)
            MEM_copy(info->mData, data, info->mDataSize);
        if (clut)
            MEM_copy(info->mClut, clut, 4 << info->mClutBits);
    }
    func_00369098(id);
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00367DB8__10cPS2TexManiRPUl);
#ifdef SKIP_ASM
void cPS2TexMan::func_00367DB8(int id, unsigned long*& packet)
{
    tPS2TexInfo* info = TexSlots[id].Info;
    unsigned long* p = packet;
    p[1] = 0;                  // VIF NOP
    p[0] = 0x10000005;         // DMA cnt, 5 quadwords
    p[2] = 0x1100000000000000; // VIF FLUSH
    p[3] = 0x5000000400000000; // VIF DIRECT, 4 quadwords
    p[4] = 0x1000000000008003; // GIF tag: 3 A+D registers, end of packet
    p[5] = 0xE;
    // FRAME_1: FBP, FBW, PSM
    p[6] = static_cast<long>(info->Unknown28[0] >> 5) |
           (static_cast<unsigned long>((1 << info->mTex0.TW) >> 6) << 16) |
           (static_cast<unsigned long>(static_cast<int>(info->mTex0.PSM)) << 24);
    p[7] = 0x4C;
    // SCISSOR_1: the whole texture
    p[8] = (static_cast<unsigned long>((1 << info->mTex0.TW) - 1) << 16) |
           (static_cast<unsigned long>((1 << info->mTex0.TH) - 1) << 48);
    p[9] = 0x40;
    // XYOFFSET_1: the texture centred on the GS's 2048 origin
    p[10] = (static_cast<unsigned long>((0x800 - ((1 << info->mTex0.TW) >> 1)) << 4)) |
            (static_cast<unsigned long>((0x800 - ((1 << info->mTex0.TH) >> 1)) << 4) << 32);
    p[11] = 0x18;
    p += 12;
    packet = p;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00367F18__10cPS2TexManiRC5tARGBRPUl);
#ifdef SKIP_ASM
void cPS2TexMan::func_00367F18(int id, const tARGB& colour, unsigned long*& packet)
{
    tPS2TexInfo* info = TexSlots[id].Info;
    unsigned long* p = packet;
    union {
        float f;
        int i;
    } q;
    p[0] = 0x10000006;         // DMA cnt, 6 quadwords
    p[1] = 0;                  // VIF NOP
    p[2] = 0;                  // VIF NOP
    p[3] = 0x5000000500000000; // VIF DIRECT, 5 quadwords
    p[4] = 0x4400000000000001; // GIF tag: PRIM, RGBAQ, XYZ2, XYZ2
    p[5] = 0x5510;
    p[6] = 0x10E; // PRIM: sprite
    // RGBAQ
    q.f = 1.0f;
    p[7] = static_cast<long>(static_cast<int>(colour.R * 128.0f)) |
           (static_cast<long>(static_cast<int>(colour.G * 128.0f)) << 8) |
           (static_cast<long>(static_cast<int>(colour.B * 128.0f)) << 16) |
           (static_cast<long>(static_cast<int>(colour.A * 128.0f)) << 24) | (static_cast<unsigned long>(q.i) << 32);
    // XYZ2: the corners, one pixel in from each edge
    p[8] = static_cast<unsigned long>((0x800 - ((1 << info->mTex0.TW) >> 1)) << 4) |
           (static_cast<unsigned long>((0x800 - ((1 << info->mTex0.TH) >> 1)) << 4) << 16) | 0x100000000;
    p[9] = static_cast<unsigned long>((((1 << info->mTex0.TW) >> 1) + 0x801) << 4) |
           (static_cast<unsigned long>((((1 << info->mTex0.TH) >> 1) + 0x801) << 4) << 16) | 0x100000000;
    p[10] = 0x1000000000008001; // GIF tag: 1 A+D register, end of packet
    p[11] = 0xE;
    // SCISSOR_1: inside the border
    p[12] = (static_cast<unsigned long>((1 << info->mTex0.TW) - 2) << 16) |
            (static_cast<unsigned long>((1 << info->mTex0.TH) - 2) << 48) | 0x100000001;
    p[13] = 0x40;
    p += 14;
    packet = p;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00368138__10cPS2TexManRPUl);
#ifdef SKIP_ASM
void cPS2TexMan::func_00368138(unsigned long*& packet)
{
    packet[0] = (reinterpret_cast<unsigned long>(D_0044B200) << 32) | 0x30000022;
    packet[1] = 0;
    packet += 2;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00368170__10cPS2TexManiRPUlT2);
#ifdef SKIP_ASM
void cPS2TexMan::func_00368170(int id, unsigned long*& chain, unsigned long*& packet)
{
    tPS2TexInfo* info = TexSlots[id].Info;
    int shift = 8;
    unsigned long* c = chain;
    int format = info->Unknown0C;
    int psm = info->mTex0.PSM;
    int width = 1 << info->mTex0.TW;
    int height = 1 << info->mTex0.TH;
    unsigned long* p = packet;
    char* data = static_cast<char*>(info->mData);
    int block = info->Unknown28[0];
    if (format == 10) {
        psm = 0;
        width >>= 1;
        height >>= 1;
    } else if (format == 9) {
        psm = 0x1B;
        shift = 6;
    } else if (format == 12) {
        psm = 0;
        if (width == height) {
            width = height >> 1;
            height >>= 2;
        } else {
            width >>= 2;
            height >>= 1;
        }
    }
    // One upload per mip level.
    for (int level = 0; level <= info->Unknown24; level++) {
        int depth = info->mClutBits;
        int levelWidth = (1 << info->mTex0.TW) >> level;
        int levelHeight = (1 << info->mTex0.TH) >> level;
        int size = levelWidth * levelHeight * depth / 8;
        int dmaSize = 0x100;
        if (size > 0xFF)
            dmaSize = size;
        int pageWidth;
        int pageHeight;
        switch (depth) {
        case 4:
            pageWidth = 0x80;
            pageHeight = 0x80;
            break;
        case 8:
            pageWidth = 0x80;
            pageHeight = 0x40;
            break;
        case 15:
        case 16:
            pageWidth = 0x40;
            pageHeight = 0x40;
            break;
        case 24:
        case 32:
        default:
            pageWidth = 0x40;
            pageHeight = 0x20;
            break;
        }
        if (levelWidth >= pageWidth)
            pageWidth = levelWidth;
        if (levelHeight >= pageHeight)
            pageHeight = levelHeight;
        int pageSize = pageWidth * pageHeight * depth / 8;
        pageSize += -pageSize & 0xFF;
        int qwc = dmaSize >> 4;
        *reinterpret_cast<u_long128*>(p) = 0x10000006; // DMA cnt, 6 quadwords; VIF NOP
        p[2] = 0x1000000000000004;                    // GIF tag: 4 A+D registers
        p[3] = 0xE;
        // BITBLTBUF: DBP, DBW, DPSM
        p[4] = (static_cast<long>(block) << 32) | (static_cast<long>((width + 63) >> 6) << 48) |
               (static_cast<long>(psm) << 56);
        p[5] = 0x50;
        p[6] = 0; // TRXPOS
        p[7] = 0x51;
        p[8] = width | (static_cast<long>(height) << 32); // TRXREG
        p[9] = 0x52;
        p[10] = 0; // TRXDIR: host to local
        p[11] = 0x53;
        p[12] = (qwc > 0 ? qwc : 1) | 0x800000000000000; // GIF tag: image data
        p[13] = 0;
        // DMA ref: the level's data
        p[14] = (qwc > 0 ? qwc : 1) | 0x30000000 | (reinterpret_cast<unsigned long>(data) << 32);
        p[15] = 0;
        p[16] = 0x10000002; // DMA cnt, 2 quadwords
        p[17] = 0;          // VIF NOP
        // GIF tag: 1 A+D register, end of packet after the last level
        p[18] = level == info->Unknown24 ? 0x1000000000008001 : 0x1000000000000001;
        p[19] = 0xE;
        p[20] = 0; // TEXFLUSH
        p[21] = 0x3F;
        data += dmaSize;
        block += pageSize >> shift;
        width >>= 1;
        height >>= 1;
        p += 22;
    }
    func_00368138(c);
    chain = c;
    packet = p;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_003684F0__10cPS2TexManiRPUlT2);
#ifdef SKIP_ASM
void cPS2TexMan::func_003684F0(int id, unsigned long*& chain, unsigned long*& packet)
{
    tPS2TexInfo* info = TexSlots[id].Info;
    unsigned long* c = chain;
    unsigned long* p = packet;
    int width;
    int height;
    int qwords;
    if (info->Unknown0C == 11 || info->Unknown0C == 12) {
        width = 8;
        height = 2;
        qwords = 0x10;
    } else {
        width = 16;
        height = 16;
        qwords = 0x40;
    }
    p[1] = 0;                  // VIF NOP
    p[0] = 0x10000006;         // DMA cnt, 6 quadwords
    p[2] = 0x1000000000000004; // GIF tag: 4 A+D registers
    p[3] = 0xE;
    p[4] = (static_cast<long>(info->Unknown28[1]) << 32) | 0x1000000000000; // BITBLTBUF: DBP, DBW 1
    p[5] = 0x50;
    p[6] = 0; // TRXPOS
    p[7] = 0x51;
    p[8] = width | (static_cast<long>(height) << 32); // TRXREG
    p[9] = 0x52;
    p[10] = 0; // TRXDIR: host to local
    p[11] = 0x53;
    p[12] = qwords | 0x800000000000000; // GIF tag: image data
    p[13] = 0;
    p[14] = 0x30000000 | qwords | (reinterpret_cast<unsigned long>(info->mClut) << 32); // DMA ref: the clut
    p[15] = 0;
    p[16] = 0x10000002;         // DMA cnt, 2 quadwords
    p[17] = 0;                  // VIF NOP
    p[18] = 0x1000000000008001; // GIF tag: 1 A+D register, end of packet
    p[19] = 0xE;
    p[20] = 0; // TEXFLUSH
    p[21] = 0x3F;
    func_00368138(c);
    chain = c;
    p += 22;
    packet = p;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00368660);

INCLUDE_ASM("render/bxps2tex", func_00368970);

INCLUDE_ASM("render/bxps2tex", func_00369098__10cPS2TexMani);
#ifdef SKIP_ASM
void cPS2TexMan::func_00369098(int id)
{
    tPS2TexInfo* info = TexSlots[id].Info;
    if (info->Unknown28[0] != -1) {
        if (info->Unknown0C != 9)
            mTexMem.func_00366E30(id);
        else
            mTexMem2.func_00366E30(id);
    }
    for (int i = 0; i < 2; i++)
        Unknown1F4C[i] = -1;
    Unknown1F54 = -1;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00369130__10cPS2TexManiiiii);
#ifdef SKIP_ASM
void cPS2TexMan::func_00369130(int id, int mmin, int mmag, int l, int k)
{
    tPS2TexInfo* info = TexSlots[id].Info;
    info->mTex1.L = l;
    info->mTex1.K = k;
    info->mTex1.MMIN = mmin;
    info->mTex1.MMAG = mmag;
}
#endif

