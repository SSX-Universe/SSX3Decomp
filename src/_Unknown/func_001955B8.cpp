#include "common.h"
#include "fe/festatebonusmaterial.h"

INCLUDE_ASM("_Unknown/func_001955B8", onWidgetMenu__21cFEStateBonusMaterialP7cUIMenuUiUi);
#ifdef SKIP_ASM
// 63%: same results; retail tests < 10 and < 8 separately with a movn. See docs/problematic_functions.md.
int cFEStateBonusMaterial::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index)
{
    if (event >= 10) {
        return 0x101;
    }
    if (event < 8) {
        return 0x101;
    }
    return 0x100;
}
#endif
