#include "common.h"
#include "bx/hashname.h"
#include "fe/ovstatepause.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"

INCLUDE_ASM("_Unknown/cOVState_PAUSE_ONLINE_ERROR_displayPingTimedOut", displayPingTimedOut__27cOVState_PAUSE_ONLINE_ERROR);
#ifdef SKIP_ASM
// Shows the "server check timed out" text.
void cOVState_PAUSE_ONLINE_ERROR::displayPingTimedOut()
{
    if (mpScreen) {
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("TextInfo")));
        if (text && mbShouldDisplayAuxInfo) {
            text->setUnicodeStringByID(GetHashValue32("kT_PauseErrorServerCheckTimedOut"));
        }
        text->setVisible(mbShouldDisplayAuxInfo);
    }
}
#endif
