#ifndef SOUND_STREAMSYS_H
#define SOUND_STREAMSYS_H

#include "common.h"
#include "sound/bankmanager.h"

extern "C" {
void SNDSYS_entercritical();
void SNDSYS_leavecritical();
void SNDSTRM_pitchmult(int handle, int pitch);
void SNDSTRM_setazimuth(int handle, int azimuth, int elevation);
void SNDSTRM_purge(int handle);
}

// One playing audio stream. Names from the PSP build. Size 0x84; only the members used by decompiled
// code are declared.
class cStreamInstance {
public:
    void SetBaseVolume(int Vol);
    void SetPitch(int pitch);
    void Set3DPosition(int azimuth, int elevation);
    void Purge();

    /* 0x00 */ char* mBuffer;
    /* 0x04 */ bool mExternalBuffer;
    /* 0x08 */ int mHandle;
    /* 0x0C */ signed char mBaseVol;
};

// The audio streams (PSP names). Its pointer to the virtual cBankManager base is at 0x0; the cSoundSys base
// follows at 0xC and the cBankManager at 0x14. Only the members used by decompiled code are declared.
class cStreamSys : virtual public cBankManager {
public:
    cStreamSys(int maxBanks, int numStreams, eSOUNDDEF_MODE mode);
    ~cStreamSys();

    // virtual base pointer (cBankManager) at 0x0
    /* 0x4 */ int mNumStreams;
    /* 0x8 */ cStreamInstance** mStreamInstance;
};

#endif /* SOUND_STREAMSYS_H */
