#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B5B68", func_003B5B68);
#ifdef SKIP_ASM
void SNDSYS_entercritical();
void SNDSYS_leavecritical();
int func_003C4EC8(int* base);

int func_003B5B68(int* base)
{
    int size;
    SNDSYS_entercritical();
    size = func_003C4EC8(base);
    SNDSYS_leavecritical();
    return size;
}
#endif
