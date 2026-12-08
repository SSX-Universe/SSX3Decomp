// Out-of-line copies of the inlines in uithread.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cUIState.
#include "common.h"
#include "ui/uithread.h"

INCLUDE_ASM("inline/uithread_3A5B48", _$_9cUIThread);
#ifdef SKIP_ASM
cUIThread::~cUIThread()
{
}
#endif
