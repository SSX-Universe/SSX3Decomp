#include "common.h"
#include "fe/festateselectmultiplayermode.h"
#include "ui/uithing.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/func_001A30F8", onWidgetCreate__29cFEStateSelectMultiplayerModeP8cUIThing);
#ifdef SKIP_ASM
// Buttons "1" and "2" carry 0 and 1 as their misc data.
void cFEStateSelectMultiplayerMode::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("1")) {
        widget->setMiscData(0);
    } else if (widget->getHashName() == GetHashValue32("2")) {
        widget->setMiscData(1);
    }
}
#endif
