#include "common.h"
#include "fe/festatebuyattrib.h"
#include "ui/uithing.h"
#include "ui/uitext.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/cFEStateBuyAttrib_onWidgetCreate", onWidgetCreate__17cFEStateBuyAttribP8cUIThing);
#ifdef SKIP_ASM
void cFEStateBuyAttrib::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("BuyAttributesPrompt")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_OVRCMNBuyAttributesColon"));
    } else if (widget->getHashName() == GetHashValue32("AttribMenu")) {
        mpAttribMenu = widget;
    } else if (widget->getHashName() == GetHashValue32("Buy_yes")) {
        widget->setMiscData(0);
    } else if (widget->getHashName() == GetHashValue32("Buy_no")) {
        widget->setMiscData(1);
    }
}
#endif
