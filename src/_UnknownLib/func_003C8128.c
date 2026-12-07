#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C8128", func_003C8128);
#ifdef SKIP_ASM
typedef struct {
    char Unknown000[0xC];
    short Unknown00C;
    char Unknown00E[0x1D2];
    void (*Unknown1E0)();
} tUnknown00515B40;

extern tUnknown00515B40 D_00515B40;
void func_003CBB78();

void func_003C8128()
{
    D_00515B40.Unknown1E0 = func_003CBB78;
    D_00515B40.Unknown00C = 0x400;
}
#endif
