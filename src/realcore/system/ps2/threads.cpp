#include "common.h"
#include "eekernel.h"
#include "thread.h"
#include "realtimer.h"
#include "abortmsg.h"

// The main thread's id: reserved[1] of the main thread's THREAD (the PSP build's static s_PspMainThread).
// Only this word is used here; July 17 checked, no name.
extern int D_00450DFC;
// Nonzero while running in an interrupt handler (see realcore/system/cmn/mutex2).
extern int D_00450DE4;
// Alarm ticks (horizontal syncs) per second: 15750, 15625 or 28800, set by func_003E6690 for the video mode.
extern int D_00450DA0;
// "THREAD_yieldticks - ERROR SETTING WAKEUP ALARM." and a newline (unsplit .rodata).
extern const char D_00495E20[];
// The wakeup alarm handler (_UnknownLib/func_003E5290.c): wakes the thread passed as its argument.
extern "C" int func_003E5290(int alarm, unsigned short time, int thread);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_init);

INCLUDE_ASM("realcore/system/ps2/threads", func_003E5068);

INCLUDE_ASM("realcore/system/ps2/threads", func_003E5098);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_createparam);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_destroy);

INCLUDE_ASM("realcore/system/ps2/threads", func_003E5268);
#ifdef SKIP_ASM
int func_003E5268(THREAD* thread)
{
    return THREAD_destroy(thread);
}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_003E5288__Fv);
#ifdef SKIP_ASM
void func_003E5288() {}
#endif

INCLUDE_ASM("realcore/system/ps2/threads", func_003E5290);
#ifdef SKIP_ASM
// An alarm handler: wakes the thread passed as its argument.
int func_003E5290(int alarm, unsigned short time, int thread) {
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
        if (SetAlarm(ticks * D_00450DA0 / TIMER_getfrequency(),
                     (void (*)(int, unsigned short, void*))func_003E5290, (void*)GetThreadId()) < 0) {
            REAL_abortmessage(D_00495E20);
        }
        SleepThread();
    } else if (D_00450DE4 != 0) {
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
    } else if (D_00450DE4 != 0) {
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
        return id == D_00450DFC;
    }
    if (thread == (THREAD*)-1) {
        return 1;
    }
    return id == thread->reserved[1];
}
#endif

INCLUDE_RODATA("realcore/system/ps2/threads", D_00495E20);

INCLUDE_ASM("realcore/system/ps2/threads", func_003E5498);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_setpriority);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_testexit);

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_waitexit);

INCLUDE_ASM("realcore/system/ps2/threads", func_003E5678);
#ifdef SKIP_ASM
void func_003E5678(void) {
    ExitDeleteThread();
}
#endif
