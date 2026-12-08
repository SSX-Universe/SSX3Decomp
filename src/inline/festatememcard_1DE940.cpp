// Out-of-line copies of the inlines in festatememcard.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cUnknownFEStateNet46B6F8.
#include "common.h"
#include "fe/festatememcard.h"

INCLUDE_ASM("inline/festatememcard_1DE940", onWidgetEvent__15cFEStateMemCardP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateMemCard::onWidgetEvent(cUIThing* widget, unsigned int event)
{
}
#endif

INCLUDE_ASM("inline/festatememcard_1DE940", hideActionButtons__15cFEStateMemCardb);
#ifdef SKIP_ASM
void cFEStateMemCard::hideActionButtons(bool hide)
{
}
#endif

// The default constructor (never called).
INCLUDE_ASM("inline/festatememcard_1DE940", __15cFEStateMemCard);
#ifdef SKIP_ASM
cFEStateMemCard::cFEStateMemCard() : cFEMemCard(0, 0)
{
}
#endif
