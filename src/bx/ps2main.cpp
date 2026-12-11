#include "common.h"
#include "main/ssxapp.h"
#include <string.h>
#include "eekernel.h"
#include "_Unknown/cAppModule.h"
#include "bx/ps2main.h"
#include "network/gamecomm.h"

INCLUDE_ASM("bx/ps2main", raiseMainThreadPriority__Fv);
#ifdef SKIP_ASM
void raiseMainThreadPriority()
{
    ChangeThreadPriority(gMainThreadId, 0x65);
}
#endif

INCLUDE_ASM("bx/ps2main", init__16cPS2ExecutionMani);
#ifdef SKIP_ASM
extern int _gp;
// The load thread's id.
extern int gMainThreadId;

void cPS2ExecutionMan::init(int)
{
    Quit = 0;
    Vu0State.save();
    MainThreadId = GetThreadId();
    ThreadParam status;
    memset(&status, 0, sizeof(status));
    ReferThreadStatus(MainThreadId, &status);
    MainThreadPriority = status.currentPriority;

    SemaParam haltParam;
    memset(&haltParam, 0, sizeof(haltParam));
    HaltSema = CreateSema(&haltParam);
    SemaParam wakeupParam;
    memset(&wakeupParam, 0, sizeof(wakeupParam));
    WakeupSema = CreateSema(&wakeupParam);
    Waiting = 0;

    SemaParam sema;
    memset(&sema, 0, sizeof(sema));
    sema.maxCount = 0x400;
    LoadSema = CreateSema(&sema);
    LoadModule = 0;
    ThreadParam thread;
    memset(&thread, 0, sizeof(thread));
    thread.status = 0x10;
    thread.entry = loadThread;
    thread.stack = LoadStack;
    thread.stackSize = sizeof(LoadStack);
    thread.initPriority = MainThreadPriority + 1;
    thread.currentPriority = MainThreadPriority + 1;
    thread.gpReg = &_gp;
    thread.attr = 0;
    thread.option = 0;
    int threadId = CreateThread(&thread);
    LoadThreadId = threadId;
    gMainThreadId = threadId;
    StartThread(threadId, this);

    Halting = 0;
    memset(&sema, 0, sizeof(sema));
    sema.maxCount = 0x400;
    TimerSema = CreateSema(&sema);
    memset(&thread, 0, sizeof(thread));
    thread.status = 0x10;
    thread.entry = _timerFunction;
    thread.stack = TimerStack;
    thread.stackSize = sizeof(TimerStack);
    thread.initPriority = MainThreadPriority - 1;
    thread.currentPriority = MainThreadPriority - 1;
    thread.gpReg = &_gp;
    thread.attr = 0;
    thread.option = 0;
    TimerThreadId = CreateThread(&thread);
    StartThread(TimerThreadId, this);

    DisableIntc(3);
    IntcHandlerId = AddIntcHandler2(3, callWithFpuSaved, 0, reinterpret_cast<void*>(reinterpret_cast<unsigned int>(timerTick)));
    EnableIntc(3);
}
#endif

INCLUDE_ASM("bx/ps2main", purge__16cPS2ExecutionMan);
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

INCLUDE_ASM("bx/ps2main", prepause__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::prepause()
{
    if (LoadModule != 0) {
        Vu0State.restore();
    }
}
#endif

INCLUDE_ASM("bx/ps2main", postpause__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::postpause()
{
    if (LoadModule != 0) {
        Vu0State.save();
    }
}
#endif

INCLUDE_ASM("bx/ps2main", wait__16cPS2ExecutionMan);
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

INCLUDE_ASM("bx/ps2main", timerTick__16cPS2ExecutionMan);
#ifdef SKIP_ASM
void cPS2ExecutionMan::timerTick()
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

INCLUDE_ASM("bx/ps2main", loadThread__16cPS2ExecutionManPv);
#ifdef SKIP_ASM
void cPS2ExecutionMan::loadThread(void* arg)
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

INCLUDE_ASM("bx/ps2main", load__16cPS2ExecutionManP10cAppModule);
#ifdef SKIP_ASM
void cPS2ExecutionMan::load(cAppModule* module)
{
    LoadModule = module;
    SignalSema(LoadSema);
}
#endif

INCLUDE_ASM("bx/ps2main", isLoadDone__16cPS2ExecutionMan);
#ifdef SKIP_ASM
bool cPS2ExecutionMan::isLoadDone()
{
    return LoadModule == 0;
}
#endif

INCLUDE_ASM("bx/ps2main", clearDiscTrayOpened__Fv);
#ifdef SKIP_ASM
void clearDiscTrayOpened()
{
    gDiscTrayOpened = 0;
}
#endif
