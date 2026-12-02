#include "common.h"
#include "fe/festaterelogin.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/func_001D5240", onPopupEvent__15cFEStateReloginP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x102 is cFEStateNet's (func_001A9668); the rest go to the login screen.
void cFEStateRelogin::onPopupEvent(cUIState* popup, unsigned int event)
{
    if (popup->miMiscData == 0x102) {
        func_001A9668(popup, event);
    } else {
        cFEStateLogin::onPopupEvent(popup, event);
    }
}
#endif
