#include "common.h"
#include "fe/festatebonusmaterial.h"

INCLUDE_ASM("_Unknown/func_001955B8", onWidgetMenu__21cFEStateBonusMaterialP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateBonusMaterial::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index)
{
    switch (event) {
    case 8:
    case 9:
        return 0x100;
    }
    return defaultWidgetMenuResult();
}
#endif
