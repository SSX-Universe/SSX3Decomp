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
extern int D_00450DEC; // the tick of the last TIMER_elapsedticks call
extern int D_00450DE8; // the tick the timeout below ends at

// Ticks since the last call.
int TIMER_elapsedticks(void)
{
    int last = D_00450DEC;
    int now = TIMER_gettick();
    D_00450DEC = now;
    return now - last;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", func_003E4EE8);
#ifdef SKIP_ASM
// Clears the last-call tick, the tick count and the timeout.
void func_003E4EE8(void)
{
    int* deadline = &D_00450DE8;
    D_00450DEC = 0;
    ticks[0] = 0;
    *deadline = 0;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", func_003E4F08);
#ifdef SKIP_ASM
// Not in the 2005 libraries. Starts a timeout of `ticks` ticks.
void func_003E4F08(int ticks)
{
    D_00450DE8 = TIMER_gettick() + ticks;
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", func_003E4F40);
#ifdef SKIP_ASM
// Not in the 2005 libraries. Waits for the timeout to end, running the sync tasks and yielding meanwhile.
void func_003E4F40(void)
{
    while (!func_003E4F80()) {
        SYNCTASK_run(0);
        THREAD_yield(0);
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/timer", func_003E4F80);
#ifdef SKIP_ASM
// Not in the 2005 libraries. Whether the timeout has ended.
int func_003E4F80(void)
{
    int sinceDeadline = TIMER_gettick() - D_00450DE8;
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
