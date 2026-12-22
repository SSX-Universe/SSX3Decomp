#ifndef SOUND_ASYNCSYS_H
#define SOUND_ASYNCSYS_H

// Inline methods have out-of-line copies in src/inline units (#pragma implementation).
#pragma interface

#include "common.h"
#include "bx/memman.h"

// A circular FIFO of ints (PSP names).
extern const char D_00482820[]; // "CircFIFOBuff" (sound/ssxAudio defines it)

class cCircBuffer {
public:
    /* 0x0 */ int ArraySize;
    /* 0x4 */ int* Array;
    /* 0x8 */ int Head;
    /* 0xC */ int Tail;

    // The array's name is the shared "CircFIFOBuff" string (no literal in a header inline).
    cCircBuffer(int Size) : ArraySize(Size), Head(0), Tail(0) { Array = new (D_00482820, 0, 0) int[Size]; }
    ~cCircBuffer() { delete[] Array; }

    // Drops every entry.
    void Clear() { Tail = Head; }

    // PSP inlines.
    bool Empty() const { return Head == Tail; }
    bool Full() const { return (Head + 1) % ArraySize == Tail; }
    int Used() const { return (Head - Tail + ArraySize) % ArraySize; }
    void Push(int Element)
    {
        if (!Full()) {
            Array[Head] = Element;
            if (++Head >= ArraySize) {
                Head = 0;
            }
        }
    }
    // The entry index places after the oldest, or -1.
    int Peek(int Offset) const
    {
        if (Empty()) {
            return -1;
        }
        if (Offset >= Used()) {
            return -1;
        }
        return Array[(Tail + Offset) % ArraySize];
    }

    // PSP inline: removes and returns the oldest entry, or -1 when empty.
    int Pop()
    {
        if (Empty()) {
            return -1;
        }
        int RetVal = Array[Tail];
        if (++Tail >= ArraySize) {
            Tail = 0;
        }
        return RetVal;
    }

    // PSP inline: the oldest entry, or -1 when empty.
    int Peek() const
    {
        if (Head == Tail) {
            return -1;
        }
        return Array[Tail];
    }
};

// Asynchronous sound file loading. Size 0x1D8. Only the members used by decompiled code are declared.
// How an asynchronous load ended. From the PSP debug build's DWARF.
enum eAsyncSysEndState {
    keAsyncSysEndState_Complete = 0,
    keAsyncSysEndState_Cancelled = 1,
    keAsyncSysEndState_Error = 2,
};

class cAsyncSys {
public:
    cAsyncSys();
    virtual ~cAsyncSys();
    // Callbacks for the user of the loader (cBankManager on the PS2); no base versions in the PSP build.
    virtual void ASYNCSYS_OnBeginAsyncLoad(int userHandle) = 0;
    virtual void* ASYNCSYS_OnAsyncMainMemAlloc(int userHandle, int size, int memflags) = 0;
    virtual int ASYNCSYS_OnAsyncMainMemSize(int userHandle) = 0;
    virtual void ASYNCSYS_OnEndAsyncLoad(int userHandle, int handle, eAsyncSysEndState endState, char* pFilename,
                                         void* pBuffer, int size) = 0;
    void ASYNCSYS_Init(unsigned int bufferSize, int memType);
    void ASYNCSYS_DeInit();
    void ASYNCSYS_QueueLoad(int userHandle, char* pFilename, int allocLocation, int memflags);
    void ASYNCSYS_Cancel(int bankID);
    int ASYNCSYS_Busy() { return mBusy; }
    // The user handle of the load in progress, or -1.
    int ASYNCSYS_GetCurrOperationUserHandle()
    {
        if (mBusy) {
            return mUserHandle.Peek();
        }
        return -1;
    }
    void ASYNCSYS_CancelCurrent() { DoCancel(false); }
    void ASYNCSYS_CancelAll() { DoCancel(true); }
    void DoCancel(bool cancelAll);
    void ASYNCSYS_StartLoad();
    void ASYNCSYS_Update();
    void* ASYNCSYS_OnCurAsyncMainMemAlloc(int size); // PSP DWARF name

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

extern cAsyncSys* gpAsyncSys; // the one loader, set by the constructor

#endif /* SOUND_ASYNCSYS_H */
