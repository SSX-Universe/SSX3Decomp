#include "common.h"
#include "main/ssxapp.h"
#include "main/memcard.h"
#include "fe/ovstateautosave.h"
#include "ui/uitext.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/cOVState_AUTOSAVE_displayOn", displayOn__17cOVState_AUTOSAVE);
#ifdef SKIP_ASM
// While the card is busy saving, pulses the warning icon and shows the autosaving text; otherwise hides them.
void cOVState_AUTOSAVE::displayOn()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    if (mIsProcessing == mLastProcessState) {
        return;
    }
    mLastProcessState = mIsProcessing;
    cUIThing* icon = mpScreen->getObjectByHashName(GetHashValue32("exclam"));
    if (icon == 0) {
        return;
    }
    if (mIsProcessing && !manager->isManagerDone() && mState != 6) {
        cUIAnimation* anim = getEngine()->getAnimBank()->getAnimationByHashName(GetHashValue32("@pulsingicon"));
        if (anim) {
            icon->playAnimation(anim, 9, 0, false);
        }
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("autosave_text")));
        text->setVisible(true);
        text->setUnicodeStringByID(GetHashValue32("kT_MEMAutosaving"));
    } else {
        icon->deleteAnimation();
        mpScreen->getObjectByHashName(GetHashValue32("autosave_text"))->setVisible(false);
    }
}
#endif
