#include "common.h"
#include "ui/uistate.h"
#include "ui/uiengine.h"
#include "ui/uiinput.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/cUIState_onUpdate", onUpdate__8cUIState);
#ifdef SKIP_ASM
// Polls both pads (mCtrlBits says which ones may press a key). The first pad with input goes to
// onInputBegin, then to the focused screens until one takes it, and finally to onInputAlways.
void cUIState::onUpdate()
{
    cUIInput* input = getEngine()->mpInput;
    char mask = mCtrlBits;
    for (mCurrentCtrl = 0; mCurrentCtrl < 2; mCurrentCtrl++) {
        input->setPadNum(mCurrentCtrl);
        if (input->isActive() && (input->getKeyReady() || (input->keyPressed() && (mask & 1)))) {
            if (!onInputBegin(input)) {
                cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
                if (screen) {
                    do {
                        if (screen->hasFocus() && screen->onInput(input)) {
                            break;
                        }
                        screen = static_cast<cUIScreen*>(screen->next());
                    } while (!screen->isSentinel());
                }
            }
            onInputAlways(input);
            break;
        }
        mask >>= 1;
    }
    mCurrentCtrl = -1;
}
#endif
