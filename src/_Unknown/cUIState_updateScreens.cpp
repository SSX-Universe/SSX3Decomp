#include "common.h"
#include "ui/uistate.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/cUIState_updateScreens", updateScreens__8cUIState);
#ifdef SKIP_ASM
void cUIState::updateScreens()
{
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    if (screen != 0) {
        do {
            screen->update();
            screen = static_cast<cUIScreen*>(screen->next());
        } while (!screen->isSentinel());
    }
}
#endif
