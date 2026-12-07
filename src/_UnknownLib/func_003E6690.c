#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E6690", func_003E6690);
#ifdef SKIP_ASM
extern int D_00450DA0[];

// Sets D_00450DA0 for a video mode (1, 2 or 3).
void func_003E6690(int mode)
{
    switch (mode) {
    case 1:
        D_00450DA0[0] = 0x3D86;
        break;
    case 2:
        D_00450DA0[0] = 0x3D09;
        break;
    case 3:
        D_00450DA0[0] = 0x7080;
        break;
    }
}
#endif
