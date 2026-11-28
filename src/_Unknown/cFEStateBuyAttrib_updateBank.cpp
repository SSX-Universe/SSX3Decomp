#include "common.h"
#include "bx/hashname.h"
#include "fe/festatebuyattrib.h"
#include "fe/festatecharequip.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"

INCLUDE_ASM("_Unknown/cFEStateBuyAttrib_updateBank", updateBank__17cFEStateBuyAttrib);
#ifdef SKIP_ASM
// Shows the money in the bank in the screen's "CurrentMoney" text.
void cFEStateBuyAttrib::updateBank()
{
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("CurrentMoney")));
    if (text != 0) {
        text->setAsciiString(getDollarString(mBank));
    }
}
#endif
