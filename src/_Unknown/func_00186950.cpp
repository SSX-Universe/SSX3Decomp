#include "common.h"
#include "fe/festateeventselect.h"
#include "ui/uimenu.h"

INCLUDE_ASM("_Unknown/func_00186950", onWidgetMenu__19cFEStateEventSelectP7cUIMenuUiUi);
#ifdef SKIP_ASM
// 0x101 when the map template handled the menu event, 0 otherwise.
int cFEStateEventSelect::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value)
{
    if (!mMap.onWidgetMenu(menu, event, value)) {
        return 0;
    }
    return 0x101;
}
#endif
