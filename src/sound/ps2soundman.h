#ifndef SOUND_PS2SOUNDMAN_H
#define SOUND_PS2SOUNDMAN_H

#include "common.h"
#include "sound/soundsys.h"

// The PS2's sound memory manager (cPSPSoundManager in the PSP build). Size 0x320.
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

    /* 0x004 */ int Unknown004;
    /* 0x008 */ int Unknown008;
    /* 0x00C */ char Unknown00C[0x300];
    /* 0x30C */ int Unknown30C;
    /* 0x310 */ int Unknown310;
    /* 0x314 */ char Unknown314[0x4];
    /* 0x318 */ int Unknown318;
    /* 0x31C */ int Unknown31C;
};

#endif /* SOUND_PS2SOUNDMAN_H */
