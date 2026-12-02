#include "common.h"
#include "fe/festateoptions.h"

INCLUDE_ASM("_Unknown/func_001DEA80", onWidgetMenu__19cFEPopupOptionResetP7cUIMenuUiUi);
#ifdef SKIP_ASM
// 63%: same results; retail tests < 10 and < 7 separately with a movn. See docs/problematic_functions.md.
int cFEPopupOptionReset::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    if (message >= 10) {
        return 0x101;
    }
    if (message < 7) {
        return 0x101;
    }
    return 0x100;
}
#endif
