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

INCLUDE_ASM("fe/festaterelogin", onNetEvent__15cFEStateReloginiPv);
#ifdef SKIP_ASM
// The online screens' events: the ones the reconnection handles itself.
int cFEStateRelogin::onNetEvent(int event, void* data)
{
    switch (event) {
    case 0xC9:
        LobbyMan::mLobbyMan->authenticate();
        break;
    case 0xD4:
        LobbyMan::mLobbyMan->selectPersona(LobbyMan::mLobbyMan->currentpersona);
        break;
    case 0x101:
        gotoState(new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine));
        break;
    case 0x111: {
        cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
        LobbyMan::mLobbyMan->reportResults(network->getIsRankedGame(), network->getIsHost() == false,
                                           network->getIsHost() != false, network->getMyStats(),
                                           network->getOpponentStats());
        break;
    }
    default:
        return cFEStateLogin::onNetEvent(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festaterelogin", onPopupEvent__15cFEStateReloginP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x102 is cFEStateNet's (onReloginPopupEvent); the rest go to the login screen.
void cFEStateRelogin::onPopupEvent(cUIState* popup, unsigned int event)
{
    if (popup->miMiscData == 0x102) {
        onReloginPopupEvent(popup, event);
    } else {
        cFEStateLogin::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festaterelogin", onNetConfigPopupEvent__15cFEStateReloginP8cUIStateUi);
#ifdef SKIP_ASM
// Accepting the popup drops back and opens the network configuration.
void cFEStateRelogin::onNetConfigPopupEvent(cUIState* popup, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        cFEStateNet::onPopupEvent(popup, event);
        mpEngine->getStateStack()->popToState();
        mpEngine->getStateStack()->getCurrentState()->setPendingDelete(true);
        getConnMan()->disconnect(0);
        gotoState(new ("cFEStateNetConfig", 0, 0) cFEStateNetConfig(mpEngine));
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_RODATA("fe/festaterelogin", D_00467778);

INCLUDE_RODATA("fe/festaterelogin", D_00467790);

