#include "common.h"
#include "sound/asyncsys.h"
#include "bx/memman.h"
#include "realtimer.h"

INCLUDE_ASM("sound/asyncsys", DoCancel__9cAsyncSysb);

INCLUDE_ASM("sound/asyncsys", __9cAsyncSys);
#ifdef SKIP_ASM
cAsyncSys::cAsyncSys()
{
    mBusy = 0;
    mFileIndex = 0;
    mUserHandle.ArraySize = 6;
    mUserHandle.Head = 0;
    mUserHandle.Tail = 0;
    mUserHandle.Array = new ("CircFIFOBuff", 0, 0) int[6];
    mFilenameIndex.ArraySize = 6;
    mFilenameIndex.Head = 0;
    mFilenameIndex.Tail = 0;
    mFilenameIndex.Array = new ("CircFIFOBuff", 0, 0) int[6];
    mMemType.ArraySize = 6;
    mMemType.Head = 0;
    mMemType.Tail = 0;
    mMemType.Array = new ("CircFIFOBuff", 0, 0) int[6];
    mMainMemFlags.ArraySize = 6;
    mMainMemFlags.Head = 0;
    mMainMemFlags.Tail = 0;
    mMainMemFlags.Array = new ("CircFIFOBuff", 0, 0) int[6];
    mpBuffer = 0;
    mBufferSize = 0;
    D_004A3610 = this;
}
#endif

INCLUDE_ASM("sound/asyncsys", _$_9cAsyncSys);
#ifdef SKIP_ASM
cAsyncSys::~cAsyncSys()
{
    ASYNCSYS_DeInit();
    D_004A3610 = 0;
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

INCLUDE_ASM("sound/asyncsys", func_0028A558);

INCLUDE_ASM("sound/asyncsys", ASYNCSYS_Cancel__9cAsyncSysi);

INCLUDE_RODATA("sound/asyncsys", D_00482988);

