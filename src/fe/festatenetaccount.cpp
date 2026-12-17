#include "common.h"
#include "bx/hashname.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "fe/festatenetbase.h"
#include "online/lobbyman.h"
#include "fe/fereal.h"
#include "fe/festatenetcreate.h"
#include "fe/festatenethelppopup.h"
#include "ui/uistatestack.h"
#include "fe/festatenetconfig.h"
#include "fe/fepopup.h"
#include "bx/memman.h"
#include "fe/festatenetaccount.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/berules.h"
#include "realmem.h"
#include "fe/fefullkeyboard.h"
#include "ui/uitext.h"
#include "ui/uimenu.h"
#include "ui/uilistbox.h"
#include "ui/uitextscroll.h"
#include "util/bxustr.h"
#include "ui/uithing.h"
#include "argb.h"
#include "ui/uiinput.h"
#include "main/ssxapp.h"
#include "online/event.h"
#include "bx/bxstring.h"
#include "network/commsystem.h"
#include "ustr.h"
#include <stdio.h>
#include <string.h>
#include "fe/felocale.h"
#include "bx/appman.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

extern int gFEPath;

// The data of event 0x102 (no source name).
struct tNetErrorReply {
    /* 0x0 */ char Unknown00[0x8];
    /* 0x8 */ unsigned int Unknown08; // a four-character code
};

// What the lobby sends back for a new persona (no source name).
struct tPersonaReply {
    /* 0x0 */ int Unknown00; // an event code, passed on to the base
    /* 0x4 */ char Unknown04[0x4];
    /* 0x8 */ unsigned int Unknown08; // a four-character code
};

