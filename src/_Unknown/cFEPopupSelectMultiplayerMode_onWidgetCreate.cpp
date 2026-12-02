#include "common.h"
#include "bx/hashname.h"
#include "ui/uimenu.h"
#include "fe/fepopupmultiplayermode.h"

INCLUDE_ASM("_Unknown/cFEPopupSelectMultiplayerMode_onWidgetCreate", onWidgetCreate__29cFEPopupSelectMultiplayerModeP8cUIThing);
#ifdef SKIP_ASM
// Makes the menu a horizontal wrapping one showing both modes, and gives each entry its mode number.
void cFEPopupSelectMultiplayerMode::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("menu0000")) {
        cUIMenu* menu = static_cast<cUIMenu*>(widget);
        menu->setOrientation(cUIThing::kOrientation_Vertical);
        menu->setScrollableMenu(2);
        menu->setWrap(true);
    } else if (widget->getHashName() == GetHashValue32("0")) {
        widget->setMiscData(0);
    } else if (widget->getHashName() == GetHashValue32("1")) {
        widget->setMiscData(1);
    }
}
#endif
