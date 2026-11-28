#include "common.h"
#include "_Unknown/cFEStateLodge.h"

INCLUDE_ASM("_Unknown/cFEStateLodge_onWidgetMenu", onWidgetMenu__13cFEStateLodgeP7cUIMenuUiUi);
#ifdef SKIP_ASM
// Events 7-9 give 0x100.
int cFEStateLodge::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    switch (event) {
    case 7:
    case 8:
    case 9:
        return 0x100;
    }
    return defaultWidgetMenuResult();
}
#endif