INCLUDE_ASM("fe/festatenetaccount", __11cFEStateNetP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cFEStateNet::cFEStateNet(cUIEngine* engine, cUIState* parentState)
    : cUIState(engine, parentState), GainedFocus(0), LastHintUpdate(0), MessageHintStart(0), ChallengeHintStart(0), IgnoreInput(0),
      KeyboardPopup(0), mPopup(0), KeyboardTarget(0), CheckConnection(1), ConnectionLostShown(0), Unknown6B0(0), EventPending(0),
      LockedMessage(0), Unknown6BC(2), SelectedPlayer(" "), PlayerOptionsShown(0)
{
    mUserNum = 0;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", _$_11cFEStateNet);
#ifdef SKIP_ASM
cFEStateNet::~cFEStateNet()
{
    while (!HeldEvents.empty()) {
        const online::Event* event = HeldEvents.front();
        HeldEvents.pop_front();
        delete event;
    }
    if (LockedMessage) {
        delete[] LockedMessage;
        LockedMessage = 0;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", setFEPath__Fi);
#ifdef SKIP_ASM
void setFEPath(int path)
{
    gFEPath = path;
    if (path == 0) {
        if (BuddyMan::mBuddyMan && BuddyMan::mBuddyMan->isConnected()) {
            if (!BuddyMan::mBuddyMan) {
                BuddyMan::construct();
            }
            if (!BuddyMan::mBuddyMan->isConnected()) {
                BuddyMan::mBuddyMan->reconnect();
            }
            if (!BuddyMan::mBuddyMan) {
                LobbyMan::mLobbyMan->disconnect();
            }
            BuddyMan::mBuddyMan->disconnect();
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onCreateScreen__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::onCreateScreen()
{
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onUpdate__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::onUpdate()
{
    updateNotifyHints();
    blinkNotifyHints();
    cUIState::onUpdate();
    cFEStateNet::handleEvent(0x114, 0);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onGainFocus__11cFEStateNetP8cUIState);
#ifdef SKIP_ASM
void cFEStateNet::onGainFocus(cUIState* state)
{
    updateSkip();
    cUIState::onGainFocus(state);
    GainedFocus = 1;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onGainTransition__11cFEStateNetb);
#ifdef SKIP_ASM
bool cFEStateNet::onGainTransition(bool firstTime)
{
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", updateSkip__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::updateSkip()
{
    if (needsBuddyConnection()) {
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::construct();
        }
        if (!BuddyMan::mBuddyMan->isConnected()) {
            BuddyMan::mBuddyMan->reconnect();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->disconnect();
        }
        BuddyMan::mBuddyMan->setPresence(1, 0, 0, 0, 0);
    } else {
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::construct();
        }
        if (!BuddyMan::mBuddyMan->isConnected()) {
            BuddyMan::mBuddyMan->reconnect();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->disconnect();
        }
        BuddyMan::mBuddyMan->setPresence(0, 1, 0, 0, 0);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWidgetEvent__11cFEStateNetP8cUIThingUi);
#ifdef SKIP_ASM
// Event 7 opens the help popup.
void cFEStateNet::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget && event == cUIState::kONOPTION) {
        cFEStateNetHelpPopup* help = new ("cFEStateNetHelpPopup", 0x100, 0) cFEStateNetHelpPopup(mpEngine, this);
        help->mbReferEventsToParent = 1;
        setupHelp(help);
        mpEngine->getStateStack()->pushPopup(help);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", checkConnection__11cFEStateNetP8cUIState);
#ifdef SKIP_ASM
// While online, a screen pushed after the connection dropped is deleted and the popup shown instead.
cUIState* cFEStateNet::checkConnection(cUIState* state)
{
    int name = state->getHashName();
    if (CheckConnection && name != 0x31 && name != 0x33 && name != 0x4D && name != 0x4E
        && LobbyMan::mLobbyMan->state == 0) {
        delete state;
        showConnectionLost();
        return 0;
    }
    return state;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", gotoState__11cFEStateNetP8cUIState);
#ifdef SKIP_ASM
bool cFEStateNet::gotoState(cUIState* popup)
{
    if (mpParentState) {
        return static_cast<cFEStateNet*>(mpParentState)->gotoState(popup);
    }
    cUIState* next = checkConnection(popup);
    if (next) {
        int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
        }
        mpEngine->getStateStack()->pushCheck(next);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", queueEvent__11cFEStateNetPQ26online5Event);
#ifdef SKIP_ASM
// Keeps a copy of an event until the screen can process it.
void cFEStateNet::queueEvent(online::Event* event)
{
    if (event) {
        online::Event* copy = event->clone();
        if (copy) {
            HeldEvents.push_back(copy);
        }
    }
}
#endif

INCLUDE_RODATA("fe/festatenetaccount", D_00461A70);

INCLUDE_ASM("fe/festatenetaccount", handleEvent__11cFEStateNetiPv);
#ifdef SKIP_ASM
// The online events (0xC8-0x116) are held back until the screen is processing events.
int cFEStateNet::handleEvent(int event, void* data)
{
    if (static_cast<unsigned int>(event - 0xC8) < 0x4F) {
        if (static_cast<unsigned int>(event - 0x115) < 2 || EventPending) {
            if (event == 0x115 && BuddyMan::mBuddyMan) {
                BuddyMan::mBuddyMan->resetServer();
                BuddyMan::mBuddyMan->disconnect();
            }
            if (canProcessEvents()) {
                if (static_cast<unsigned int>(event - 0x115) < 2) {
                    onNetEvent(static_cast<online::Event*>(data)->Type, data);
                } else {
                    onNetEvent(0x115, 0);
                }
                EventPending = 0;
            } else {
                EventPending = 1;
            }
            return 1;
        }
        if (event != 0x114) {
            queueEvent(static_cast<online::Event*>(data));
        }
        if (!HeldEvents.empty()) {
            if (!canProcessEvents()) {
                return 0;
            }
            if (mAttrState.mHasPopup && mPopup) {
                cPopupInfo* info = &mPopup->info;
                if (info && info->mbDeferEventsFlag) {
                    return 0;
                }
            }
            while (!HeldEvents.empty()) {
                const online::Event* next = HeldEvents.front();
                HeldEvents.pop_front();
                onNetEvent(next->Type, const_cast<online::Event*>(next));
                switch (next->Type) {
                case 0xEC:
                    cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_FEChallenge);
                case 0xED:
                case 0xEF:
                case 0xF1:
                case 0x112:
                case 0x113:
                    updateNotifyHints();
                    break;
                case 0x109:
                    cAudioInterface::bxAudio()->MenuSound(keMenuSoundType_FEMail);
                    updateNotifyHints();
                    break;
                }
                delete next;
            }
        }
    } else {
        onNetEvent(event, data);
    }
    return 0;
}
#endif

INCLUDE_RODATA("fe/festatenetaccount", D_00461B30);

INCLUDE_ASM("fe/festatenetaccount", onNetEvent__11cFEStateNetiPv);
#ifdef SKIP_ASM
int cFEStateNet::onNetEvent(int event, void* data)
{
    switch (event) {
    case 0x115:
    case 0x116:
        showConnectionLost();
        break;
    case 0xDC:
        if (!LobbyMan::mLobbyMan->getCurrentRoomName()) {
            gotoState(new ("cFEStateLobbyMenu", 0, 0) cFEStateLobbyMenu(mpEngine));
        }
        break;
    case 0xEF:
        gotoState(new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine));
        break;
    case 0x102:
        if (static_cast<tNetErrorReply*>(data)->Unknown08 == 'time') {
            showNetInterrupted();
        } else {
            cScreenPopup* popup = createPopup();
            fillLobbyErrorPopup(popup, this, data);
            showPopup(popup);
        }
        break;
    case 0xDD:
    case 0xDE:
    case 0xE0:
    case 0xE1:
        if (mpParentState) {
            mpParentState->handleEvent(event, data);
        }
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", showNetInterrupted__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::showNetInterrupted()
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(ePopupType_1Option);
    popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
    popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNNetInterrupted"));
    popup->info.miMiscData = 0x83E;
    popup->info.setLayerOffset(6);
    showPopup(popup);
    if (!BuddyMan::mBuddyMan) {
        BuddyMan::construct();
    }
    if (!BuddyMan::mBuddyMan->isConnected()) {
        BuddyMan::mBuddyMan->reconnect();
    }
    if (!BuddyMan::mBuddyMan) {
        LobbyMan::mLobbyMan->disconnect();
    }
    BuddyMan::mBuddyMan->disconnect();
    LobbyMan::mLobbyMan->disconnect();
    getConnMan()->disconnect(0);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", openKeyboard__11cFEStateNetP7cUITextPCcT2bii);
#ifdef SKIP_ASM
void cFEStateNet::openKeyboard(cUIText* target, const char* title, const char* input, bool password, int miscData,
                                int maxChars)
{
    openKeyboard(target, password, miscData, maxChars);
    static_cast<cKeyboardPopup*>(KeyboardPopup)->setStatic(title);
    static_cast<cKeyboardPopup*>(KeyboardPopup)->setInputText(input);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", openKeyboard__11cFEStateNetP7cUITextPCUsPCcbii);
#ifdef SKIP_ASM
void cFEStateNet::openKeyboard(cUIText* target, const unsigned short* title, const char* input, bool password, int miscData,
                                int maxChars)
{
    openKeyboard(target, password, miscData, maxChars);
    static_cast<cKeyboardPopup*>(KeyboardPopup)->setStatic(title);
    static_cast<cKeyboardPopup*>(KeyboardPopup)->setInputText(input);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", openKeyboard__11cFEStateNetP7cUITextUiPCcbii);
#ifdef SKIP_ASM
void cFEStateNet::openKeyboard(cUIText* target, unsigned int titleID, const char* input, bool password, int miscData,
                                int maxChars)
{
    openKeyboard(target, password, miscData, maxChars);
    static_cast<cKeyboardPopup*>(KeyboardPopup)->setStatic(titleID);
    static_cast<cKeyboardPopup*>(KeyboardPopup)->setInputText(input);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", openKeyboard__11cFEStateNetP7cUITextbii);
#ifdef SKIP_ASM
void cFEStateNet::openKeyboard(cUIText* target, bool password, int miscData, int maxChars)
{
    cKeyboardPopup* keyboard = new ("cKeyboardPopup", 0x100, 0) cKeyboardPopup(mpEngine, this, password, 0xF);
    KeyboardPopup = keyboard;
    mpScreen->getEngine()->getStateStack()->pushPopup(keyboard);
    KeyboardPopup->miMiscData = miscData;
    static_cast<cKeyboardPopup*>(KeyboardPopup)->setMaxCharacters(maxChars);
    KeyboardTarget = target;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onOnlineCharSelectPopupEvent__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x833: on event 0xF, closes it and opens the online character select.
void cFEStateNet::onOnlineCharSelectPopupEvent(cUIState* state, unsigned int event)
{
    if (event == 0xF) {
        onDefaultPopupEvent(state, 0xF);
        gotoState(new ("cFEStateOnlineCharacterSelect", 0x100, 0) cFEStateOnlineCharacterSelect(mpEngine));
    } else {
        onDefaultPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onChallengePopupEvent__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x834.
void cFEStateNet::onChallengePopupEvent(cUIState* state, unsigned int event)
{
    switch (event) {
    case 0x15:
        Unknown6BC = 2;
        onDefaultPopupEvent(state, 0x15);
        break;
    case 0xF:
        Unknown6BC = 0;
        onDefaultPopupEvent(state, 0xF);
        break;
    case 0x16:
        updateSkip();
        if (Unknown6BC == 0) {
            mpParentState->onPopupEvent(this, 0xF);
        }
        onDefaultPopupEvent(state, 0x16);
        break;
    default:
        onDefaultPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_RODATA("fe/festatenetaccount", D_00461C40);

INCLUDE_RODATA("fe/festatenetaccount", D_00461C60);

INCLUDE_ASM("fe/festatenetaccount", onDefaultPopupEvent__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// The default popup handling: most answers close the popup; 0x16 forgets it when it is the state's own.
void cFEStateNet::onDefaultPopupEvent(cUIState* state, unsigned int event)
{
    switch (event) {
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x14:
        mpEngine->getStateStack()->pop(1);
        break;
    case 0x16:
        if (state == mPopup) {
            mPopup = 0;
        }
        break;
    case 0x13:
    case 0x15:
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onLoginPopupEvent__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x832: on 0x16, goes to the login screen.
void cFEStateNet::onLoginPopupEvent(cUIState* state, unsigned int event)
{
    if (event == 0x16) {
        updateSkip();
        gotoState(new ("cFEStateLogin MemoryCard", 0, 0) cFEStateLogin(mpEngine));
        onDefaultPopupEvent(state, 0x16);
    } else {
        onDefaultPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onChallengeError__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::onChallengeError() {}
#endif

INCLUDE_ASM("fe/festatenetaccount", onStoredPopupEvent__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// The stored popup (KeyboardPopup): on 0x16 it is skipped and forgotten.
void cFEStateNet::onStoredPopupEvent(cUIState* state, unsigned int event)
{
    switch (event) {
    case 0x15:
        onDefaultPopupEvent(state, 0x15);
        break;
    case 0x16:
        updateSkip();
        KeyboardPopup = 0;
        onDefaultPopupEvent(state, 0x16);
        break;
    default:
        onDefaultPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onReturnPopupEvent__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x837: on 0xF or 0x14, closes it and moves on to the chat room (when in a lobby room) or the online main menu.
void cFEStateNet::onReturnPopupEvent(cUIState* state, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        onDefaultPopupEvent(state, event);
        cUIState* next;
        if (LobbyMan::mLobbyMan->getCurrentRoomName() && gNetChallengePending.mPending == 0) {
            next = new ("cFEStateChatRoom", 0, 0) cFEStateChatRoom(mpEngine);
        } else {
            next = new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine);
        }
        gotoState(next);
    } else {
        onDefaultPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWaitPlayerPopupEvent__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNet::onWaitPlayerPopupEvent(cUIState* state, unsigned int event)
{
    if (event != 0xF && event != 0x14) {
        onDefaultPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onReloginPopupEvent__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x83D: drops back and opens the login screen.
void cFEStateNet::onReloginPopupEvent(cUIState* state, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        onDefaultPopupEvent(state, event);
        mpEngine->getStateStack()->popToState();
        IgnoreInput = 1;
        mpEngine->getStateStack()->getCurrentState()->setPendingDelete(true);
        gotoState(new ("cFEStateLogin", 0, 0) cFEStateLogin(mpEngine));
        ConnectionLostShown = 0;
    } else {
        onDefaultPopupEvent(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onNetConfigPopupEvent__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x83E: drops back and opens the network configuration.
void cFEStateNet::onNetConfigPopupEvent(cUIState* state, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        onDefaultPopupEvent(state, event);
        mpEngine->getStateStack()->popToState();
        IgnoreInput = 1;
        mpEngine->getStateStack()->getCurrentState()->setPendingDelete(true);
        gotoState(new ("cFEStateNetConfig", 0, 0) cFEStateNetConfig(mpEngine));
        ConnectionLostShown = 0;
    } else {
        onDefaultPopupEvent(state, event);
    }
}
#endif

INCLUDE_RODATA("fe/festatenetaccount", D_00461CA0);

INCLUDE_RODATA("fe/festatenetaccount", D_00461CC0);

INCLUDE_RODATA("fe/festatenetaccount", D_00461CD8);

INCLUDE_ASM("fe/festatenetaccount", onPopupEvent__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNet::onPopupEvent(cUIState* state, unsigned int event)
{
    if (state == KeyboardPopup) {
        onStoredPopupEvent(state, event);
        return;
    }
    switch (state->miMiscData) {
    case 0x832:
        onLoginPopupEvent(state, event);
        break;
    case 0x833:
        onOnlineCharSelectPopupEvent(state, event);
        break;
    case 0x834:
        onChallengePopupEvent(state, event);
        break;
    case 0x837:
        onReturnPopupEvent(state, event);
        break;
    case 0x836:
        onWaitPlayerPopupEvent(state, event);
        break;
    case 0x83D:
        onReloginPopupEvent(state, event);
        break;
    case 0x83E:
        onNetConfigPopupEvent(state, event);
        break;
    default:
        onDefaultPopupEvent(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", setSelectedPlayer__11cFEStateNetPCc);
#ifdef SKIP_ASM
void cFEStateNet::setSelectedPlayer(const char* text)
{
    SelectedPlayer = text;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", getSelectedPlayer__11cFEStateNet);
#ifdef SKIP_ASM
const char* cFEStateNet::getSelectedPlayer()
{
    return SelectedPlayer;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", maskPassword__11cFEStateNetPCc);
#ifdef SKIP_ASM
void cFEStateNet::maskPassword(const char* text)
{
    int length = strlen(text);
    for (int i = 0; i < length && i < 0x3F; i++) {
        MaskedText[i] = '*';
    }
    if (length == 0) {
        MaskedText[0] = ' ';
        length = 1;
    }
    MaskedText[length] = '\0';
}
#endif

INCLUDE_ASM("fe/festatenetaccount", showConnectionLost__11cFEStateNet);
#ifdef SKIP_ASM
// Drops back and shows the connection-lost popup, once.
void cFEStateNet::showConnectionLost()
{
    if (!ConnectionLostShown) {
        ConnectionLostShown = 1;
        mpEngine->getStateStack()->popToState();
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.mbDeferEventsFlag = true;
        popup->info.setReceivePrevCommand(false);
        popup->info.setLayerOffset(6);
        if (getConnMan()->mConnecting == 0) {
            popup->info.miMiscData = 0x83E;
            popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNNetInterrupted"));
        } else {
            popup->info.miMiscData = 0x83D;
            popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNDisconnected"));
        }
        showPopup(popup);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", fillYesNoList__11cFEStateNetP10cUIListBoxi);
#ifdef SKIP_ASM
// Fills a yes/no list box.
void cFEStateNet::fillYesNoList(cUIListBox* list, int no)
{
    list->mAttr.mOrientation = 0;
    list->mAttr.mWrap = 1;
    list->addEntryByStringID(GetHashValue32("kT_CMNYes"), reinterpret_cast<void*>(1));
    list->addEntryByStringID(GetHashValue32("kT_CMNNo"), 0);
    list->setCurrentEntryByIndex(!no);
    list->setVisible(true);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", fillOnOffList__11cFEStateNetP10cUIListBoxi);
#ifdef SKIP_ASM
// Fills an on/off list box.
void cFEStateNet::fillOnOffList(cUIListBox* list, int off)
{
    list->mAttr.mOrientation = 0;
    list->mAttr.mWrap = 1;
    list->addEntryByStringID(GetHashValue32("kT_CMNOn"), reinterpret_cast<void*>(1));
    list->addEntryByStringID(GetHashValue32("kT_CMNOff"), 0);
    list->setCurrentEntryByIndex(!off);
    list->setVisible(true);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", openMessenger__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::openMessenger()
{
    cFEStateNetMessenger* messenger = new ("cFEStateNetMessenger", 0x100, 0) cFEStateNetMessenger(mpEngine, this);
    messenger->miMiscData = 0x833;
    mpScreen->getEngine()->getStateStack()->pushPopup(messenger);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", showPopup__11cFEStateNetP12cScreenPopup);
#ifdef SKIP_ASM
void cFEStateNet::showPopup(cScreenPopup* popup)
{
    cUIState* top = mpScreen->getEngine()->getStateStack()->getTopState();
    if (popup->mbShowing == 0) {
        if (popup != top) {
            mpScreen->getEngine()->getStateStack()->pushPopup(popup);
        }
    } else {
        popup->setMode(cUIState::kUPDATE);
        mPopup->redrawPopup();
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", createPopup__11cFEStateNet);
#ifdef SKIP_ASM
cScreenPopup* cFEStateNet::createPopup()
{
    if (mPopup == 0) {
        mPopup = new ("createPopup", 0x100, 0) cScreenPopup(mpEngine, this);
        mPopup->info.mbCenterText = false;
    } else {
        mPopup->info.clear();
        mPopup->info.mbCenterText = false;
    }
    return mPopup;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", fillLobbyErrorPopup__11cFEStateNetRP12cScreenPopupP8cUIStatePv);
#ifdef SKIP_ASM
// Fills the popup for a lobby error event: one OK button and the message for the error code ('lock' and 'down'
// build theirs from the event's strings). Unknown codes, 'dnsf' and 'cdev' also disconnect the buddy and lobby
// managers and the connection.
void cFEStateNet::fillLobbyErrorPopup(cScreenPopup*& popup, cUIState* state, void* data)
{
    const online::ErrorEvent* error = static_cast<online::ErrorEvent*>(data);
    int resetNetwork = 0;
    int cheatDevice = 0;
    cScreenPopup* newPopup = createPopup();
    popup = newPopup;
    cPopupInfo* info = &newPopup->info;
    newPopup->info.setPopupType(ePopupType_1Option);
    info->setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
    newPopup->info.setMiscData(0x102);
    switch (error->Error) {
    case 'imst':
        info->setPopupMessage(GetHashValue32("kT_POPUPTITLEInvalidAccount"));
        break;
    case 'iper':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNUserInvalid"));
        break;
    case 'pass':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNPasswordInvalid"));
        break;
    case 'dber':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNDatabaseError"));
        break;
    case 'miss':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNMissingParameter"));
        break;
    case 'invp':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNInvalidParameters"));
        break;
    case 'dupl':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNDuplicate"));
        break;
    case 'maxp':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNMaxPersona"));
        break;
    case 'defp':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNDefaultPersona"));
        break;
    case 'maut':
        newPopup->info.getPopupMessage()->Data = GetHashValue32("kT_POPUPCMNMasterAuth");
        newPopup->info.getPopupMessage()->eType = ePopupStringType_ID;
        newPopup->info.setMiscData(2109);
        break;
    case 'paut':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNPersonaAuth"));
        break;
    case 'urom':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNUnknownRoom"));
        break;
    case 'ulst':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNUnknownRankingList"));
        break;
    case 'uusr':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNUnknownUser"));
        break;
    case 'ugam':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNUnknownGame"));
        break;
    case 'umac':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNUnknownMachine"));
        break;
    case 'rang':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNInvalidRange"));
        break;
    case 'strt':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNInvalidStartPoint"));
        break;
    case 'dete':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNUserDetention"));
        break;
    case 'kick':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNKicked"));
        break;
    case 'host':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNHostNotExist"));
        break;
    case 'ingm':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNUserInGame"));
        break;
    case 'self':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNSelf"));
        break;
    case 'npri':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNRejectPrivate"));
        break;
    case 'nrom':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNNoRoom"));
        break;
    case 'ngam':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNNoGame"));
        break;
    case 'room':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNInRoom"));
        break;
    case 'auth':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNPrivileges"));
        break;
    case 'new0':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNNewsStartIndex"));
        break;
    case 'pset':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNPersonaSet"));
        break;
    case 'nown':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNNotOwner"));
        break;
    case 'logn':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNAlreadyLoggedIn"));
        break;
    case 'filt':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNProfanity"));
        break;
    case 'lock':
        {
        const char* format = "%s\\\\%S\\\\%S";
        const online::AcctLockedEvent* locked = static_cast<const online::AcctLockedEvent*>(error);
        const char* text2 = locked->Intro;
        cFELocale* locale = SSXApp->getFELocale();
        const char* text1 = locked->Date;
        unsigned short* text = locale->getStringByHash(GetHashValue32("kT_POPUPCMNLocked"));
        int length = USTR_length(text) + strlen(text2) + strlen(text1) + 7;
        if (LockedMessage) {
            delete[] LockedMessage;
            LockedMessage = 0;
        }
        LockedMessage = new ("EC_LOCKED", 0, 0) unsigned short[length];
        sprintf(LockedMessage, format, text, text2, text1);
        info->setPopupMessage(LockedMessage);
        break;
    }
    case 'rsrv':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNReserved"));
        break;
    case 'tosa':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNTOSA"));
        break;
    case 'same':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNSameHost"));
        break;
    case 'igno':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNIgnore"));
        break;
    case 'chal':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNAlreadyChallenge"));
        break;
    case 'gpar':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNNoGameParams"));
        break;
    case 'full':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNNoSpace"));
        break;
    case 'disa':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNDisabled"));
        break;
    case 'wolf':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNWolf"));
        break;
    case 'kikh':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNKickHost"));
        break;
    case 'rank':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNNotRanked"));
        break;
    case 'bogu':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNBogus"));
        break;
    case 'quit':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNGameQuit"));
        break;
    case 'soon':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNGameFinishedEarly"));
        break;
    case 'time':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNTimeout"));
        break;
    case 'over':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNOverflow"));
        break;
    case 'badc':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNBadCommandLine"));
        break;
    case 'onln':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNUserOnline"));
        break;
    case 'aunr':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNUserUnranked"));
        break;
    case 'nkik':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNUserNotKicked"));
        break;
    case 'blak':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNBlackListed"));
        break;
    case 'mail':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNInvalidEmail"));
        break;
    case 'pmal':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUP211InvalidParentalEmail"));
        break;
    case 'born':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNInvalidBirthdate"));
        break;
    case 'gend':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNInvalidGender"));
        break;
    case 'spam':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNInvalidSpam"));
        break;
    case 'raut':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNRoomAuth"));
        break;
    case 'neml':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNNoEmail"));
        break;
    case 'many':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNTooMany"));
        break;
    case 'econ':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNClientNotConnected"));
        break;
    case 'igam':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNInvalidGame"));
        break;
    case 'iadr':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNInvalidIPAddress"));
        break;
    case 'npla':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNNotPlayer"));
        break;
    case 'chet':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNCheating"));
        break;
    case 'tooy':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNTooYoung"));
        break;
    case 'nsrv':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNNoServer"));
        break;
    case 'ipas':
        info->setPopupMessage(GetHashValue32("kT_POPUP210AccountNameLength"));
        break;
    case 'inam':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUP210AccountNameLength"));
        break;
    case 'elen':
        info->setPopupMessage(GetHashValue32("kT_POPUP210EmailLength"));
        break;
    case 'itrn':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNInvalidTournamentLength"));
        break;
    case 'join':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNNotJoined"));
        break;
    case 'ajoi':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNAlreadyJoined"));
        break;
    case 'nspc':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNNoSpace"));
        break;
    case 'nfnd':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNNotFound"));
        break;
    case 'xist':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNAlreadyExists"));
        break;
    case 'team':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNInvalidTeam"));
        break;
    case 'maxt':
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNMaxTourn"));
        break;
    case 'tsta':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNTournStarted"));
        break;
    case 'inps':
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNInvalidNewPass"));
        break;
    case 'cdev':
        cheatDevice = 1;
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNCheatDevice"));
        break;
    case 'down':
        {
        cBXString text(static_cast<const online::tDownEvent*>(error)->Text);
        int pos;
        while ((pos = text.find('\n', 0)) != -1) {
            int next = pos + 1;
            if (text.Str[next] == '\n') {
                text.setAt(pos, '\r');
                text.setAt(next, '\r');
            } else {
                text.setAt(pos, ' ');
            }
        }
        info->setPopupMessage(text.Str);
        info->setPopupTitle(GetHashValue32("kT_POPUP200Maintenance2"));
        break;
    }
    case 'dnsf':
        resetNetwork = 1;
        newPopup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNNetInterrupted"));
        break;

    default:
        resetNetwork = 1;
        info->setPopupMessage(GetHashValue32("kT_POPUPCMNUnknownServerError"));
        break;
    }
    if (!resetNetwork) {
        if (!cheatDevice) {
            return;
        }
        info->setMiscData(2109);
    } else {
        cCommSystem::mCommSystem->netConnDisconnect();
        info->setMiscData(2110);
    }
    BuddyMan::func_unknownInstance()->disconnect();
    LobbyMan::mLobbyMan->disconnect();
    getConnMan()->disconnect(0);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", blinkNotifyHints__11cFEStateNet);
#ifdef SKIP_ASM
// Blinks the challenge and message hints: off for the first 31 frames of every 60.
void cFEStateNet::blinkNotifyHints()
{
    unsigned int frame = cAppMan::TheAppMan->TimerTick;
    cUIThing* icon = mpScreen->getObjectByHashName(GetHashValue32("IconChallengeHint"));
    if (icon) {
        if (ChallengeHintStart) {
            icon->setVisible((frame - ChallengeHintStart) % 60 > 30);
        } else {
            icon->setVisible(false);
        }
    }
    cUIThing* count = mpScreen->getObjectByHashName(GetHashValue32("TextMessageCount"));
    icon = mpScreen->getObjectByHashName(GetHashValue32("IconMessageHint"));
    if (icon) {
        if (MessageHintStart) {
            icon->setVisible((frame - MessageHintStart) % 60 > 30);
            if (count) {
                count->setVisible((frame - MessageHintStart) % 60 > 30);
            }
        } else {
            icon->setVisible(false);
            if (count) {
                count->setVisible(false);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", updateNotifyHints__11cFEStateNet);
#ifdef SKIP_ASM
// Once a second, notes when messages or challenges are waiting and shows the number of messages.
void cFEStateNet::updateNotifyHints()
{
    if (mpScreen && needsBuddyConnection()) {
        int frame = cAppMan::TheAppMan->TimerTick;
        if (static_cast<unsigned int>(frame - LastHintUpdate - 1) >= 59) {
            LastHintUpdate = frame;
            int messages = BuddyMan::func_unknownInstance()->getMessageCount();
            if (MessageHintStart) {
                if (messages <= 0) {
                    MessageHintStart = 0;
                }
            } else if (messages > 0) {
                MessageHintStart = frame;
            }
            bool challenged = BuddyMan::func_unknownInstance()->mChallengers.size() != 0;
            if (ChallengeHintStart) {
                if (!challenged) {
                    ChallengeHintStart = 0;
                }
            } else if (challenged) {
                ChallengeHintStart = frame;
            }
            cUIThing* count = mpScreen->getObjectByHashName(GetHashValue32("TextMessageCount"));
            if (count) {
                if (messages > 0) {
                    count->setVisible(true);
                    char buffer[16];
                    sprintf(buffer, "%d", messages);
                    static_cast<cUIText*>(count)->setAsciiString(buffer);
                } else {
                    count->setVisible(false);
                    static_cast<cUIText*>(count)->setAsciiString(" ");
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", showConnectionQuality__FP9cUIScreenii);
#ifdef SKIP_ASM
// Colours the "quality<n><a-e>" bars of row no and shows as many as the ping allows.
void showConnectionQuality(cUIScreen* screen, int no, int ping)
{
    if (screen) {
        tARGB colour(1.0f, 0.22f, 0.54f, 0.1f);
        int count = 5;
        char name[0x20];
        cUIThing* bars[5];
        for (unsigned char i = 0; i < 5; i++) {
            sprintf(name, "quality%d%c", no + 1, i + 'a');
            cUIThing* bar = screen->getObjectByHashName(GetHashValue32(name));
            if (bar) {
                bars[i] = bar;
            }
        }
        if (ping >= 201 && ping < 300) {
            count = 4;
            colour = tARGB(1.0f, 0.22f, 0.54f, 0.1f);
        } else if (ping >= 301 && ping < 400) {
            count = 3;
            colour = tARGB(1.0f, 0.95f, 0.82f, 0.2f);
        } else if (ping >= 401 && ping < 500) {
            count = 2;
            colour = tARGB(1.0f, 0.95f, 0.82f, 0.2f);
        } else if (ping > 500) {
            count = 1;
            colour = tARGB(1.0f, 0.8f, 0.16f, 0.02f);
        }
        for (int j = 0; j < 5; j++) {
            cUIThing* bar = bars[j];
            if (j < count) {
                bar->setVisible(true);
                bar->setColour(colour);
            } else {
                bar->setVisible(false);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", getErrorMessage__11cFEStateNetPC14tNetErrorReply);
#ifdef SKIP_ASM
// The message for an error event's four-character code.
const unsigned short* cFEStateNet::getErrorMessage(const tNetErrorReply* reply)
{
    unsigned int hash;
    switch (reply->Unknown08) {
    case '-dif':
        hash = GetHashValue32("kT_POPUP200DifferentPS2");
        break;
    case '-dev':
        hash = GetHashValue32("kT_POPUP200Locate");
        break;
    case '-cfg':
        hash = GetHashValue32("kT_POPUP200NetConfig");
        break;
    case '-ini':
        hash = GetHashValue32("kT_POPUP200HardwareInit");
        break;
    case '-ton':
        hash = GetHashValue32("kT_POPUP200Dialtone");
        break;
    case '-bsy':
        hash = GetHashValue32("kT_POPUP200Busy");
        break;
    case '-con':
        hash = GetHashValue32("kT_POPUP200Connect");
        break;
    case '-ath':
        hash = GetHashValue32("kT_POPUP200PPP");
        break;
    case '-???':
    case '-dns':
    case 'time':
        hash = GetHashValue32("kT_POPUP200ISPFail");
        break;
    default:
        return 0;
    }
    return SSXApp->FELocale->getStringByHash(hash);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", showWaitPlayerPopup__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::showWaitPlayerPopup()
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(ePopupType_NoButton);
    popup->info.mbDeferEventsFlag = false;
    popup->info.miMiscData = 0x836;
    popup->info.setLayerOffset(6);
    popup->info.mtMessage.Data = GetHashValue32("kT_OVRCMNWaitPlayer");
    popup->info.mtMessage.eType = ePopupStringType_ID;
    popup->info.setReceivePrevCommand(false);
    showPopup(popup);
}
#endif

INCLUDE_RODATA("fe/festatenetaccount", D_00461D28);

INCLUDE_RODATA("fe/festatenetaccount", D_00461D40);

INCLUDE_RODATA("fe/festatenetaccount", D_00461D58);

INCLUDE_RODATA("fe/festatenetaccount", D_00461D68);

INCLUDE_RODATA("fe/festatenetaccount", D_00461D88);

INCLUDE_RODATA("fe/festatenetaccount", D_00461DA0);

INCLUDE_RODATA("fe/festatenetaccount", D_00461DC0);

INCLUDE_RODATA("fe/festatenetaccount", D_00461DE0);

INCLUDE_RODATA("fe/festatenetaccount", D_00461E00);

INCLUDE_RODATA("fe/festatenetaccount", D_00461E20);

INCLUDE_RODATA("fe/festatenetaccount", D_00461E38);

INCLUDE_RODATA("fe/festatenetaccount", D_00461E50);

INCLUDE_RODATA("fe/festatenetaccount", D_00461E70);

INCLUDE_RODATA("fe/festatenetaccount", D_00461E88);

INCLUDE_RODATA("fe/festatenetaccount", D_00461EA0);

INCLUDE_RODATA("fe/festatenetaccount", D_00461EB8);

INCLUDE_RODATA("fe/festatenetaccount", D_00461ED8);

INCLUDE_RODATA("fe/festatenetaccount", D_00461EF0);

INCLUDE_RODATA("fe/festatenetaccount", D_00461F08);

INCLUDE_RODATA("fe/festatenetaccount", D_00461F28);

INCLUDE_RODATA("fe/festatenetaccount", D_00461F40);

INCLUDE_RODATA("fe/festatenetaccount", D_00461F60);

INCLUDE_RODATA("fe/festatenetaccount", D_00461F80);

INCLUDE_RODATA("fe/festatenetaccount", D_00461F98);

INCLUDE_RODATA("fe/festatenetaccount", D_00461FB0);

INCLUDE_RODATA("fe/festatenetaccount", D_00461FC8);

INCLUDE_RODATA("fe/festatenetaccount", D_00461FD8);

INCLUDE_RODATA("fe/festatenetaccount", D_00461FF8);

INCLUDE_RODATA("fe/festatenetaccount", D_00462010);

INCLUDE_RODATA("fe/festatenetaccount", D_00462028);

INCLUDE_RODATA("fe/festatenetaccount", D_00462040);

INCLUDE_RODATA("fe/festatenetaccount", D_00462058);

INCLUDE_RODATA("fe/festatenetaccount", D_00462078);

INCLUDE_RODATA("fe/festatenetaccount", D_00462090);

INCLUDE_RODATA("fe/festatenetaccount", D_004620A8);

INCLUDE_RODATA("fe/festatenetaccount", D_004620C8);

INCLUDE_RODATA("fe/festatenetaccount", D_004620E0);

INCLUDE_RODATA("fe/festatenetaccount", D_004620F0);

INCLUDE_RODATA("fe/festatenetaccount", D_00462108);

INCLUDE_RODATA("fe/festatenetaccount", D_00462118);

INCLUDE_RODATA("fe/festatenetaccount", D_00462130);

INCLUDE_RODATA("fe/festatenetaccount", D_00462140);

INCLUDE_RODATA("fe/festatenetaccount", D_00462158);

INCLUDE_RODATA("fe/festatenetaccount", D_00462170);

INCLUDE_RODATA("fe/festatenetaccount", D_00462190);

INCLUDE_RODATA("fe/festatenetaccount", D_004621A8);

INCLUDE_RODATA("fe/festatenetaccount", D_004621C0);

INCLUDE_RODATA("fe/festatenetaccount", D_004621D8);

INCLUDE_RODATA("fe/festatenetaccount", D_004621E8);

INCLUDE_RODATA("fe/festatenetaccount", D_00462200);

INCLUDE_RODATA("fe/festatenetaccount", D_00462218);

INCLUDE_RODATA("fe/festatenetaccount", D_00462230);

INCLUDE_RODATA("fe/festatenetaccount", D_00462248);

INCLUDE_RODATA("fe/festatenetaccount", D_00462268);

INCLUDE_RODATA("fe/festatenetaccount", D_00462280);

INCLUDE_RODATA("fe/festatenetaccount", D_00462298);

INCLUDE_RODATA("fe/festatenetaccount", D_004622B8);

INCLUDE_RODATA("fe/festatenetaccount", D_004622D0);

INCLUDE_RODATA("fe/festatenetaccount", D_004622E8);

INCLUDE_RODATA("fe/festatenetaccount", D_00462308);

INCLUDE_RODATA("fe/festatenetaccount", D_00462320);

INCLUDE_RODATA("fe/festatenetaccount", D_00462338);

INCLUDE_RODATA("fe/festatenetaccount", D_00462358);

INCLUDE_RODATA("fe/festatenetaccount", D_00462378);

INCLUDE_RODATA("fe/festatenetaccount", D_00462398);

INCLUDE_RODATA("fe/festatenetaccount", D_004623B0);

INCLUDE_RODATA("fe/festatenetaccount", D_004623C8);

INCLUDE_RODATA("fe/festatenetaccount", D_004623E0);

INCLUDE_RODATA("fe/festatenetaccount", D_004623F8);

INCLUDE_RODATA("fe/festatenetaccount", D_00462418);

INCLUDE_RODATA("fe/festatenetaccount", D_00462430);

INCLUDE_RODATA("fe/festatenetaccount", D_00462450);

INCLUDE_RODATA("fe/festatenetaccount", D_00462468);

INCLUDE_RODATA("fe/festatenetaccount", D_00462480);

INCLUDE_RODATA("fe/festatenetaccount", D_00462498);

INCLUDE_RODATA("fe/festatenetaccount", D_004624B0);

INCLUDE_RODATA("fe/festatenetaccount", D_004624D0);

INCLUDE_RODATA("fe/festatenetaccount", D_004624E8);

INCLUDE_RODATA("fe/festatenetaccount", D_00462510);

INCLUDE_RODATA("fe/festatenetaccount", D_00462528);

INCLUDE_RODATA("fe/festatenetaccount", D_00462548);

INCLUDE_RODATA("fe/festatenetaccount", D_00462560);

INCLUDE_RODATA("fe/festatenetaccount", D_00462580);

INCLUDE_RODATA("fe/festatenetaccount", D_00462598);

INCLUDE_RODATA("fe/festatenetaccount", D_004625B0);

INCLUDE_RODATA("fe/festatenetaccount", D_004625C8);

INCLUDE_RODATA("fe/festatenetaccount", D_004625E8);

INCLUDE_RODATA("fe/festatenetaccount", D_00462600);

INCLUDE_RODATA("fe/festatenetaccount", D_00462618);

INCLUDE_RODATA("fe/festatenetaccount", D_00462638);

INCLUDE_RODATA("fe/festatenetaccount", D_00462650);

INCLUDE_RODATA("fe/festatenetaccount", D_00462668);

INCLUDE_RODATA("fe/festatenetaccount", D_00462678);

INCLUDE_RODATA("fe/festatenetaccount", D_00462688);

INCLUDE_RODATA("fe/festatenetaccount", D_004626A0);

INCLUDE_RODATA("fe/festatenetaccount", D_004626B8);

INCLUDE_RODATA("fe/festatenetaccount", D_004626D0);

INCLUDE_RODATA("fe/festatenetaccount", D_004626E8);

INCLUDE_RODATA("fe/festatenetaccount", D_00462700);

INCLUDE_RODATA("fe/festatenetaccount", D_00462710);

INCLUDE_RODATA("fe/festatenetaccount", D_00462728);

INCLUDE_RODATA("fe/festatenetaccount", D_00462740);

INCLUDE_RODATA("fe/festatenetaccount", D_00462750);

INCLUDE_RODATA("fe/festatenetaccount", D_00462768);

INCLUDE_RODATA("fe/festatenetaccount", D_00462780);

INCLUDE_RODATA("fe/festatenetaccount", D_004627A0);

INCLUDE_RODATA("fe/festatenetaccount", D_004627B8);

INCLUDE_RODATA("fe/festatenetaccount", D_004627D8);

INCLUDE_ASM("fe/festatenetaccount", showChallengeErrorPopup__11cFEStateNeti);
#ifdef SKIP_ASM
void cFEStateNet::showChallengeErrorPopup(int event)
{
    cScreenPopup* popup = createPopup();
    cPopupInfo& info = popup->info;
    info.setPopupType(ePopupType_1Option);
    info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
    info.miMiscData = 0x835;
    info.setLayerOffset(6);
    info.mbDeferEventsFlag = false;
    switch (event) {
    case 0xF2:
        info.setPopupMessage(GetHashValue32("kT_POPUPCMNBadVersion"));
        break;
    case 0xF1:
    case 0x10C:
    case 0x113:
        info.setPopupMessage(GetHashValue32("kT_POPUPCMNConnectionLost"));
        break;
    case 0x112:
        info.setPopupMessage(GetHashValue32("kT_POPUPCMNNotEstablish"));
        break;
    case 0xF0:
        info.setPopupMessage(GetHashValue32("kT_POPUPCMNIgnore"));
        break;
    case 0xED:
        info.setPopupMessage(GetHashValue32("kT_POPUP241DeclineChallenge"));
        break;
    case 0xEE:
        info.setPopupMessage(GetHashValue32("kT_POPUPCMNExitedChallenge"));
        break;
    }
    showPopup(popup);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", showChallengeEndedPopup__11cFEStateNeti);
#ifdef SKIP_ASM
void cFEStateNet::showChallengeEndedPopup(int event)
{
    cScreenPopup* popup = createPopup();
    cPopupInfo& info = popup->info;
    info.setPopupType(ePopupType_1Option);
    info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
    info.miMiscData = 0x837;
    info.setLayerOffset(6);
    info.mbDeferEventsFlag = false;
    switch (event) {
    case 0xF1:
    case 0xFA:
    case 0x10C:
    case 0x113:
        info.setPopupMessage(GetHashValue32("kT_POPUPCMNConnectionLost"));
        break;
    case 0x112:
        info.setPopupMessage(GetHashValue32("kT_POPUPCMNNotEstablish"));
        break;
    case 0xEE:
    case 0xF8:
        info.setPopupMessage(GetHashValue32("kT_POPUPCMNExitedChallenge"));
        break;
    }
    showPopup(popup);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", showPlayerOptions__11cFEStateNetPCci);
#ifdef SKIP_ASM
void cFEStateNet::showPlayerOptions(const char* name, int unknown)
{
    cScreenPopup* popup = createPopup();
    PlayerOptionsShown = 1;
    fillPlayerOptions(popup, name, unknown, 0);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", refreshPlayerOptions__11cFEStateNetPCci);
#ifdef SKIP_ASM
// Rebuilds the player-options popup (0x80B or 0x80C) while it is up, keeping the selection.
void cFEStateNet::refreshPlayerOptions(const char* name, int unknown)
{
    if (mAttrState.mHasPopup && mPopup && PlayerOptionsShown
        && (mPopup->getMiscData() == 0x80B || mPopup->getMiscData() == 0x80C) && mPopup->getMode() < 6) {
        int selected = mPopup->getCurrentlySelected();
        fillPlayerOptions(mPopup, name, unknown, selected);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", fillPlayerOptions__11cFEStateNetP12cScreenPopupPCcii);
#ifdef SKIP_ASM
// Fills the options popup for another player: the challenge entry, messages, the buddy list, blocking and,
// when unknown is set, reporting.
void cFEStateNet::fillPlayerOptions(cScreenPopup* popup, const char* name, int unknown, int selected)
{
    if (!popup) {
        return;
    }
    bool flag = BuddyMan::func_unknownInstance()->isUsingSameResource(name);
    int state = BuddyMan::func_unknownInstance()->isOnline(name);
    {
        LobbyMan* lobby = LobbyMan::mLobbyMan;
        cBXString player(name);
        lobby->opponent = player;
    }
    int option = 0;
    cPopupInfo* info = &popup->info;
    info->setPopupTitle(name);
    info->setLayerOffset(3);
    if (unknown) {
        info->setPopupType(ePopupType_5Option);
        info->miMiscData = 0x80B;
        info->clearPopupConfirmation(0);
        if (BuddyMan::func_unknownInstance()->hasChallenged(name)) {
            info->setPopupOptionNames(0, GetHashValue32("kT_TITLEChallengeReceived"));
        } else {
            info->setPopupOptionNames(0, GetHashValue32("kT_TITLEChallenge"));
        }
        option = 1;
    } else if (state && (flag || BuddyMan::func_unknownInstance()->hasChallenged(name))) {
        info->setPopupType(ePopupType_4Option);
        info->clearPopupConfirmation(0);
        if (BuddyMan::func_unknownInstance()->hasChallenged(name)) {
            info->setPopupOptionNames(0, GetHashValue32("kT_TITLEChallengeReceived"));
        } else {
            info->setPopupOptionNames(0, GetHashValue32("kT_TITLEChallenge"));
        }
        info->miMiscData = 0x80B;
        option = 1;
    } else {
        info->setPopupType(ePopupType_3Option);
        info->miMiscData = 0x80C;
    }
    if (BuddyMan::func_unknownInstance()->hasMessageFrom(name)) {
        info->clearPopupConfirmation(option);
        info->setPopupOptionNames(option++, GetHashValue32("kT_POPUP235ReadMessage"));
    } else {
        info->clearPopupConfirmation(option);
        info->setPopupOptionNames(option++, GetHashValue32("kT_POPUP235SendMessage"));
    }
    if (BuddyMan::func_unknownInstance()->isBuddy(name)) {
        unsigned short* message = reinterpret_cast<unsigned short*>(&MessageBuffer[0x400]);
        sprintf(message, SSXApp->FELocale->getString("kT_POPUP279ConfirmRemoveMessenger"), name);
        info->setPopupConfirmation(option, message, cScreenPopup::eConfirmDefault_Yes);
        info->setPopupOptionNames(option, GetHashValue32("kT_POPUP235RemoveMessenger"));
        option++;
    } else {
        unsigned short* message = reinterpret_cast<unsigned short*>(&MessageBuffer[0x400]);
        sprintf(message, SSXApp->FELocale->getString("kT_POPUP279ConfirmAddMessenger"), name);
        info->setPopupConfirmation(option, message, cScreenPopup::eConfirmDefault_Yes);
        info->setPopupOptionNames(option, GetHashValue32("kT_POPUP235AddMessenger"));
        option++;
    }
    if (BuddyMan::func_unknownInstance()->isBlocked(name)) {
        unsigned short* message = reinterpret_cast<unsigned short*>(&MessageBuffer[0x500]);
        sprintf(message, SSXApp->FELocale->getString("kT_POPUP235RemoveBlockConfirm"), name);
        info->setPopupConfirmation(option, message, cScreenPopup::eConfirmDefault_Yes);
        info->setPopupOptionNames(option, GetHashValue32("kT_POPUP235UnblockUser"));
        option++;
    } else {
        unsigned short* message = reinterpret_cast<unsigned short*>(&MessageBuffer[0x500]);
        sprintf(message, SSXApp->FELocale->getString("kT_POPUP235BlockAllConfirm"), name);
        info->setPopupConfirmation(option, message, cScreenPopup::eConfirmDefault_Yes);
        info->setPopupOptionNames(option, GetHashValue32("kT_POPUP235BlockUser"));
        option++;
    }
    if (unknown) {
        info->clearPopupConfirmation(option);
        info->setPopupOptionNames(option, GetHashValue32("kT_235ReportAbuse"));
    }
    info->setDefaultOption(selected);
    info->mbCenterOptions = true;
    showPopup(popup);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", readOrSendMessage__11cFEStateNetPCcP8cUIStateUi);
#ifdef SKIP_ASM
// Reads the player's messages, or opens a keyboard popup to write one.
void cFEStateNet::readOrSendMessage(const char* name, cUIState* popup, unsigned int event)
{
    PlayerOptionsShown = 0;
    if (!BuddyMan::mBuddyMan) {
        BuddyMan::construct();
    }
    if (!BuddyMan::mBuddyMan->isConnected()) {
        BuddyMan::mBuddyMan->reconnect();
    }
    if (!BuddyMan::mBuddyMan) {
        LobbyMan::mLobbyMan->disconnect();
    }
    if (BuddyMan::mBuddyMan->hasMessageFrom(name)) {
        cFEStateReadMessagePopup* popup
            = new ("cFEStateReadMessagePopup", 0x100, 0) cFEStateReadMessagePopup(mpEngine, this, name);
        mpScreen->getEngine()->getStateStack()->pushPopup(popup);
    } else {
        openKeyboard(0, name, "", false, 2, 0x3F);
        static_cast<cKeyboardPopup*>(KeyboardPopup)->meType = 0;
        static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_SPACE, true,
                                                                eKeyStateType_Both);
        static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeQuickKeyRow(true);
        static_cast<cKeyboardPopup*>(KeyboardPopup)->mbReferEventsToParent = 1;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", toggleBlocked__11cFEStateNetPCcPi);
#ifdef SKIP_ASM
void cFEStateNet::toggleBlocked(const char* name, int* result)
{
    PlayerOptionsShown = 0;
    if (!BuddyMan::mBuddyMan) {
        BuddyMan::construct();
    }
    if (!BuddyMan::mBuddyMan->isConnected()) {
        BuddyMan::mBuddyMan->reconnect();
    }
    if (!BuddyMan::mBuddyMan) {
        LobbyMan::mLobbyMan->disconnect();
    }
    BuddyMan::mBuddyMan->addToRoster(name, 1, result);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", challengePlayer__11cFEStateNetPCcP8cUIStateUii);
#ifdef SKIP_ASM
// Challenges name: shows their own challenge if they already sent one, else opens the challenge popup.
void cFEStateNet::challengePlayer(const char* name, cUIState* popup, unsigned int event, int unknown)
{
    PlayerOptionsShown = 0;
    cFEStateNet::onPopupEvent(popup, event);
    if (BuddyMan::func_unknownInstance()->hasChallenged(name)) {
        cFEStateChallengeReceivedPopup* received =
            new ("cFEStateChallengeReceivedPopup", 0x100, 0) cFEStateChallengeReceivedPopup(mpEngine, this, name);
        if (unknown) {
            received->miMiscData = 0x834;
        } else {
            received->miMiscData = 0x801;
        }
        mpScreen->mpState->mpEngine->getStateStack()->pushPopup(received);
    } else {
        MEM_fill(&cBERules::mRules, 0, 0x20);
        {
            LobbyMan* lobby = LobbyMan::mLobbyMan;
            gNetChallengePending.mNumAIRidersToPreselect = 4;
            cBXString player(name);
            lobby->opponent = player;
        }
        cFEStateChallengePopup* challenge =
            new ("cFEStateChallengePopup", 0x100, 0) cFEStateChallengePopup(mpEngine, this);
        if (unknown) {
            challenge->miMiscData = 0x834;
        } else {
            challenge->miMiscData = 0x800;
        }
        mpScreen->mpState->mpEngine->getStateStack()->pushPopup(challenge);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", toggleBuddy__11cFEStateNetPCcPi);
#ifdef SKIP_ASM
void cFEStateNet::toggleBuddy(const char* name, int* result)
{
    PlayerOptionsShown = 0;
    if (!BuddyMan::mBuddyMan) {
        BuddyMan::construct();
    }
    if (!BuddyMan::mBuddyMan->isConnected()) {
        BuddyMan::mBuddyMan->reconnect();
    }
    if (!BuddyMan::mBuddyMan) {
        LobbyMan::mLobbyMan->disconnect();
    }
    BuddyMan::mBuddyMan->addToRoster(name, 0, result);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", showMaxBuddiesPopup__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::showMaxBuddiesPopup()
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(ePopupType_1Option);
    popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
    popup->info.mtMessage.Data = GetHashValue32("kT_POPUP235MaxBuddiesExceeded");
    popup->info.mtMessage.eType = ePopupStringType_ID;
    popup->info.miMiscData = 0x845;
    popup->info.setLayerOffset(6);
    showPopup(popup);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", __13cFEBlankPopupP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cFEBlankPopup::cFEBlankPopup(cUIEngine* engine, cUIState* parentState)
    : cFEStateNet(engine, parentState)
{
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onCreateScreen__13cFEBlankPopup);
#ifdef SKIP_ASM
void cFEBlankPopup::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("Blank"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", __21cFEUseExistingAccountP9cUIEngine);
#ifdef SKIP_ASM
cFEUseExistingAccount::cFEUseExistingAccount(cUIEngine* engine) : cFEStateNet(engine, 0)
{
    setHashName(0x35);
    Unknown6D0 = 0;
    mpTextForgotPassword = 0;
    CheckConnection = 0;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", _$_21cFEUseExistingAccount);
#ifdef SKIP_ASM
cFEUseExistingAccount::~cFEUseExistingAccount()
{
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onCreateScreen__21cFEUseExistingAccount);
#ifdef SKIP_ASM
void cFEUseExistingAccount::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("204use_existing_account"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    LobbyMan::mLobbyMan->accountname = "";
    LobbyMan::mLobbyMan->password = "";
    cFEStateNet::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onUpdate__21cFEUseExistingAccount);
#ifdef SKIP_ASM
void cFEUseExistingAccount::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWidgetCreate__21cFEUseExistingAccountP8cUIThing);
#ifdef SKIP_ASM
void cFEUseExistingAccount::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("PairAccountName")) {
        widget->setMiscData(0);
    } else if (widget->getHashName() == GetHashValue32("PairPassword")) {
        widget->setMiscData(1);
    } else if (widget->getHashName() == GetHashValue32("TextForgotPassword")) {
        mpTextForgotPassword = widget;
        widget->setMiscData(2);
        static_cast<cUIText*>(mpTextForgotPassword)->setUseStaticColour(true);
        mpTextForgotPassword->setStatic(true);
    } else if (widget->getHashName() == GetHashValue32("TextForgotAccount")) {
        widget->setMiscData(3);
    } else if (widget->getHashName() == GetHashValue32("EnterAccountName")
        || widget->getHashName() == GetHashValue32("EnterPassword")) {
        static_cast<cUIText*>(widget)->setAsciiString("");
    } else if (widget->getHashName() == GetHashValue32("TextOK")) {
        widget->setMiscData(4);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", validatePassword__21cFEUseExistingAccount);
#ifdef SKIP_ASM
bool cFEUseExistingAccount::validatePassword()
{
    if (strlen(LobbyMan::mLobbyMan->password) == 0) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210PasswordMissing"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        showPopup(popup);
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", validateAccountName__21cFEUseExistingAccount);
#ifdef SKIP_ASM
bool cFEUseExistingAccount::validateAccountName()
{
    if (strlen(LobbyMan::mLobbyMan->accountname) == 0) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210AccountNameMissing"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        showPopup(popup);
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", validateFields__21cFEUseExistingAccount);
#ifdef SKIP_ASM
long cFEUseExistingAccount::validateFields()
{
    int ok = validateAccountName();
    long result = 0;
    if (ok) {
        int second = validatePassword();
        result = 1;
        if (!second) {
            result = 0;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", validateEmail__21cFEUseExistingAccount);
#ifdef SKIP_ASM
bool cFEUseExistingAccount::validateEmail()
{
    if (Email.length() == 0) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210EmailMissing"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        showPopup(popup);
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", setupHelp__21cFEUseExistingAccountP8cUIState);
#ifdef SKIP_ASM
void cFEUseExistingAccount::setupHelp(cUIState* state)
{
    cFEStateNetHelpPopup* popup = static_cast<cFEStateNetHelpPopup*>(state);
    popup->setNumHelpOptions(3);
    popup->muiScreenName = GetHashValue32("kT_HELP204UseAnotherAccount");
    popup->setDescription(0, GetHashValue32("kT_HELP204UseAnotherAccountMessage"));
    popup->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
    popup->setOption(1, GetHashValue32("kT_HELPCmnSelectHighlight"), cFEStateNetHelpPopup::eHelpObjectType_X);
    popup->setOption(2, GetHashValue32("kT_HELPCmnPrevious"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWidgetMenu__21cFEUseExistingAccountP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEUseExistingAccount::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    if (event == cUIMenu::kONMISC) {
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_RODATA("fe/festatenetaccount", D_00462938);

INCLUDE_RODATA("fe/festatenetaccount", D_00462958);

INCLUDE_RODATA("fe/festatenetaccount", D_00462970);

INCLUDE_RODATA("fe/festatenetaccount", D_00462988);

INCLUDE_RODATA("fe/festatenetaccount", D_004629A0);

INCLUDE_RODATA("fe/festatenetaccount", D_004629C8);

INCLUDE_RODATA("fe/festatenetaccount", D_004629E8);

INCLUDE_RODATA("fe/festatenetaccount", D_00462A08);

INCLUDE_RODATA("fe/festatenetaccount", D_00462A20);

INCLUDE_RODATA("fe/festatenetaccount", D_00462A40);

INCLUDE_RODATA("fe/festatenetaccount", D_00462A58);

INCLUDE_RODATA("fe/festatenetaccount", D_00462A78);

INCLUDE_RODATA("fe/festatenetaccount", D_00462A90);

INCLUDE_RODATA("fe/festatenetaccount", D_00462AA8);

INCLUDE_RODATA("fe/festatenetaccount", D_00462AC8);

INCLUDE_RODATA("fe/festatenetaccount", D_00462AE8);

INCLUDE_RODATA("fe/festatenetaccount", D_00462B00);

INCLUDE_RODATA("fe/festatenetaccount", D_00462B20);

INCLUDE_RODATA("fe/festatenetaccount", D_00462B38);

INCLUDE_RODATA("fe/festatenetaccount", D_00462B48);

INCLUDE_RODATA("fe/festatenetaccount", D_00462B58);

INCLUDE_RODATA("fe/festatenetaccount", D_00462B70);

INCLUDE_RODATA("fe/festatenetaccount", D_00462B88);

INCLUDE_RODATA("fe/festatenetaccount", D_00462BA0);

INCLUDE_RODATA("fe/festatenetaccount", D_00462BB0);

INCLUDE_RODATA("fe/festatenetaccount", D_00462BD0);

INCLUDE_RODATA("fe/festatenetaccount", D_00462BF0);

INCLUDE_RODATA("fe/festatenetaccount", D_00462C08);

INCLUDE_RODATA("fe/festatenetaccount", D_00462C28);

INCLUDE_RODATA("fe/festatenetaccount", D_00462C50);

INCLUDE_RODATA("fe/festatenetaccount", D_00462C70);

INCLUDE_RODATA("fe/festatenetaccount", D_00462C88);

INCLUDE_RODATA("fe/festatenetaccount", D_00462C98);

INCLUDE_RODATA("fe/festatenetaccount", D_00462CB8);

INCLUDE_RODATA("fe/festatenetaccount", D_00462CD0);

INCLUDE_RODATA("fe/festatenetaccount", D_00462CE8);

INCLUDE_RODATA("fe/festatenetaccount", D_00462D00);

INCLUDE_RODATA("fe/festatenetaccount", D_00462D10);

INCLUDE_ASM("fe/festatenetaccount", onWidgetEvent__21cFEUseExistingAccountP8cUIThingUi);
#ifdef SKIP_ASM
void cFEUseExistingAccount::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case cUIState::kONNEXT:
        switch (widget->mMiscData) {
        case 4:
            if (validateFields()) {
                cScreenPopup* popup = createPopup();
                popup->info.setPopupType(ePopupType_1Option);
                popup->info.setPopupMessage(GetHashValue32("kT_POPUP201Verify"));
                popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNCancel"));
                popup->info.miMiscData = 0x80E;
                showPopup(popup);
                Request = 4;
                LobbyMan::mLobbyMan->connect(0);
            }
            break;
        case 2:
            if (validateAccountName()) {
                cScreenPopup* popup = createPopup();
                popup->info.setPopupType(ePopupType_NoButton);
                popup->info.mtMessage.Data = GetHashValue32("kT_POPUP204RequestPassword");
                popup->info.mtMessage.eType = ePopupStringType_ID;
                popup->info.setReceivePrevCommand(false);
                popup->info.miMiscData = 0x812;
                showPopup(popup);
                Request = 2;
                LobbyMan::mLobbyMan->connect(0);
            }
            break;
        case 3: {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(ePopupType_EntryBox);
            popup->info.miMaxChars = 0x32;
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP204CheckAccount"));
            popup->info.setPopupEntryBoxTitle(GetHashValue32("kT_210EmailAddress"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
            popup->info.miMiscData = 0x80F;
            showPopup(popup);
            break;
        }
        case 0: {
            cUIThing* text = mpScreen->getObjectByHashName(GetHashValue32("EnterAccountName"));
            if (text) {
                const char* input = LobbyMan::mLobbyMan->accountname;
                openKeyboard(static_cast<cUIText*>(text), GetHashValue32("kT_204AccountName"),
                              input, false, 6, 0x10);
                static_cast<cKeyboardPopup*>(KeyboardPopup)->mbDisableForFirst = true;
                static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
                static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_APOS,
                                                                        false, eKeyStateType_Both);
            }
            break;
        }
        case 1: {
            cUIThing* text = mpScreen->getObjectByHashName(GetHashValue32("EnterPassword"));
            if (text) {
                const char* input = LobbyMan::mLobbyMan->password;
                openKeyboard(static_cast<cUIText*>(text), GetHashValue32("kT_210Password"), input,
                              true, 7, 0x10);
                static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_APOS,
                                                                        false, eKeyStateType_Both);
            }
            break;
        }
        }
        break;
    case cUIState::kONPREV: {
        cFEStateNetAccountMem* account =
            new ("cFEStateNetAccountMem", 0, 0) cFEStateNetAccountMem(mpEngine, this, 0, 0, 0);
        account->miMiscData = 0x832;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
        break;
    }
    case cUIState::kONKEYBOARDEND:
        onKeyboardDone();
        break;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onPopupEvent__21cFEUseExistingAccountP8cUIStateUi);
#ifdef SKIP_ASM
void cFEUseExistingAccount::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (popup->miMiscData) {
    case 0x80E:
        onVerifyPopupEvent(popup, event);
        break;
    case 0x80F:
        onEmailPopupEvent(popup, event);
        break;
    case 0x82C:
        onAccountMemPopupEvent(popup, event);
        break;
    case 0x81E:
        onSaveAccountPopupEvent(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onEmailPopupEvent__21cFEUseExistingAccountP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x80F: on 0xF, takes the typed e-mail address and requests the account.
void cFEUseExistingAccount::onEmailPopupEvent(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cFEStateNet::onPopupEvent(popup, 0xF);
        Email = static_cast<const char*>(static_cast<cScreenPopup*>(popup)->mszInputText);
        cScreenPopup* wait = createPopup();
        wait->info.setPopupType(ePopupType_NoButton);
        wait->info.setPopupMessage(GetHashValue32("kT_POPUP204RequestAccount"));
        wait->info.miMiscData = 0x810;
        wait->info.setReceivePrevCommand(false);
        showPopup(wait);
        if (validateEmail()) {
            Request = 3;
            LobbyMan::mLobbyMan->connect(0);
        }
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onVerifyPopupEvent__21cFEUseExistingAccountP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x80E: cancelling resets the buddy and lobby connections.
void cFEUseExistingAccount::onVerifyPopupEvent(cUIState* popup, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::construct();
        }
        if (!BuddyMan::mBuddyMan->isConnected()) {
            BuddyMan::mBuddyMan->reconnect();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->disconnect();
        }
        BuddyMan::mBuddyMan->disconnect();
        LobbyMan::mLobbyMan->disconnect();
        cFEStateNet::onPopupEvent(popup, event);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onAccountMemPopupEvent__21cFEUseExistingAccountP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x82C.
void cFEUseExistingAccount::onAccountMemPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
    case 0x10:
        AskSaveAccount = 0;
        cFEStateNet::onPopupEvent(popup, event);
        gotoState(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
        break;
    case 0x11:
        AskSaveAccount = 1;
        cFEStateNet::onPopupEvent(popup, 0x11);
        break;
    case 0x16:
        if (AskSaveAccount) {
            cScreenPopup* save = createPopup();
            save->info.setPopupType(ePopupType_2Option);
            save->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
            save->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
            save->info.miMiscData = 0x81E;
            save->info.mtMessage.Data = GetHashValue32("kT_POPUP204SaveAccount");
            save->info.mtMessage.eType = ePopupStringType_ID;
            save->info.setDefaultOption(0);
            save->info.setReceivePrevCommand(false);
            showPopup(save);
        }
        AskSaveAccount = 0;
        cFEStateNet::onPopupEvent(popup, 0x16);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onSaveAccountPopupEvent__21cFEUseExistingAccountP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x81E.
void cFEUseExistingAccount::onSaveAccountPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF: {
        cFEStateNet::onPopupEvent(popup, 0xF);
        cFEStateNetAccountMem* account = new ("cFEStateNetAccountMem", 0, 0)
            cFEStateNetAccountMem(mpEngine, this, 1, LobbyMan::mLobbyMan->accountname, LobbyMan::mLobbyMan->password);
        account->miMiscData = 0x82C;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
        break;
    }
    case 0x10:
    case 0x14:
        gotoState(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onKeyboardDone__21cFEUseExistingAccount);
#ifdef SKIP_ASM
// The keyboard popup's result: stores the account name or the password.
void cFEUseExistingAccount::onKeyboardDone()
{
    cKeyboardPopup* keyboard = static_cast<cKeyboardPopup*>(KeyboardPopup);
    switch (keyboard->miMiscData) {
    case 6: {
        const char* text = keyboard->mszEditString;
        cUIText* name = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("EnterAccountName")));
        if (name) {
            name->setAsciiString(text);
        }
        if (strlen(text)) {
            mpTextForgotPassword->setStatic(false);
        } else {
            mpTextForgotPassword->setStatic(true);
        }
        LobbyMan::mLobbyMan->accountname = text;
        break;
    }
    case 7: {
        const char* text = keyboard->mszEditString;
        if (mpScreen->getObjectByHashName(GetHashValue32("EnterPassword"))) {
            maskPassword(text);
            KeyboardTarget->setAsciiString(MaskedText);
        }
        LobbyMan::mLobbyMan->password = text;
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onNetEvent__21cFEUseExistingAccountiPv);
#ifdef SKIP_ASM
int cFEUseExistingAccount::onNetEvent(int event, void* data)
{
    switch (event) {
    case 0xC9:
        switch (Request) {
        case 2:
            LobbyMan::mLobbyMan->requestLostPassword(LobbyMan::mLobbyMan->accountname);
            break;
        case 3:
            LobbyMan::mLobbyMan->requestLostAccount(Email);
            break;
        case 4:
            LobbyMan::mLobbyMan->authenticate();
            break;
        }
        break;
    case 0xCF: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP204MailAccount"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x811;
        showPopup(popup);
        break;
    }
    case 0xD2: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP204MailPassword"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x813;
        showPopup(popup);
        break;
    }
    case 0xD4: {
        cScreenPopup* save = createPopup();
        save->info.setPopupType(ePopupType_2Option);
        save->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
        save->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
        save->info.miMiscData = 0x81E;
        save->info.mtMessage.Data = GetHashValue32("kT_POPUP204SaveAccount");
        save->info.mtMessage.eType = ePopupStringType_ID;
        save->info.setDefaultOption(0);
        save->info.setReceivePrevCommand(false);
        showPopup(save);
        break;
    }
    default:
        return cFEStateNet::onNetEvent(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", __21cFEStateSelectPersonaP9cUIEngine);
#ifdef SKIP_ASM
cFEStateSelectPersona::cFEStateSelectPersona(cUIEngine* engine) : cFEStateNet(engine, 0)
{
    setHashName(0x38);
    CheckingName = 0;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onCreateScreen__21cFEStateSelectPersona);
#ifdef SKIP_ASM
void cFEStateSelectPersona::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("220select_persona"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cFEStateNet::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onUpdate__21cFEStateSelectPersona);
#ifdef SKIP_ASM
void cFEStateSelectPersona::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetaccount", submitPersona__21cFEStateSelectPersonaPCc);
#ifdef SKIP_ASM
// Submits a new persona name of at least three characters.
void cFEStateSelectPersona::submitPersona(const char* name)
{
    if (static_cast<int>(strlen(name)) < 3) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP220PersonaNameLength"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x814;
        showPopup(popup);
    } else {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_NoButton);
        popup->info.mtMessage.Data = GetHashValue32("kT_POPUP220SubmittingPersona");
        popup->info.mtMessage.eType = ePopupStringType_ID;
        popup->info.miMiscData = 0x815;
        popup->info.setReceivePrevCommand(false);
        showPopup(popup);
        LobbyMan::mLobbyMan->createPersona(name);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWidgetCreate__21cFEStateSelectPersonaP8cUIThing);
#ifdef SKIP_ASM
void cFEStateSelectPersona::onWidgetCreate(cUIThing* widget)
{
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    if (widget->getHashName() == GetHashValue32("PersonaMenu")) {
        fillPersonaMenu(static_cast<cUIMenu*>(widget));
    } else if (widget->getHashName() == GetHashValue32("EditAccount")) {
        widget->setMiscData(-1);
    } else if (widget->getHashName() == GetHashValue32("TextAccountName")) {
        static_cast<cUIText*>(widget)->setAsciiString(lobby->accountname);
    } else if (widget->getHashName() == GetHashValue32("TextESRBNotice")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_220ESRBNotice"));
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", fillPersonaMenu__21cFEStateSelectPersonaP7cUIMenu);
#ifdef SKIP_ASM
// Lists the account's personas, then "create new" entries up to four.
void cFEStateSelectPersona::fillPersonaMenu(cUIMenu* menu)
{
    LobbyMan* lobby = LobbyMan::mLobbyMan;
    int i;
    for (i = 0; i < lobby->numpersonas; i++) {
        cUIText* entry = static_cast<cUIText*>(menu->mList.getByIndex(i));
        entry->setMiscData(i);
        entry->setAsciiString(lobby->personas[i]);
        entry->setVisible(true);
    }
    for (; i < 4; i++) {
        cUIText* entry = static_cast<cUIText*>(menu->mList.getByIndex(i));
        entry->setMiscData(i);
        entry->setUnicodeStringByID(GetHashValue32("kT_220CreateNewPersona"));
        entry->setVisible(true);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", setupHelp__21cFEStateSelectPersonaP8cUIState);
#ifdef SKIP_ASM
void cFEStateSelectPersona::setupHelp(cUIState* state)
{
    cFEStateNetHelpPopup* popup = static_cast<cFEStateNetHelpPopup*>(state);
    popup->setNumHelpOptions(4);
    popup->muiScreenName = GetHashValue32("kT_HELP220Persona");
    popup->setDescription(0, GetHashValue32("kT_HELP220CreateName"));
    popup->setDescription(1, GetHashValue32("kT_HELP220SelectName"));
    popup->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
    popup->setOption(1, GetHashValue32("kT_HELP220DeleteName"), cFEStateNetHelpPopup::eHelpObjectType_Circle);
    popup->setOption(2, GetHashValue32("kT_HELPCmnSelectHighlight"), cFEStateNetHelpPopup::eHelpObjectType_X);
    popup->setOption(3, GetHashValue32("kT_HELPCmnPrevious"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
}
#endif

INCLUDE_RODATA("fe/festatenetaccount", D_00462D48);

INCLUDE_RODATA("fe/festatenetaccount", D_00462D68);

INCLUDE_RODATA("fe/festatenetaccount", D_00462D80);

INCLUDE_RODATA("fe/festatenetaccount", D_00462D98);

INCLUDE_RODATA("fe/festatenetaccount", D_00462DB0);

INCLUDE_RODATA("fe/festatenetaccount", D_00462DC8);

INCLUDE_RODATA("fe/festatenetaccount", D_00462DE0);

INCLUDE_RODATA("fe/festatenetaccount", D_00462E00);

INCLUDE_RODATA("fe/festatenetaccount", D_00462E10);

INCLUDE_RODATA("fe/festatenetaccount", D_00462E20);

INCLUDE_RODATA("fe/festatenetaccount", D_00462E30);

INCLUDE_RODATA("fe/festatenetaccount", D_00462E40);

INCLUDE_RODATA("fe/festatenetaccount", D_00462E58);

INCLUDE_RODATA("fe/festatenetaccount", D_00462E70);

INCLUDE_RODATA("fe/festatenetaccount", D_00462E88);

INCLUDE_RODATA("fe/festatenetaccount", D_00462EA0);

INCLUDE_RODATA("fe/festatenetaccount", D_00462EB8);

INCLUDE_RODATA("fe/festatenetaccount", D_00462ED0);

INCLUDE_RODATA("fe/festatenetaccount", D_00462EE8);

INCLUDE_RODATA("fe/festatenetaccount", D_00462F08);

INCLUDE_RODATA("fe/festatenetaccount", D_00462F18);

INCLUDE_ASM("fe/festatenetaccount", onWidgetEvent__21cFEStateSelectPersonaP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateSelectPersona::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case cUIState::kONNEXT:
        if (widget->mMiscData == -1) {
            gotoState(new ("cFEStateCreateStep1", 0, 0) cFEStateCreateStep1(mpEngine, 0));
        } else if (widget->mMiscData >= LobbyMan::mLobbyMan->numpersonas) {
            openKeyboard(static_cast<cUIText*>(widget), GetHashValue32("kT_220CreateNewPersona"), "", false, -1, 0xC);
            static_cast<cKeyboardPopup*>(KeyboardPopup)->mbDisableForFirst = true;
            static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
            static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_APOS, false,
                                                                    eKeyStateType_Both);
            CheckingName = 0;
        } else {
            LobbyMan::mLobbyMan->selectPersona(widget->mMiscData);
            CheckingName = 1;
        }
        break;
    case cUIState::kONPREV: {
        BuddyMan::func_unknownInstance()->disconnect();
        LobbyMan::mLobbyMan->disconnect();
        cFEStateNetAccountMem* account =
            new ("cFEStateNetAccountMem", 0, 0) cFEStateNetAccountMem(mpEngine, this, 0, 0, 0);
        account->miMiscData = 0x832;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
        break;
    }
    case cUIState::kONMISC: {
        int persona = widget->mMiscData;
        if (persona >= 0 && persona < LobbyMan::mLobbyMan->numpersonas) {
            DeleteIndex = persona;
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(ePopupType_2Option);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP220DeleteInitial"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNDelete"));
            popup->info.setPopupOptionNames(1, GetHashValue32("kT_BTNCancel"));
            popup->info.setPopupConfirmation(0, GetHashValue32("kT_POPUP220DeleteFinal"), cScreenPopup::eConfirmDefault_No);
            popup->info.setDefaultOption(1);
            popup->info.miMiscData = 0x816;
            showPopup(popup);
        }
        break;
    }
    case cUIState::kONKEYBOARDEND:
        submitPersona(static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString);
        break;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    case cUIState::kONKEYBOARDCANCEL:
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onPopupEvent__21cFEStateSelectPersonaP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateSelectPersona::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (popup->miMiscData) {
    case 0x816:
        onDeletePersonaPopupEvent(popup, event);
        break;
    case 0x819:
        onMessengerErrorPopupEvent(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onMessengerErrorPopupEvent__21cFEStateSelectPersonaP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x819.
void cFEStateSelectPersona::onMessengerErrorPopupEvent(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cFEStateNet::onPopupEvent(popup, 0xF);
        cFEStateNetAccountMem* account
            = new ("cFEStateNetAccountMem", 0, 0) cFEStateNetAccountMem(mpEngine, this, 0, 0, 0);
        account->miMiscData = 0x832;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onDeletePersonaPopupEvent__21cFEStateSelectPersonaP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x816: deletes the persona.
void cFEStateSelectPersona::onDeletePersonaPopupEvent(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        LobbyMan::mLobbyMan->deletePersona(DeleteIndex);
        cFEStateNet::onPopupEvent(popup, 0xF);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_RODATA("fe/festatenetaccount", D_00462F58);

INCLUDE_RODATA("fe/festatenetaccount", D_00462F78);

INCLUDE_ASM("fe/festatenetaccount", onNetEvent__21cFEStateSelectPersonaiPv);
#ifdef SKIP_ASM
int cFEStateSelectPersona::onNetEvent(int event, void* data)
{
    switch (event) {
    case 0xD9: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_NoButton);
        popup->info.mtMessage.Data = GetHashValue32("kT_POPUP220SelectingPersona");
        popup->info.mtMessage.eType = ePopupStringType_ID;
        popup->info.miMiscData = 0x817;
        popup->info.setReceivePrevCommand(false);
        showPopup(popup);
        break;
    }
    case 0x104: {
        if (!BuddyMan::mBuddyMan) {
            BuddyMan::construct();
        }
        if (!BuddyMan::mBuddyMan->isConnected()) {
            BuddyMan::mBuddyMan->reconnect();
        }
        if (!BuddyMan::mBuddyMan) {
            LobbyMan::mLobbyMan->disconnect();
        }
        BuddyMan::mBuddyMan->disconnect();
        LobbyMan::mLobbyMan->disconnect();
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNErrorEAMessenger"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x819;
        popup->info.setReceivePrevCommand(false);
        showPopup(popup);
    } // falls through
    case 0xD6:
        mpEngine->getStateStack()->pop(1);
        // falls through
    case 0xD8:
        onWidgetCreate(mpScreen->getObjectByHashName(GetHashValue32("PersonaMenu")));
        break;
    case 0xE1:
        break;
    case 0x102:
        onPersonaError(data);
        break;
    case 0x111:
        gotoState(new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine));
        break;
    default:
        return cFEStateNet::onNetEvent(event, data);
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onPersonaError__21cFEStateSelectPersonaPv);
#ifdef SKIP_ASM
// The lobby's answer to a new persona: a duplicate name, an invalid one, or a rejected one.
void cFEStateSelectPersona::onPersonaError(void* data)
{
    tPersonaReply* reply = static_cast<tPersonaReply*>(data);
    switch (reply->Unknown08) {
    case 0x6475706C: // 'dupl'
        gotoState(new ("cFEStateCreateDuplicate", 0, 0) cFEStateCreateDuplicate(mpEngine, 0));
        break;
    case 0x696E616D: { // 'inam'
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_1Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP220PersonaNameLength"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x818;
        showPopup(popup);
        break;
    }
    case 0x66696C74: { // 'filt'
        cScreenPopup* popup = createPopup();
        cPopupInfo& info = popup->info;
        info.setPopupType(ePopupType_1Option);
        if (CheckingName == 0) {
            info.mtMessage.Data = GetHashValue32("kT_POPUPCMNProfanityPersona");
            info.mtMessage.eType = ePopupStringType_ID;
            info.miMiscData = 0x818;
        } else {
            info.mtMessage.Data = GetHashValue32("kT_POPUPCMNProfanity");
            info.mtMessage.eType = ePopupStringType_ID;
            info.miMiscData = 0x83D;
        }
        info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        showPopup(popup);
        break;
    }
    default:
        cFEStateNet::onNetEvent(reply->Unknown00, data);
        break;
    }
}
#endif

INCLUDE_RODATA("fe/festatenetaccount", D_00463090);

INCLUDE_RODATA("fe/festatenetaccount", D_004630A8);

