#include "common.h"
#include "be/be.h"
#include "bx/hashname.h"
#include "bx/memman.h"
#include "fe/fecustom.h"
#include "fe/felocale.h"
#include "fe/fepopup.h"
#include "fe/festatelodge.h"
#include "fe/festateprofile.h"
#include "main/ssxapp.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cFEStateLodge_onWidgetEvent", onWidgetEvent__13cFEStateLodgeP8cUIThingUi);
#ifdef SKIP_ASM
// Non-zero for the lodge menu entries that do something, by the widget's data.
extern int D_00441AF8[];

// Saving and quitting ask for confirmation, the profile entry loads one, and the rest move to the state the
// front end gives.
void cFEStateLodge::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    switch (event) {
    case 5: {
        if (D_00441AF8[widget->getMiscData()] == 0) {
            break;
        }
        cBE::getBE()->getInterface(kInt_Option);
        if (widget->getMiscData() == 0 && !bToNextState) {
            unsigned short* message = SSXApp->getFELocale()->getString("kT_CMNSaveProgress");
            cFEPopupConfirm* popup = new ("cFEPopupConfirm", 0x100, 0)
                cFEPopupConfirm(getEngine(), this, message, false, false, 0, false, false);
            mPathToSaveProfile = 0x10;
            getEngine()->getStateStack()->pushPopup(popup);
            break;
        }
        unsigned int action = widget->getMiscData();
        if (action == 6 && !bToNextState) {
            unsigned short* message = SSXApp->getFELocale()->getString("kT_OVRCMNQuitTitlePrompt");
            cFEPopupConfirm* popup = new ("cFEPopupConfirm", 0x100, 0)
                cFEPopupConfirm(getEngine(), this, message, false, false, 0, false, false);
            mPathToSaveProfile = action;
            getEngine()->getStateStack()->pushPopup(popup);
        } else if (action == 8) {
            static_cast<cFECustom*>(getEngine()->getCustomInterface())->Unknown0C = 0x27;
            cFEStateProfileLoad* load = new ("cFEStateProfileLoad", 0, 0)
                cFEStateProfileLoad(getEngine(), 3, 1 << mCurrentCtrl);
            getEngine()->getStateStack()->push(load);
        } else {
            int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            cUIState* next = getEngine()->getCustomInterface()->getNextState(this, widget->getMiscData());
            if (next != 0) {
                getEngine()->getStateStack()->push(next);
            }
        }
        break;
    }
    }
}
#endif
