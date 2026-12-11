#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E5A10", SYNCTASK_runticks);
#ifdef SKIP_ASM
int TIMER_gettick(void);
int SYNCTASK_run(int arg);

// Runs the sync tasks for up to ticks ticks, stopping early when one returns nonzero.
int SYNCTASK_runticks(int ticks)
{
    int result = 0;
    int end = TIMER_gettick() + ticks;
    while (TIMER_gettick() < end && !result) {
        result = SYNCTASK_run(0);
    }
    return result;
}
#endif
