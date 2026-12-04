#include "common.h"
#include "realexit.h"

// The PSP build names this file exit.cpp; the unit is realexit because objects are named by basename and
// sce/libkernl/exit already has exit.o.

// The registered exit functions.
extern void (*D_00450C78[64])(void);

INCLUDE_ASM("realcore/system/cmn/realexit", REAL_restore);
#ifdef SKIP_ASM
void REAL_restore(void)
{
    int i;

    for (i = 63; i >= 0; i--) {
        if (D_00450C78[i] != 0) {
            D_00450C78[i]();
        }
        D_00450C78[i] = 0;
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
// 45.1%: the second loop indexes D_00450C78[i] each pass in retail, see docs/problematic_functions.md
void REAL_addexit(void (*func)(void))
{
    int i;

    for (i = 0; i < 64; i++) {
        if (D_00450C78[i] == func) {
            return;
        }
    }
    for (i = 0; i < 64; i++) {
        if (D_00450C78[i] == 0) {
            D_00450C78[i] = func;
            return;
        }
    }
}
#endif
