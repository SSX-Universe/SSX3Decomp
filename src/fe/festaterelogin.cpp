#include "common.h"
#include "fe/festaterelogin.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"
#include "bx/hashname.h"
#include "bx/memman.h"
#include "be/be.h"
#include "be/beintnetwork.h"
#include "be/belibrary.h"
#include "fe/festatenetaccount.h"
#include "fe/festatenetconfig.h"
#include "fe/fereal.h"
#include "main/ssxapp.h"
#include "online/lobbyman.h"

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
#ifdef SKIP_ASM
// The online screens' events: the ones the reconnection handles itself.
int cFEStateRelogin::func_001A8E40(int event, void* data)
{
    switch (event) {
    case 0xC9:
        LobbyMan::mLobbyMan->func_0025C610();
        break;
    case 0xD4:
        LobbyMan::mLobbyMan->func_0025CD50(LobbyMan::mLobbyMan->Unknown80);
        break;
    case 0x101:
        func_001A8A40(new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine));
        break;
    case 0x111: {
        SSXApp->BE->getInterface(kInt_Network);
        tBENetworkDB& options = cBENetworkInterface::networkOpt;
        LobbyMan::mLobbyMan->func_0025FD50(options.bIsRankedGame, options.bIsHost == false, options.bIsHost != false,
                                           reinterpret_cast<int>(&options.Unknown330),
                                           reinterpret_cast<int>(&options.Unknown3DC));
        break;
    }
    default:
        return cFEStateLogin::func_001A8E40(event, data);
    }
    return 0;
}
#endif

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

INCLUDE_ASM("fe/festaterelogin", func_001BF378__15cFEStateReloginP8cUIStateUi);
#ifdef SKIP_ASM
// Accepting the popup drops back and opens the network configuration.
void cFEStateRelogin::func_001BF378(cUIState* popup, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        cFEStateNet::onPopupEvent(popup, event);
        mpEngine->getStateStack()->func_0039F698();
        mpEngine->getStateStack()->getCurrentState()->setPendingDelete(true);
        func_002591B8()->func_002636F0(0);
        func_001A8A40(new ("cFEStateNetConfig", 0, 0) cFEStateNetConfig(mpEngine));
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_RODATA("fe/festaterelogin", D_00467778);

INCLUDE_RODATA("fe/festaterelogin", D_00467790);

