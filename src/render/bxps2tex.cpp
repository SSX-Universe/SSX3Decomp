#include "common.h"
#include "bx/memman.h"
#include "render/bxps2tex.h"
#include "realmem.h"
#include "eekernel.h"
#include "eamath.h"
#include "render/ps2scratchpad.h"

#ifndef SKIP_ASM
// .sdata: the small literals and file data the asm functions reach by name (strings, words; the C++ bodies
// emit their own). Each object is at most 8 bytes, like everything GCC puts in .sdata.
char D_004A4060[] = "TempTex";
char D_004A4068[] = "LockTex";
unsigned int D_004A4070 = 0x2;
unsigned int D_004A4074 = 0x0;
unsigned int D_004A4078 = 0x0;
unsigned int D_004A407C = 0x2;
unsigned int D_004A4080 = 0x2;
unsigned int D_004A4084 = 0x0;
unsigned int D_004A4088 = 0x1;
unsigned int D_004A408C = 0x20;
unsigned int D_004A4090 = 0x0;
unsigned int D_004A4094 = 0x2;
unsigned int D_004A4098 = 0x20;
unsigned int D_004A409C = 0x0;
unsigned int D_004A40A0 = 0x3;
unsigned int D_004A40A4 = 0x20;
unsigned int D_004A40A8 = 0x0;
unsigned int D_004A40AC = 0x8;
unsigned int D_004A40B0 = 0x20;
unsigned int D_004A40B4 = 0x0;
unsigned int D_004A40B8 = 0x1;
unsigned int D_004A40BC = 0x20;
unsigned int D_004A40C0 = 0x0;
unsigned int D_004A40C4 = 0x2;
unsigned int D_004A40C8 = 0x17;
unsigned int D_004A40CC = 0x1;
unsigned int D_004A40D0 = 0x1;
unsigned int D_004A40D4 = 0x16;
unsigned int D_004A40D8 = 0x1;
unsigned int D_004A40DC = 0x2;
unsigned int D_004A40E0 = 0x14;
unsigned int D_004A40E4 = 0x1;
unsigned int D_004A40E8 = 0x8;
unsigned int D_004A40EC = 0xC;
unsigned int D_004A40F0 = 0x1;
unsigned int D_004A40F4 = 0x5;
unsigned int D_004A40F8 = 0x2;
unsigned int D_004A40FC = 0x1;
unsigned int D_004A4100 = 0x1;
unsigned int D_004A4104 = 0x20;
unsigned int D_004A4108 = 0x0;
unsigned int D_004A410C = 0x2;
unsigned int D_004A4110 = 0x0;
unsigned int D_004A4114 = 0x1;
unsigned int D_004A4118 = 0x13;
unsigned int D_004A411C = 0xA;
unsigned int D_004A4120 = 0x2;
unsigned int D_004A4124 = 0x5;
unsigned int D_004A4128 = 0x5;
unsigned int D_004A412C = 0x2;
unsigned int D_004A4130 = 0x4;
unsigned int D_004A4134 = 0x6;
unsigned int D_004A4138 = 0x0;
unsigned int D_004A413C = 0x2;
unsigned int D_004A4140 = 0xA;
unsigned int D_004A4144 = 0x0;
unsigned int D_004A4148 = 0x8;
unsigned int D_004A414C = 0xC;
unsigned int D_004A4150 = 0x0;
unsigned int D_004A4154 = 0x5;
unsigned int D_004A4158 = 0x0;
unsigned int D_004A415C = 0x2;
unsigned int D_004A4160 = 0x3;
unsigned int D_004A4164 = 0x20;
unsigned int D_004A4168 = 0x0;
unsigned int D_004A416C = 0x2;
unsigned int D_004A4170 = 0x20;
unsigned int D_004A4174 = 0x0;
unsigned int D_004A4178 = 0x1E;
unsigned int D_004A417C = 0x0;
unsigned int D_004A4180 = 0x3;
unsigned int D_004A4184 = 0x5;
unsigned int D_004A4188 = 0x20;
unsigned int D_004A418C = 0x0;
unsigned int D_004A4190 = 0x1;
unsigned int D_004A4194 = 0x20;
unsigned int D_004A4198 = 0x0;
unsigned int D_004A419C = 0x0;
#endif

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
unsigned long gTexUploadPacket[68] = {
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

INCLUDE_ASM("render/bxps2tex", init__10tTexMemManiiP11tPS2TexSlot);
#ifdef SKIP_ASM
void tTexMemMan::init(int base, int size, tPS2TexSlot* slots)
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
    addFreeBlock(0);
    mUnusedHead.mPrev = -1;
    mUnusedHead.mNext = 1;
    mUnusedHead.mPrevFree = -1;
    mUnusedHead.mNextFree = -1;
    mSlots = slots;
}
#endif

