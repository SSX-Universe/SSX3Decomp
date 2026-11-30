#include "common.h"
#include <string.h>
#include "eekernel.h"
#include "_Unknown/cAppModule.h"
#include "bx/ps2main.h"

INCLUDE_ASM("_Unknown/func_0031A6D8", init__16cPS2ExecutionMan);
#ifdef SKIP_ASM
extern int _gp;
// The load thread's id.
extern int D_004A3ECC;

void cPS2ExecutionMan::init()
{
    Quit = 0;
    Vu0State.func_0031A308();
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
    thread.entry = func_0031AC60;
    thread.stack = LoadStack;
    thread.stackSize = sizeof(LoadStack);
    thread.initPriority = MainThreadPriority + 1;
    thread.currentPriority = MainThreadPriority + 1;
    thread.gpReg = &_gp;
    thread.attr = 0;
    thread.option = 0;
    int threadId = CreateThread(&thread);
    LoadThreadId = threadId;
    D_004A3ECC = threadId;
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
    IntcHandlerId = AddIntcHandler2(3, func_0031A490, 0, reinterpret_cast<void*>(reinterpret_cast<unsigned int>(func_0031ABD0)));
    EnableIntc(3);
}
#endif
