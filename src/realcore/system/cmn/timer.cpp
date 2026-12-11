#include "common.h"
#include "realtimer.h"
#include "synctask.h"
#include "thread.h"

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_gettick);
#ifdef SKIP_ASM
extern volatile int ticks[];

int TIMER_gettick(void) {
    return ticks[0];
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_elapsedticks);
#ifdef SKIP_ASM
extern int timerlastelapsed; // the tick of the last TIMER_elapsedticks call
extern int timertimeout; // the tick the timeout below ends at

// Ticks since the last call.
int TIMER_elapsedticks(void)
{
    int last = timerlastelapsed;
    int now = TIMER_gettick();
    timerlastelapsed = now;
    return now - last;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_reset);
#ifdef SKIP_ASM
// Clears the last-call tick, the tick count and the timeout.
void TIMER_reset(void)
{
    int* deadline = &timertimeout;
    timerlastelapsed = 0;
    ticks[0] = 0;
    *deadline = 0;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_settimeout);
#ifdef SKIP_ASM
// Not in the 2005 libraries. Starts a timeout of `ticks` ticks.
void TIMER_settimeout(int ticks)
{
    timertimeout = TIMER_gettick() + ticks;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_waittimeout);
#ifdef SKIP_ASM
// Not in the 2005 libraries. Waits for the timeout to end, running the sync tasks and yielding meanwhile.
void TIMER_waittimeout(void)
{
    while (!TIMER_testtimeout()) {
        SYNCTASK_run(0);
        THREAD_yield(0);
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_testtimeout);
#ifdef SKIP_ASM
// Not in the 2005 libraries. Whether the timeout has ended.
int TIMER_testtimeout(void)
{
    int sinceDeadline = TIMER_gettick() - timertimeout;
    if (sinceDeadline > -1)
        return 1;
    return 0;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_waitticks);
#ifdef SKIP_ASM
// Waits the given number of timer ticks, running the sync tasks and yielding meanwhile.
void TIMER_waitticks(int ticks)
{
    int end = TIMER_gettick() + ticks;

    while (TIMER_gettick() - end < 0) {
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
