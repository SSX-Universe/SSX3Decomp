#include "common.h"
#include "fe/festaterelogin.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/func_001D5078", onCreateScreen__15cFEStateRelogin);
#ifdef SKIP_ASM
void cFEStateRelogin::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("248lobby_reconnect"), 0);
    if (mpScreen != 0) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif
