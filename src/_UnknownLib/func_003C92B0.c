#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C92B0", func_003C92B0);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x18];
    void (*Unknown018[6])();
    char Unknown030[0x30];
    int Unknown060[6];
} tUnknown00515B40;

extern tUnknown00515B40 D_00515B40;
void func_003CA028();
void func_003CA388();
void func_003CA610();

void func_003C92B0()
{
    D_00515B40.Unknown018[3] = func_003CA028;
    D_00515B40.Unknown060[3] = 0x2C;
    D_00515B40.Unknown060[4] = 0x54;
    D_00515B40.Unknown018[4] = func_003CA388;
    D_00515B40.Unknown018[5] = func_003CA610;
    D_00515B40.Unknown060[5] = 0x3C;
}
#endif
