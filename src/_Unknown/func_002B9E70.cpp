#include "common.h"
#include "sound/asyncsys.h"

INCLUDE_ASM("_Unknown/func_002B9E70", ASYNCSYS_CancelCurrent__9cAsyncSys);
#ifdef SKIP_ASM
void cAsyncSys::ASYNCSYS_CancelCurrent()
{
    DoCancel(false);
}
#endif
