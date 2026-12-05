#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D8040", func_003D8040);
#ifdef SKIP_ASM
extern int D_004A484C; /* gp+0x175C: re-entry guard */
int func_003DA3F0(int a);
int func_003D7EC8(int a);
int func_003D9BD8(int a);

int func_003D8040(int a) {
    int result = 0;

    if (D_004A484C == 0) {
        D_004A484C = 1;
        if (func_003DA3F0(a) != 0 || func_003D7EC8(a) != 0) {
            result = func_003D9BD8(a);
        }
    }
    D_004A484C = 0;
    return result;
}
#endif
