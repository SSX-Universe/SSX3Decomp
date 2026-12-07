#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6538", func_003F6538);
#ifdef SKIP_ASM
void func_003F63F0();
int func_003F6348(void);
int func_003F6520(int index);

int func_003F6538()
{
    int i;
    func_003F63F0();
    for (i = 0; i < func_003F6348(); i++) {
        if (func_003F6520(i) == 1) {
            return 1;
        }
    }
    return 0;
}
#endif
