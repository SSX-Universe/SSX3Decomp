#ifndef SOUND_ASYNCSYS_H
#define SOUND_ASYNCSYS_H

#include "common.h"
#include "bx/memman.h"

// A circular FIFO of ints (PSP names).
class cCircBuffer {
public:
    /* 0x0 */ int ArraySize;
    /* 0x4 */ int* Array;
    /* 0x8 */ int Head;
    /* 0xC */ int Tail;
};

// Asynchronous sound file loading. Size 0x1D8. Only the members used by decompiled code are declared.
class cAsyncSys {
public:
    cAsyncSys();
    virtual ~cAsyncSys();
    void ASYNCSYS_Init(unsigned int bufferSize, int memFlags);
    void ASYNCSYS_DeInit();
    void ASYNCSYS_Cancel(int userHandle);
    void ASYNCSYS_CancelAll() { DoCancel(true); }
    void DoCancel(bool bAll);

    /* 0x000 */ int mHandle;
    /* 0x004 */ int mBusy;
    /* 0x008 */ int mFileIndex;
    /* 0x00C */ char mFilename[6][64];
    /* 0x18C */ cCircBuffer mUserHandle;
    /* 0x19C */ cCircBuffer mFilenameIndex;
    /* 0x1AC */ cCircBuffer mMemType;
    /* 0x1BC */ cCircBuffer mMainMemFlags;
    /* 0x1CC */ char* mpBuffer;
    /* 0x1D0 */ int mBufferSize;
    // vtable pointer at 0x1D4
};

extern cAsyncSys* D_004A3610; // the one loader, set by the constructor

#endif /* SOUND_ASYNCSYS_H */
