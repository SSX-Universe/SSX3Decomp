#include "common.h"
#include "realexit.h"
#include "realtimer.h"

// The PSP build names this file exit.cpp; the unit is realexit because objects are named by basename and
// sce/libkernl/exit already has exit.o.

// The registered exit functions.
void (*exitfunctions[64])(void) = {0};
// The rest of this unit's .data: ten words nothing in the game reads, the video mode's line rate
// (realcore/system/ps2/timermode sets it) and the flag DEBUG_break traps on (debugexit: the name realcore's
// systemvars gives the flag in the MOH and GoldenEye GC symbol tables).
int D_00450D78[10] = { 0 };
int timerlinerate = 0;
int debugexit = 0;

INCLUDE_ASM("realcore/system/cmn/realexit", REAL_restore);
#ifdef SKIP_ASM
void REAL_restore(void)
{
    int i;

    for (i = 63; i >= 0; i--) {
        if (exitfunctions[i] != 0) {
            exitfunctions[i]();
        }
        exitfunctions[i] = 0;
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/realexit", REAL_exit);
#ifdef SKIP_ASM
void REAL_exit(void)
{
    REAL_restore();
    __asm__ volatile("break 63, 1023");
}
#endif

INCLUDE_ASM("realcore/system/cmn/realexit", REAL_addexit);
#ifdef SKIP_ASM
void REAL_addexit(void (*func)(void))
{
    int i;

    for (i = 0; i < 64; i++) {
        if (exitfunctions[i] == func) {
            return;
        }
    }
    for (i = 0; i < 64; i++) {
        if (exitfunctions[i] == 0) {
            exitfunctions[i] = func;
            break;
        }
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/realexit", REAL_removeexit);
#ifdef SKIP_ASM
void REAL_removeexit(void (*func)(void))
{
    int i;

    for (i = 0; i < 64; i++) {
        if (exitfunctions[i] == func) {
            exitfunctions[i] = 0;
            break;
        }
    }
}
#endif
