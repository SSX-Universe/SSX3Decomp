#include "common.h"
#include "main/game.h"
#include "bx/appman.h"
#include "fe/messagecenter.h"

INCLUDE_ASM("_Unknown/func_001E1458", func_001E1458__Fv);
#ifdef SKIP_ASM
void func_001E1458()
{
    if (D_004A20C0 == 0) {
        if (D_004A20C8 == 0) {
            D_004A20C8 = 1;
            func_001E12F0();
        }
        int tick = cAppMan::TheAppMan->Tick;
        if (tick - D_004A20BC > 600) {
            func_001E14C0(1);
            D_004A20BC = tick;
        }
    }
}
#endif
