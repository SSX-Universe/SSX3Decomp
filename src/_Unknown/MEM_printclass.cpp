#include "common.h"
#include "debug.h"
#include "realmem.h"

INCLUDE_ASM("_Unknown/MEM_printclass", MEM_printclass);

#ifdef SKIP_ASM
void MEM_printclass(int classID)
{
    MEM_printclassf(classID, "%-12s %-24.24s %08lx %11lu %11lu %04x %04x %3s %s", DEBUG_trace);
}
#endif
