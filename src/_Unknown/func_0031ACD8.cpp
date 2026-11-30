#include "common.h"
#include "eekernel.h"
#include "_Unknown/cAppModule.h"
#include "bx/ps2main.h"

INCLUDE_ASM("_Unknown/func_0031ACD8", load__16cPS2ExecutionManP10cAppModule);
#ifdef SKIP_ASM
void cPS2ExecutionMan::load(cAppModule* module)
{
    LoadModule = module;
    SignalSema(LoadSema);
}
#endif
