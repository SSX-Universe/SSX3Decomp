// Out-of-line copies of the inlines in beintsavefile.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/beintcharacter_15C6C8.
#include "common.h"
#include "be/beintsavefile.h"

INCLUDE_ASM("inline/beintsavefile_15C6D8", submit__16cBESaveInterface);
#ifdef SKIP_ASM
void cBESaveInterface::submit() {}
#endif

INCLUDE_ASM("inline/beintsavefile_15C6D8", discard__16cBESaveInterface);
#ifdef SKIP_ASM
void cBESaveInterface::discard() {}
#endif
