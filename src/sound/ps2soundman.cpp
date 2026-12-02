#include "common.h"
#include "bx/memman.h"
#include "sound/ps2soundman.h"
#include "snd.h"

INCLUDE_ASM("sound/ps2soundman", __16cPS2SoundManager);
#ifdef SKIP_ASM
cPS2SoundManager::cPS2SoundManager()
{
    mSoundHeap = 0;
    mMode = 0;
    mTop = -1;
    mUnusedHead = -1;
    mFreedHead = -1;
    mLoadLimited = 0;
}
#endif

INCLUDE_ASM("sound/ps2soundman", _$_16cPS2SoundManager);
#ifdef SKIP_ASM
cPS2SoundManager::~cPS2SoundManager()
{
    delete[] mSoundHeap;
}
#endif

INCLUDE_ASM("sound/ps2soundman", Init__16cPS2SoundManager14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
void cPS2SoundManager::Init(eSOUNDDEF_MODE mode)
{
    mSoundHeap = new ("mSoundHeap", 0, 0) char[0x32000];
    func_003B5478();
    SetMode(mode);
    func_003B5158(mSoundHeap, 0x32000, 0x80303);
    mUnusedHead = 31;
    mFreedHead = -1;
    for (int i = 31; i >= 0; i--) {
        mBlocks[i].mId = i;
        mBlocks[i].mAddress = -1;
        mBlocks[i].mTop = -1;
        mBlocks[i].mSize = 0;
        mBlocks[i].mState = 0;
        mBlocks[i].mNext = i - 1;
    }
    mLoadLimited = 0;
    int base = 0;
    int size = func_003B5B68(&base);
    mTop = base + size;
}
#endif

INCLUDE_ASM("sound/ps2soundman", SetMode__16cPS2SoundManager14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
eSOUNDMANAGER_SETMODE cPS2SoundManager::SetMode(eSOUNDDEF_MODE mode)
{
    tUnknownSoundSysOptions options;
    func_003B4DD8(&options);
    options.Unknown2A = 36000;
    options.Unknown2C = 24000;
    options.Unknown3F = 0;
    options.Unknown40 = 50;
    options.Unknown41 = 50;
    options.Unknown28 = 20;
    switch (mode) {
    case keSOUNDDEF_MODE_Num:
        if (mMode == 1) {
            return keSOUNDMANAGER_SETMODE_RESTART;
        }
        options.Unknown2E = 16;
        options.Unknown2F = 8;
        options.Unknown30 = 24;
        options.Unknown47 = 4;
        options.Unknown4C = mode;
        options.Unknown4E[0] = 0x28;
        options.Unknown4E[1] = 0x120;
        options.Unknown4E[2] = 0x24;
        options.Unknown49 = 2;
        func_003BC930();
        mMode = 2;
        break;
    case keSOUNDDEF_MODE_DOLBYSURROUND:
        if (mMode == mode) {
            return keSOUNDMANAGER_SETMODE_RESTART;
        }
        options.Unknown2E = 16;
        options.Unknown2F = 8;
        options.Unknown30 = 48;
        options.Unknown49 = 1;
        options.Unknown47 = mode;
        options.Unknown4C = 6;
        options.Unknown4E[0] = 0x48;
        options.Unknown4E[1] = 0x140;
        options.Unknown4E[2] = 0x44;
        options.Unknown4E[3] = 0x28;
        options.Unknown4E[4] = 0x120;
        options.Unknown4E[5] = 0x24;
        mMode = 1;
        break;
    case keSOUNDDEF_MODE_MONO:
    case keSOUNDDEF_MODE_STEREO:
        if (mMode == 2) {
            return keSOUNDMANAGER_SETMODE_RESTART;
        }
        options.Unknown2E = 16;
        options.Unknown2F = 8;
        options.Unknown30 = 48;
        options.Unknown49 = 1;
        options.Unknown47 = 2;
        options.Unknown4C = 3;
        options.Unknown4E[0] = 0x28;
        options.Unknown4E[1] = 0x120;
        options.Unknown4E[2] = 0x24;
        mMode = 1;
        break;
    }
    func_003B4FC0(&options);
    return keSOUNDMANAGER_SETMODE_SUCCESS;
}
#endif

INCLUDE_ASM("sound/ps2soundman", Shutdown__16cPS2SoundManager);
#ifdef SKIP_ASM
void cPS2SoundManager::Shutdown()
{
    func_003B5B20(-1, -1);
    SNDSYS_restore();
    delete[] mSoundHeap;
    mSoundHeap = 0;
}
#endif

INCLUDE_ASM("sound/ps2soundman", Construct__13cSoundManager);
#ifdef SKIP_ASM
cSoundManager* cSoundManager::Construct()
{
    return new ("PS2SoundManager", 0, 0) cPS2SoundManager;
}
#endif

INCLUDE_ASM("sound/ps2soundman", AllocSoundMem__16cPS2SoundManageri);
#ifdef SKIP_ASM
// Reuses a freed block of the same size, splits a bigger one, or takes new memory below mTop. Returns the
// block's id, -1 when there isn't room and -2 while loads are limited.
int cPS2SoundManager::AllocSoundMem(int size)
{
    tUnknownSoundBlock* block;

    if (mFreedHead >= 0) {
        tUnknownSoundBlock* prev = 0;
        block = &mBlocks[mFreedHead];
        for (;;) {
            if (block->mSize == size) {
                block->mState = 2;
                if (prev) {
                    prev->mNext = block->mNext;
                }
                block->mNext = -1;
                return block->mId;
            }
            if (size < block->mSize) {
                tUnknownSoundBlock* split = func_002A92B8();
                int end = block->mTop;
                split->mState = 2;
                split->mNext = -1;
                split->mTop = end;
                split->mAddress = end - size;
                split->mSize = size;
                block->mTop = end - size;
                block->mSize -= size;
                return split->mId;
            }
            if (block->mNext < 0) {
                break;
            }
            prev = block;
            block = &mBlocks[block->mNext];
        }
    }

    int address = 0;
    if (func_003B5B68(&address) < size) {
        return -1;
    }
    if (mLoadLimited) {
        return -2;
    }
    block = func_002A92B8();
    int end = mTop;
    block->mState = 2;
    block->mAddress = end - size;
    block->mNext = -1;
    block->mTop = end;
    block->mSize = size;
    mTop -= size;
    func_003B5B20(-1, mTop);
    return block->mId;
}
#endif

INCLUDE_ASM("sound/ps2soundman", DeallocSoundMem__16cPS2SoundManageri);
#ifdef SKIP_ASM
void cPS2SoundManager::DeallocSoundMem(int soundMemHandle)
{
    tUnknownSoundBlock* block = &mBlocks[soundMemHandle];
    block->mState = 1;

    if (block->mAddress == mTop) {
        func_002A92F8(block);
        int head = mFreedHead;
        if (head >= 0) {
            do {
                tUnknownSoundBlock* next = &mBlocks[head];
                if (next->mAddress != mTop) {
                    break;
                }
                mFreedHead = next->mNext;
                func_002A92F8(next);
                head = mFreedHead;
            } while (head >= 0);
        }
    } else if (mFreedHead < 0) {
        block->mNext = mFreedHead;
        mFreedHead = block->mId;
    } else {
        tUnknownSoundBlock* prev = 0;
        tUnknownSoundBlock* other = &mBlocks[mFreedHead];
        for (;;) {
            if (block->mAddress < other->mAddress) {
                if (prev) {
                    block->mNext = prev->mNext;
                    prev->mNext = block->mId;
                    return;
                }
                block->mNext = mFreedHead;
                mFreedHead = block->mId;
                return;
            }
            if (other->mNext < 0) {
                other->mNext = block->mId;
                block->mNext = -1;
                return;
            }
            prev = other;
            other = &mBlocks[other->mNext];
        }
    }
}
#endif

INCLUDE_ASM("sound/ps2soundman", SetSoundMemLoadLimits__16cPS2SoundManageri);
#ifdef SKIP_ASM
void cPS2SoundManager::SetSoundMemLoadLimits(int soundMemHandle)
{
    mLoadLimited = 1;
    tUnknownSoundBlock* block = &mBlocks[soundMemHandle];
    func_003B5B20(block->mAddress, block->mTop);
}
#endif

INCLUDE_ASM("sound/ps2soundman", RestoreSoundMemLoadLimits__16cPS2SoundManager);
#ifdef SKIP_ASM
void cPS2SoundManager::RestoreSoundMemLoadLimits()
{
    func_003B5B20(-1, mTop);
    mLoadLimited = 0;
}
#endif

INCLUDE_ASM("sound/ps2soundman", func_002A92B8__16cPS2SoundManager);
#ifdef SKIP_ASM
tUnknownSoundBlock* cPS2SoundManager::func_002A92B8()
{
    if (mUnusedHead < 0) {
        return 0;
    }
    tUnknownSoundBlock* block = &mBlocks[mUnusedHead];
    mUnusedHead = block->mNext;
    block->mNext = -1;
    return block;
}
#endif

INCLUDE_ASM("sound/ps2soundman", func_002A92F8__16cPS2SoundManagerP18tUnknownSoundBlock);
#ifdef SKIP_ASM
void cPS2SoundManager::func_002A92F8(tUnknownSoundBlock* block)
{
    mTop = block->mTop;
    block->mAddress = -1;
    block->mTop = -1;
    block->mSize = 0;
    block->mState = 0;
    block->mNext = mUnusedHead;
    mUnusedHead = block->mId;
    if (!mLoadLimited) {
        func_003B5B20(-1, mTop);
    }
}
#endif

INCLUDE_RODATA("sound/ps2soundman", D_00483158);

INCLUDE_RODATA("sound/ps2soundman", D_00483168);

