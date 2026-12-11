#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003D2FE0", PATH_shutdown);
#ifdef SKIP_ASM
int PATH_destroy(int id);
extern char inited[];
extern int pflock[];

int PATH_shutdown()
{
    PATH_destroy(-1);
    inited[0] = 0;
    pflock[0] = 0;
    return 0;
}
#endif
