#include "common.h"
#include "sound/asyncsys.h"
#include "bx/memman.h"
#include "realtimer.h"
#include "asyncfile.h"
#include "snd.h"
#include "realmem.h"
#include "sound/bankmanager.h"

INCLUDE_ASM("sound/asyncsys", DoCancel__9cAsyncSysb);
#ifdef SKIP_ASM
// Takes the current request off the queues and cancels its file operation if one is running; with bAll the
// waiting requests are dropped too. Then the next load is started.
void cAsyncSys::DoCancel(bool bAll)
{
    // The first pop is written out (retail does not lay it out like the inline Pop used for the other three).
    int userHandle = -1;
    {
        cCircBuffer* queue = &mUserHandle;
        if (queue->Head != queue->Tail) {
            int value = queue->Array[queue->Tail];
            if (++queue->Tail >= queue->ArraySize) {
                queue->Tail = 0;
            }
            userHandle = value;
        }
    }
    int filenameIndex = mFilenameIndex.Pop();
    int memType = mMemType.Pop();
    mMainMemFlags.Pop();
    if (mBusy) {
        switch (memType) {
        case 0:
        case 2: {
            int result = ASYNCFILE_cancel(mHandle);
            ASYNCFILE_release(mHandle, 0, 0);
            ASYNCSYS_OnEndAsyncLoad(userHandle, -1,
                                    result == 1 ? keAsyncSysEndState_Cancelled : keAsyncSysEndState_Error,
                                    mFilename[filenameIndex], 0, 0);
            mBusy = 0;
            break;
        }
        case 1: {
            int result = ASYNCFILE_cancel(mHandle);
            ASYNCFILE_release(mHandle, 0, 0);
            ASYNCSYS_OnEndAsyncLoad(userHandle, -1,
                                    result == 1 ? keAsyncSysEndState_Cancelled : keAsyncSysEndState_Error,
                                    mFilename[filenameIndex], 0, 0);
            mBusy = 0;
            break;
        }
        }
    }
    if (bAll) {
        mUserHandle.Clear();
        mFilenameIndex.Clear();
        mMemType.Clear();
        mMainMemFlags.Clear();
    }
    ASYNCSYS_StartLoad();
}
#endif

INCLUDE_ASM("sound/asyncsys", __9cAsyncSys);
#ifdef SKIP_ASM
cAsyncSys::cAsyncSys()
    : mBusy(0), mFileIndex(0), mUserHandle(6), mFilenameIndex(6), mMemType(6), mMainMemFlags(6)
{
    mpBuffer = 0;
    mBufferSize = 0;
    gpAsyncSys = this;
}
#endif

INCLUDE_ASM("sound/asyncsys", _$_9cAsyncSys);
#ifdef SKIP_ASM
cAsyncSys::~cAsyncSys()
{
    ASYNCSYS_DeInit();
    gpAsyncSys = 0;
}
#endif

INCLUDE_ASM("sound/asyncsys", ASYNCSYS_Init__9cAsyncSysUii);
#ifdef SKIP_ASM
void cAsyncSys::ASYNCSYS_Init(unsigned int bufferSize, int memFlags)
{
    if (bufferSize) {
        mBufferSize = bufferSize;
        mpBuffer = new ("AsyncSysBuffer", memFlags, 0) char[bufferSize];
    }
}
#endif

INCLUDE_ASM("sound/asyncsys", ASYNCSYS_DeInit__9cAsyncSys);
#ifdef SKIP_ASM
void cAsyncSys::ASYNCSYS_DeInit()
{
    ASYNCSYS_CancelAll();
    while (mBusy) {
        TIMER_waitticks(2);
        ASYNCSYS_CancelAll();
    }
    if (mpBuffer) {
        delete[] mpBuffer;
        mpBuffer = 0;
        mBufferSize = 0;
    }
}
#endif

