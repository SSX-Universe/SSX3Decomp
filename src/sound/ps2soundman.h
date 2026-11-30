#ifndef SOUND_PS2SOUNDMAN_H
#define SOUND_PS2SOUNDMAN_H

#include "common.h"
#include "sound/soundsys.h"

// One block of the sound heap (no source name). Size 0x18.
struct tUnknownSoundBlock {
    /* 0x00 */ int mId;      // its index in mBlocks
    /* 0x04 */ int mAddress; // the block's lowest address
    /* 0x08 */ int mTop;     // one past its highest
    /* 0x0C */ int mSize;
    /* 0x10 */ int mState; // 0 unused, 1 freed, 2 allocated
    /* 0x14 */ int mNext;  // the next block in the free or used list, or -1
};

// The PS2's sound memory manager (cPSPSoundManager in the PSP build). Blocks are taken downwards from the top
// of the sound library's memory; a block freed above the lowest one waits in a list sorted by address. Size 0x320.
class cPS2SoundManager : public cSoundManager {
public:
    cPS2SoundManager();
    virtual void Init(eSOUNDDEF_MODE mode);
    virtual eSOUNDMANAGER_SETMODE SetMode(eSOUNDDEF_MODE mode);
    virtual void Shutdown();
    virtual int AllocSoundMem(int size);
    virtual void DeallocSoundMem(int soundMemHandle);
    virtual void SetSoundMemLoadLimits(int soundMemHandle);
    virtual void RestoreSoundMemLoadLimits();
    virtual ~cPS2SoundManager(); // slot 8: cSoundManager declares no destructor

    tUnknownSoundBlock* func_002A92B8();                 // takes a block from the unused list
    void func_002A92F8(tUnknownSoundBlock* block);       // gives back the lowest block

    /* 0x004 */ char* mSoundHeap; // named from the allocation tag
    /* 0x008 */ int mMode;        // 1 stereo or mono, 2 surround (as set up in the library)
    /* 0x00C */ tUnknownSoundBlock mBlocks[32];
    /* 0x30C */ int mTop;        // the lowest address handed out
    /* 0x310 */ int mUnusedHead; // unused blocks, or -1
    /* 0x314 */ char Unknown314[0x4];
    /* 0x318 */ int mFreedHead; // freed blocks above mTop, by address, or -1
    /* 0x31C */ int mLoadLimited;
};

#endif /* SOUND_PS2SOUNDMAN_H */
