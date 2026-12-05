#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D6840", func_003D6840);
#ifdef SKIP_ASM
#include "_UnknownLib/sn114lib/sn114lib.h"

extern int D_0044FFA8[];
extern int D_004506A0[];

typedef struct {
    unsigned short id;
    int value;
} UnkEntry_00450660;

extern UnkEntry_00450660 D_00450660[];

int func_003D6840(int a, int b, int c) {
    int i;
    long j;

    D_0044FF90[0] = a;
    D_004A4838 = c;
    D_0044FF90[1] = 0;
    D_0044FF90[2] = 0;
    D_0044FFA8[0] = 0;
    D_0044FFA8[1] = 0;
    D_0044FFA8[2] = 0;
    D_004A482C = func_003D76F0;
    D_004A4834 = b;
    func_003DB790(b);
    func_003D9A40();
    func_003DA3C0(0);
    for (i = 7; i >= 0; i--) {
        D_004506A0[i] = 0;
    }
    func_003D8278();
    for (j = 0; j < 8; j++) {
        D_00450660[(int)j].id = 0xFFFF;
        D_00450660[(int)j].value = 0;
    }
    func_003D6D40();
    func_003D71D8();
    D_004A4820 = SN114LIB_INIT_MAGIC;
    return 1;
}
#endif
