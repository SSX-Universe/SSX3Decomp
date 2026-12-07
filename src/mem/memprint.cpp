#include "common.h"
#include "debug.h"
#include "realmem.h"

INCLUDE_ASM("mem/memprint", MEM_printclass);
#ifdef SKIP_ASM
void MEM_printclass(int classID)
{
    MEM_printclassf(classID, "%-12s %-24.24s %08lx %11lu %11lu %04x %04x %3s %s", DEBUG_trace);
}
#endif

INCLUDE_ASM("mem/memprint", MEM_print);
#ifdef SKIP_ASM
void MEM_print()
{
    MEM_printclass(mb_default);
}
#endif

INCLUDE_RODATA("mem/memprint", D_004800A8);

