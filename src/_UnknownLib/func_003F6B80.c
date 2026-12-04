#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6B80", func_003F6B80);
#ifdef SKIP_ASM
extern int func_003F6C40(void);

int func_003F6B80(void) {
    return func_003F6C40() & 1;
}
#endif
