#include "common.h"
#include "fe/fepopupmultiplayermode.h"
#include "ui/uimenu.h"

INCLUDE_ASM("_Unknown/func_001E0470", onWidgetMenu__29cFEPopupSelectMultiplayerModeP7cUIMenuUiUi);
#ifdef SKIP_ASM
// Messages 2 and 3 move the selection (2 falls through into 3, as in the retail code).
int cFEPopupSelectMultiplayerMode::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    switch (message) {
    case 2:
        menu->setSelectedByIndex(index - 1);
    case 3:
        menu->setSelectedByIndex(index + 1);
        break;
    case 6:
    case 7:
        return 0x101;
    }
    return 0x101;
}
#endif
