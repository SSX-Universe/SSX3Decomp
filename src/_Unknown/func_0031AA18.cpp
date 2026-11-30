#include "common.h"
#include "eekernel.h"
#include "_Unknown/cAppModule.h"
#include "bx/ps2main.h"

INCLUDE_ASM("_Unknown/func_0031AA18", postpause__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::postpause()
{
    if (LoadModule != 0) {
        Vu0State.func_0031A308();
    }
}
#endif
