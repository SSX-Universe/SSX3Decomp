#include "common.h"
#include "realtimer.h"
#include "synctask.h"
#include "thread.h"

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_gettick);
#ifdef SKIP_ASM
extern volatile int D_00450DCC[];

int TIMER_gettick(void) {
    return D_00450DCC[0];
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
// 71.7%: same behaviour; the original compares against -1 held in a register (docs/problematic_functions.md).
int func_003E4F80(void)
{
    return TIMER_gettick() - D_00450DE8 >= 0;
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
