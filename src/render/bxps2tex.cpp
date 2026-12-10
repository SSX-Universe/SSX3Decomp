#include "common.h"
#include "bx/memman.h"
#include "render/bxps2tex.h"
#include "realmem.h"
#include "eekernel.h"
#include "eamath.h"
#include "render/ps2scratchpad.h"

// A texture memory DMA packet (0x22 quadwords).

// The bytes a width x height texture level of the given depth takes in GS memory: at least one page, rounded up
// to 256 bytes. No source name; retail has it inlined in every upload and bind packet builder.
static inline int texLevelSize(int width, int height, int depth)
{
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
    if (width >= pageWidth)
        pageWidth = width;
    if (height >= pageHeight)
        pageHeight = height;
    int size = pageWidth * pageHeight * depth / 8;
    size += -size & 0xFF;
    return size;
}

// The same for one mip level of a texture.
static inline int texLevelSize(const tPS2TexInfo* info, int level)
{
    return texLevelSize((1 << info->mTex0.TW) >> level, (1 << info->mTex0.TH) >> level, info->mClutBits);
}

// A GS packet (DMA and GIF tags with their register data) that the texture upload packets chain to.
unsigned long D_0044B200[68] = {
    0x0000000000000000, 0x1100000000000000, 0x0000000000000000, 0x5000000100000000,
    0x1000000000008000, 0x000000000000000E, 0x0000000000000000, 0x1300000000000000,
    0x0000000000000000, 0x0600000000000000, 0x0000000000000000, 0x0000000000000000,
    0x0000000000000000, 0x0000000000000000, 0x0000000000000000, 0x0000000000000000,
    0x0000000000000000, 0x0000000000000000, 0x0000000000000000, 0x0000000000000000,
    0x0000000000000000, 0x0000000000000000, 0x0000000000000000, 0x0000000000000000,
    0x0000000000000000, 0x0000000000000000, 0x0000000000000000, 0x0000000000000000,
    0x0000000000000000, 0x0000000000000000, 0x0000000000000000, 0x0000000000000000,
    0x0000000000000000, 0x0000000000000000, 0x0000000000000000, 0x0000000000000000,
    0x0000000000000000, 0x0000000000000000, 0x0000000000000000, 0x0000000000000000,
    0x0000000000000000, 0x0000000000000000, 0x0000000000000000, 0x0000000000000000,
    0x0000000000000000, 0x0000000000000000, 0x0000000000000000, 0x0000000000000000,
    0x0000000000000000, 0x0000000000000000, 0x0000000000000000, 0x0000000000000000,
    0x0000000000000000, 0x0000000000000000, 0x0000000000000000, 0x0000000000000000,
    0x0000000000000000, 0x0000000000000000, 0x0000000000000000, 0x0600800000000000,
    0x0000000000000000, 0x1100000000000000, 0x0000000000000000, 0x5000000100000000,
    0x1000000000008000, 0x000000000000000E, 0x0000000000000000, 0x1300000000000000
};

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

INCLUDE_ASM("render/bxps2tex", func_003666F8__Fv);
#ifdef SKIP_ASM
// The bytes of scratchpad from D_004A5B84 to its end (retail has this twice).
static inline unsigned int scratchpadBytesLeft()
{
    return D_004A5B84 ? 0x70004000 - reinterpret_cast<unsigned int>(D_004A5B84) : 0;
}

// Resets every texture usage entry to never used: fills the scratchpad with empty entries and DMAs them out.
void func_003666F8()
{
    union {
        unsigned long entries[2];
        u_long128 quad;
    } empty;
    empty.entries[1] = empty.entries[0] = 0xFFFFFFFF;
    u_long128 quad = empty.quad;
    InvalidDCache(gTexUsage, reinterpret_cast<char*>(gTexUsage) + sizeof(gTexUsage) - 1);
    u_long128* out = static_cast<u_long128*>(D_004A5B84);
    for (unsigned int n = scratchpadBytesLeft() / sizeof(u_long128); n != 0; n--) {
        *out++ = quad;
    }
    int count = scratchpadBytesLeft() / sizeof(tUnknownTexUsage);
    int i = 0;
    do {
        if (2000 - i < count) {
            count = 2000 - i;
        }
        func_0038F738(&gTexUsage[i], count * sizeof(tUnknownTexUsage), 2);
        i += count;
    } while (i < 2000);
}
#endif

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
        tUnknownTexUsage* usage = &gTexUsage[entry->mId];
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
            tUnknownTexUsage* usage = &gTexUsage[first->mId];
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
            tUnknownTexUsage* usage = &gTexUsage[last->mId];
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

