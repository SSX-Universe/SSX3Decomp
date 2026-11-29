#include "common.h"
#include "fe/ovstateautosave.h"
#include "main/memcard.h"
#include "main/ssxapp.h"

INCLUDE_ASM("_Unknown/func_00212208", onUpdate__17cOVState_AUTOSAVE);
#ifdef SKIP_ASM
// Starts the profile autosave, then gives it up if the selected card can't take it.
void cOVState_AUTOSAVE::onUpdate()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    if (mState == 1 && !mIsProcessing) {
        manager->writeSetFileType(kMCFileType_Profile, 0);
        mState = 3;
        mIsProcessing = true;
        mIsSavePressed = true;
        mIsOverwriteOK = true;
    } else if (mState == 3) {
        if (!manager->mDevices[manager->mSelectedDevice].bPluggedIn || !manager->mDevices[manager->mSelectedDevice].bValid
            || !manager->mDevices[manager->mSelectedDevice].bFormatted) {
            mIsCancelPressed = true;
            mState = 6;
            mIsSavePressed = false;
            mIsProcessing = false;
        }
    }
    cFEMemCard::onUpdate();
}
#endif
