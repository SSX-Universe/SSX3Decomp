#ifndef SOUND_SOUNDSYS_H
#define SOUND_SOUNDSYS_H
#pragma interface

#include "common.h"
#include "snd.h"

// The speaker mode the sound system runs in (PSP enum).
enum eSOUNDDEF_MODE {
    keSOUNDDEF_MODE_MONO = 0,
    keSOUNDDEF_MODE_STEREO = 1,
    keSOUNDDEF_MODE_DOLBYSURROUND = 2,
    keSOUNDDEF_MODE_Num = 3,
};

// The result of cSoundSys::SetMode (PSP enum).
enum eSOUNDMANAGER_SETMODE {
    keSOUNDMANAGER_SETMODE_FAIL = 0,
    keSOUNDMANAGER_SETMODE_RESTART = 1,
    keSOUNDMANAGER_SETMODE_SUCCESS = 2,
};

// The platform's sound memory manager. Virtual order from the PSP build; parameters and return types of the
// slots no decompiled code calls are unknown.
class cSoundManager {
public:
    // Creates the platform's sound manager (cPS2SoundManager on the PS2).
    static cSoundManager* Construct();
    virtual void Init(eSOUNDDEF_MODE mode);
    virtual eSOUNDMANAGER_SETMODE SetMode(eSOUNDDEF_MODE mode);
    virtual void Shutdown();
    virtual int AllocSoundMem(int size);
    virtual void DeallocSoundMem(int memHandle);
    virtual void SetSoundMemLoadLimits(int soundMemHandle);
    virtual void RestoreSoundMemLoadLimits();
    // vtable pointer at 0x0
};

// Registers a function the sound library calls at 100 Hz (EA sound library, C code).
// The base of every sound system class, always inherited virtually (cSndPlayOpts, cBankManager...).
// Size 0x8 as in the PSP build: the vtable pointer follows pManager. Virtual order from the PS2 vtable
// (0x483C00): the destructor, then SetMode.
class cSoundSys {
public:
    cSoundSys(eSOUNDDEF_MODE audioMode);
    virtual ~cSoundSys();
    virtual eSOUNDMANAGER_SETMODE SetMode(eSOUNDDEF_MODE mode);
    cSoundManager* GetSoundManager() { return pManager; }
    void SndAssert(int assertion, char* Desc, char* File, int Line); // PSP name and parameters; empty in retail
    int SndRand();

    /* 0x0 */ cSoundManager* pManager;
    // vtable pointer at 0x4
};

// The one cSoundSys (set by its constructor; see docs/unnamed_symbols.md).
extern cSoundSys* SoundSys;

#endif /* SOUND_SOUNDSYS_H */
