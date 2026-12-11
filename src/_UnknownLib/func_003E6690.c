#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E6690", TIMER_setvideomode);
#ifdef SKIP_ASM
extern int timerlinerate[];

// Sets timerlinerate for a video mode (1, 2 or 3).
void TIMER_setvideomode(int mode)
{
    switch (mode) {
    case 1:
        timerlinerate[0] = 0x3D86;
        break;
    case 2:
        timerlinerate[0] = 0x3D09;
        break;
    case 3:
        timerlinerate[0] = 0x7080;
        break;
    }
}
#endif
