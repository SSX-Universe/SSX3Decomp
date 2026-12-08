// Out-of-line copies of the inlines in asyncsys.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/bankmonitor_2B9DE0.
#ifdef SKIP_ASM
#pragma implementation "asyncsys.h"
#endif
#include "common.h"
#include "sound/asyncsys.h"

INCLUDE_ASM("inline/asyncsys_2B9E20", ASYNCSYS_Busy__9cAsyncSys);

INCLUDE_ASM("inline/asyncsys_2B9E20", ASYNCSYS_GetCurrOperationUserHandle__9cAsyncSys);

INCLUDE_ASM("inline/asyncsys_2B9E20", ASYNCSYS_CancelCurrent__9cAsyncSys);

INCLUDE_ASM("inline/asyncsys_2B9E20", ASYNCSYS_CancelAll__9cAsyncSys);
