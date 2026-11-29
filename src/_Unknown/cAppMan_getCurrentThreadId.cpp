#include "common.h"
#include "bx/appman.h"

INCLUDE_ASM("_Unknown/cAppMan_getCurrentThreadId", getCurrentThreadId__7cAppMan);
#ifdef SKIP_ASM
// 0xFFFFFFFF without an execution manager.
unsigned int cAppMan::getCurrentThreadId()
{
    return ExecutionMan == 0 ? 0xFFFFFFFF : ExecutionMan->getCurrentThreadId();
}
#endif
