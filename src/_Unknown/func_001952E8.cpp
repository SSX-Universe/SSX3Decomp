#include "common.h"
#include "fe/festatemainmenu.h"

INCLUDE_ASM("_Unknown/func_001952E8", onWidgetMenu__16cFEStateMainMenuP7cUIMenuUiUi);
#ifdef SKIP_ASM
// Message 6 is swallowed once the menu is moving on to the next state.
int cFEStateMainMenu::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    switch (message) {
    case 6:
        return !mGoToNextState ? 1 : 0x101;
    case 9:
        return 0x100;
    }
    return 0x101;
}
#endif
