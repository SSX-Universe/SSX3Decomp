#ifndef SOUND_SOUNDSYS_H
#define SOUND_SOUNDSYS_H

#include "common.h"

// The platform's sound memory manager. Virtual order from the PSP build; parameters and return types of the
// slots no decompiled code calls are unknown.
class cSoundManager {
public:
    virtual void Init();
    virtual int SetMode();
    virtual void Shutdown();
    virtual int AllocSoundMem(int size);
    virtual void DeallocSoundMem(int soundMemHandle);
    virtual void SetSoundMemLoadLimits(int soundMemHandle);
    virtual void RestoreSoundMemLoadLimits();
    // vtable pointer at 0x0
};

// Registers a function the sound library calls at 100 Hz (EA sound library, C code).
extern "C" void SNDSYS_add100hzclient(void (*callback)());

// The base of every sound system class, always inherited virtually (cSndPlayOpts, cBankManager...).
// Size 0x8 in the PSP build, with its vtable pointer at 0x4; its virtual functions aren't declared yet.
class cSoundSys {
public:
    cSoundManager* GetSoundManager() { return pManager; }
    int SndRand();

    /* 0x0 */ cSoundManager* pManager;
};

#endif /* SOUND_SOUNDSYS_H */
