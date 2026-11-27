#ifndef SOUND_ASYNCSYS_H
#define SOUND_ASYNCSYS_H

#include "common.h"

// Asynchronous sound file loading. Size 0x1D8. Only the members used by decompiled code are declared.
class cAsyncSys {
public:
    void ASYNCSYS_Init(unsigned int bufferSize, int memFlags);
    void ASYNCSYS_DeInit();
    void ASYNCSYS_Cancel(int userHandle);
    void ASYNCSYS_CancelAll() { DoCancel(true); }
    void DoCancel(bool bAll);

    /* 0x000 */ int mHandle;
    /* 0x004 */ int mBusy;
    /* 0x008 */ char Unknown008[0x1C4];
    /* 0x1CC */ char* mpBuffer;
    /* 0x1D0 */ int mBufferSize;
    /* 0x1D4 */ char Unknown1D4[0x4];
};

#endif /* SOUND_ASYNCSYS_H */
