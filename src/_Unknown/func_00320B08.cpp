#include "common.h"
#include "eekernel.h"
#include "_Unknown/cAppModule.h"
#include "bx/ps2main.h"

INCLUDE_ASM("_Unknown/func_00320B08", getCurrentThreadId__16cPS2ExecutionMan);
#ifdef SKIP_ASM
unsigned int cPS2ExecutionMan::getCurrentThreadId()
{
    return GetThreadId();
}
#endif
