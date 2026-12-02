#include "common.h"
#include "fe/festatebonusmaterial.h"
#include "ui/uithing.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/func_00195540", onWidgetCreate__21cFEStateBonusMaterialP8cUIThing);
#ifdef SKIP_ASM
// Buttons "1" to "3" carry 0 to 2 as their misc data.
void cFEStateBonusMaterial::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("1")) {
        widget->setMiscData(0);
    }
    if (widget->getHashName() == GetHashValue32("2")) {
        widget->setMiscData(1);
    }
    if (widget->getHashName() == GetHashValue32("3")) {
        widget->setMiscData(2);
    }
}
#endif
