#include "common.h"
#include "realtimer.h"

// descriptive file name: the PS2 timer's line rate for each video mode. A one-function file after MEM_copy at the
// end of the realcore system library; the PSP build has no counterpart (its timer needs no line rate).

INCLUDE_ASM("realcore/system/ps2/timermode", TIMER_setvideomode);
#ifdef SKIP_ASM
// Sets timerlinerate (lines a second) for video mode 1, 2 or 3: 15750, 15625 or 28800.
void TIMER_setvideomode(int mode)
{
    switch (mode) {
    case 1:
        timerlinerate = 0x3D86;
        break;
    case 2:
        timerlinerate = 0x3D09;
        break;
    case 3:
        timerlinerate = 0x7080;
        break;
    }
}
#endif
