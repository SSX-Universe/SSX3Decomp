#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B17A8", func_003B17A8);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0x430];
    int Unknown430;
} tUnknown0050A088;

extern tUnknown0050A088* D_0050A088[];
extern int D_00509554[];
extern unsigned int D_00509558[];
extern int D_0050955C[];
extern int D_00509560[];
extern int D_00509564[];
extern int D_00509568[];
extern int D_0050956C[];

int func_003B1300(int bits);
void func_003B2318(void);
void func_003B1988(void);
void func_003B2440(void);

void func_003B17A8(void)
{
    D_0050A088[0]->Unknown430 = 0;
    D_00509554[0] = func_003B1300(0xA);
    D_00509558[0] = func_003B1300(3);
    D_0050955C[0] = func_003B1300(0x10);
    if (D_00509558[0] - 2 < 2) {
        D_00509560[0] = func_003B1300(1);
        D_00509564[0] = func_003B1300(3);
    }
    if (D_00509558[0] == 3) {
        D_00509568[0] = func_003B1300(1);
        D_0050956C[0] = func_003B1300(3);
    }
    func_003B2318();
    func_003B1988();
    func_003B2440();
}
#endif
