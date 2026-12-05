#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D8190", func_003D8190);
#ifdef SKIP_ASM
extern int D_004A484C; /* gp+0x175C: re-entry guard */
int func_003DA3F0(int a);
int func_003D7EC8(int a);
int func_003D9BD8(int a);

void func_003D8190(void) {
    if (D_004A484C == 0) {
        D_004A484C = 1;
        if (func_003DA3F0(0) != 0) {
            func_003D9BD8(0);
        } else if (func_003D7EC8(0) != 0) {
            func_003D9BD8(0);
        }
    }
    D_004A484C = 0;
}
#endif
