#include "common.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/cUIState_onRender2D", onRender2D__8cUIState);
#ifdef SKIP_ASM
void cUIState::onRender2D()
{
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    if (screen != 0) {
        onPreRender2D();
        do {
            cUIThing* root = &screen->mRootGroup;
            if (root->isVisible()) {
                root->render2D(0.0f, 0.0f);
            }
            screen = static_cast<cUIScreen*>(screen->next());
        } while (!screen->isSentinel());
    }
}
#endif
