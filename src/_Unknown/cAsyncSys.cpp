#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "asyncsys.h"
#endif
#include "sound/asyncsys.h"

// Out-of-line copies of the inlines in sound/asyncsys.h (#pragma implementation).
INCLUDE_ASM("_Unknown/cAsyncSys", ASYNCSYS_GetCurrOperationUserHandle__9cAsyncSys);
#ifdef SKIP_ASM
// The user handle of the load in progress, or -1.
int cAsyncSys::ASYNCSYS_GetCurrOperationUserHandle()
{
    if (mBusy) {
        return mUserHandle.Peek();
    }
    return -1;
}
#endif

INCLUDE_ASM("_Unknown/cAsyncSys", ASYNCSYS_CancelCurrent__9cAsyncSys);
#ifdef SKIP_ASM
void cAsyncSys::ASYNCSYS_CancelCurrent()
{
    DoCancel(false);
}
#endif

INCLUDE_ASM("_Unknown/cAsyncSys", ASYNCSYS_CancelAll__9cAsyncSys);
