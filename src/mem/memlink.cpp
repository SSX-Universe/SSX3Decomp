#include "common.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2E50[] = "%s LINK";
#endif

INCLUDE_ASM("mem/memlink", MEMCLASS_link);
