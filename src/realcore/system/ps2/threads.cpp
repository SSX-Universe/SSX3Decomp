#include "common.h"
#include "eekernel.h"
#include "thread.h"
#include "realtimer.h"

// The main thread's id: reserved[1] of the main thread's THREAD (the PSP build's static s_PspMainThread).
// Only this word is used here; July 17 checked, no name.
extern int D_00450DFC;
// Nonzero while running in an interrupt handler (see realcore/system/cmn/mutex2).
extern int D_00450DE4;

INCLUDE_ASM("realcore/system/ps2/threads", THREAD_yieldticks);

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
