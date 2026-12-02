#include "common.h"
#include "fe/festatelegal.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/func_00187CB8", onUpdate__13cFEStateLegal);
#ifdef SKIP_ASM
// Shows the legal screen for 240 frames, then plays its way out.
void cFEStateLegal::onUpdate()
{
    cUIState::onUpdate();
    if (++mDisplayTicks == 240) {
        unsigned int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
        getEngine()->getStateStack()->pop(1);
    }
}
#endif
