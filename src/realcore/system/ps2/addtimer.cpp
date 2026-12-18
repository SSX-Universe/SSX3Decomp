#include "common.h"
#include "realtimer.h"

// PAL only (v1.00 and v2.00): NTSC-U has no addtimer unit. The PSP build has the same pair in addtimer.cpp of
// librealsystem; PAL's cPS2ExecutionMan::init and purge call them. They add and remove a client function of
// timer 1 (inittmr's tmrsub[8], which tmrint calls on every tick).
#ifndef VERSION_US

INCLUDE_ASM("realcore/system/ps2/addtimer", TIMER_addtask);
#ifdef SKIP_ASM
// Adds func to the timer's client functions, unless it is there already or all eight slots are taken.
void TIMER_addtask(void (*func)(void))
{
    int i;

    for (i = 0; i < 8; i++) {
        if (tmrsub[i] == func) {
            return;
        }
    }
    for (i = 0; i < 8; i++) {
        if (tmrsub[i] == 0) {
            tmrsub[i] = func;
            return;
        }
    }
}
#endif

INCLUDE_ASM("realcore/system/ps2/addtimer", TIMER_removetask);
#ifdef SKIP_ASM
// Takes func out of the timer's client functions.
void TIMER_removetask(void (*func)(void))
{
    int i;

    for (i = 0; i < 8; i++) {
        if (tmrsub[i] == func) {
            tmrsub[i] = 0;
            return;
        }
    }
}
#endif

#endif // VERSION_US
