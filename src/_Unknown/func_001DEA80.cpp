#include "common.h"
#include "fe/festateoptions.h"

INCLUDE_ASM("_Unknown/func_001DEA80", onWidgetMenu__19cFEPopupOptionResetP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEPopupOptionReset::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    switch (message) {
    case 7:
    case 8:
    case 9:
        return 0x100;
    }
    return defaultWidgetMenuResult();
}
#endif
