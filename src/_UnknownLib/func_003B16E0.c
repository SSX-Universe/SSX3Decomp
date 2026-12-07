#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B16E0", func_003B16E0);
#ifdef SKIP_ASM
extern char D_00509648[];
extern char* D_0050A088[];
extern int D_0044C378[];
extern int D_0044C37C[];
extern int D_0044C380[];
extern int D_00509628[];
extern int D_0050962C[];
extern int D_00509630[];
extern int D_00509634[];
extern int D_00509638[];
extern int D_0050963C[];
extern int D_00509640[];
extern char D_00495468[];

int func_003B1300(int bits);
void func_003B2360(char* label);
void func_003B1988(void);

void func_003B16E0(void)
{
    if (D_0050A088[0] == D_00509648) {
        D_0044C378[0] = D_0044C37C[0] + 1;
        D_0044C380[0] = 1;
    }
    D_00509628[0] = func_003B1300(1);
    D_0050962C[0] = func_003B1300(5);
    D_00509630[0] = func_003B1300(6);
    func_003B2360(D_00495468);
    D_00509634[0] = func_003B1300(6);
    D_00509638[0] = func_003B1300(6);
    D_0050963C[0] = func_003B1300(1);
    D_00509640[0] = func_003B1300(1);
    func_003B1988();
}
#endif
