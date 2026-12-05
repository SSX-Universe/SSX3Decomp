#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D80B0", func_003D80B0);
#ifdef SKIP_ASM
extern int D_004A484C; /* gp+0x175C: re-entry guard */
extern unsigned int D_0044FFF8[][8];

void func_003D9A40(void);
int func_003DA418(unsigned int a);
void func_003D7C38(unsigned int a);
int func_003D9BD8(int a);

void func_003D80B0(int index) {
    unsigned int a;
    unsigned int b;
    int ok;
    int valid;

    if (D_004A484C == 0) {
        D_004A484C = 1;
        a = D_0044FFF8[1][index];
        b = D_0044FFF8[2][index];
        valid = 1;
        if (a >= 16) {
            valid = 0;
        }
        if (b >= 16) {
            valid = 0;
        }
        if (valid) {
            func_003D9A40();
            ok = func_003DA418(b);
            func_003D7C38(b);
            if (ok) {
                func_003D9BD8(index);
            }
        }
    }
    D_004A484C = 0;
}
#endif
