#include "common.h"
#include "eekernel.h"
#include "_Unknown/cAppModule.h"
#include "bx/ps2main.h"

INCLUDE_ASM("_Unknown/func_0031AC60", func_0031AC60__16cPS2ExecutionManPv);
#ifdef SKIP_ASM
void cPS2ExecutionMan::func_0031AC60(void* arg)
{
    cPS2ExecutionMan* execMan = static_cast<cPS2ExecutionMan*>(arg);
    while (true) {
        WaitSema(execMan->LoadSema);
        if (execMan->Quit) {
            break;
        }
        execMan->LoadModule->load();
        execMan->LoadModule = 0;
    }
    WakeupThread(execMan->MainThreadId);
    SleepThread();
}
#endif
