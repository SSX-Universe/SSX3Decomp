#include "common.h"
#include "bx/hashname.h"
#include "fe/fecustom.h"
#include "ui/uistate.h"

INCLUDE_ASM("_Unknown/func_001A07C8", onScreenEvent__9cFECustomP9cUIScreenUi);
#ifdef SKIP_ASM
// On the "whitefade" screen event, tells the transition state (handleEvent 1).
bool cFECustom::onScreenEvent(cUIScreen* screen, unsigned int event)
{
    if (event == GetHashValue32("whitefade")) {
        if (mpTransition) {
            mpTransition->handleEvent(1, 0);
        }
        return true;
    }
    return false;
}
#endif
