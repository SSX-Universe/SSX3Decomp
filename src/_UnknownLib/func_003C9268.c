#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C9268", func_003C9268);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x18];
    void (*Unknown018[6])();
    char Unknown030[0x30];
    int Unknown060[6];
} tUnknown00515B40;

extern tUnknown00515B40 D_00515B40;
void func_003C9AC8();
void func_003C9BC8();
void func_003C9D28();

void func_003C9268()
{
    D_00515B40.Unknown018[0] = func_003C9AC8;
    D_00515B40.Unknown060[0] = 0x2C;
    D_00515B40.Unknown018[1] = func_003C9BC8;
    D_00515B40.Unknown060[1] = 0x30;
    D_00515B40.Unknown018[2] = func_003C9D28;
    D_00515B40.Unknown060[2] = 0x34;
}
#endif
