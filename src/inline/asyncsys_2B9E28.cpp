// Out-of-line copies of the inlines in asyncsys.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_002B9E20.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "asyncsys.h"
#endif
#include "sound/asyncsys.h"
// Out-of-line copies of the inlines in sound/asyncsys.h (#pragma implementation).

INCLUDE_ASM("inline/asyncsys_2B9E28", ASYNCSYS_GetCurrOperationUserHandle__9cAsyncSys);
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

INCLUDE_ASM("inline/asyncsys_2B9E28", ASYNCSYS_CancelCurrent__9cAsyncSys);
#ifdef SKIP_ASM
void cAsyncSys::ASYNCSYS_CancelCurrent()
{
    DoCancel(false);
}
#endif

INCLUDE_ASM("inline/asyncsys_2B9E28", ASYNCSYS_CancelAll__9cAsyncSys);