INCLUDE_ASM("sound/asyncsys", ASYNCSYS_StartLoad__9cAsyncSys);
#ifdef SKIP_ASM
// Starts the oldest queued load if the loader is idle. Memory types 0 and 2 load into the loader's own buffer;
// type 1 asks the user for a buffer and falls back to a plain load if it gives none.
void cAsyncSys::ASYNCSYS_StartLoad()
{
    if (mBusy) {
        return;
    }
    if (mUserHandle.Empty()) {
        return;
    }
    mBusy = 1;
    // Read directly: the queue is known not to be empty here (retail has no empty check on this read).
    cCircBuffer* userHandles = &mUserHandle;
    ASYNCSYS_OnBeginAsyncLoad(userHandles->Array[userHandles->Tail]);
    switch (mMemType.Peek()) {
    case 0:
        mHandle = ASYNCFILE_loadat(mFilename[mFilenameIndex.Peek()], mpBuffer, mBufferSize);
        break;
    case 2:
        mHandle = ASYNCFILE_loadat(mFilename[mFilenameIndex.Peek()], mpBuffer, mBufferSize);
        break;
    case 1: {
        char* pFilename = mFilename[mFilenameIndex.Peek()];
        void* pBuffer = ASYNCSYS_OnAsyncMainMemAlloc(mUserHandle.Peek(), -1, mMainMemFlags.Peek());
        int size = ASYNCSYS_OnAsyncMainMemSize(mUserHandle.Peek());
        if (pBuffer) {
            mHandle = ASYNCFILE_loadat(pFilename, pBuffer, size);
        } else {
            mHandle = ASYNCFILE_load(pFilename, mMainMemFlags.Peek());
        }
        break;
    }
    }
}
#endif

INCLUDE_ASM("sound/asyncsys", ASYNCSYS_QueueLoad__9cAsyncSysiPcii);
#ifdef SKIP_ASM
// Queues a file load for userHandle and starts it if the loader is idle.
void cAsyncSys::ASYNCSYS_QueueLoad(int userHandle, char* pFilename, int allocLocation, int memflags)
{
    mUserHandle.Push(userHandle);
    mMemType.Push(allocLocation);
    mMainMemFlags.Push(memflags);
    strcpy(mFilename[mFileIndex], pFilename);
    mFilenameIndex.Push(mFileIndex++);
    if (mFileIndex >= 6) {
        mFileIndex = 0;
    }
    ASYNCSYS_StartLoad();
}
#endif

INCLUDE_ASM("sound/asyncsys", ASYNCSYS_Cancel__9cAsyncSysi);
#ifdef SKIP_ASM
// Cancels every request of userHandle: the running one through DoCancel, the waiting ones by cycling the queues
// once and dropping their entries.
void cAsyncSys::ASYNCSYS_Cancel(int userHandle)
{
    if (mBusy && mUserHandle.Peek() == userHandle) {
        DoCancel(false);
        return;
    }
    int count = mUserHandle.Used();
    for (int i = 0; i < count; i++) {
        int handle = mUserHandle.Pop();
        if (handle == userHandle) {
            mFilenameIndex.Pop();
            mMemType.Pop();
            mMainMemFlags.Pop();
        } else {
            mUserHandle.Push(handle);
            int filenameIndex = mFilenameIndex.Pop();
            mFilenameIndex.Push(filenameIndex);
            int memType = mMemType.Pop();
            mMemType.Push(memType);
            int memFlags = mMainMemFlags.Pop();
            mMainMemFlags.Push(memFlags);
        }
    }
    if (!mBusy) {
        ASYNCSYS_StartLoad();
    }
}
#endif

INCLUDE_RODATA("sound/asyncsys", D_00482988);

