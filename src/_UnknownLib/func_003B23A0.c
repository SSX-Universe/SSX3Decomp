#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B23A0", func_003B23A0);
#ifdef SKIP_ASM
extern int D_00509610[];
extern int D_00509614[];
extern int D_00509618[];
extern int D_0050961C[];
extern int D_00509620[];
extern int D_00509624[];
extern char D_00495630[];
extern char D_00495658[];
extern char D_00495688[];

int func_003B1300(int bits);
void func_003B2360(char* label);

void func_003B23A0(void)
{
    D_00509610[0] = func_003B1300(1);
    D_00509614[0] = func_003B1300(8);
    D_00509618[0] = func_003B1300(1);
    func_003B1300(7);
    func_003B2360(D_00495630);
    D_0050961C[0] = func_003B1300(0x14);
    func_003B2360(D_00495658);
    D_00509620[0] = func_003B1300(0x16);
    func_003B2360(D_00495688);
    D_00509624[0] = func_003B1300(0x16);
}
#endif
