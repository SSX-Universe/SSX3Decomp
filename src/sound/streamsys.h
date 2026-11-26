#ifndef SOUND_STREAMSYS_H
#define SOUND_STREAMSYS_H

#include "common.h"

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

#endif /* SOUND_STREAMSYS_H */
