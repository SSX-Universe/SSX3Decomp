#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C92F8", func_003C92F8);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0x18];
    void (*Unknown018[12])();
    char Unknown048[0x18];
    int Unknown060[12];
} tUnknown00515B40;

extern tUnknown00515B40 D_00515B40;
void func_003C9420();
void func_003C9618();
void func_003C9960();

void func_003C92F8()
{
    D_00515B40.Unknown018[6] = func_003C9420;
    D_00515B40.Unknown060[6] = 0x2C;
    D_00515B40.Unknown018[8] = func_003C9960;
    D_00515B40.Unknown060[8] = 0x3C;
    D_00515B40.Unknown018[7] = func_003C9618;
    D_00515B40.Unknown060[7] = 0x30;
    D_00515B40.Unknown018[9] = func_003C9420;
    D_00515B40.Unknown060[9] = 0x2C;
    D_00515B40.Unknown018[11] = func_003C9960;
    D_00515B40.Unknown060[11] = 0x3C;
    D_00515B40.Unknown018[10] = func_003C9618;
    D_00515B40.Unknown060[10] = 0x30;
}
#endif
