#include "common.h"
#include "sound/asyncsys.h"
#include "bx/memman.h"
#include "realtimer.h"

INCLUDE_ASM("sound/asyncsys", DoCancel__9cAsyncSysb);

INCLUDE_ASM("sound/asyncsys", __9cAsyncSys);

INCLUDE_ASM("sound/asyncsys", func_0028A148);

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

