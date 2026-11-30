#include "common.h"
#include "bx/hashname.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "fe/festatenetbase.h"
#include "online/lobbyman.h"
#include "fe/festatenetcreate.h"
#include "fe/festatenethelppopup.h"
#include "ui/uistatestack.h"
#include "fe/festatenetconfig.h"
#include "fe/fepopup.h"
#include "bx/memman.h"
#include "fe/festatenetaccount.h"
#include "fe/fefullkeyboard.h"
#include "ui/uitext.h"
#include "ui/uimenu.h"
#include "ui/uilistbox.h"
#include <string.h>

extern int D_004A1A70;

// What the lobby sends back for a new persona (no source name).
struct tUnknownPersonaReply {
    /* 0x0 */ int Unknown00; // an event code, passed on to the base
    /* 0x4 */ char Unknown04[0x4];
    /* 0x8 */ unsigned int Unknown08; // a four-character code
};

INCLUDE_ASM("fe/festatenetaccount", func_001A3DC8);

INCLUDE_ASM("fe/festatenetaccount", func_001A3E30);

INCLUDE_ASM("fe/festatenetaccount", func_001A3EA0);

INCLUDE_ASM("fe/festatenetaccount", func_001A3F68);

INCLUDE_ASM("fe/festatenetaccount", func_001A3FE0);

INCLUDE_ASM("fe/festatenetaccount", func_001A4040);

INCLUDE_ASM("fe/festatenetaccount", func_001A4170);

INCLUDE_ASM("fe/festatenetaccount", func_001A41C0);

INCLUDE_ASM("fe/festatenetaccount", func_001A4300);

INCLUDE_ASM("fe/festatenetaccount", func_001A4330);

INCLUDE_ASM("fe/festatenetaccount", func_001A4670);

INCLUDE_ASM("fe/festatenetaccount", func_001A4740);

INCLUDE_ASM("fe/festatenetaccount", func_001A4750);

INCLUDE_ASM("fe/festatenetaccount", func_001A4810);

INCLUDE_ASM("fe/festatenetaccount", func_001A4928);

INCLUDE_ASM("fe/festatenetaccount", func_001A49A0);

INCLUDE_ASM("fe/festatenetaccount", func_001A4B20);

INCLUDE_ASM("fe/festatenetaccount", func_001A4C58);

INCLUDE_ASM("fe/festatenetaccount", func_001A4CE8);

INCLUDE_ASM("fe/festatenetaccount", func_001A4D90);

INCLUDE_ASM("fe/festatenetaccount", func_001A4E28);

INCLUDE_ASM("fe/festatenetaccount", func_001A4FB0);

INCLUDE_ASM("fe/festatenetaccount", func_001A5010);

INCLUDE_ASM("fe/festatenetaccount", func_001A5128);

INCLUDE_ASM("fe/festatenetaccount", func_001A52B0);

INCLUDE_ASM("fe/festatenetaccount", func_001A5450);

INCLUDE_ASM("fe/festatenetaccount", func_001A54D8);

INCLUDE_ASM("fe/festatenetaccount", func_001A56D0);

INCLUDE_ASM("fe/festatenetaccount", func_001A5768);

INCLUDE_ASM("fe/festatenetaccount", func_001A5800);

INCLUDE_ASM("fe/festatenetaccount", func_001A5898);

INCLUDE_ASM("fe/festatenetaccount", func_001A5FB8);

INCLUDE_ASM("fe/festatenetaccount", func_001A6070);

INCLUDE_ASM("fe/festatenetaccount", func_001A63C8);

INCLUDE_ASM("fe/festatenetaccount", func_001A6618);

INCLUDE_ASM("fe/festatenetaccount", func_001A66A8);

INCLUDE_ASM("fe/festatenetaccount", func_001A6978);

INCLUDE_ASM("fe/festatenetaccount", func_001A6C40);

INCLUDE_ASM("fe/festatenetaccount", func_001A6CA0);

INCLUDE_ASM("fe/festatenetaccount", func_001A6E70);

INCLUDE_ASM("fe/festatenetaccount", func_001A6F70);

INCLUDE_ASM("fe/festatenetaccount", func_001A71B0);

INCLUDE_ASM("fe/festatenetaccount", func_001A7390);

INCLUDE_ASM("fe/festatenetaccount", __24cFEStateReadMessagePopupP9cUIEngineP8cUIStatePCc);

INCLUDE_ASM("fe/festatenetaccount", func_001A7848);

INCLUDE_ASM("fe/festatenetaccount", func_001A7970);

INCLUDE_ASM("fe/festatenetaccount", func_001A7B20);

INCLUDE_ASM("fe/festatenetaccount", func_001A7B40);

INCLUDE_ASM("fe/festatenetaccount", func_001A7BB0__Fv);
#ifdef SKIP_ASM
void func_001A7BB0() {}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A7BB8);

INCLUDE_ASM("fe/festatenetaccount", func_001A7D10);

INCLUDE_ASM("fe/festatenetaccount", func_001A7D40);

INCLUDE_ASM("fe/festatenetaccount", func_001A7D90);

