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

INCLUDE_ASM("fe/festatenetaccount", func_001A77A0);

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

INCLUDE_ASM("fe/festatenetaccount", func_001A83D8);

INCLUDE_ASM("fe/festatenetaccount", __18cUnknownFEStateNetP9cUIEngineP8cUIState);

INCLUDE_ASM("fe/festatenetaccount", _$_18cUnknownFEStateNet);

INCLUDE_ASM("fe/festatenetaccount", func_001A86E8);

INCLUDE_ASM("fe/festatenetaccount", onCreateScreen__18cUnknownFEStateNet);
#ifdef SKIP_ASM
void cUnknownFEStateNet::onCreateScreen()
{
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onUpdate__18cUnknownFEStateNet);
#ifdef SKIP_ASM
void cUnknownFEStateNet::onUpdate()
{
    func_001AAB68();
    func_001AA9B0();
    cUIState::onUpdate();
    cUnknownFEStateNet::handleEvent(0x114, 0);
}
#endif

INCLUDE_ASM("fe/festatenetaccount", onGainFocus__18cUnknownFEStateNetP8cUIState);
#ifdef SKIP_ASM
void cUnknownFEStateNet::onGainFocus(cUIState* state)
{
    updateSkip();
    cUIState::onGainFocus(state);
    Unknown48 = 1;
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A8828);

INCLUDE_ASM("fe/festatenetaccount", updateSkip__18cUnknownFEStateNet);
#ifdef SKIP_ASM
void cUnknownFEStateNet::updateSkip()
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

INCLUDE_ASM("fe/festatenetaccount", onWidgetEvent__18cUnknownFEStateNetP8cUIThingUi);
#ifdef SKIP_ASM
// Event 7 opens the help popup.
void cUnknownFEStateNet::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget && event == 7) {
        cFEStateNetHelpPopup* help = new ("cFEStateNetHelpPopup", 0x100, 0) cFEStateNetHelpPopup(mpEngine, this);
        help->Unknown50 = 1;
        func_001DE868(help);
        mpEngine->getStateStack()->pushPopup(help);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A89B0__18cUnknownFEStateNet);

INCLUDE_ASM("fe/festatenetaccount", func_001A8A40__18cUnknownFEStateNetP8cUIState);

INCLUDE_ASM("fe/festatenetaccount", func_001A8AE8);

INCLUDE_ASM("fe/festatenetaccount", handleEvent__18cUnknownFEStateNetiPv);

INCLUDE_ASM("fe/festatenetaccount", func_001A8E40__18cUnknownFEStateNetiPv);

INCLUDE_ASM("fe/festatenetaccount", func_001A8F98);

INCLUDE_ASM("fe/festatenetaccount", func_001A9090);

INCLUDE_ASM("fe/festatenetaccount", func_001A90F0);

INCLUDE_ASM("fe/festatenetaccount", func_001A9150);

INCLUDE_ASM("fe/festatenetaccount", func_001A91B0);

