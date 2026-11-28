#include "common.h"
#include "bx/hashname.h"
#include "fe/festatebuyattrib.h"
#include "fe/festatecharequip.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"

INCLUDE_ASM("_Unknown/cFEStateBuyAttrib_updateTotalCost", updateTotalCost__17cFEStateBuyAttrib);
#ifdef SKIP_ASM
// Shows the total cost in the screen's "AttributeCost" text.
void cFEStateBuyAttrib::updateTotalCost()
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("AttributeCost")));
    if (text != 0) {
        text->setAsciiString(getDollarString(mTotalCost));
    }
}
#endif
