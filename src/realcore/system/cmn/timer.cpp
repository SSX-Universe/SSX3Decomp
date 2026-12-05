#include "common.h"
#include "realtimer.h"
#include "synctask.h"
#include "thread.h"

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_waitticks);
#ifdef SKIP_ASM
// Waits the given number of timer ticks, running the sync tasks and yielding meanwhile.
void TIMER_waitticks(int ticks)
{
    int end = func_003E4E98() + ticks;

    while (func_003E4E98() - end < 0) {
        SYNCTASK_run(0);
        THREAD_yield(0);
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_getfrequency);
#ifdef SKIP_ASM
int TIMER_getfrequency()
{
    return TIMERhz;
}
#endif
