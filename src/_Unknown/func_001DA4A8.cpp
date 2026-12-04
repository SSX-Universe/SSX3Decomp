#include "common.h"
#include "fe/festatenethelppopup.h"

INCLUDE_ASM("_Unknown/func_001DA4A8", clear__20cFEStateNetHelpPopup);
#ifdef SKIP_ASM
void cFEStateNetHelpPopup::clear()
{
    miNumOptions = 0;
    muiScreenName = 0;
    for (int i = 2; i >= 0; i--) {
        muiDescription[i] = 0;
    }
    muiBottomText = 0;
    for (int i = 0; i < 7; i++) {
        muiOptions[i] = 0;
        meObject[i] = -1;
    }
}
#endif
