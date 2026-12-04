#include "common.h"

INCLUDE_ASM("_UnknownLib/sn114lib/func_003D66C0", func_003D66C0);
#ifdef SKIP_ASM
extern int func_003D6498(int a, int b);

int func_003D66C0(int a, unsigned int b) {
    int result = 0;

    if (b < 8) {
        result = func_003D6498(a, b);
    }
    return result;
}
#endif
