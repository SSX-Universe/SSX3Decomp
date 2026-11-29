#include "common.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/MEM_print", MEM_print);
#ifdef SKIP_ASM
void MEM_print()
{
    MEM_printclass(D_004A2E78);
}
#endif
