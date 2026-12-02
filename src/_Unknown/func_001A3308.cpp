#include "common.h"
#include "fe/festatempcircuit.h"
#include "ui/uilistbox.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/func_001A3308", onGainFocus__17cFEStateMPCircuitP8cUIState);
#ifdef SKIP_ASM
// Plays the frame named after the circuit the list box shows.
void cFEStateMPCircuit::onGainFocus(cUIState* state)
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("ListBox")));
    if (list) {
        unsigned int frame = mpScreen->getFrameByLabel(GetHashValue32(list->getCurrentAsciiText()));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
    }
    func_001A34A8();
    cUIState::onGainFocus(state);
}
#endif