INCLUDE_ASM("render/bxps2tex", copyToScratchpad__10tTexMemMan);
#ifdef SKIP_ASM
void tTexMemMan::copyToScratchpad()
{
    SyncDCache(this, reinterpret_cast<char*>(this) + sizeof(mBlockData) - 1);
    mBlocks = static_cast<tTexBlock*>(loadScratchpad(this, sizeof(mBlockData), 2));
}
#endif

INCLUDE_ASM("render/bxps2tex", copyFromScratchpad__10tTexMemMan);
#ifdef SKIP_ASM
void tTexMemMan::copyFromScratchpad()
{
    InvalidDCache(this, reinterpret_cast<char*>(this) + sizeof(mBlockData) - 1);
    storeScratchpad(this, sizeof(mBlockData), 2);
    mBlocks = mBlockData;
}
#endif

INCLUDE_ASM("render/bxps2tex", newBlock__10tTexMemMan);
#ifdef SKIP_ASM
int tTexMemMan::newBlock()
{
    int block = mUnusedHead.mNext;
    mUnusedHead.mNext = mBlocks[block].mNext;
    return block;
}
#endif

INCLUDE_ASM("render/bxps2tex", unlinkBlock__10tTexMemMani);
#ifdef SKIP_ASM
void tTexMemMan::unlinkBlock(int block)
{
    tTexBlock* entry = &mBlocks[block];
    int prev = entry->mPrev;
    tTexBlock* before;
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

INCLUDE_ASM("render/bxps2tex", addFreeBlock__10tTexMemMani);
#ifdef SKIP_ASM
// Used blocks are kept in address order, free ones in size order. A head's link holds its bucket with a tag in the
// top bits (0x9 used, 0xA free).
void tTexMemMan::addFreeBlock(int block)
{
    tTexBlock* entry = &mBlocks[block];
    tTexBlock* heads;
    int tag;
    if (entry->mFlags & 1) {
        heads = mBucketHeads;
        tag = 0x90000000;
    } else {
        heads = mFreeHeads;
        tag = 0xA0000000;
    }
    int bucket = INLINE_intlog2(entry->mSize) - 6;
    tTexBlock* head = &heads[bucket];
    int first = head->mNextFree;
    if (first == -1) {
        head->mNextFree = block;
        entry->mPrevFree = bucket | tag;
        entry->mNextFree = first;
        return;
    }
    for (int i = first; i >= 0; i = mBlocks[i].mNextFree) {
        tTexBlock* cur = &mBlocks[i];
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
            tTexBlock* before;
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

INCLUDE_ASM("render/bxps2tex", unlinkFree__10tTexMemMani);
#ifdef SKIP_ASM
void tTexMemMan::unlinkFree(int block)
{
    tTexBlock* entry = &mBlocks[block];
    int prev = entry->mPrevFree;
    tTexBlock* before;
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

INCLUDE_ASM("render/bxps2tex", splitBlock__10tTexMemManii);
#ifdef SKIP_ASM
void tTexMemMan::splitBlock(int block, int size)
{
    tTexBlock* entry = &mBlocks[block];
    unlinkFree(block);
    if (size == entry->mSize || mUnusedHead.mNext == -1) {
        entry->mFlags |= 1;
    } else {
        int rest = newBlock();
        tTexBlock* split = &mBlocks[rest];
        split->mFlags = entry->mFlags + size;
        split->mSize = entry->mSize - size;
        split->mId = -1;
        split->mPrev = block;
        split->mNext = entry->mNext;
        if (split->mNext >= 0)
            mBlocks[split->mNext].mPrev = rest;
        entry->mNext = rest;
        addFreeBlock(rest);
        entry->mSize = size;
        entry->mFlags |= 1;
    }
    addFreeBlock(block);
}
#endif

INCLUDE_ASM("render/bxps2tex", freeBlock__10tTexMemMani);
#ifdef SKIP_ASM
void tTexMemMan::freeBlock(int block)
{
    tTexBlock* entry = &mBlocks[block];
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
    unlinkFree(block);
    addFreeBlock(block);
    // Merge with the free neighbours.
    while (true) {
        int prev = entry->mPrev;
        if (prev >= 0 && (mBlocks[prev].mFlags & 1) == 0) {
            block = prev;
            entry = &mBlocks[prev];
        } else if (entry->mNext < 0 || (mBlocks[entry->mNext].mFlags & 1)) {
            break;
        }
        unlinkFree(block);
        unlinkFree(entry->mNext);
        int next = entry->mNext;
        entry->mSize += mBlocks[next].mSize;
        unlinkBlock(next);
        addFreeBlock(block);
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", freeUnlocked__10tTexMemMan);
#ifdef SKIP_ASM
void tTexMemMan::freeUnlocked()
{
    int i = mListHead.mNext;
    while (i >= 0) {
        tTexBlock* entry = &mBlocks[i];
        int next;
        for (next = entry->mNext; next >= 0; next = mBlocks[next].mNext) {
            if (mBlocks[next].mFlags & 1)
                break;
        }
        if (entry->mFlags & 1) {
            if (((entry->mFlags >> 1) & 1) == 0)
                freeBlock(i);
        }
        i = next;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", freeAll__10tTexMemMan);
#ifdef SKIP_ASM
void tTexMemMan::freeAll()
{
    int i = mListHead.mNext;
    while (i >= 0) {
        tTexBlock* entry = &mBlocks[i];
        int next;
        for (next = entry->mNext; next >= 0; next = mBlocks[next].mNext) {
            if (mBlocks[next].mFlags & 1)
                break;
        }
        if (entry->mFlags & 1) {
            if ((entry->mFlags >> 1) & 1)
                entry->mFlags &= ~2;
            freeBlock(i);
        }
        i = next;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", resetTextureUsage__Fv);
#ifdef SKIP_ASM
// The bytes of scratchpad from gpScratchpadWork to its end (retail has this twice).
static inline unsigned int scratchpadBytesLeft()
{
    return gpScratchpadWork ? 0x70004000 - reinterpret_cast<unsigned int>(gpScratchpadWork) : 0;
}

// Resets every texture usage entry to never used: fills the scratchpad with empty entries and DMAs them out.
void resetTextureUsage()
{
    union {
        unsigned long entries[2];
        u_long128 quad;
    } empty;
    empty.entries[1] = empty.entries[0] = 0xFFFFFFFF;
    u_long128 quad = empty.quad;
    InvalidDCache(gTexUsage, reinterpret_cast<char*>(gTexUsage) + sizeof(gTexUsage) - 1);
    u_long128* out = static_cast<u_long128*>(gpScratchpadWork);
    for (unsigned int n = scratchpadBytesLeft() / sizeof(u_long128); n != 0; n--) {
        *out++ = quad;
    }
    int count = scratchpadBytesLeft() / sizeof(tTexUsage);
    int i = 0;
    do {
        if (2000 - i < count) {
            count = 2000 - i;
        }
        storeScratchpad(&gTexUsage[i], count * sizeof(tTexUsage), 2);
        i += count;
    } while (i < 2000);
}
#endif

INCLUDE_ASM("render/bxps2tex", findFree__10tTexMemMani);
#ifdef SKIP_ASM
int tTexMemMan::findFree(int size)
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

INCLUDE_ASM("render/bxps2tex", findLargestFree__10tTexMemMan);
#ifdef SKIP_ASM
int tTexMemMan::findLargestFree()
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

INCLUDE_ASM("render/bxps2tex", evictCheapestBlock__10tTexMemManiiii);
#ifdef SKIP_ASM
bool tTexMemMan::evictCheapestBlock(int size, int id, int id2, int frame)
{
    int bucket = INLINE_intlog2(size) - 6;
    int best = -1;
    int bestCost = 0x7FFFFFFF;
    for (int i = mBucketHeads[bucket].mNextFree; i >= 0; i = mBlocks[i].mNextFree) {
        tTexBlock* entry = &mBlocks[i];
        int blockSize = entry->mSize;
        if (blockSize < size || ((entry->mFlags >> 1) & 1) || entry->mId == id || entry->mId == id2)
            continue;
        tTexUsage* usage = &gTexUsage[entry->mId];
        int cost = frame < usage->Frame ? blockSize * usage->Count : 0;
        if (cost < bestCost) {
            bestCost = cost;
            best = i;
        }
    }
    if (best >= 0) {
        freeBlock(best);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("render/bxps2tex", evictCheapestRun__10tTexMemManiiii);
#ifdef SKIP_ASM
void tTexMemMan::evictCheapestRun(int size, int id, int id2, int frame)
{
    int best = -1;
    int bestCost = 0x7FFFFFFF;
    // The run is [start, end); blocks that are locked or hold id or id2 can't be part of one.
    int start = mListHead.mNext;
    tTexBlock* first = &mBlocks[start];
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
    tTexBlock* last = first;
    int total = 0;
    int cost = 0;
    while (end >= 0 && bestCost > 0) {
        if (total >= size) {
            if (cost < bestCost) {
                best = start;
                bestCost = cost;
            }
            total -= first->mSize;
            tTexUsage* usage = &gTexUsage[first->mId];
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
            tTexUsage* usage = &gTexUsage[last->mId];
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
        freeBlock(blocks[j]);
}
#endif

INCLUDE_ASM("render/bxps2tex", allocBlock__10tTexMemManiiiib);
#ifdef SKIP_ASM
int tTexMemMan::allocBlock(int size, int id, int unknown1, int unknown2, bool align)
{
    if (align)
        size += -size & 0x1FFF;
    if (size <= 0xFF)
        size = 0x100;
    while (true) {
        int block = findFree(size);
        if (block >= 0) {
            splitBlock(block, size);
            mBlocks[block].mId = id;
            return block;
        }
        if (!evictCheapestBlock(size, id, unknown1, unknown2))
            evictCheapestRun(size, id, unknown1, unknown2);
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", findBlock__10tTexMemMani);
#ifdef SKIP_ASM
int tTexMemMan::findBlock(int id)
{
    for (int i = mListHead.mNext; i >= 0; i = mBlocks[i].mNext) {
        if ((mBlocks[i].mFlags & 1) && mBlocks[i].mId == id)
            return i;
    }
    return -1;
}
#endif

INCLUDE_ASM("render/bxps2tex", freeTexture__10tTexMemMani);
#ifdef SKIP_ASM
void tTexMemMan::freeTexture(int id)
{
    tPS2TexInfo* info = mSlots[id].Info;
    if (info->mBlock[0] >= 0)
        freeBlock(info->mBlock[0]);
    if (info->mBlock[1] >= 0)
        freeBlock(info->mBlock[1]);
}
#endif

INCLUDE_ASM("render/bxps2tex", UploadMipLevels__10cPS2TexManP11tPS2TexInfo);
#ifdef SKIP_ASM
// Uploads each mip level through a temporary buffer.
void cPS2TexMan::UploadMipLevels(tPS2TexInfo* info)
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
        Swizzle8(width, height, buffer, data);
        data += size;
        width >>= 1;
        height >>= 1;
    }
    delete[] buffer;
    info->Unknown0C = 10;
}
#endif

INCLUDE_ASM("render/bxps2tex", SetTextureMemType__10cPS2TexMani);
#ifdef SKIP_ASM
void cPS2TexMan::SetTextureMemType(int value)
{
    Unknown1F58 = value;
}
#endif

INCLUDE_ASM("render/bxps2tex", Init__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::Init()
{
    Unknown1F58 = 0;
    InitTexInfo();
    for (int i = 1; i >= 0; i--)
        Unknown1F4C[i] = -1;
    Unknown1F54 = -1;
    mTexMem.init(0, 0x400000, TexSlots);
    mTexMem2.init(0, 0x1000, TexSlots);
}
#endif

INCLUDE_ASM("render/bxps2tex", FlushTextureMemory__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::FlushTextureMemory()
{
    mTexMem2.freeAll();
    mTexMem.freeAll();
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

INCLUDE_ASM("render/bxps2tex", ClearTexSlots__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::ClearTexSlots()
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

INCLUDE_ASM("render/bxps2tex", ClearBindSlots__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::ClearBindSlots()
{
    // As ClearTexSlots, over the 1500 bind slots.
    for (int i = 1499; i >= 0; i--) {
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", InitTextureMemory__10cPS2TexManii);
#ifdef SKIP_ASM
void cPS2TexMan::InitTextureMemory(int base, int size)
{
    mTexMem2.init(base, size, TexSlots);
}
#endif

INCLUDE_ASM("render/bxps2tex", Purge__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::Purge()
{
    ClearTexSlots();
    ClearBindSlots();
    mTexMem.freeUnlocked();
    mTexMem2.freeUnlocked();
    for (int i = 1; i >= 0; i--)
        Unknown1F4C[i] = -1;
    Unknown1F54 = -1;
}
#endif

INCLUDE_ASM("render/bxps2tex", func_003673D0__10cPS2TexMan);
#ifdef SKIP_ASM
void cPS2TexMan::func_003673D0() {}
#endif

INCLUDE_ASM("render/bxps2tex", AllocFrameBlock__10cPS2TexMani);
#ifdef SKIP_ASM
int cPS2TexMan::AllocFrameBlock(int size)
{
    int block = mTexMem.allocBlock(size, -1, -1, -1, true);
    tTexBlock* entry = &mTexMem.mBlocks[block];
    entry->mFlags |= 0x22;
    entry->mId = 0x7FFFFFFF;
    return entry->mFlags >> 13;
}
#endif

INCLUDE_RODATA("render/bxps2tex", D_00492068);

INCLUDE_RODATA("render/bxps2tex", D_00492078);

// 99.81%, see docs/problematic_functions.md.
INCLUDE_ASM("render/bxps2tex", AddTexture__10cPS2TexManPCcT1UiUiUi14eGMTexelFormat13eGMClutFormatT114eGMTexLockTypebi);
#ifdef SKIP_ASM
// Bits per texel of a GS pixel format (0 for an unknown one).
static inline int psmDepth(int psm)
{
    switch (psm) {
    case 0:
    case 1:
    case 0x30:
    case 0x31:
        return 32;
    case 2:
    case 0xA:
    case 0x32:
    case 0x3A:
        return 16;
    case 0x13:
    case 0x1B:
        return 8;
    case 0x14:
    case 0x24:
    case 0x2C:
        return 4;
    }
    return 0;
}

// Bytes per clut entry for a clut format (0 when there is no clut).
static inline int clutEntrySize(int format)
{
    switch (format) {
    case 0:
        return 0;
    case 1:
        return 4;
    case 2:
        return 2;
    }
    return 0;
}

// TEX0's CPSM for a clut format: PSMCT32 or PSMCT16.
static inline int clutPsm(int format)
{
    switch (format) {
    case 0:
        return 0;
    case 1:
        return 0;
    case 2:
        return 2;
    }
    return 0;
}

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
    int depth = psmDepth(psm);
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

    int entrySize;
    if (clut && (entrySize = clutEntrySize(clutFormat)) != 0) {
        {
            int entries = info->Unknown0C == 11 || info->Unknown0C == 12 ? 0x10 : 0x100;
            if (info->Unknown00) {
                info->mClut = new (name, Unknown1F58 | 0x5000000, 0) char[0x400];
                MEM_copy(info->mClut, clut, entries * entrySize);
            } else {
                info->mClut = const_cast<char*>(clut);
            }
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
    int cpsm = clutPsm(clutFormat);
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
        int block = mTexMem.allocBlock(info->Unknown14, id, -1, -1, true);
        tTexBlock* entry = &mTexMem.mBlocks[block];
        entry->mFlags |= 2;
        info->Unknown28[0] = entry->mFlags >> 8;
        info->mBlock[0] = block;
    } else if (lock == GM_TEXTYPE_WINDOW) {
        int block = mTexMem.allocBlock(info->Unknown14 + 0x2000, id, -1, -1, true);
        tTexBlock* entry = &mTexMem.mBlocks[block];
        entry->mFlags |= 0x22;
        int tbp = entry->mFlags >> 8;
        info->mBlock[0] = block;
        tbp += -tbp & 0x1F;
        info->Unknown28[0] = tbp;
    }

    if (info->Unknown00) {
        if (info->Unknown0C == 9) {
            if (mTexMem2.mSize < info->Unknown14 && lock == GM_TEXTYPE_DYNAMIC)
                UploadMipLevels(info);
            else
                info->mTex0.PSM = 0x1B; // PSMT8H
        }
    } else if (info->Unknown0C == 9) {
        info->mTex0.PSM = 0x1B; // PSMT8H
    }
    return id;
}
#endif

INCLUDE_ASM("render/bxps2tex", UnlockTexture__10cPS2TexMani);
#ifdef SKIP_ASM
void cPS2TexMan::UnlockTexture(int id)
{
    tPS2TexInfo* info = TexSlots[id].Info;
    if (info->Unknown28[0] != -1) {
        tTexMemMan* memory = info->Unknown0C != 9 ? &mTexMem : &mTexMem2;
        memory->GetBlock(info->mBlock[0])->mFlags &= ~2;
    }
}
#endif

INCLUDE_ASM("render/bxps2tex", RemoveTexture__10cPS2TexMani);
#ifdef SKIP_ASM
void cPS2TexMan::RemoveTexture(int id)
{
    tPS2TexInfo* info = TexSlots[id].Info;
    if (info->Unknown28[0] != -1) {
        tTexMemMan* memory = info->Unknown0C != 9 ? &mTexMem : &mTexMem2;
        memory->freeBlock(info->mBlock[0]);
    }
    if (info->Unknown28[1] != -1)
        mTexMem.freeBlock(info->mBlock[1]);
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
    EvictTexture(id);
}
#endif

INCLUDE_ASM("render/bxps2tex", AddFrameTargetPacket__10cPS2TexManiRPUl);
#ifdef SKIP_ASM
void cPS2TexMan::AddFrameTargetPacket(int id, unsigned long*& packet)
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

INCLUDE_ASM("render/bxps2tex", AddClearPacket__10cPS2TexManiRC5tARGBRPUl);
#ifdef SKIP_ASM
void cPS2TexMan::AddClearPacket(int id, const tARGB& colour, unsigned long*& packet)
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

INCLUDE_ASM("render/bxps2tex", appendUploadPacket__10cPS2TexManRPUl);
#ifdef SKIP_ASM
void cPS2TexMan::appendUploadPacket(unsigned long*& packet)
{
    packet[0] = (reinterpret_cast<unsigned long>(gTexUploadPacket) << 32) | 0x30000022;
    packet[1] = 0;
    packet += 2;
}
#endif

INCLUDE_ASM("render/bxps2tex", AddUploadPacket__10cPS2TexManiRPUlT2);
#ifdef SKIP_ASM
// The larger of two ints (no source name; retail needs the level size as one inlined call).
static inline int maxInt(int a, int b)
{
    return a >= b ? a : b;
}

void cPS2TexMan::AddUploadPacket(int id, unsigned long*& chain, unsigned long*& packet)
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
    appendUploadPacket(c);
    chain = c;
    packet = p;
}
#endif

INCLUDE_ASM("render/bxps2tex", AddClutUploadPacket__10cPS2TexManiRPUlT2);
#ifdef SKIP_ASM
void cPS2TexMan::AddClutUploadPacket(int id, unsigned long*& chain, unsigned long*& packet)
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
    appendUploadPacket(c);
    chain = c;
    p += 22;
    packet = p;
}
#endif

INCLUDE_ASM("render/bxps2tex", EnsureResident__10cPS2TexManiiiRPUlRPc);
#ifdef SKIP_ASM
// For each of the two textures (GS contexts 1 and 2) not in GS memory, takes a block (protecting the other
// texture) and queues the pixel upload, and likewise for a palette not in GS memory. When nothing was uploaded
// a no-op DMA tag goes into the chain instead. Then adds each texture's register settings.
void cPS2TexMan::EnsureResident(int id, int otherId, int level, unsigned long*& chain, char*& upload)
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
        tTexMemMan* mem;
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
            int block = mem->allocBlock(info->Unknown14, slot, other, level, true);
            tTexBlock* node = &mem->mBlocks[block];
            int flags = node->mFlags;
            info->mBlock[0] = block;
            info->Unknown28[0] = (flags >> 8) << shift;
            if (packet == 0) {
                packet = reinterpret_cast<unsigned long*>(SPRMan->GetBuffer(upload, -1, 0));
            }
            AddUploadPacket(slot, cur, packet);
            sent = 1;
        }
        if (info->mClut != 0 && info->Unknown28[1] < 0) {
            Unknown1F54 = -1;
            int block = mTexMem.allocBlock(static_cast<unsigned int>(info->Unknown0C - 11) < 2 ? 0x100 : 0x400,
                                              slot, other, level, false);
            int* nodeFlags = &mTexMem.mBlocks[block].mFlags;
            int flags = *nodeFlags | 4;
            *nodeFlags = flags;
            info->mBlock[1] = block;
            info->Unknown28[1] = flags >> 8;
            if (packet == 0) {
                packet = reinterpret_cast<unsigned long*>(SPRMan->GetBuffer(upload, -1, 0));
            }
            AddClutUploadPacket(slot, cur, packet);
            sent = 1;
        }
    }
    if (packet != 0) {
        upload = SPRMan->FlushTo(reinterpret_cast<char*>(packet), 4);
    }
    if (!sent) {
        cur[0] = 0x10000001;
        cur[1] = 0;
        cur[2] = 0;
        cur[3] = 0x8800ul << 45;
        cur += 4;
    }
    if (id >= 0) {
        AddBindPacket(id, 0, cur);
    }
    if (otherId >= 0) {
        AddBindPacket(otherId, 1, cur);
    }
    chain = cur;
}
#endif

INCLUDE_ASM("render/bxps2tex", AddBindPacket__10cPS2TexManiiRPUl);
#ifdef SKIP_ASM
void cPS2TexMan::AddBindPacket(int id, int context, unsigned long*& packet)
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

INCLUDE_ASM("render/bxps2tex", EvictTexture__10cPS2TexMani);
#ifdef SKIP_ASM
void cPS2TexMan::EvictTexture(int id)
{
    tPS2TexInfo* info = TexSlots[id].Info;
    if (info->Unknown28[0] != -1) {
        if (info->Unknown0C != 9)
            mTexMem.freeTexture(id);
        else
            mTexMem2.freeTexture(id);
    }
    for (int i = 0; i < 2; i++)
        Unknown1F4C[i] = -1;
    Unknown1F54 = -1;
}
#endif

INCLUDE_ASM("render/bxps2tex", SetTextureFilter__10cPS2TexManiiiii);
#ifdef SKIP_ASM
void cPS2TexMan::SetTextureFilter(int id, int mmin, int mmag, int l, int k)
{
    tPS2TexInfo* info = TexSlots[id].Info;
    info->mTex1.L = l;
    info->mTex1.K = k;
    info->mTex1.MMIN = mmin;
    info->mTex1.MMAG = mmag;
}
#endif

INCLUDE_ASM("render/bxps2tex", SetTextureFunction__10cPS2TexManii);
#ifdef SKIP_ASM
// Sets the texture function (GS TEX0 TFX) of a texture.
void cPS2TexMan::SetTextureFunction(int id, int tfx)
{
    if (id != -1) {
        TexSlots[id].Info->mTex0.TFX = tfx;
    }
}
#endif

