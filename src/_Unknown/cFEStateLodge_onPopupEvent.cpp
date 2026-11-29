#include "common.h"
#include "bx/hashname.h"
#include "bx/memman.h"
#include "fe/felocale.h"
#include "fe/fepopup.h"
#include "fe/festatelodge.h"
#include "fe/festateprofile.h"
#include "main/ssxapp.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cFEStateLodge_onPopupEvent", onPopupEvent__13cFEStateLodgeP8cUIStateUi);
#ifdef SKIP_ASM
// Answers to the save and quit prompts: mPathToSaveProfile is the prompt that is up.
void cFEStateLodge::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 15:
        mbIsYesOrNo = true;
        if (mPathToSaveProfile == 6 || mPathToSaveProfile == 0x10 || mPathToSaveProfile == 0x11) {
            getEngine()->getStateStack()->pop(1);
        }
        break;
    case 16:
        mbIsYesOrNo = false;
        getEngine()->getStateStack()->pop(1);
        switch (mPathToSaveProfile) {
        case 0x10:
            bToNextState = true;
            onWidgetEvent(mpScreen->getObjectByHashName(GetHashValue32("option_0")), 5);
            break;
        case 0x11: {
            bToNextState = true;
            int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            cUIState* next = getEngine()->getCustomInterface()->getNextState(this, 6);
            if (next != 0) {
                getEngine()->getStateStack()->pushCheck(next);
            }
            break;
        }
        }
        break;
    case 22:
        if (popup->getHashName() != 0) {
            break;
        }
        if (!mbIsYesOrNo) {
            break;
        }
        switch (mPathToSaveProfile) {
        case 0x10: {
            cFEStateProfileLoad* load = new ("cFEStateProfileLoad", 0x100, 0)
                cFEStateProfileLoad(getEngine(), 3, mCtrlBits);
            load->mTypeOfQuit = 1;
            load->setMode(1);
            getEngine()->getStateStack()->pushSpecial(load, false, true);
            break;
        }
        case 0x11: {
            cFEStateProfileLoad* load = new ("cFEStateProfileLoad", 0x100, 0)
                cFEStateProfileLoad(getEngine(), 3, mCtrlBits);
            load->mTypeOfQuit = 2;
            load->setMode(1);
            getEngine()->getStateStack()->pushSpecial(load, false, true);
            break;
        }
        case 6: {
            unsigned short* message = SSXApp->getFELocale()->getString("kT_CMNSaveBeforeQuit");
            cFEPopupConfirm* confirm = new ("cFEPopupConfirm", 0x100, 0)
                cFEPopupConfirm(getEngine(), this, message, false, false, 0, false, false);
            mPathToSaveProfile = 0x11;
            getEngine()->getStateStack()->pushPopup(confirm);
            break;
        }
        }
        break;
    case 21:
        break;
    }
}
#endif
