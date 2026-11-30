#include "common.h"
#include "eekernel.h"
#include "_Unknown/cAppModule.h"
#include "bx/ps2main.h"

INCLUDE_ASM("_Unknown/func_0031AA58", wait__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::wait()
{
    Waiting = 1;
    prepause();
    WaitSema(WakeupSema);
    Waiting = 0;
    while (PollSema(WakeupSema) == WakeupSema) {
    }
    postpause();
}
#endif
