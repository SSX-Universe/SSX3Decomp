#include "common.h"
#include "sound/asyncsys.h"

INCLUDE_ASM("_Unknown/cAsyncSys_ASYNCSYS_GetCurrOperationUserHandle", ASYNCSYS_GetCurrOperationUserHandle__9cAsyncSys);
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
