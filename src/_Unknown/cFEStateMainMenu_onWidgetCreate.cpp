#include "common.h"
#include "fe/festatemainmenu.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/cFEStateMainMenu_onWidgetCreate", onWidgetCreate__16cFEStateMainMenuP8cUIThing);
#ifdef SKIP_ASM
// Tags each of the five main menu options with the value it selects.
void cFEStateMainMenu::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("1conquer")) {
        widget->setMiscData(0xB);
    } else if (widget->getHashName() == GetHashValue32("2quick play")) {
        widget->setMiscData(9);
    } else if (widget->getHashName() == GetHashValue32("3multi play")) {
        widget->setMiscData(0x16);
    } else if (widget->getHashName() == GetHashValue32("4bonus material")) {
        widget->setMiscData(5);
    } else if (widget->getHashName() == GetHashValue32("5online")) {
        widget->setMiscData(0x31);
    }
}
#endif
