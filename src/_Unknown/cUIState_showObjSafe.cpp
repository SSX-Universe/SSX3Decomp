#include "common.h"
#include "ui/uistate.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/cUIState_showObjSafe", showObjSafe__8cUIStatePc);
#ifdef SKIP_ASM
void cUIState::showObjSafe(char* name)
{
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    if (screen != 0) {
        do {
            cUIThing* thing = screen->getObjectByHashName(GetHashValue32(name));
            if (thing != 0) {
                thing->setVisible(true);
                return;
            }
            screen = static_cast<cUIScreen*>(screen->next());
        } while (!screen->isSentinel());
    }
}
#endif
