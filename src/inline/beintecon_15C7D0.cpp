// Out-of-line copies of the inlines in beintecon.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/beintscore_15C7C0.
#include "common.h"
#include "be/beintecon.h"

INCLUDE_ASM("inline/beintecon_15C7D0", submit__16cBEEconInterface);
#ifdef SKIP_ASM
void cBEEconInterface::submit() {}
#endif

INCLUDE_ASM("inline/beintecon_15C7D0", discard__16cBEEconInterface);
#ifdef SKIP_ASM
void cBEEconInterface::discard() {}
#endif
