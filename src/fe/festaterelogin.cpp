#include "common.h"
#include "fe/festaterelogin.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"
#include "bx/hashname.h"

INCLUDE_ASM("fe/festaterelogin", __15cFEStateReloginP9cUIEngine);
#ifdef SKIP_ASM
cFEStateRelogin::cFEStateRelogin(cUIEngine* engine) : cFEStateLogin(engine)
{
    mHashName = 0x34;
}
#endif

INCLUDE_ASM("fe/festaterelogin", onCreateScreen__15cFEStateRelogin);
#ifdef SKIP_ASM
void cFEStateRelogin::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("248lobby_reconnect"), 0);
    if (mpScreen != 0) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/festaterelogin", onWidgetCreate__15cFEStateReloginP8cUIThing);
#ifdef SKIP_ASM
void cFEStateRelogin::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("TextReconnecting")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_POPUPCMNReconnecting"));
    }
}
#endif

INCLUDE_ASM("fe/festaterelogin", func_001A8E40__15cFEStateReloginiPv);

INCLUDE_ASM("fe/festaterelogin", onPopupEvent__15cFEStateReloginP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x102 is cFEStateNet's (func_001A9668); the rest go to the login screen.
void cFEStateRelogin::onPopupEvent(cUIState* popup, unsigned int event)
{
    if (popup->miMiscData == 0x102) {
        func_001A9668(popup, event);
    } else {
        cFEStateLogin::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festaterelogin", func_001D5280);

INCLUDE_RODATA("fe/festaterelogin", D_00467778);

INCLUDE_RODATA("fe/festaterelogin", D_00467790);

