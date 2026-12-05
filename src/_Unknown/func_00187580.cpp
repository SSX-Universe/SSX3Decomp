#include "common.h"
#include "fe/festatememcard.h"
#include "main/memcard.h"
#include "main/ssxapp.h"

INCLUDE_ASM("_Unknown/func_00187580", onPopupEvent__15cFEStateMemCardP8cUIStateUi);
#ifdef SKIP_ASM
// 99.84%, see docs/problematic_functions.md.
void cFEStateMemCard::onPopupEvent(cUIState* popup, unsigned int event)
{
    cFEMemCard::onPopupEvent(popup, event);
    if (mPopupType == 0x15) {
        cMCOverlayManager* manager = SSXApp->getMCManager();
        manager->selectDevice(0);
        manager->setSelectedDevice();
        if (!(mCard1MissingSavedFileTypeFlags & 2)) {
            func_00187920();
            return;
        }
        if (!(mCard1MissingSavedFileTypeFlags & 1)) {
            func_001877B0();
            return;
        }
        func_00187318();
    } else {
        if (mPopupType == 0xA && event == 0xF) {
            func_00187318();
            return;
        }
        if (mPopupType == 4) {
            func_00187318();
        } else if (event - 0xF < 2 && mPopupType == 0x14) {
            bool cancelled = event != 0x10;
            if (cancelled) {
                cancel();
                SSXApp->getMCManager()->update();
                func_00187270();
            } else {
                mIsRetryPressed = true;
            }
        }
    }
}
#endif
