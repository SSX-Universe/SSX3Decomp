#include "common.h"
#include "eekernel.h"
#include "_Unknown/cAppModule.h"
#include "bx/ps2main.h"

INCLUDE_ASM("_Unknown/func_0031A9D8", prepause__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::prepause()
{
    if (LoadModule != 0) {
        Vu0State.func_0031A3C0();
    }
}
#endif
