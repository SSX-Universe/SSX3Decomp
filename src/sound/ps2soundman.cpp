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
    SNDSYS_vectortoreal();
    SetMode(mode);
    SNDSYSI_init(mSoundHeap, 0x32000, 0x80303);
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
    SNDSYSOPTS options;
    SNDSYS_getopts(&options);
    options.set.outputrate = 36000;
    options.set.outputrateiopcpu = 24000;
    options.set.loadiopmodules = 0;
    options.set.resamplequality = 50;
    options.set.iopcpuresamplequality = 50;
    options.set.maxbanks = 20;
    switch (mode) {
    case keSOUNDDEF_MODE_Num:
        if (mMode == 1) {
            return keSOUNDMANAGER_SETMODE_RESTART;
        }
        options.set.voicesmaincpu = 16;
        options.set.voicesiopcpu = 8;
        options.set.voicesspu = 24;
        options.set.outputchannels = 4;
        options.set.numrendermodes = mode;
        options.set.rendermode[0] = 0x28;
        options.set.rendermode[1] = 0x120;
        options.set.rendermode[2] = 0x24;
        options.set.outputspdifmode = 2;
        func_003BC930();
        mMode = 2;
        break;
    case keSOUNDDEF_MODE_DOLBYSURROUND:
        if (mMode == mode) {
            return keSOUNDMANAGER_SETMODE_RESTART;
        }
        options.set.voicesmaincpu = 16;
        options.set.voicesiopcpu = 8;
        options.set.voicesspu = 48;
        options.set.outputspdifmode = 1;
        options.set.outputchannels = mode;
        options.set.numrendermodes = 6;
        options.set.rendermode[0] = 0x48;
        options.set.rendermode[1] = 0x140;
        options.set.rendermode[2] = 0x44;
        options.set.rendermode[3] = 0x28;
        options.set.rendermode[4] = 0x120;
        options.set.rendermode[5] = 0x24;
        mMode = 1;
        break;
    case keSOUNDDEF_MODE_MONO:
    case keSOUNDDEF_MODE_STEREO:
        if (mMode == 2) {
            return keSOUNDMANAGER_SETMODE_RESTART;
        }
        options.set.voicesmaincpu = 16;
        options.set.voicesiopcpu = 8;
        options.set.voicesspu = 48;
        options.set.outputspdifmode = 1;
        options.set.outputchannels = 2;
        options.set.numrendermodes = 3;
        options.set.rendermode[0] = 0x28;
        options.set.rendermode[1] = 0x120;
        options.set.rendermode[2] = 0x24;
        mMode = 1;
        break;
    }
    SNDSYS_setopts(&options);
    return keSOUNDMANAGER_SETMODE_SUCCESS;
}
#endif

INCLUDE_ASM("sound/ps2soundman", Shutdown__16cPS2SoundManager);
#ifdef SKIP_ASM
void cPS2SoundManager::Shutdown()
{
    SNDmemlimits(-1, -1);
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
    SNDmemlimits(-1, mTop);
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
    SNDmemlimits(block->mAddress, block->mTop);
}
#endif

INCLUDE_ASM("sound/ps2soundman", RestoreSoundMemLoadLimits__16cPS2SoundManager);
#ifdef SKIP_ASM
void cPS2SoundManager::RestoreSoundMemLoadLimits()
{
    SNDmemlimits(-1, mTop);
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
        SNDmemlimits(-1, mTop);
    }
}
#endif

INCLUDE_RODATA("sound/ps2soundman", D_00483158);

INCLUDE_RODATA("sound/ps2soundman", D_00483168);

