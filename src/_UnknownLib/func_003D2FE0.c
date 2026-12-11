#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D2FE0", PATH_shutdown);
#ifdef SKIP_ASM
int PATH_destroy(int id);
extern char D_0044F42C[];
extern int D_0044F430[];

int PATH_shutdown()
{
    PATH_destroy(-1);
    D_0044F42C[0] = 0;
    D_0044F430[0] = 0;
    return 0;
}
#endif
