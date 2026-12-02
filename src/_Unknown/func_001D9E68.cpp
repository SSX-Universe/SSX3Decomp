#include "common.h"
#include "fe/festatenethelppopup.h"
#include "main/ssxapp.h"
#include "input/input.h"
#include "input/inputpad.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"

INCLUDE_ASM("_Unknown/func_001D9E68", onUpdate__20cFEStateNetHelpPopup);

#ifdef SKIP_ASM
// Closes the popup once no pad holds up any more.
void cFEStateNetHelpPopup::onUpdate()
{
    bool held = false;
    for (int i = 0; i < 2; i++) {
        cInput* input = SSXApp->getInput(i);
        if (input->isActive() && input->getValue(kIS_UIUpHeld) != 0.0f) {
            held = true;
        }
    }
    if (!held) {
        getEngine()->getStateStack()->pop(1);
    }
}
#endif
