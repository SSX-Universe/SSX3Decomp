#include "common.h"
#include "eekernel.h"
#include "thread.h"
#include "realtimer.h"
#include "abortmsg.h"
#include "mutex.h"
#include "realmem.h"

// The main thread (the PSP build's static s_PspMainThread, named for the PS2).
THREAD s_Ps2MainThread = { { 0, 0 } };
// The mutex THREAD_init creates; its use is not known yet.
extern MUTEX threadmutex;
// reserved[0] of a thread that was set up ('PS2T').
#define THREAD_MAGIC 0x50533254
// Alarm ticks (horizontal syncs) per second: 15750, 15625 or 28800, set by TIMER_setvideomode for the video mode.
extern int timerlinerate;
// "THREAD_yieldticks - ERROR SETTING WAKEUP ALARM." and a newline (unsplit .rodata).
extern const char D_00495E20[];
// The wakeup alarm handler (realcore/system/ps2/threads.cpp): wakes the thread passed as its argument.
extern "C" int alarmwakeup(int alarm, unsigned short time, int thread);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_init);
#ifdef SKIP_ASM
// Records the calling thread as the main thread, at priority 100.
void THREAD_init(void)
{
    int id = GetThreadId();

    s_Ps2MainThread.reserved[0] = THREAD_MAGIC;
    s_Ps2MainThread.reserved[1] = id;
    ChangeThreadPriority(id, 100);
    MUTEX_create(&threadmutex);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_restore);
