#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B5B68", SNDmemlargest);
#ifdef SKIP_ASM
void SNDSYS_entercritical();
void SNDSYS_leavecritical();
int SNDDRV_memlargest(int* base);

int SNDmemlargest(int* base)
{
    int size;
    SNDSYS_entercritical();
    size = SNDDRV_memlargest(base);
    SNDSYS_leavecritical();
    return size;
}
#endif
