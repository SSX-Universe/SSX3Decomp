// Out-of-line copies of the inlines in fememcard.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cFEMemCard.
#include "common.h"
#include "fe/fememcard.h"

// The default constructor (never called).
INCLUDE_ASM("inline/fememcard_1DDE18", __10cFEMemCard);
#ifdef SKIP_ASM
cFEMemCard::cFEMemCard() : cOVState(0, (tOVStateEnum)0)
{
}
#endif