#ifdef SKIP_ASM
// Undoes THREAD_init.
void THREAD_restore(void)
{
    MUTEX_destroy(&threadmutex);
    MEM_clear(&s_Ps2MainThread, sizeof(s_Ps2MainThread));
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_create);
#ifdef SKIP_ASM
// THREAD_createparam with a null argument for the thread.
int THREAD_create(THREAD* thread, void (*entry)(void* arg), void* stack, int stackSize, int priority)
{
    return THREAD_createparam(thread, entry, 0, stack, stackSize, priority);
}
#endif

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495DC8);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495DD0);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495DD8);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495DE0);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495DF0);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_createparam);
#ifdef SKIP_ASM
// Creates and starts a thread running entry(arg). Priorities 97 to 103 are used as given, any other becomes 100.
// Returns whether the thread was created.
int THREAD_createparam(THREAD* thread, void (*entry)(void* arg), void* arg, void* stack, int stackSize, int priority)
{
    struct ThreadParam param;
    int threadPriority;
    int id;

    switch (priority) {
    case 97:
        threadPriority = 97;
        break;
    case 98:
        threadPriority = 98;
        break;
    case 99:
        threadPriority = 99;
        break;
    case 101:
        threadPriority = 101;
        break;
    case 102:
        threadPriority = 102;
        break;
    case 103:
        threadPriority = 103;
        break;
    default:
        threadPriority = 100;
        break;
    }
    param.entry = entry;
    param.stack = stack;
    param.stackSize = stackSize;
    param.initPriority = threadPriority;
    param.gpReg = &_gp;
    id = CreateThread(&param);
    thread->reserved[1] = id;
    if (id != 0) {
        thread->reserved[0] = THREAD_MAGIC;
        StartThread(id, arg);
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_destroy);
#ifdef SKIP_ASM
// Terminates (if still running) and deletes a thread; (THREAD*)-1 means the calling thread.
int THREAD_destroy(THREAD* thread)
{
    struct ThreadParam status;
    int id;

    if (thread == (THREAD*)-1) {
        id = GetThreadId();
    } else {
        id = thread->reserved[1];
    }
    if (bInTimerSubroutine != 0) {
        iReferThreadStatus(id, &status);
    } else {
        ReferThreadStatus(id, &status);
    }
    if (status.status & 0xF) {
        if (bInTimerSubroutine != 0) {
            iTerminateThread(id);
        } else {
            TerminateThread(id);
        }
        DeleteThread(id);
    } else if (status.status & 0x10) {
        DeleteThread(id);
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_release);
#ifdef SKIP_ASM
int THREAD_release(THREAD* thread)
{
    return THREAD_destroy(thread);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_003E5288__Fv);
#ifdef SKIP_ASM
void func_003E5288() {}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", alarmwakeup);
#ifdef SKIP_ASM
// An alarm handler: wakes the thread passed as its argument.
int alarmwakeup(int alarm, unsigned short time, int thread) {
    return iWakeupThread(thread);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_yieldticks);
#ifdef SKIP_ASM
void THREAD_yieldticks(int ticks)
{
    struct ThreadParam status;

    if (ticks > 0) {
        // Sleep until an alarm, set ticks timer ticks ahead, wakes this thread.
        if (SetAlarm(ticks * timerlinerate / TIMER_getfrequency(),
                     (void (*)(int, unsigned short, void*))alarmwakeup, (void*)GetThreadId()) < 0) {
            REAL_abortmessage(D_00495E20);
        }
        SleepThread();
    } else if (bInTimerSubroutine != 0) {
        iReferThreadStatus(GetThreadId(), &status);
        iRotateThreadReadyQueue(status.currentPriority);
    } else {
        ReferThreadStatus(GetThreadId(), &status);
        RotateThreadReadyQueue(status.currentPriority);
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_yield);
#ifdef SKIP_ASM
void THREAD_yield(int ms)
{
    struct ThreadParam status;
    int ticks;

    if (ms != 0) {
        ticks = ms * TIMERhz / 1000;
        if (ticks <= 0) {
            ticks = 1;
        }
        THREAD_yieldticks(ticks);
    } else if (bInTimerSubroutine != 0) {
        iReferThreadStatus(GetThreadId(), &status);
        iRotateThreadReadyQueue(status.currentPriority);
    } else {
        ReferThreadStatus(GetThreadId(), &status);
        RotateThreadReadyQueue(status.currentPriority);
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_iscurrent);
#ifdef SKIP_ASM
int THREAD_iscurrent(THREAD* thread)
{
    int id;

    id = GetThreadId();
    if (thread == 0) {
        return id == s_Ps2MainThread.reserved[1];
    }
    if (thread == (THREAD*)-1) {
        return 1;
    }
    return id == thread->reserved[1];
}
#endif

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495E20);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_getpriority);
#ifdef SKIP_ASM
// A thread's current priority; null means the main thread, (THREAD*)-1 the calling thread.
int THREAD_getpriority(THREAD* thread)
{
    struct ThreadParam status;
    int id;

    if (thread == 0) {
        id = s_Ps2MainThread.reserved[1];
    } else if (thread == (THREAD*)-1) {
        id = GetThreadId();
    } else {
        id = thread->reserved[1];
    }
    if (bInTimerSubroutine != 0) {
        iReferThreadStatus(id, &status);
    } else {
        ReferThreadStatus(id, &status);
    }
    return status.currentPriority;
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_setpriority);
#ifdef SKIP_ASM
int THREAD_setpriority(THREAD* thread, int priority)
{
    int id;

    if (thread == 0) {
        id = s_Ps2MainThread.reserved[1];
    } else if (thread == (THREAD*)-1) {
        id = GetThreadId();
    } else {
        id = thread->reserved[1];
    }
    if (bInTimerSubroutine != 0) {
        iChangeThreadPriority(id, priority);
    } else {
        ChangeThreadPriority(id, priority);
    }
    return 1;
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_testexit);
#ifdef SKIP_ASM
int THREAD_testexit(THREAD* thread)
{
    struct ThreadParam status;
    int ended;

    if (bInTimerSubroutine != 0) {
        iReferThreadStatus(thread->reserved[1], &status);
    } else {
        ReferThreadStatus(thread->reserved[1], &status);
    }
    ended = 0;
    if ((status.status & 0x10) || status.status == 0) {
        ended = 1;
    }
    return ended;
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_waitexit);
#ifdef SKIP_ASM
// Retail keeps waiting while the time is past the end, not before it.
int THREAD_waitexit(THREAD* thread, int ticks)
{
    struct ThreadParam status;
    int end = TIMER_gettick() + ticks;
    int id = thread->reserved[1];

    do {
        ReferThreadStatus(id, &status);
        if ((status.status & 0x10) || status.status == 0) {
            break;
        }
        THREAD_yieldticks(0);
    } while (ticks == 0 || TIMER_gettick() > end);
    return status.status == 0x10;
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_exit);
#ifdef SKIP_ASM
void THREAD_exit(void) {
    ExitDeleteThread();
}
#endif

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495E58);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495E60);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495E68);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495E70);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495E78);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495E80);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495E90);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495EA0);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495EA8);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495EB0);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495EB8);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495EC0);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495EC8);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495ED0);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495ED8);

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495EE0);

