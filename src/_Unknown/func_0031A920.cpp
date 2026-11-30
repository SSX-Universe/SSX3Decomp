#include "common.h"
#include "eekernel.h"
#include "_Unknown/cAppModule.h"
#include "bx/ps2main.h"

INCLUDE_ASM("_Unknown/func_0031A920", purge__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::purge()
{
    DisableIntc(3);
    RemoveIntcHandler(3, IntcHandlerId);
    EnableIntc(3);
    Quit = 1;
    SignalSema(LoadSema);
    SignalSema(TimerSema);
    SleepThread();
    SleepThread();
    TerminateThread(TimerThreadId);
    DeleteThread(TimerThreadId);
    TerminateThread(LoadThreadId);
    DeleteThread(LoadThreadId);
    DeleteSema(TimerSema);
    DeleteSema(LoadSema);
    DeleteSema(WakeupSema);
    DeleteSema(HaltSema);
}
#endif
