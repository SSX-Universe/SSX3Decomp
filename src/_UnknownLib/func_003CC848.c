#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003CC848", func_003CC848);
#ifdef SKIP_ASM
typedef struct {
    char Unknown00[0xF];
    char Unknown0F;
    int Unknown10;
} tUnknown00515B40;

extern tUnknown00515B40 D_00515B40;
void func_003CBEC8();

void func_003CC848()
{
    D_00515B40.Unknown10 = 0;
    func_003CBEC8();
    D_00515B40.Unknown0F = 0;
}
#endif
