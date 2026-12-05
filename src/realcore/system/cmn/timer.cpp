#include "common.h"
#include "realtimer.h"

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_waitticks);

INCLUDE_ASM("realcore/system/cmn/timer", TIMER_getfrequency);
#ifdef SKIP_ASM
int TIMER_getfrequency()
{
    return TIMERhz;
}
#endif