INCLUDE_ASM("render/bxps2tex", func_003673D0__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::func_003673D0() {}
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

// 99.52%, see docs/problematic_functions.md.
INCLUDE_ASM("render/bxps2tex", AddTexture__10cPS2TexManPCcT1UiUiUi14eGMTexelFormat13eGMClutFormatT114eGMTexLockTypebi);
#ifdef SKIP_ASM
int cPS2TexMan::AddTexture(const char* data, const char* name, unsigned int width, unsigned int height,
                           unsigned int lastLevel, eGMTexelFormat texelFormat, eGMClutFormat clutFormat,
                           const char* clut, eGMTexLockType lock, bool copy, int index)
{
    int id;
    if (index < 0) {
        id = NewNonBindTexID();
    } else {
        NewBindTexID(index);
        id = index;
    }
    tPS2TexInfo* info = TexSlots[id].Info;
    strncpy(info->mName, name, 8);
    info->Unknown00 = copy;
    info->Unknown0C = texelFormat;
    info->Unknown28[0] = -1;
    info->mBlock[0] = -1;
    info->Unknown28[1] = -1;
    info->Unknown24 = lastLevel;
    info->mBlock[1] = -1;
    int psm;
    switch (texelFormat) {
    case 8:
        psm = 1; // PSMCT24
        break;
    case 2:
        psm = 2; // PSMCT16
        break;
    case 9:
    case 10:
        psm = 0x13; // PSMT8
        break;
    case 11:
    case 12:
        psm = 0x14; // PSMT4
        break;
    case 0:
    default:
        psm = 0; // PSMCT32
        break;
    }
    int depth;
    switch (psm) {
    case 0:
    case 1:
    case 0x30:
    case 0x31:
        depth = 32;
        break;
    case 2:
    case 0xA:
    case 0x32:
    case 0x3A:
        depth = 16;
        break;
    case 0x13:
    case 0x1B:
        depth = 8;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        depth = 4;
        break;
    default:
        depth = 0;
        break;
    }
    info->mClutBits = depth;
    if (depth <= 0)
        return -1;

    if (data) {
        int dataSize = 0;
        int memSize = 0;
        for (int level = 0; level <= static_cast<int>(lastLevel); level++) {
            int levelWidth = width >> level;
            int levelHeight = height >> level;
            int size = levelWidth * levelHeight * depth / 8;
            if (size < 0x100)
                size = 0x100;
            dataSize += size;
            memSize += texLevelSize(levelWidth, levelHeight, depth);
        }
        info->Unknown14 = memSize;
        info->mDataSize = dataSize;
        if (info->Unknown00) {
            info->mData = new (name, Unknown1F58 | 0x5000000, 0) char[dataSize];
            MEM_copy(info->mData, data, dataSize);
        } else {
            info->mData = const_cast<char*>(data);
        }
    } else {
        info->mData = 0;
        info->mDataSize = 0;
        info->Unknown14 = texLevelSize(width, height, depth);
    }

    if (clut) {
        int entrySize;
        switch (clutFormat) {
        case 0:
        default:
            entrySize = 0;
            break;
        case 1:
            entrySize = 4;
            break;
        case 2:
            entrySize = 2;
            break;
        }
        if (entrySize) {
            int entries = info->Unknown0C == 11 || info->Unknown0C == 12 ? 0x10 : 0x100;
            if (info->Unknown00) {
                info->mClut = new (name, Unknown1F58 | 0x5000000, 0) char[0x400];
                MEM_copy(info->mClut, clut, entries * entrySize);
            } else {
                info->mClut = const_cast<char*>(clut);
            }
        } else {
            info->mClut = 0;
        }
    } else {
        info->mClut = 0;
    }

    // TEX1: mipmapped textures filter trilinearly with a fixed LOD bias.
    int lcm = 0;
    int l = 0;
    int k = -0xB9;
    int mmin = 5;
    if (lastLevel == 0) {
        lcm = 1;
        l = lastLevel;
        k = 0;
        mmin = 1;
    }
    // TEX0: TBW, PSM, TW, TH, TCC, CPSM, and CLD for the clut formats
    unsigned long* tex0 = reinterpret_cast<unsigned long*>(&info->mTex0);
    int tw = INLINE_intlog2(width - 1);
    int th = INLINE_intlog2(height - 1);
    int cpsm;
    switch (clutFormat) {
    case 0:
    default:
        cpsm = 0;
        break;
    case 1:
        cpsm = 0; // PSMCT32
        break;
    case 2:
        cpsm = 2; // PSMCT16
        break;
    }
    *tex0 =
        (static_cast<unsigned long>((width + 63) >> 6) << 14) | (static_cast<long>(psm) << 20) |
        (static_cast<long>(tw + 1) << 26) | (static_cast<long>(th + 1) << 30) | 0x400000000 |
        (static_cast<long>(cpsm) << 51) | (static_cast<long>(depth <= 8) << 61);
    *reinterpret_cast<unsigned long*>(&info->mTex1) = lcm | (static_cast<long>(lastLevel) << 2) | 0x20 | (mmin << 6) |
                                                      (static_cast<long>(l) << 19) | (static_cast<long>(k) << 32);
    if (lastLevel != 0) {
        // MIPTBP1 and MIPTBP2: the buffer widths of levels 1-6
        info->mMipTbp[0] = (static_cast<unsigned long>((width + 127) >> 7) << 14) |
                           (static_cast<unsigned long>((width + 255) >> 8) << 34) |
                           (static_cast<unsigned long>((width + 511) >> 9) << 54);
        info->mMipTbp[1] = (static_cast<unsigned long>((width + 1023) >> 10) << 14) |
                           (static_cast<unsigned long>((width + 2047) >> 11) << 34) |
                           (static_cast<unsigned long>((width + 4095) >> 12) << 54);
    }

    if (lock == GM_TEXTYPE_LOCKED) {
        int block = mTexMem.func_00366CE0(info->Unknown14, id, -1, -1, true);
        tUnknownTexBlock* entry = &mTexMem.mBlocks[block];
        entry->mFlags |= 2;
        info->Unknown28[0] = entry->mFlags >> 8;
        info->mBlock[0] = block;
    } else if (lock == GM_TEXTYPE_WINDOW) {
        int block = mTexMem.func_00366CE0(info->Unknown14 + 0x2000, id, -1, -1, true);
        tUnknownTexBlock* entry = &mTexMem.mBlocks[block];
        entry->mFlags |= 0x22;
        int tbp = entry->mFlags >> 8;
        info->mBlock[0] = block;
        tbp += -tbp & 0x1F;
        info->Unknown28[0] = tbp;
    }

    if (info->Unknown00) {
        if (info->Unknown0C == 9) {
            if (mTexMem2.mSize < info->Unknown14 && lock == GM_TEXTYPE_DYNAMIC)
                func_00366E90(info);
            else
                info->mTex0.PSM = 0x1B; // PSMT8H
        }
    } else if (info->Unknown0C == 9) {
        info->mTex0.PSM = 0x1B; // PSMT8H
    }
    return id;
}
#endif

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
    q.f = 1.0f;
    p[0] = 0x10000006;         // DMA cnt, 6 quadwords
    p[1] = 0;                  // VIF NOP
    p[2] = 0;                  // VIF NOP
    p[3] = 0x5000000500000000; // VIF DIRECT, 5 quadwords
    p[4] = 0x4400000000000001; // GIF tag: PRIM, RGBAQ, XYZ2, XYZ2
    p[5] = 0x5510;
    p[6] = 0x10E; // PRIM: sprite
    // RGBAQ
    p[7] = static_cast<unsigned long>(static_cast<int>(colour.R * 128.0f)) |
           (static_cast<unsigned long>(static_cast<int>(colour.G * 128.0f)) << 8) |
           (static_cast<unsigned long>(static_cast<int>(colour.B * 128.0f)) << 16) |
           (static_cast<unsigned long>(static_cast<int>(colour.A * 128.0f)) << 24) | (static_cast<unsigned long>(q.i) << 32);
    // XYZ2: the corners, one pixel in from each edge
    p[8] = static_cast<unsigned long>((0x800 - ((1 << info->mTex0.TW) >> 1)) << 4) |
           (static_cast<unsigned long>((0x800 - ((1 << info->mTex0.TH) >> 1)) << 4) << 16) | 0x100000000;
    p[9] = static_cast<unsigned long>((((1 << info->mTex0.TW) >> 1) + 0x801) << 4) |
           (static_cast<unsigned long>((((1 << info->mTex0.TH) >> 1) + 0x801) << 4) << 16) | 0x100000000;
    p[10] = 0x1000000000008001; // GIF tag: 1 A+D register, end of packet
    p[11] = 0xE;
    // SCISSOR_1: inside the border
    {
        unsigned long high = (static_cast<unsigned long>((1 << info->mTex0.TH) - 2) << 48) | 0x100000001;
        p[12] = (static_cast<unsigned long>((1 << info->mTex0.TW) - 2) << 16) | high;
    }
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
// The larger of two ints (no source name; retail needs the level size as one inlined call).
static inline int maxInt(int a, int b)
{
    return a >= b ? a : b;
}

void cPS2TexMan::func_00368170(int id, unsigned long*& chain, unsigned long*& packet)
{
    tPS2TexInfo* info = TexSlots[id].Info;
    int format = info->Unknown0C;
    unsigned long* c = chain;
    int width = 1 << info->mTex0.TW;
    int height = 1 << info->mTex0.TH;
    int psm = info->mTex0.PSM;
    unsigned long* p = packet;
    char* data = static_cast<char*>(info->mData);
    int block = info->Unknown28[0];
    int shift = 8;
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
        int levelWidth = (1 << info->mTex0.TW) >> level;
        int levelHeight = (1 << info->mTex0.TH) >> level;
        int size = maxInt(levelWidth * levelHeight * info->mClutBits / 8, 0x100);
        int pageSize = texLevelSize(info, level);
        *reinterpret_cast<u_long128*>(p) = 0x10000006; // DMA cnt, 6 quadwords; VIF NOP
        p[2] = 0x1000000000000004;                    // GIF tag: 4 A+D registers
        p[3] = 0xE;
        // BITBLTBUF: DBP, DBW, DPSM
        p[4] = (static_cast<unsigned long>(block) << 32) | (static_cast<unsigned long>((width + 63) >> 6) << 48) |
               (static_cast<unsigned long>(psm) << 56);
        p[5] = 0x50;
        p[6] = 0; // TRXPOS
        p[7] = 0x51;
        p[8] = width | (static_cast<unsigned long>(height) << 32); // TRXREG
        p[9] = 0x52;
        p[10] = 0; // TRXDIR: host to local
        p[11] = 0x53;
        int loops = size >> 4;
        if (loops < 1) {
            loops = 1;
        }
        p[12] = loops | 0x800000000000000; // GIF tag: image data
        p[13] = 0;
        int qwc = size >> 4;
        if (qwc < 1) {
            qwc = 1;
        }
        // DMA ref: the level's data
        p[14] = qwc | 0x30000000 | (reinterpret_cast<unsigned long>(data) << 32);
        p[15] = 0;
        p[16] = 0x10000002; // DMA cnt, 2 quadwords
        p[17] = 0;          // VIF NOP
        // GIF tag: 1 A+D register, end of packet after the last level
        p[18] = level == info->Unknown24 ? 0x1000000000008001 : 0x1000000000000001;
        p[19] = 0xE;
        p[20] = 0; // TEXFLUSH
        p[21] = 0x3F;
        data += size;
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

INCLUDE_ASM("render/bxps2tex", func_00368660__10cPS2TexManiiiRPUlRPc);
#ifdef SKIP_ASM
// For each of the two textures (GS contexts 1 and 2) not in GS memory, takes a block (protecting the other
// texture) and queues the pixel upload, and likewise for a palette not in GS memory. When nothing was uploaded
// a no-op DMA tag goes into the chain instead. Then adds each texture's register settings.
void cPS2TexMan::func_00368660(int id, int otherId, int level, unsigned long*& chain, char*& upload)
{
    unsigned long* cur = chain;
    tPS2TexInfo* infos[2];
    if (id < 0 && otherId < 0) {
        return;
    }
    infos[0] = id >= 0 ? TexSlots[id].Info : 0;
    infos[1] = otherId >= 0 ? TexSlots[otherId].Info : 0;
    int sent = 0;
    unsigned long* packet = 0;
    for (int k = 0; k < 2; k++) {
        int slot = otherId;
        if (k == 0) {
            slot = id;
        }
        if (slot < 0) {
            continue;
        }
        int other = id;
        if (k == 0) {
            other = otherId;
        }
        tPS2TexInfo* info = TexSlots[slot].Info;
        tUnknownTexMemMan* mem;
        int shift;
        if (info->Unknown0C == 9) {
            mem = &mTexMem2;
            shift = 2;
        } else {
            mem = &mTexMem;
            shift = 0;
        }
        if (info->Unknown28[0] < 0) {
            Unknown1F4C[k] = -1;
            int block = mem->func_00366CE0(info->Unknown14, slot, other, level, true);
            tUnknownTexBlock* node = &mem->mBlocks[block];
            int flags = node->mFlags;
            info->mBlock[0] = block;
            info->Unknown28[0] = (flags >> 8) << shift;
            if (packet == 0) {
                packet = reinterpret_cast<unsigned long*>(D_004A4474->func_0038F460(upload, -1, 0));
            }
            func_00368170(slot, cur, packet);
            sent = 1;
        }
        if (info->mClut != 0 && info->Unknown28[1] < 0) {
            Unknown1F54 = -1;
            int block = mTexMem.func_00366CE0(static_cast<unsigned int>(info->Unknown0C - 11) < 2 ? 0x100 : 0x400,
                                              slot, other, level, false);
            int* nodeFlags = &mTexMem.mBlocks[block].mFlags;
            int flags = *nodeFlags | 4;
            *nodeFlags = flags;
            info->mBlock[1] = block;
            info->Unknown28[1] = flags >> 8;
            if (packet == 0) {
                packet = reinterpret_cast<unsigned long*>(D_004A4474->func_0038F460(upload, -1, 0));
            }
            func_003684F0(slot, cur, packet);
            sent = 1;
        }
    }
    if (packet != 0) {
        upload = D_004A4474->func_0038F668(reinterpret_cast<char*>(packet), 4);
    }
    if (!sent) {
        cur[0] = 0x10000001;
        cur[1] = 0;
        cur[2] = 0;
        cur[3] = 0x8800ul << 45;
        cur += 4;
    }
    if (id >= 0) {
        func_00368970(id, 0, cur);
    }
    if (otherId >= 0) {
        func_00368970(otherId, 1, cur);
    }
    chain = cur;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_00368970__10cPS2TexManiiRPUl);
#ifdef SKIP_ASM
void cPS2TexMan::func_00368970(int id, int context, unsigned long*& packet)
{
    // The cached id of this context. Retail computes the offset before it loads the packet cursor.
    int offset = context * 4;
    int* slots = Unknown1F4C;
    unsigned long* p = packet;
    int* bound = reinterpret_cast<int*>(reinterpret_cast<char*>(slots) + offset);
    if (*bound != id) {
        *bound = id;
        tPS2TexInfo* info = TexSlots[id].Info;
        int tex0Reg;
        int tex1Reg;
        int mipTbp1Reg;
        int mipTbp2Reg;
        if (context == 0) {
            tex0Reg = 0x6;
            tex1Reg = 0x14;
            mipTbp1Reg = 0x34;
            mipTbp2Reg = 0x36;
        } else {
            tex0Reg = 0x7;
            tex1Reg = 0x15;
            mipTbp1Reg = 0x35;
            mipTbp2Reg = 0x37;
        }
        int shift = info->Unknown0C == 9 ? 6 : 8;
        // TEX1 and TEX0, plus MIPTBP1 for levels 1-3 and MIPTBP2 for levels 4-6.
        int count;
        if (info->Unknown24 >= 4) {
            count = 4;
        } else {
            count = 2;
            if (info->Unknown24 >= 1) {
                count = 3;
            }
        }
        p[0] = (count + 2) | 0x10000000; // DMA cnt
        p[1] = 0;                        // VIF NOP
        p[2] = 0;                        // VIF NOP
        unsigned int direct = (count + 1) | 0x50000000;
        p[3] = static_cast<unsigned long>(direct) << 32; // VIF DIRECT
        p[4] = static_cast<unsigned long>(count | 0x8000) | 0x1000000000000000; // GIF tag: A+D, end of packet
        p[5] = 0xE;
        p += 6;
        if (info->Unknown24 > 0) {
            int tbp1 = info->Unknown28[0] +
                       (texLevelSize(info, 0) >> shift);
            int tbp2 = tbp1 + (texLevelSize(info, 1) >> shift);
            int tbp3 = tbp2 + (texLevelSize(info, 2) >> shift);
            p[0] = info->mMipTbp[0] | (static_cast<unsigned long>(tbp1) | (static_cast<unsigned long>(tbp2) << 20) |
                                       (static_cast<unsigned long>(tbp3) << 40));
            p[1] = mipTbp1Reg;
            p += 2;
            if (info->Unknown24 >= 4) {
                int tbp4 = tbp3 + (texLevelSize(info, 3) >> shift);
                int tbp5 = tbp4 + (texLevelSize(info, 4) >> shift);
                int tbp6 = tbp5 + (texLevelSize(info, 5) >> shift);
                p[0] = info->mMipTbp[1] | (static_cast<unsigned long>(tbp4) | (static_cast<unsigned long>(tbp5) << 20) |
                                           (static_cast<unsigned long>(tbp6) << 40));
                p[1] = mipTbp2Reg;
                p += 2;
            }
        }
        p[0] = *reinterpret_cast<unsigned long*>(&info->mTex1);
        p[1] = tex1Reg;
        int clut = info->Unknown28[1];
        int cbp = 0;
        if (clut >= 0) {
            Unknown1F54 = id;
            cbp = clut;
        }
        p[2] = *reinterpret_cast<unsigned long*>(&info->mTex0) |
               (static_cast<unsigned long>(info->Unknown28[0]) | (static_cast<unsigned long>(cbp) << 37));
        p[3] = tex0Reg;
        p += 4;
    } else if (Unknown1F54 != id) {
        // Already bound: only reload the clut through TEX2.
        tPS2TexInfo* info = TexSlots[id].Info;
        if (info->Unknown28[1] >= 0) {
            Unknown1F54 = id;
            p[0] = 0x10000003;         // DMA cnt, 3 quadwords
            p[1] = 0;                  // VIF NOP
            p[2] = 0;                  // VIF NOP
            p[3] = 0x5000000200000000; // VIF DIRECT, 2 quadwords
            p[4] = 0x1000000000008001; // GIF tag: 1 A+D register, end of packet
            p[5] = 0xE;
            p[6] = *reinterpret_cast<unsigned long*>(&info->mTex0) |
                   (static_cast<unsigned long>(info->Unknown28[1]) << 37);
            p[7] = context == 0 ? 0x16 : 0x17; // TEX2_1 or TEX2_2
            p += 8;
        }
    }
    packet = p;
}
#endif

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

INCLUDE_ASM("render/bxps2tex", func_003691B0__10cPS2TexManii);
#ifdef SKIP_ASM
// Sets the texture function (GS TEX0 TFX) of a texture.
void cPS2TexMan::func_003691B0(int id, int tfx)
{
    if (id != -1) {
        TexSlots[id].Info->mTex0.TFX = tfx;
    }
}
#endif

