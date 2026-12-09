#include "common.h"

// realtimer.h declares TIMERhz as an int, which the compiler reaches through gp; retail reads it with an absolute
// lui/%lo, as an array of unknown size would. Hide the header's declaration and declare the array here.
#define TIMERhz TIMERhzDeclaredByHeader
#include "realtimer.h"
#undef TIMERhz
extern int TIMERhz[];

INCLUDE_ASM("_Unknown/func_002AF370", func_002AF370__Fv);
#ifdef SKIP_ASM
// Unnamed: the current time in milliseconds (the timer tick over TIMERhz, times 1000).
unsigned int func_002AF370()
{
    return (unsigned int)((float)TIMER_gettick() / (float)TIMERhz[0] * 1000.0f);
}
#endif