INCLUDE_ASM("sound/asyncsys", ASYNCSYS_Update__9cAsyncSys);
#ifdef SKIP_ASM
// Polls the running load. When it has finished, the file is handed to the sound library as a bank and to the
// user, the request leaves the queues and the next load starts. A failed status cancels the request.
// ASYNCFILE_getstatus: 0 still loading, 1 done, anything else failed. Each memory type has its own status switch
// and queue-pop tail (PSP); the compiler merges the two tails. The case -1 label is needed for retail's <= 0 test.
void cAsyncSys::ASYNCSYS_Update()
{
    if (!mBusy) {
        return;
    }
    switch (mMemType.Peek()) {
    case 0:
    case 2:
        switch (ASYNCFILE_getstatus(mHandle)) {
        case 0:
            break;
        case 1:
            {
                void* pBuffer = 0;
                int size = 0;
                ASYNCFILE_release(mHandle, &pBuffer, &size);
                if (size > 0) {
                    if (SNDbankadd(&mHandle, pBuffer) != 7) {
                        SNDbankremove(mHandle);
                        void* pMainMem = ASYNCSYS_OnAsyncMainMemAlloc(mUserHandle.Peek(), size, mMainMemFlags.Peek());
                        MEM_copy(pMainMem, pBuffer, size);
                        SNDbankadd(&mHandle, pMainMem);
                        ASYNCSYS_OnEndAsyncLoad(mUserHandle.Peek(), mHandle, keAsyncSysEndState_Complete,
                                                mFilename[mFilenameIndex.Peek()], pMainMem, size);
                    } else {
                        // Only part of the bank has to stay in main memory: copy that part.
                        int keepSize = SNDbankheadersize(mHandle);
                        void* pMainMem =
                            ASYNCSYS_OnAsyncMainMemAlloc(mUserHandle.Peek(), keepSize, mMainMemFlags.Peek());
                        SNDbankheadercopy(pMainMem, mHandle);
                        ASYNCSYS_OnEndAsyncLoad(mUserHandle.Peek(), mHandle, keAsyncSysEndState_Complete,
                                                mFilename[mFilenameIndex.Peek()], pMainMem, keepSize);
                    }
                } else {
                    ASYNCSYS_OnEndAsyncLoad(mUserHandle.Peek(), -1, keAsyncSysEndState_Error,
                                            mFilename[mFilenameIndex.Peek()], 0, 0);
                }
                mBusy = 0;
                mUserHandle.Pop();
                mFilenameIndex.Pop();
                mMemType.Pop();
                mMainMemFlags.Pop();
                ASYNCSYS_StartLoad();
            }
            break;
        case -1:
        default:
            DoCancel(false);
            break;
        }
        break;
    case 1:
        switch (ASYNCFILE_getstatus(mHandle)) {
        case 0:
            break;
        case 1:
            {
                void* pBuffer = 0;
                int size = 0;
                ASYNCFILE_release(mHandle, &pBuffer, &size);
                if (size > 0) {
                    SNDbankadd(&mHandle, pBuffer);
                    ASYNCSYS_OnEndAsyncLoad(mUserHandle.Peek(), mHandle, keAsyncSysEndState_Complete,
                                            mFilename[mFilenameIndex.Peek()], pBuffer, size);
                } else {
                    ASYNCSYS_OnEndAsyncLoad(mUserHandle.Peek(), -1, keAsyncSysEndState_Error,
                                            mFilename[mFilenameIndex.Peek()], pBuffer, 0);
                }
                mBusy = 0;
                mUserHandle.Pop();
                mFilenameIndex.Pop();
                mMemType.Pop();
                mMainMemFlags.Pop();
                ASYNCSYS_StartLoad();
            }
            break;
        case -1:
        default:
            DoCancel(false);
            break;
        }
        break;
    }
}
#endif

INCLUDE_ASM("sound/asyncsys", ASYNCSYS_OnCurAsyncMainMemAlloc__9cAsyncSysi);
#ifdef SKIP_ASM
// Allocates main memory for the current load through the user callback, with its user handle and memory flags
// (PSP DWARF name).
void* cAsyncSys::ASYNCSYS_OnCurAsyncMainMemAlloc(int size)
{
    return ASYNCSYS_OnAsyncMainMemAlloc(mUserHandle.Peek(), size, mMainMemFlags.Peek());
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cAsyncSys* gpAsyncSys = 0;
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cBankManager* gpBankManager = 0;
int gLongJumpPredicted = 0;
#endif
