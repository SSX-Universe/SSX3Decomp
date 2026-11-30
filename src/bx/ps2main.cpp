#include "common.h"
#include "eekernel.h"
#include "_Unknown/cAppModule.h"
#include "bx/ps2main.h"

INCLUDE_ASM("bx/ps2main", wakeup__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::wakeup()
{
    if (Waiting) {
        SignalSema(WakeupSema);
    }
}
#endif

INCLUDE_ASM("bx/ps2main", waitHalt__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::waitHalt()
{
    WaitSema(HaltSema);
}
#endif

INCLUDE_ASM("bx/ps2main", signalHalt__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::signalHalt()
{
    SignalSema(HaltSema);
    while (true) {
        SleepThread();
    }
}
#endif

INCLUDE_ASM("bx/ps2main", halt__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::halt()
{
    Halting = 1;
    int threadId = GetThreadId();
    if (threadId != LoadThreadId) {
        SuspendThread(LoadThreadId);
    }
    if (threadId == MainThreadId) {
        checkHalt(false);
    } else {
        wakeup();
        waitHalt();
    }
}
#endif

INCLUDE_ASM("bx/ps2main", setTimerHz__16cPS2ExecutionMani);
#ifdef SKIP_ASM
void cPS2ExecutionMan::setTimerHz(int hz)
{
}
#endif

INCLUDE_ASM("bx/ps2main", getTimerHz__16cPS2ExecutionMan);
#ifdef SKIP_ASM
int cPS2ExecutionMan::getTimerHz()
{
    return 60;
}
#endif

INCLUDE_ASM("bx/ps2main", func_0031ABD0__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::func_0031ABD0()
{
    cPS2ExecutionMan* execMan = static_cast<cPS2ExecutionMan*>(getTheExecutionMan());
    if (!execMan->Halting) {
        iSignalSema(execMan->TimerSema);
    }
}
#endif

INCLUDE_ASM("bx/ps2main", _timerFunction__16cPS2ExecutionManPv);
#ifdef SKIP_ASM
void cPS2ExecutionMan::_timerFunction(void* arg)
{
    cPS2ExecutionMan* execMan = static_cast<cPS2ExecutionMan*>(arg);
    while (true) {
        WaitSema(execMan->TimerSema);
        if (execMan->Quit) {
            break;
        }
        execMan->timerFunction();
    }
    WakeupThread(execMan->MainThreadId);
    SleepThread();
}
#endif