INCLUDE_ASM("fe/festatenetaccount", func_001A9268__18cUnknownFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x833: on event 0xF, closes it and opens the online character select.
void cUnknownFEStateNet::func_001A9268(cUIState* state, unsigned int event)
{
    if (event == 0xF) {
        func_001A93D0(state, 0xF);
        func_001A8A40(new ("cFEStateOnlineCharacterSelect", 0x100, 0) cFEStateOnlineCharacterSelect(mpEngine));
    } else {
        func_001A93D0(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A92D8__18cUnknownFEStateNetP8cUIStateUi);

INCLUDE_ASM("fe/festatenetaccount", func_001A93D0__18cUnknownFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// The default popup handling: most answers close the popup; 0x16 forgets it when it is the state's own.
void cUnknownFEStateNet::func_001A93D0(cUIState* state, unsigned int event)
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

INCLUDE_ASM("fe/festatenetaccount", func_001A9438__18cUnknownFEStateNetP8cUIStateUi);

INCLUDE_ASM("fe/festatenetaccount", func_001A94D8__Fv);
#ifdef SKIP_ASM
void func_001A94D8() {}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A94E0__18cUnknownFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// The stored popup (Unknown69C): on 0x16 it is skipped and forgotten.
void cUnknownFEStateNet::func_001A94E0(cUIState* state, unsigned int event)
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

INCLUDE_ASM("fe/festatenetaccount", func_001A9578__18cUnknownFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
// Popup 0x837: on 0xF or 0x14, closes it and moves on to the chat room (when in a lobby room) or the online main menu.
void cUnknownFEStateNet::func_001A9578(cUIState* state, unsigned int event)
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

INCLUDE_ASM("fe/festatenetaccount", func_001A9638__18cUnknownFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
void cUnknownFEStateNet::func_001A9638(cUIState* state, unsigned int event)
{
    if (event != 0xF && event != 0x14) {
        func_001A93D0(state, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetaccount", func_001A9668__18cUnknownFEStateNetP8cUIStateUi);

INCLUDE_ASM("fe/festatenetaccount", func_001A9710__18cUnknownFEStateNetP8cUIStateUi);

INCLUDE_ASM("fe/festatenetaccount", onPopupEvent__18cUnknownFEStateNetP8cUIStateUi);
#ifdef SKIP_ASM
void cUnknownFEStateNet::onPopupEvent(cUIState* state, unsigned int event)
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

INCLUDE_ASM("fe/festatenetaccount", func_001A9890);

INCLUDE_ASM("fe/festatenetaccount", func_001A98B0);

INCLUDE_ASM("fe/festatenetaccount", func_001A98B8);

INCLUDE_ASM("fe/festatenetaccount", func_001A9930);

INCLUDE_ASM("fe/festatenetaccount", func_001A9A18);

INCLUDE_ASM("fe/festatenetaccount", func_001A9AB8);

INCLUDE_ASM("fe/festatenetaccount", func_001A9B58);

INCLUDE_ASM("fe/festatenetaccount", func_001A9BC0__18cUnknownFEStateNetP12cScreenPopup);

INCLUDE_ASM("fe/festatenetaccount", createPopup__18cUnknownFEStateNet);
#ifdef SKIP_ASM
// 88.75%: same code; retail schedules ld ra after lq s0 (docs/problematic_functions.md).
cScreenPopup* cUnknownFEStateNet::createPopup()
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

INCLUDE_ASM("fe/festatenetaccount", func_001AA9B0__18cUnknownFEStateNet);

INCLUDE_ASM("fe/festatenetaccount", func_001AAB68__18cUnknownFEStateNet);

INCLUDE_ASM("fe/festatenetaccount", func_001AAD50);

INCLUDE_ASM("fe/festatenetaccount", func_001AAF90);

INCLUDE_ASM("fe/festatenetaccount", func_001AB108);

INCLUDE_ASM("fe/festatenetaccount", func_001AB178);

INCLUDE_ASM("fe/festatenetaccount", func_001AB288);

INCLUDE_ASM("fe/festatenetaccount", func_001AB370);

INCLUDE_ASM("fe/festatenetaccount", func_001AB3D0);

INCLUDE_ASM("fe/festatenetaccount", func_001AB478);

INCLUDE_ASM("fe/festatenetaccount", func_001ABB30);

INCLUDE_ASM("fe/festatenetaccount", func_001ABC50);

INCLUDE_ASM("fe/festatenetaccount", func_001ABCD0);

INCLUDE_ASM("fe/festatenetaccount", func_001ABE58);

INCLUDE_ASM("fe/festatenetaccount", func_001ABED8);

INCLUDE_ASM("fe/festatenetaccount", __24cUnknownFEStateNet46B6F8P9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cUnknownFEStateNet46B6F8::cUnknownFEStateNet46B6F8(cUIEngine* engine, cUIState* parentState)
    : cUnknownFEStateNet(engine, parentState)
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

INCLUDE_ASM("fe/festatenetaccount", func_001AC010);

INCLUDE_ASM("fe/festatenetaccount", func_001AC068);

INCLUDE_ASM("fe/festatenetaccount", func_001AC0B8);

INCLUDE_ASM("fe/festatenetaccount", func_001AC150);

INCLUDE_ASM("fe/festatenetaccount", func_001AC170);

INCLUDE_ASM("fe/festatenetaccount", func_001AC2B8);

INCLUDE_ASM("fe/festatenetaccount", func_001AC360);

INCLUDE_ASM("fe/festatenetaccount", func_001AC408);

INCLUDE_ASM("fe/festatenetaccount", func_001AC448);

INCLUDE_ASM("fe/festatenetaccount", func_001AC4F0);

INCLUDE_ASM("fe/festatenetaccount", func_001AC5A8);

INCLUDE_ASM("fe/festatenetaccount", func_001AC5C0);

INCLUDE_ASM("fe/festatenetaccount", func_001AC920);

INCLUDE_ASM("fe/festatenetaccount", func_001AC9C0);

INCLUDE_ASM("fe/festatenetaccount", func_001ACA88);

INCLUDE_ASM("fe/festatenetaccount", func_001ACB48);

INCLUDE_ASM("fe/festatenetaccount", func_001ACCD0);

INCLUDE_ASM("fe/festatenetaccount", func_001ACDD0);

INCLUDE_ASM("fe/festatenetaccount", func_001ACEF8);

INCLUDE_ASM("fe/festatenetaccount", func_001AD130);

INCLUDE_ASM("fe/festatenetaccount", func_001AD178);

INCLUDE_ASM("fe/festatenetaccount", func_001AD1E8);

INCLUDE_ASM("fe/festatenetaccount", func_001AD208);

INCLUDE_ASM("fe/festatenetaccount", func_001AD308);

INCLUDE_ASM("fe/festatenetaccount", func_001AD3E8);

INCLUDE_ASM("fe/festatenetaccount", func_001AD4F0);

INCLUDE_ASM("fe/festatenetaccount", func_001AD5E8);

INCLUDE_ASM("fe/festatenetaccount", func_001AD8C0);

INCLUDE_ASM("fe/festatenetaccount", func_001AD930);

INCLUDE_ASM("fe/festatenetaccount", func_001AD9C8);

INCLUDE_ASM("fe/festatenetaccount", func_001ADA30);

INCLUDE_ASM("fe/festatenetaccount", func_001ADC30);

INCLUDE_ASM("fe/festatenetaccount", func_001ADDD0);