INCLUDE_ASM("fe/festatenetaccount", func_001A7DD8);

INCLUDE_ASM("fe/festatenetaccount", func_001A7ED8);

INCLUDE_ASM("fe/festatenetaccount", func_001A7F78);

INCLUDE_ASM("fe/festatenetaccount", func_001A81F0);

INCLUDE_ASM("fe/festatenetaccount", func_001A83D8__FP13cUITextScrolliiUsUsUsbT6);

INCLUDE_ASM("fe/festatenetaccount", __11cFEStateNetP9cUIEngineP8cUIState);

INCLUDE_ASM("fe/festatenetaccount", _$_11cFEStateNet);

INCLUDE_ASM("fe/festatenetaccount", func_001A86E8__Fi);
#ifdef SKIP_ASM
void func_001A86E8(int path)
{
    D_004A1A70 = path;
    if (path == 0) {
        if (D_004A3328 && D_004A3328->func_00261460()) {
            if (!D_004A3328) {
                BuddyMan::func_00260F80();
            }
            if (!D_004A3328->func_00261460()) {
                D_004A3328->func_002613C8();
            }
            if (!D_004A3328) {
                D_004A3028->func_0025B800();
            }
            D_004A3328->func_00261408();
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
    func_001AAB68();
    func_001AA9B0();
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
    Unknown48 = 1;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A8828);

INCLUDE_ASM("fe/festatenetaccount", updateSkip__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::updateSkip()
{
    if (func_001DE870()) {
        if (!D_004A3328) {
            BuddyMan::func_00260F80();
        }
        if (!D_004A3328->func_00261460()) {
            D_004A3328->func_002613C8();
        }
        if (!D_004A3328) {
            D_004A3028->func_0025B800();
        }
        D_004A3328->func_00262768(1, 0, 0, 0, 0);
    } else {
        if (!D_004A3328) {
            BuddyMan::func_00260F80();
        }
        if (!D_004A3328->func_00261460()) {
            D_004A3328->func_002613C8();
        }
        if (!D_004A3328) {
            D_004A3028->func_0025B800();
        }
        D_004A3328->func_00262768(0, 1, 0, 0, 0);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWidgetEvent__11cFEStateNetP8cUIThingUi);
#ifdef SKIP_ASM
// Event 7 opens the help popup.
void cFEStateNet::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget && event == 7) {
        cFEStateNetHelpPopup* help = new ("cFEStateNetHelpPopup", 0x100, 0) cFEStateNetHelpPopup(mpEngine, this);
        help->mbReferEventsToParent = 1;
        func_001DE868(help);
        mpEngine->getStateStack()->pushPopup(help);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A89B0__11cFEStateNetP8cUIState);
#ifdef SKIP_ASM
// While online, a screen pushed after the connection dropped is deleted and the popup shown instead.
cUIState* cFEStateNet::func_001A89B0(cUIState* state)
{
    if (Unknown6A8 && state->getHashName() != 0x31 && state->getHashName() != 0x33 && state->getHashName() != 0x4D
        && state->getHashName() != 0x4E && D_004A3028->Unknown00 == 0) {
        delete state;
        func_001A9930();
        return 0;
    }
    return state;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A8A40__11cFEStateNetP8cUIState);
#ifdef SKIP_ASM
bool cFEStateNet::func_001A8A40(cUIState* popup)
{
    if (mpParentState) {
        return static_cast<cFEStateNet*>(mpParentState)->func_001A8A40(popup);
    }
    cUIState* next = func_001A89B0(popup);
    if (next) {
        int frame = mpScreen->getFrameByLabel(GetHashValue32("TransitionOut"));
        if (frame != 0xFFFF) {
            mpScreen->playFrame(frame, static_cast<cUIThread::tType>(1));
        }
        mpEngine->getStateStack()->pushCheck(next);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A8AE8);

INCLUDE_ASM("fe/festatenetaccount", handleEvent__11cFEStateNetiPv);

INCLUDE_ASM("fe/festatenetaccount", func_001A8E40__11cFEStateNetiPv);

INCLUDE_ASM("fe/festatenetaccount", func_001A8F98__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::func_001A8F98()
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(1);
    popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
    popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNNetInterrupted"));
    popup->info.miMiscData = 0x83E;
    popup->info.setLayerOffset(6);
    func_001A9BC0(popup);
    if (!D_004A3328) {
        BuddyMan::func_00260F80();
    }
    if (!D_004A3328->func_00261460()) {
        D_004A3328->func_002613C8();
    }
    if (!D_004A3328) {
        D_004A3028->func_0025B800();
    }
    D_004A3328->func_00261408();
    D_004A3028->func_0025B800();
    func_002636F0(func_002591B8(), 0);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9090__11cFEStateNetP7cUITextPCcT2bii);
#ifdef SKIP_ASM
void cFEStateNet::func_001A9090(cUIText* target, const char* title, const char* input, bool password, int miscData,
                                int maxChars)
{
    func_001A91B0(target, password, miscData, maxChars);
    static_cast<cKeyboardPopup*>(Unknown69C)->setStatic(title);
    static_cast<cKeyboardPopup*>(Unknown69C)->setInputText(input);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A90F0__11cFEStateNetP7cUITextPCUsPCcbii);
#ifdef SKIP_ASM
void cFEStateNet::func_001A90F0(cUIText* target, const unsigned short* title, const char* input, bool password, int miscData,
                                int maxChars)
{
    func_001A91B0(target, password, miscData, maxChars);
    static_cast<cKeyboardPopup*>(Unknown69C)->setStatic(title);
    static_cast<cKeyboardPopup*>(Unknown69C)->setInputText(input);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9150__11cFEStateNetP7cUITextUiPCcbii);
#ifdef SKIP_ASM
void cFEStateNet::func_001A9150(cUIText* target, unsigned int titleID, const char* input, bool password, int miscData,
                                int maxChars)
{
    func_001A91B0(target, password, miscData, maxChars);
    static_cast<cKeyboardPopup*>(Unknown69C)->setStatic(titleID);
    static_cast<cKeyboardPopup*>(Unknown69C)->setInputText(input);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A91B0__11cFEStateNetP7cUITextbii);
#ifdef SKIP_ASM
void cFEStateNet::func_001A91B0(cUIText* target, bool password, int miscData, int maxChars)
{
    cKeyboardPopup* keyboard = new ("cKeyboardPopup", 0x100, 0) cKeyboardPopup(mpEngine, this, password, 0xF);
    Unknown69C = keyboard;
    mpScreen->getEngine()->getStateStack()->pushPopup(keyboard);
    Unknown69C->miMiscData = miscData;
    static_cast<cKeyboardPopup*>(Unknown69C)->setMaxCharacters(maxChars);
    Unknown6A4 = target;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9268__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x833: on event 0xF, closes it and opens the online character select.
void cFEStateNet::func_001A9268(cUIState* state, unsigned int event)
{
    if (event == 0xF) {
        func_001A93D0(state, 0xF);
        func_001A8A40(new ("cFEStateOnlineCharacterSelect", 0x100, 0) cFEStateOnlineCharacterSelect(mpEngine));
    } else {
        func_001A93D0(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A92D8__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x834.
void cFEStateNet::func_001A92D8(cUIState* state, unsigned int event)
{
    switch (event) {
    case 0x15:
        Unknown6BC = 2;
        func_001A93D0(state, 0x15);
        break;
    case 0xF:
        Unknown6BC = 0;
        func_001A93D0(state, 0xF);
        break;
    case 0x16:
        updateSkip();
        if (Unknown6BC == 0) {
            mpParentState->onPopupEvent(this, 0xF);
        }
        func_001A93D0(state, 0x16);
        break;
    default:
        func_001A93D0(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A93D0__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// The default popup handling: most answers close the popup; 0x16 forgets it when it is the state's own.
void cFEStateNet::func_001A93D0(cUIState* state, unsigned int event)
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

INCLUDE_ASM("fe/festatenetaccount", func_001A9438__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x832: on 0x16, goes to the login screen.
void cFEStateNet::func_001A9438(cUIState* state, unsigned int event)
{
    if (event == 0x16) {
        updateSkip();
        func_001A8A40(new ("cFEStateLogin MemoryCard", 0, 0) cFEStateLogin(mpEngine));
        func_001A93D0(state, 0x16);
    } else {
        func_001A93D0(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A94D8__Fv);
#ifdef SKIP_ASM
void func_001A94D8() {}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A94E0__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// The stored popup (Unknown69C): on 0x16 it is skipped and forgotten.
void cFEStateNet::func_001A94E0(cUIState* state, unsigned int event)
{
    switch (event) {
    case 0x15:
        func_001A93D0(state, 0x15);
        break;
    case 0x16:
        updateSkip();
        Unknown69C = 0;
        func_001A93D0(state, 0x16);
        break;
    default:
        func_001A93D0(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9578__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x837: on 0xF or 0x14, closes it and moves on to the chat room (when in a lobby room) or the online main menu.
void cFEStateNet::func_001A9578(cUIState* state, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        func_001A93D0(state, event);
        cUIState* next;
        if (D_004A3028->func_0025DA90() && D_004A4E88 == 0) {
            next = new ("cFEStateChatRoom", 0, 0) cFEStateChatRoom(mpEngine);
        } else {
            next = new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine);
        }
        func_001A8A40(next);
    } else {
        func_001A93D0(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9638__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNet::func_001A9638(cUIState* state, unsigned int event)
{
    if (event != 0xF && event != 0x14) {
        func_001A93D0(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9668__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x83D: drops back and opens the login screen.
void cFEStateNet::func_001A9668(cUIState* state, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        func_001A93D0(state, event);
        mpEngine->getStateStack()->func_0039F698();
        Unknown58 = 1;
        mpEngine->getStateStack()->getCurrentState()->setPendingDelete(true);
        func_001A8A40(new ("cFEStateLogin", 0, 0) cFEStateLogin(mpEngine));
        Unknown6AC = 0;
    } else {
        func_001A93D0(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9710__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x83E: drops back and opens the network configuration.
void cFEStateNet::func_001A9710(cUIState* state, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        func_001A93D0(state, event);
        mpEngine->getStateStack()->func_0039F698();
        Unknown58 = 1;
        mpEngine->getStateStack()->getCurrentState()->setPendingDelete(true);
        func_001A8A40(new ("cFEStateNetConfig", 0, 0) cFEStateNetConfig(mpEngine));
        Unknown6AC = 0;
    } else {
        func_001A93D0(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onPopupEvent__11cFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNet::onPopupEvent(cUIState* state, unsigned int event)
{
    if (state == Unknown69C) {
        func_001A94E0(state, event);
        return;
    }
    switch (state->miMiscData) {
    case 0x832:
        func_001A9438(state, event);
        break;
    case 0x833:
        func_001A9268(state, event);
        break;
    case 0x834:
        func_001A92D8(state, event);
        break;
    case 0x837:
        func_001A9578(state, event);
        break;
    case 0x836:
        func_001A9638(state, event);
        break;
    case 0x83D:
        func_001A9668(state, event);
        break;
    case 0x83E:
        func_001A9710(state, event);
        break;
    default:
        func_001A93D0(state, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9890__11cFEStateNetPCc);
#ifdef SKIP_ASM
void cFEStateNet::func_001A9890(const char* text)
{
    Unknown6C0 = text;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A98B0__11cFEStateNet);
#ifdef SKIP_ASM
const char* cFEStateNet::func_001A98B0()
{
    return Unknown6C0;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A98B8__11cFEStateNetPCc);
#ifdef SKIP_ASM
void cFEStateNet::func_001A98B8(const char* text)
{
    int length = strlen(text);
    for (int i = 0; i < length && i < 0x3F; i++) {
        Unknown05C[i] = '*';
    }
    if (length == 0) {
        Unknown05C[0] = ' ';
        length = 1;
    }
    Unknown05C[length] = '\0';
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9930__11cFEStateNet);
#ifdef SKIP_ASM
// Drops back and shows the connection-lost popup, once.
void cFEStateNet::func_001A9930()
{
    if (!Unknown6AC) {
        Unknown6AC = 1;
        mpEngine->getStateStack()->func_0039F698();
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.mbDeferEventsFlag = true;
        popup->info.setReceivePrevCommand(false);
        popup->info.setLayerOffset(6);
        if (*func_002591B8() == 0) {
            popup->info.miMiscData = 0x83E;
            popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNNetInterrupted"));
        } else {
            popup->info.miMiscData = 0x83D;
            popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNDisconnected"));
        }
        func_001A9BC0(popup);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9A18__11cFEStateNetP10cUIListBoxi);
#ifdef SKIP_ASM
// Fills a yes/no list box.
void cFEStateNet::func_001A9A18(cUIListBox* list, int no)
{
    list->mAttr.mOrientation = 0;
    list->mAttr.mWrap = 1;
    list->addEntryByStringID(GetHashValue32("kT_CMNYes"), reinterpret_cast<void*>(1));
    list->addEntryByStringID(GetHashValue32("kT_CMNNo"), 0);
    list->setCurrentEntryByIndex(!no);
    list->setVisible(true);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9AB8);

INCLUDE_ASM("fe/festatenetaccount", func_001A9B58__11cFEStateNet);

INCLUDE_ASM("fe/festatenetaccount", func_001A9BC0__11cFEStateNetP12cScreenPopup);
#ifdef SKIP_ASM
void cFEStateNet::func_001A9BC0(cScreenPopup* popup)
{
    cUIState* top = mpScreen->getEngine()->getStateStack()->func_0039FAE8();
    if (popup->mbShowing == 0) {
        if (popup != top) {
            mpScreen->getEngine()->getStateStack()->pushPopup(popup);
        }
    } else {
        popup->setMode(5);
        mPopup->redrawPopup();
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", createPopup__11cFEStateNet);
#ifdef SKIP_ASM
// 88.75%: same code; retail schedules ld ra after lq s0 (docs/problematic_functions.md).
cScreenPopup* cFEStateNet::createPopup()
{
    if (mPopup == 0) {
        mPopup = new ("createPopup", 0x100, 0) cScreenPopup(mpEngine, this);
    } else {
        mPopup->info.clear();
    }
    mPopup->info.mbCenterText = false;
    return mPopup;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9CC0);

INCLUDE_ASM("fe/festatenetaccount", func_001AA9B0__11cFEStateNet);

INCLUDE_ASM("fe/festatenetaccount", func_001AAB68__11cFEStateNet);

INCLUDE_ASM("fe/festatenetaccount", func_001AAD50__FP9cUIScreenii);

INCLUDE_ASM("fe/festatenetaccount", func_001AAF90);

INCLUDE_ASM("fe/festatenetaccount", func_001AB108__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::func_001AB108()
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(0);
    popup->info.mbDeferEventsFlag = false;
    popup->info.miMiscData = 0x836;
    popup->info.setLayerOffset(6);
    popup->info.mtMessage.Data = GetHashValue32("kT_OVRCMNWaitPlayer");
    popup->info.mtMessage.eType = 3;
    popup->info.setReceivePrevCommand(false);
    func_001A9BC0(popup);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AB178__11cFEStateNeti);
#ifdef SKIP_ASM
void cFEStateNet::func_001AB178(int event)
{
    cScreenPopup* popup = createPopup();
    cPopupInfo& info = popup->info;
    info.setPopupType(1);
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
    func_001A9BC0(popup);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AB288__11cFEStateNeti);
#ifdef SKIP_ASM
void cFEStateNet::func_001AB288(int event)
{
    cScreenPopup* popup = createPopup();
    cPopupInfo& info = popup->info;
    info.setPopupType(1);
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
    func_001A9BC0(popup);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AB370__11cFEStateNetPCci);
#ifdef SKIP_ASM
void cFEStateNet::func_001AB370(const char* name, int unknown)
{
    cScreenPopup* popup = createPopup();
    Unknown6C4 = 1;
    func_001AB478(popup, name, unknown, 0);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AB3D0__11cFEStateNetPCci);
#ifdef SKIP_ASM
// Rebuilds the player-options popup (0x80B or 0x80C) while it is up, keeping the selection.
void cFEStateNet::func_001AB3D0(const char* name, int unknown)
{
    if (mHasPopup && mPopup && Unknown6C4
        && (mPopup->getMiscData() == 0x80B || mPopup->getMiscData() == 0x80C) && mPopup->getMode() < 6) {
        int selected = mPopup->getCurrentlySelected();
        func_001AB478(mPopup, name, unknown, selected);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AB478__11cFEStateNetP12cScreenPopupPCcii);

INCLUDE_ASM("fe/festatenetaccount", func_001ABB30__11cFEStateNetPCc);
#ifdef SKIP_ASM
// Reads the player's messages, or opens a keyboard popup to write one.
void cFEStateNet::func_001ABB30(const char* name)
{
    Unknown6C4 = 0;
    if (!D_004A3328) {
        BuddyMan::func_00260F80();
    }
    if (!D_004A3328->func_00261460()) {
        D_004A3328->func_002613C8();
    }
    if (!D_004A3328) {
        D_004A3028->func_0025B800();
    }
    if (D_004A3328->func_00262A38(name)) {
        cFEStateReadMessagePopup* popup
            = new ("cFEStateReadMessagePopup", 0x100, 0) cFEStateReadMessagePopup(mpEngine, this, name);
        mpScreen->getEngine()->getStateStack()->pushPopup(popup);
    } else {
        func_001A9090(0, name, "", false, 2, 0x3F);
        static_cast<cKeyboardPopup*>(Unknown69C)->meType = 0;
        static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_SPACE, true,
                                                                eKeyStateType_Both);
        static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeQuickKeyRow(true);
        static_cast<cKeyboardPopup*>(Unknown69C)->mbReferEventsToParent = 1;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001ABC50__11cFEStateNetPCcPi);
#ifdef SKIP_ASM
void cFEStateNet::func_001ABC50(const char* name, int* result)
{
    Unknown6C4 = 0;
    if (!D_004A3328) {
        BuddyMan::func_00260F80();
    }
    if (!D_004A3328->func_00261460()) {
        D_004A3328->func_002613C8();
    }
    if (!D_004A3328) {
        D_004A3028->func_0025B800();
    }
    D_004A3328->func_00261EF8(name, 1, result);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001ABCD0);

INCLUDE_ASM("fe/festatenetaccount", func_001ABE58__11cFEStateNetPCcPi);
#ifdef SKIP_ASM
void cFEStateNet::func_001ABE58(const char* name, int* result)
{
    Unknown6C4 = 0;
    if (!D_004A3328) {
        BuddyMan::func_00260F80();
    }
    if (!D_004A3328->func_00261460()) {
        D_004A3328->func_002613C8();
    }
    if (!D_004A3328) {
        D_004A3028->func_0025B800();
    }
    D_004A3328->func_00261EF8(name, 0, result);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001ABED8__11cFEStateNet);
#ifdef SKIP_ASM
void cFEStateNet::func_001ABED8()
{
    cScreenPopup* popup = createPopup();
    popup->info.setPopupType(1);
    popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
    popup->info.mtMessage.Data = GetHashValue32("kT_POPUP235MaxBuddiesExceeded");
    popup->info.mtMessage.eType = 3;
    popup->info.miMiscData = 0x845;
    popup->info.setLayerOffset(6);
    func_001A9BC0(popup);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", __24cUnknownFEStateNet46B6F8P9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cUnknownFEStateNet46B6F8::cUnknownFEStateNet46B6F8(cUIEngine* engine, cUIState* parentState)
    : cFEStateNet(engine, parentState)
{
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onCreateScreen__24cUnknownFEStateNet46B6F8);
#ifdef SKIP_ASM
void cUnknownFEStateNet46B6F8::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("Blank"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, static_cast<cUIThread::tType>(0));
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
    Unknown6A8 = 0;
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
        mpScreen->playFrame(0, static_cast<cUIThread::tType>(0));
    }
    D_004A3028->Unknown48 = "";
    D_004A3028->Unknown4C = "";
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

INCLUDE_ASM("fe/festatenetaccount", func_001AC2B8__21cFEUseExistingAccount);
#ifdef SKIP_ASM
bool cFEUseExistingAccount::func_001AC2B8()
{
    if (strlen(D_004A3028->Unknown4C) == 0) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210PasswordMissing"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        func_001A9BC0(popup);
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AC360__21cFEUseExistingAccount);
#ifdef SKIP_ASM
bool cFEUseExistingAccount::func_001AC360()
{
    if (strlen(D_004A3028->Unknown48) == 0) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210AccountNameMissing"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        func_001A9BC0(popup);
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AC408__21cFEUseExistingAccount);
#ifdef SKIP_ASM
bool cFEUseExistingAccount::func_001AC408()
{
    int ok = func_001AC360();
    int result = 0;
    if (ok) {
        int second = func_001AC2B8();
        result = 1;
        if (!second) {
            result = 0;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AC448__21cFEUseExistingAccount);
#ifdef SKIP_ASM
bool cFEUseExistingAccount::func_001AC448()
{
    if (Unknown6DC.length() == 0) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP210EmailMissing"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x80D;
        func_001A9BC0(popup);
        return false;
    }
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001DE868__21cFEUseExistingAccountP8cUIState);
#ifdef SKIP_ASM
void cFEUseExistingAccount::func_001DE868(cUIState* state)
{
    cFEStateNetHelpPopup* popup = static_cast<cFEStateNetHelpPopup*>(state);
    popup->func_001DA528(3);
    popup->muiScreenName = GetHashValue32("kT_HELP204UseAnotherAccount");
    popup->func_001DA530(0, GetHashValue32("kT_HELP204UseAnotherAccountMessage"));
    popup->func_001DA510(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    popup->func_001DA510(1, GetHashValue32("kT_HELPCmnSelectHighlight"), 0);
    popup->func_001DA510(2, GetHashValue32("kT_HELPCmnPrevious"), 1);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWidgetMenu__21cFEUseExistingAccountP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEUseExistingAccount::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    if (event == 9) {
        return 0x100;
    }
    return 0x101;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AC5C0);

INCLUDE_ASM("fe/festatenetaccount", onPopupEvent__21cFEUseExistingAccountP8cUIStateUi);
#ifdef SKIP_ASM
void cFEUseExistingAccount::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (popup->miMiscData) {
    case 0x80E:
        func_001ACA88(popup, event);
        break;
    case 0x80F:
        func_001AC9C0(popup, event);
        break;
    case 0x82C:
        func_001ACB48(popup, event);
        break;
    case 0x81E:
        func_001ACCD0(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AC9C0__21cFEUseExistingAccountP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x80F: on 0xF, takes the typed e-mail address and requests the account.
void cFEUseExistingAccount::func_001AC9C0(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cFEStateNet::onPopupEvent(popup, 0xF);
        Unknown6DC = static_cast<const char*>(static_cast<cScreenPopup*>(popup)->mszInputText);
        cScreenPopup* wait = createPopup();
        wait->info.setPopupType(0);
        wait->info.setPopupMessage(GetHashValue32("kT_POPUP204RequestAccount"));
        wait->info.miMiscData = 0x810;
        wait->info.setReceivePrevCommand(false);
        func_001A9BC0(wait);
        if (func_001AC448()) {
            Unknown6D8 = 3;
            D_004A3028->func_0025B6D8(0);
        }
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001ACA88__21cFEUseExistingAccountP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x80E: cancelling resets the buddy and lobby connections.
void cFEUseExistingAccount::func_001ACA88(cUIState* popup, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        if (!D_004A3328) {
            BuddyMan::func_00260F80();
        }
        if (!D_004A3328->func_00261460()) {
            D_004A3328->func_002613C8();
        }
        if (!D_004A3328) {
            D_004A3028->func_0025B800();
        }
        D_004A3328->func_00261408();
        D_004A3028->func_0025B800();
        cFEStateNet::onPopupEvent(popup, event);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001ACB48__21cFEUseExistingAccountP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x82C.
void cFEUseExistingAccount::func_001ACB48(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
    case 0x10:
        Unknown6D4 = 0;
        cFEStateNet::onPopupEvent(popup, event);
        func_001A8A40(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
        break;
    case 0x11:
        Unknown6D4 = 1;
        cFEStateNet::onPopupEvent(popup, 0x11);
        break;
    case 0x16:
        if (Unknown6D4) {
            cScreenPopup* save = createPopup();
            save->info.setPopupType(2);
            save->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
            save->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
            save->info.miMiscData = 0x81E;
            save->info.mtMessage.Data = GetHashValue32("kT_POPUP204SaveAccount");
            save->info.mtMessage.eType = 3;
            save->info.setDefaultOption(0);
            save->info.setReceivePrevCommand(false);
            func_001A9BC0(save);
        }
        Unknown6D4 = 0;
        cFEStateNet::onPopupEvent(popup, 0x16);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001ACCD0__21cFEUseExistingAccountP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x81E.
void cFEUseExistingAccount::func_001ACCD0(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF: {
        cFEStateNet::onPopupEvent(popup, 0xF);
        cUnknownFEStateNet4687D0* account = new ("cFEStateNetAccountMem", 0, 0)
            cUnknownFEStateNet4687D0(mpEngine, this, 1, D_004A3028->Unknown48, D_004A3028->Unknown4C);
        account->miMiscData = 0x82C;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
        break;
    }
    case 0x10:
    case 0x14:
        func_001A8A40(new ("cFEStateSelectPersona", 0, 0) cFEStateSelectPersona(mpEngine));
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001ACDD0__21cFEUseExistingAccount);
#ifdef SKIP_ASM
// The keyboard popup's result: stores the account name or the password.
void cFEUseExistingAccount::func_001ACDD0()
{
    cKeyboardPopup* keyboard = static_cast<cKeyboardPopup*>(Unknown69C);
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
        D_004A3028->Unknown48 = text;
        break;
    }
    case 7: {
        const char* text = keyboard->mszEditString;
        if (mpScreen->getObjectByHashName(GetHashValue32("EnterPassword"))) {
            func_001A98B8(text);
            Unknown6A4->setAsciiString(Unknown05C);
        }
        D_004A3028->Unknown4C = text;
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A8E40__21cFEUseExistingAccountiPv);
#ifdef SKIP_ASM
int cFEUseExistingAccount::func_001A8E40(int event, void* data)
{
    switch (event) {
    case 0xC9:
        switch (Unknown6D8) {
        case 2:
            D_004A3028->func_0025C3F8(D_004A3028->Unknown48);
            break;
        case 3:
            D_004A3028->func_0025C1E0(Unknown6DC);
            break;
        case 4:
            D_004A3028->func_0025C610();
            break;
        }
        break;
    case 0xCF: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP204MailAccount"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x811;
        func_001A9BC0(popup);
        break;
    }
    case 0xD2: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP204MailPassword"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x813;
        func_001A9BC0(popup);
        break;
    }
    case 0xD4: {
        cScreenPopup* save = createPopup();
        save->info.setPopupType(2);
        save->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
        save->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
        save->info.miMiscData = 0x81E;
        save->info.mtMessage.Data = GetHashValue32("kT_POPUP204SaveAccount");
        save->info.mtMessage.eType = 3;
        save->info.setDefaultOption(0);
        save->info.setReceivePrevCommand(false);
        func_001A9BC0(save);
        break;
    }
    default:
        return cFEStateNet::func_001A8E40(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", __21cFEStateSelectPersonaP9cUIEngine);
#ifdef SKIP_ASM
cFEStateSelectPersona::cFEStateSelectPersona(cUIEngine* engine) : cFEStateNet(engine, 0)
{
    setHashName(0x38);
    Unknown6D0 = 0;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onCreateScreen__21cFEStateSelectPersona);
#ifdef SKIP_ASM
void cFEStateSelectPersona::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("220select_persona"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, static_cast<cUIThread::tType>(0));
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

INCLUDE_ASM("fe/festatenetaccount", func_001AD208__21cFEStateSelectPersonaPCc);
#ifdef SKIP_ASM
// Submits a new persona name of at least three characters.
void cFEStateSelectPersona::func_001AD208(const char* name)
{
    if (static_cast<int>(strlen(name)) < 3) {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP220PersonaNameLength"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x814;
        func_001A9BC0(popup);
    } else {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(0);
        popup->info.mtMessage.Data = GetHashValue32("kT_POPUP220SubmittingPersona");
        popup->info.mtMessage.eType = 3;
        popup->info.miMiscData = 0x815;
        popup->info.setReceivePrevCommand(false);
        func_001A9BC0(popup);
        D_004A3028->func_0025D1B8(name);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onWidgetCreate__21cFEStateSelectPersonaP8cUIThing);
#ifdef SKIP_ASM
void cFEStateSelectPersona::onWidgetCreate(cUIThing* widget)
{
    LobbyMan* lobby = D_004A3028;
    if (widget->getHashName() == GetHashValue32("PersonaMenu")) {
        func_001AD3E8(static_cast<cUIMenu*>(widget));
    } else if (widget->getHashName() == GetHashValue32("EditAccount")) {
        widget->setMiscData(-1);
    } else if (widget->getHashName() == GetHashValue32("TextAccountName")) {
        static_cast<cUIText*>(widget)->setAsciiString(lobby->Unknown48);
    } else if (widget->getHashName() == GetHashValue32("TextESRBNotice")) {
        static_cast<cUIText*>(widget)->setUnicodeStringByID(GetHashValue32("kT_220ESRBNotice"));
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AD3E8__21cFEStateSelectPersonaP7cUIMenu);
#ifdef SKIP_ASM
// Lists the account's personas, then "create new" entries up to four.
void cFEStateSelectPersona::func_001AD3E8(cUIMenu* menu)
{
    LobbyMan* lobby = D_004A3028;
    int i;
    for (i = 0; i < lobby->Unknown6C; i++) {
        cUIText* entry = static_cast<cUIText*>(menu->mList.getByIndex(i));
        entry->setMiscData(i);
        entry->setAsciiString(lobby->Unknown70[i]);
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

INCLUDE_ASM("fe/festatenetaccount", func_001DE868__21cFEStateSelectPersonaP8cUIState);
#ifdef SKIP_ASM
void cFEStateSelectPersona::func_001DE868(cUIState* state)
{
    cFEStateNetHelpPopup* popup = static_cast<cFEStateNetHelpPopup*>(state);
    popup->func_001DA528(4);
    popup->muiScreenName = GetHashValue32("kT_HELP220Persona");
    popup->func_001DA530(0, GetHashValue32("kT_HELP220CreateName"));
    popup->func_001DA530(1, GetHashValue32("kT_HELP220SelectName"));
    popup->func_001DA510(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    popup->func_001DA510(1, GetHashValue32("kT_HELP220DeleteName"), 2);
    popup->func_001DA510(2, GetHashValue32("kT_HELPCmnSelectHighlight"), 0);
    popup->func_001DA510(3, GetHashValue32("kT_HELPCmnPrevious"), 1);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AD5E8);

INCLUDE_ASM("fe/festatenetaccount", onPopupEvent__21cFEStateSelectPersonaP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateSelectPersona::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (popup->miMiscData) {
    case 0x816:
        func_001AD9C8(popup, event);
        break;
    case 0x819:
        func_001AD930(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AD930__21cFEStateSelectPersonaP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x819.
void cFEStateSelectPersona::func_001AD930(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cFEStateNet::onPopupEvent(popup, 0xF);
        cUnknownFEStateNet4687D0* account
            = new ("cFEStateNetAccountMem", 0, 0) cUnknownFEStateNet4687D0(mpEngine, this, 0, 0, 0);
        account->miMiscData = 0x832;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001AD9C8__21cFEStateSelectPersonaP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x816: deletes the persona.
void cFEStateSelectPersona::func_001AD9C8(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        D_004A3028->func_0025D428(Unknown6D4);
        cFEStateNet::onPopupEvent(popup, 0xF);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A8E40__21cFEStateSelectPersonaiPv);
#ifdef SKIP_ASM
int cFEStateSelectPersona::func_001A8E40(int event, void* data)
{
    switch (event) {
    case 0xD9: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(0);
        popup->info.mtMessage.Data = GetHashValue32("kT_POPUP220SelectingPersona");
        popup->info.mtMessage.eType = 3;
        popup->info.miMiscData = 0x817;
        popup->info.setReceivePrevCommand(false);
        func_001A9BC0(popup);
        break;
    }
    case 0x104: {
        if (!D_004A3328) {
            BuddyMan::func_00260F80();
        }
        if (!D_004A3328->func_00261460()) {
            D_004A3328->func_002613C8();
        }
        if (!D_004A3328) {
            D_004A3028->func_0025B800();
        }
        D_004A3328->func_00261408();
        D_004A3028->func_0025B800();
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNErrorEAMessenger"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x819;
        popup->info.setReceivePrevCommand(false);
        func_001A9BC0(popup);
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
        func_001ADC30(data);
        break;
    case 0x111:
        func_001A8A40(new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine));
        break;
    default:
        return cFEStateNet::func_001A8E40(event, data);
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001ADC30__21cFEStateSelectPersonaPv);
#ifdef SKIP_ASM
// The lobby's answer to a new persona: a duplicate name, an invalid one, or a rejected one.
void cFEStateSelectPersona::func_001ADC30(void* data)
{
    tUnknownPersonaReply* reply = static_cast<tUnknownPersonaReply*>(data);
    switch (reply->Unknown08) {
    case 0x6475706C: // 'dupl'
        func_001A8A40(new ("cFEStateCreateDuplicate", 0, 0) cFEStateCreateDuplicate(mpEngine, 0));
        break;
    case 0x696E616D: { // 'inam'
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(1);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP220PersonaNameLength"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        popup->info.miMiscData = 0x818;
        func_001A9BC0(popup);
        break;
    }
    case 0x66696C74: { // 'filt'
        cScreenPopup* popup = createPopup();
        cPopupInfo& info = popup->info;
        info.setPopupType(1);
        if (Unknown6D0 == 0) {
            info.mtMessage.Data = GetHashValue32("kT_POPUPCMNProfanityPersona");
            info.mtMessage.eType = 3;
            info.miMiscData = 0x818;
        } else {
            info.mtMessage.Data = GetHashValue32("kT_POPUPCMNProfanity");
            info.mtMessage.eType = 3;
            info.miMiscData = 0x83D;
        }
        info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
        func_001A9BC0(popup);
        break;
    }
    default:
        cFEStateNet::func_001A8E40(reply->Unknown00, data);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001ADDD0);

