#include "common.h"
#include "eekernel.h"
#include "_Unknown/cAppModule.h"
#include "bx/ps2main.h"

INCLUDE_ASM("_Unknown/func_0031AD00", isLoadDone__16cPS2ExecutionMan);
#ifdef SKIP_ASM
bool cPS2ExecutionMan::isLoadDone()
{
    return LoadModule == 0;
}
#endif
