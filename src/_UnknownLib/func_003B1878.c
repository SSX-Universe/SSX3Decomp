#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B1878", func_003B1878);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x420];
    int Unknown420;
    int Unknown424;
    int Unknown428;
    char Unknown42C[8];
    int Unknown434;
    int Unknown438;
    int Unknown43C;
} tUnknown0050A088;

extern tUnknown0050A088* D_0050A088[];
extern int D_005094F8[];
extern unsigned char D_0044C2D8[];

int func_003B1300(int bits);
void func_003B2318(void);

int func_003B1878(void)
{
    int result;
    int value;
    if (D_0050A088[0]->Unknown420 && D_005094F8[0] > 0xAF0) {
        result = func_003B1300(3);
    } else {
        result = 0;
    }
    if (D_0050A088[0]->Unknown424 == 1) {
        D_0050A088[0]->Unknown434 = func_003B1300(7);
    }
    value = func_003B1300(5);
    D_0050A088[0]->Unknown438 = D_0050A088[0]->Unknown420
                                    ? (D_0050A088[0]->Unknown428 ? D_0044C2D8[value] : value << 1)
                                    : value;
    if (func_003B1300(1)) {
        D_0050A088[0]->Unknown43C = func_003B1300(1);
        func_003B1300(1);
        func_003B1300(6);
        func_003B2318();
    } else {
        D_0050A088[0]->Unknown43C = 0;
    }
    return result;
}
#endif
