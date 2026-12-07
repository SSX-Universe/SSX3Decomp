#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F62F8", func_003F62F8);
#ifdef SKIP_ASM
typedef struct {
    int Unknown0;
    int Unknown4;
} tUnknown00525F80;

extern tUnknown00525F80 D_00525F80[];
void func_0040C220();
int func_003F5E90(int id, int kind);

int func_003F62F8(void)
{
    int first;
    func_0040C220();
    first = func_003F5E90(D_00525F80[0].Unknown4, 1);
    return first | func_003F5E90(D_00525F80[0].Unknown0, 2);
}
#endif
