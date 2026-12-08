// Out-of-line copies of the inlines in beintcharacter.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/beintstat_15C678.
#include "common.h"
#include "be/beintcharacter.h"

INCLUDE_ASM("inline/beintcharacter_15C6C8", submit__21cBECharacterInterface);
#ifdef SKIP_ASM
void cBECharacterInterface::submit() {}
#endif

INCLUDE_ASM("inline/beintcharacter_15C6C8", discard__21cBECharacterInterface);
#ifdef SKIP_ASM
void cBECharacterInterface::discard() {}
#endif
