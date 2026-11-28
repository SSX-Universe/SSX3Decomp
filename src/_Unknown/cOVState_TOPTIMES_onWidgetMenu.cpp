#include "common.h"
#include "fe/ovstates.h"

INCLUDE_ASM("_Unknown/cOVState_TOPTIMES_onWidgetMenu", onWidgetMenu__17cOVState_TOPTIMESP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_TOPTIMES::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value)
{
    if (event == 6) {
        return defaultWidgetMenuResult();
    }
    return 0;
}
#endif
