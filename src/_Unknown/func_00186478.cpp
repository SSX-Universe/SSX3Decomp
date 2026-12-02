#include "common.h"
#include "fe/festatecredits.h"
#include "ui/uiengine.h"
#include "ui/uiinput.h"
#include "ui/uistatestack.h"

INCLUDE_ASM("_Unknown/func_00186478", onWidgetMenu__17cFEOptionsCreditsP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEOptionsCredits::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    switch (message) {
    case 6:
    case 8:
    case 9:
        return 0x100;
    }
    return 0x101;
}
#endif
