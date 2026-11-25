#include "common.h"
#include "sound/asyncsys.h"
#include "bx/memman.h"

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

INCLUDE_ASM("sound/asyncsys", ASYNCSYS_StartLoad__9cAsyncSys);

INCLUDE_ASM("sound/asyncsys", func_0028A558);

INCLUDE_ASM("sound/asyncsys", ASYNCSYS_Cancel__9cAsyncSysi);

INCLUDE_RODATA("sound/asyncsys", D_00482988);

