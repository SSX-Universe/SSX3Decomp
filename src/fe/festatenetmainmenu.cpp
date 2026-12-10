#include "common.h"
#include <stdio.h>
#include "fe/fepopup.h"
#include "fe/festatenetmainmenu.h"
#include "online/lobbyman.h"
#include "fe/fereal.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithread.h"
#include "ui/uimenu.h"
#include "render/font.h"
#include "util/menu.h"
#include "fe/fefullkeyboard.h"
#include "be/beintoption.h"
#include "ui/uilistbox.h"
#include "be/beintnewrace.h"
#include "be/beintnetwork.h"
#include "ui/uisound.h"
#include "ui/uipair.h"
#include "ui/uitextscroll.h"
#include "realmem.h"
#include "be/berules.h"
#include "be/beintoption.h"
#include "be/be.h"
#include "fe/festatenethelppopup.h"
#include "fe/festatenetconfig.h"
#include "fe/festatenetcreate.h"
#include "fe/festateoptions.h"
#include "fe/festatemainmenu.h"
#include "ui/uitext.h"
#include "main/ssxapp.h"
#include "ustr.h"
#include "fe/felocale.h"
#include "bx/bxstring.h"
#include "ui/uiinput.h"
#include "ui/uistatestack.h"

INCLUDE_RODATA("fe/festatenetmainmenu", D_004654E0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465500);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465510);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465530);

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A1C00[] = "LBRace";
char D_004A1C08[] = "Q%d: ";
char D_004A1C10[] = "rankhl";
char D_004A1C18[] = "slider";
char D_004A1C20[] = "% 3d:";
char D_004A1C28[] = "Race_hl";
char D_004A1C30[] = "252News";
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetEvent__22cFEStateOnlineMainMenuP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateOnlineMainMenu::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (!widget) {
        return;
    }
    switch (event) {
    case 5: {
        switch (widget->mMiscData) {
        case 1: {
            D_004A4E88 = 1;
            cFEStateNetQuickPlayPopup* popup =
                new ("cFEStateNetQuickPlayPopup", 0, 0) cFEStateNetQuickPlayPopup(mpEngine, this);
            popup->miMiscData = 0x82E;
            mpScreen->getEngine()->getStateStack()->pushPopup(popup);
            return;
        }
        case 2:
            func_001A8A40(new ("cFEStateLobbyMenu", 0, 0) cFEStateLobbyMenu(mpEngine));
            return;
        case 3:
            func_001A8A40(new ("cFEStateStats", 0, 0) cFEStateStats(mpEngine));
            return;
        case 0: {
            cUIState* next = mpEngine->mpCustomInterface->getNextState(this, 0);
            if (!next) {
                return;
            }
            func_001A8A40(next);
            return;
        }
        case 4:
            func_001A8A40(new ("cFEStateNetSSXWorld", 0, 0) cFEStateNetSSXWorld(mpEngine));
            return;
        case 5: {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(2);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP230WarningLeaving"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
            popup->info.setPopupOptionNames(1, GetHashValue32("kT_BTNCancel"));
            popup->info.miMiscData = 0x82D;
            func_001A9BC0(popup);
            return;
        }
        default:
            return;
        }
    }
    case 6: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(2);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNDisconnectServer"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
        popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
        popup->info.miMiscData = 0x846;
        func_001A9BC0(popup);
        return;
    }
    case 8:
        if (!mAttrState.mHasPopup) {
            func_001A9B58();
        }
        return;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        return;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C0138__22cFEStateOnlineMainMenuP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateOnlineMainMenu::func_001C0138(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cFEStateNet::onPopupEvent(popup, 0xF);
        Unknown6B0 = 1;
        if (func_001A8A40(new ("cFEStateMainMenu", 0, 0) cFEStateMainMenu(mpEngine))) {
            BuddyMan::func_unknownInstance()->func_00261408();
            LobbyMan::mLobbyMan->func_0025B800();
            func_002591B8()->func_002636F0(0);
        }
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C0218__22cFEStateOnlineMainMenuP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateOnlineMainMenu::func_001C0218(cUIState* popup, unsigned int event)
{
    if (event != 0xF) {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C0240__22cFEStateOnlineMainMenuP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateOnlineMainMenu::func_001C0240(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cFEStateNet::onPopupEvent(popup, 0xF);
        BuddyMan::mBuddyMan->func_00261408();
        BuddyMan::mBuddyMan->func_00261070();
        BuddyMan::mBuddyMan->func_00261058();
        LobbyMan::mLobbyMan->func_0025B800();
        cFEStateNetAccountMem* account = new ("cFEStateNetAccountMem", 0, 0) cFEStateNetAccountMem(mpEngine, this, 0, 0, 0);
        account->miMiscData = 0x832;
        mpScreen->getEngine()->getStateStack()->pushPopup(account);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onPopupEvent__22cFEStateOnlineMainMenuP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateOnlineMainMenu::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (popup->miMiscData) {
    case 0x82D:
        func_001C0138(popup, event);
        break;
    case 0x846:
        func_001C0240(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001A8E40__22cFEStateOnlineMainMenuiPv);
#ifdef SKIP_ASM
int cFEStateOnlineMainMenu::func_001A8E40(int event, void* data)
{
    if (event == 0xEF) {
    } else if (event == 0xF3) {
        func_001A8A40(new ("cFEStateOnlineCharacterSelect", 0x100, 0) cFEStateOnlineCharacterSelect(mpEngine));
    } else {
        return cFEStateNet::func_001A8E40(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", __23cFEStateOnlineAgreementP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cFEStateOnlineAgreement::cFEStateOnlineAgreement(cUIEngine* engine, cUIState* parent) : cFEStateNet(engine, parent)
{
    mHashName = 0x43;
    Unknown6D0 = 0;
    Unknown6D8 = 0;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", __23cFEStateOnlineAgreementP9cUIEngine);
#ifdef SKIP_ASM
cFEStateOnlineAgreement::cFEStateOnlineAgreement(cUIEngine* engine) : cFEStateNet(engine, 0)
{
    mHashName = 0x43;
    Unknown6D0 = 0;
    Unknown6D8 = 0;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", __23cFEStateOnlineAgreement);
#ifdef SKIP_ASM
cFEStateOnlineAgreement::cFEStateOnlineAgreement() : cFEStateNet(0, 0)
{
    Unknown6D0 = 0;
    Unknown6D8 = 0;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onCreateScreen__23cFEStateOnlineAgreement);
#ifdef SKIP_ASM
void cFEStateOnlineAgreement::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("259Online_Agreement"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        func_001C0540();
    }
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("AgreementMenu")));
    if (menu) {
        menu->mDisableDirSound = 1;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C0540__23cFEStateOnlineAgreement);
#ifdef SKIP_ASM
// Fills Unknown6D0 with the string IDs of the agreement, kT_TOS000 to kT_TOS165 with the lettered parts of some
// clauses between them.
void cFEStateOnlineAgreement::func_001C0540()
{
    Unknown6D4 = 0xB2;
    if (Unknown6D0) {
        delete[] Unknown6D0;
        Unknown6D0 = 0;
    }
    if (Unknown6D4) {
        char name[0x20];
        int n = 0;
        Unknown6D0 = new ("cFEStateOnlineAgreement", 0x100, 0) unsigned int[Unknown6D4];
            for (int i = 0x0; i < 0x74; i++) {
                sprintf(name, "kT_TOS%03d", i);
                Unknown6D0[n++] = GetHashValue32(name);
            }
            Unknown6D0[n++] = GetHashValue32("kT_TOS115a");
            for (int i = 0x74; i < 0x76; i++) {
                sprintf(name, "kT_TOS%03d", i);
                Unknown6D0[n++] = GetHashValue32(name);
            }
            Unknown6D0[n++] = GetHashValue32("kT_TOS117a");
            Unknown6D0[n++] = GetHashValue32("kT_TOS117b");
            Unknown6D0[n++] = GetHashValue32("kT_TOS117c");
            Unknown6D0[n++] = GetHashValue32("kT_TOS117d");
            Unknown6D0[n++] = GetHashValue32("kT_TOS117e");
            for (int i = 0x7A; i < 0x7D; i++) {
                sprintf(name, "kT_TOS%03d", i);
                Unknown6D0[n++] = GetHashValue32(name);
            }
            Unknown6D0[n++] = GetHashValue32("kT_TOS124a");
            Unknown6D0[n++] = GetHashValue32("kT_TOS125");
            Unknown6D0[n++] = GetHashValue32("kT_TOS125a");
            Unknown6D0[n++] = GetHashValue32("kT_TOS125b");
            for (int i = 0x7E; i < 0x81; i++) {
                sprintf(name, "kT_TOS%03d", i);
                Unknown6D0[n++] = GetHashValue32(name);
            }
            Unknown6D0[n++] = GetHashValue32("kT_TOS128a");
            Unknown6D0[n++] = GetHashValue32("kT_TOS128b");
            Unknown6D0[n++] = GetHashValue32("kT_TOS128c");
            Unknown6D0[n++] = GetHashValue32("kT_TOS128d");
            Unknown6D0[n++] = GetHashValue32("kT_TOS128e");
            Unknown6D0[n++] = GetHashValue32("kT_TOS129");
            Unknown6D0[n++] = GetHashValue32("kT_TOS130");
            Unknown6D0[n++] = GetHashValue32("kT_TOS130a");
            Unknown6D0[n++] = GetHashValue32("kT_TOS130b");
            Unknown6D0[n++] = GetHashValue32("kT_TOS130c");
            Unknown6D0[n++] = GetHashValue32("kT_TOS130d");
            for (int i = 0x83; i < 0x9A; i++) {
                sprintf(name, "kT_TOS%03d", i);
                Unknown6D0[n++] = GetHashValue32(name);
            }
            Unknown6D0[n++] = GetHashValue32("kT_TOS153a");
            Unknown6D0[n++] = GetHashValue32("kT_TOS153b");
            for (int i = 0x9E; i < 0xA6; i++) {
                sprintf(name, "kT_TOS%03d", i);
                Unknown6D0[n++] = GetHashValue32(name);
            }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", _$_23cFEStateOnlineAgreement);
#ifdef SKIP_ASM
cFEStateOnlineAgreement::~cFEStateOnlineAgreement()
{
    if (Unknown6D0) {
        delete[] Unknown6D0;
        Unknown6D0 = 0;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onUpdate__23cFEStateOnlineAgreement);
#ifdef SKIP_ASM
void cFEStateOnlineAgreement::onUpdate()
{
    if (Unknown6D8 < Unknown6D4 && Unknown6D0) {
        cUITextScroll* scroll =
            static_cast<cUITextScroll*>(mpScreen->getObjectByHashName(GetHashValue32("AgTextScroll")));
        if (scroll) {
            scroll->addUnicodeStringByID(Unknown6D0[Unknown6D8++]);
        }
    }
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetMenu__23cFEStateOnlineAgreementP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateOnlineAgreement::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    return event != cUIMenu::kONMISC ? 0x101 : 0x100;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onGainTransition__23cFEStateOnlineAgreementb);
#ifdef SKIP_ASM
bool cFEStateOnlineAgreement::onGainTransition(bool firstTime)
{
    updateSkip();
    cUIScrollBar* slider = static_cast<cUIScrollBar*>(mpScreen->getObjectByHashName(GetHashValue32("AgreementSlider")));
    cUIThing* up = mpScreen->getObjectByHashName(GetHashValue32("ChatUpArrow"));
    cUIThing* down = mpScreen->getObjectByHashName(GetHashValue32("ChatDownArrow"));
    cUIThing* outline = mpScreen->getObjectByHashName(GetHashValue32("slideroutline2"));
    slider->mpUpArrow = up;
    slider->mpDownArrow = down;
    slider->setUpHighlight("top arrow");
    slider->setDownHighlight("bot arrow");
    slider->setDownHighlight("bot arrow");
    slider->mpHideOnEmpty = outline;
    cUITextScroll* text = static_cast<cUITextScroll*>(mpScreen->getObjectByHashName(GetHashValue32("AgTextScroll")));
    text->mpScrollBar = slider;
    text->setInputMap(1);
    text->setFocus(true);
    if (slider) {
        slider->setVisible(true);
    }
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetCreate__23cFEStateOnlineAgreementP8cUIThing);
#ifdef SKIP_ASM
void cFEStateOnlineAgreement::onWidgetCreate(cUIThing* widget)
{
    unsigned int hash = widget->mHashName;
    if (hash == GetHashValue32("AgreementSlider")) {
        widget->mAttr.mOrientation = 1;
    }
}
#endif

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465568);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465580);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465590);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004655A0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004655B0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004655C0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004655D0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004655E0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004655F0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465600);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465610);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465620);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465630);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465640);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465650);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465660);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465670);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465680);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465690);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004656A0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004656B0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004656C0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004656D0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004656E0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004656F0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465700);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465710);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465720);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465730);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465740);

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetEvent__23cFEStateOnlineAgreementP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateOnlineAgreement::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget) {
        if (event < 7) {
            if (event > 4) {
                cUIState* next;
                switch (miMiscData) {
                case 0x12:
                    next = new ("cFEStateNetLogin", 0, 0) cFEStateLogin(mpEngine);
                    break;
                case 0x14:
                    next = new ("cFEStateCreateStep1", 0, 0) cFEStateCreateStep1(mpEngine, reinterpret_cast<void*>(1));
                    break;
                case 0x15:
                    next = new ("cFEStateCreateStep1", 0, 0) cFEStateCreateStep1(mpEngine, 0);
                    break;
                case 0x16:
                    next = new ("cFEStateCreateStep2", 0, 0) cFEStateCreateStep2(mpEngine);
                    break;
                case 0x13:
                default:
                    next = new ("cFEStateNetSSXWorld", 0, 0) cFEStateNetSSXWorld(mpEngine);
                    break;
                }
                func_001A8A40(next);
                return;
            }
        }
        cFEStateNet::onWidgetEvent(widget, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001A8E40__23cFEStateOnlineAgreementiPv);
#ifdef SKIP_ASM
int cFEStateOnlineAgreement::func_001A8E40(int event, void* data)
{
    return cFEStateNet::func_001A8E40(event, data);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001DE868__23cFEStateOnlineAgreementP8cUIState);
#ifdef SKIP_ASM
void cFEStateOnlineAgreement::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(2);
    help->muiScreenName = GetHashValue32("kT_HELP259MembershipAgreement");
    help->setDescription(0, GetHashValue32("kT_HELP259MembershipAgreementMessage"));
    help->setOption(0, GetHashValue32("kT_HELP259ScrollAgreement"), 8);
    help->setOption(1, GetHashValue32("kT_HELPCmnPrevious"), 1);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", __25cFEStateNetQuickPlayPopupP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cFEStateNetQuickPlayPopup::cFEStateNetQuickPlayPopup(cUIEngine* engine, cUIState* parent) : cFEStateNet(engine, parent)
{
    mHashName = 0x48;
    Unknown6EC = 0;
    Unknown720[0] = 0;
    Unknown720[1] = 0;
    Unknown720[2] = 0;
    Unknown720[3] = 0;
    Unknown720[4] = 0;
    Unknown6F8[0] = 0;
    Unknown6F8[1] = 0;
    Unknown6F8[2] = 0;
    Unknown6F8[3] = 0;
    Unknown6F8[4] = 0;
    Unknown6F8[5] = 0;
    Unknown6F8[6] = 0;
    Unknown6F8[7] = 0;
    Unknown6F8[8] = 0;
    Unknown6F8[9] = 0;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onCreateScreen__25cFEStateNetQuickPlayPopup);
#ifdef SKIP_ASM
void cFEStateNetQuickPlayPopup::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("233QuickPlayPopup"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        MEM_fill(&cBERules::mRules, 0, sizeof(cBERules::mRules));
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onUpdate__25cFEStateNetQuickPlayPopup);
#ifdef SKIP_ASM
void cFEStateNetQuickPlayPopup::onUpdate()
{
    if (Unknown6EC) {
        int count = Unknown6E8--;
        if (count == 0) {
            Unknown6E8 = 30;
        }
    }
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetCreate__25cFEStateNetQuickPlayPopupP8cUIThing);
#ifdef SKIP_ASM
void cFEStateNetQuickPlayPopup::onWidgetCreate(cUIThing* widget)
{
    unsigned int hash = widget->mHashName;
    widget->setVisible(true);
    if (hash == GetHashValue32("TextOK")) {
        Unknown6F4 = static_cast<cUIText*>(widget);
        Unknown6F4->setUseStaticColour(true);
    } else if (hash == GetHashValue32("LBRanked")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        func_001A9AB8(list, 1);
        list->setUseStaticColour(true);
        Unknown6F8[5] = widget;
    } else if (hash == GetHashValue32("LBRace")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        func_001A9AB8(list, 1);
        list->setUseStaticColour(true);
        Unknown6F8[6] = widget;
    } else if (hash == GetHashValue32("LBBigAir")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        func_001A9AB8(list, 1);
        list->setUseStaticColour(true);
        Unknown6F8[7] = widget;
    } else if (hash == GetHashValue32("LBSuperpipe")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        func_001A9AB8(list, 1);
        list->setUseStaticColour(true);
        Unknown6F8[8] = widget;
    } else if (hash == GetHashValue32("LBSlopeStyle")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        func_001A9AB8(list, 1);
        list->setUseStaticColour(true);
        Unknown6F8[9] = widget;
    } else if (hash == GetHashValue32("StaticRanked")) {
        static_cast<cUIText*>(widget)->setUseStaticColour(true);
        Unknown6F8[0] = widget;
    } else if (hash == GetHashValue32("StaticRace")) {
        static_cast<cUIText*>(widget)->setUseStaticColour(true);
        Unknown6F8[1] = widget;
    } else if (hash == GetHashValue32("StaticBigAir")) {
        static_cast<cUIText*>(widget)->setUseStaticColour(true);
        Unknown6F8[2] = widget;
    } else if (hash == GetHashValue32("StaticSuperpipe")) {
        static_cast<cUIText*>(widget)->setUseStaticColour(true);
        Unknown6F8[3] = widget;
    } else if (hash == GetHashValue32("StaticSlopeStyle")) {
        static_cast<cUIText*>(widget)->setUseStaticColour(true);
        Unknown6F8[4] = widget;
    } else if (hash == GetHashValue32("RankedPair")) {
        Unknown720[0] = widget;
    } else if (hash == GetHashValue32("RacePair")) {
        Unknown720[1] = widget;
    } else if (hash == GetHashValue32("BigAirPair")) {
        Unknown720[2] = widget;
    } else if (hash == GetHashValue32("SuperpipePair")) {
        Unknown720[3] = widget;
    } else if (hash == GetHashValue32("SlopestylePair")) {
        Unknown720[4] = widget;
    } else if (hash == GetHashValue32("TextSearching")) {
        Unknown6E4 = widget;
        widget->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C13E0__25cFEStateNetQuickPlayPopupb);
#ifdef SKIP_ASM
void cFEStateNetQuickPlayPopup::func_001C13E0(bool visible)
{
    if (mpScreen) {
        cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("Txt_Options"));
        if (thing) {
            thing->setVisible(visible);
        }
        thing = mpScreen->getObjectByHashName(GetHashValue32("ps2Square"));
        if (thing) {
            thing->setVisible(visible);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001DE868__25cFEStateNetQuickPlayPopupP8cUIState);
#ifdef SKIP_ASM
void cFEStateNetQuickPlayPopup::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(4);
    help->muiScreenName = GetHashValue32("kT_HELP233QuickMatchup");
    help->setDescription(0, GetHashValue32("kT_HELP233QuickMatchupMessage"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    help->setOption(1, GetHashValue32("kT_HELPCmnToggleHighlight"), 4);
    help->setOption(2, GetHashValue32("kT_HELPCmnSelectHighlight"), 0);
    help->setOption(3, GetHashValue32("kT_HELPCmnPrevious"), 1);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetEvent__25cFEStateNetQuickPlayPopupP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateNetQuickPlayPopup::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case cUIState::kONOPTION:
        if (Unknown6EC == 0) {
            cFEStateNet::onWidgetEvent(widget, cUIState::kONOPTION);
        }
        return;
    case cUIState::kONNEXT: {
        if (Unknown6F4 != widget) {
            return;
        }
        if (Unknown6EC != 0) {
            static_cast<cUIText*>(Unknown6E4)->setUnicodeStringByID(GetHashValue32("kT_233AbortingQuickmatch"));
            Unknown6F4->setStatic(true);
            func_001C13E0(!Unknown6EC);
            LobbyMan::mLobbyMan->func_0025EED8();
            return;
        }
        Unknown6F0 = 0;
        Unknown6EC = 1;
        func_001C13E0(false);
        cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
        cBENetworkInterface::networkOpt.bIsRankedGame =
            static_cast<cUIListBox*>(Unknown6F8[5])->getCurrentEntryData() != 0;
        network->submit();
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(SSXApp->BE->getInterface(kInt_Newrace));
        race->setNumberAI(0);
        Unknown6D0[0] = static_cast<cUIListBox*>(Unknown6F8[5])->getCurrentEntryData();
        Unknown6D0[1] = static_cast<cUIListBox*>(Unknown6F8[6])->getCurrentEntryData();
        Unknown6D0[2] = static_cast<cUIListBox*>(Unknown6F8[7])->getCurrentEntryData();
        Unknown6D0[3] = static_cast<cUIListBox*>(Unknown6F8[8])->getCurrentEntryData();
        Unknown6D0[4] = static_cast<cUIListBox*>(Unknown6F8[9])->getCurrentEntryData();
        LobbyMan::mLobbyMan->func_0025EE20(Unknown6D0, mCurrentCtrl);
        Unknown6E4->setVisible(true);
        Unknown6F4->setUnicodeStringByID(GetHashValue32("kT_BTNCancel"));
        Unknown6E8 = 0x1E;
        func_001C17F8(true);
        return;
    }
    case cUIState::kONPREV:
        func_001C13E0(!Unknown6EC);
        if (Unknown6EC != 0) {
            static_cast<cUIText*>(Unknown6E4)->setUnicodeStringByID(GetHashValue32("kT_233AbortingQuickmatch"));
            Unknown6F4->setStatic(true);
            LobbyMan::mLobbyMan->func_0025EED8();
            return;
        }
        mpParentState->onPopupEvent(this, 0x14);
        return;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        return;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetPair__25cFEStateNetQuickPlayPopupP7cUIPairUi);
#ifdef SKIP_ASM
int cFEStateNetQuickPlayPopup::onWidgetPair(cUIPair* pair, unsigned int event)
{
    return 0x101;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetMenu__25cFEStateNetQuickPlayPopupP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateNetQuickPlayPopup::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    return event != cUIMenu::kONMISC ? 0x101 : 0x100;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C17F8__25cFEStateNetQuickPlayPopupb);
#ifdef SKIP_ASM
// Sets the static flag of the five static texts, the five list boxes and the five pairs.
void cFEStateNetQuickPlayPopup::func_001C17F8(bool unknown)
{
    Unknown6F8[0]->setStatic(unknown);
    Unknown6F8[1]->setStatic(unknown);
    Unknown6F8[2]->setStatic(unknown);
    Unknown6F8[3]->setStatic(unknown);
    Unknown6F8[4]->setStatic(unknown);
    Unknown6F8[5]->setStatic(unknown);
    Unknown6F8[6]->setStatic(unknown);
    Unknown6F8[7]->setStatic(unknown);
    Unknown6F8[8]->setStatic(unknown);
    Unknown6F8[9]->setStatic(unknown);
    Unknown720[0]->setStatic(unknown);
    Unknown720[1]->setStatic(unknown);
    Unknown720[2]->setStatic(unknown);
    Unknown720[3]->setStatic(unknown);
    Unknown720[4]->setStatic(unknown);
}
#endif

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465778);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465798);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004657C0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004657E0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004657F8);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465808);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465818);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465828);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465838);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465848);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465858);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465868);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465878);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465890);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004658A0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004658B0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004658C0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004658D0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004658E0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_004658F0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465900);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465918);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465938);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465958);

INCLUDE_ASM("fe/festatenetmainmenu", func_001A8E40__25cFEStateNetQuickPlayPopupiPv);
#ifdef SKIP_ASM
int cFEStateNetQuickPlayPopup::func_001A8E40(int event, void* data)
{
    switch (event) {
    case 0xE6:
        Unknown6F0 = 1;
        break;
    case 0x10C:
    case 0x112:
        mpEngine->getStateStack()->func_0039F698();
        func_001AB178(event);
        break;
    case 0xE7:
        if (Unknown6F0 != 0) {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(1);
            unsigned int ok = GetHashValue32("kT_BTNOK");
            popup->info.setPopupOptionNames(0, ok);
            unsigned int message = GetHashValue32("kT_POPUP233QuickMatchTimeout");
            popup->info.mtMessage.Data = message;
            popup->info.mtMessage.eType = 3;
            popup->info.miMiscData = 0x82F;
            popup->info.setLayerOffset(6);
            func_001A9BC0(popup);
        } else {
            Unknown6EC = 0;
            mpParentState->onPopupEvent(this, 0x14);
        }
        break;
    case 0xF3:
        func_001A8A40(new ("cFEStateOnlineCharacterSelect", 0x100, 0) cFEStateOnlineCharacterSelect(mpEngine));
        break;
    default:
        return cFEStateNet::func_001A8E40(event, data);
    case 0xEF:
        break;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onPopupEvent__25cFEStateNetQuickPlayPopupP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetQuickPlayPopup::onPopupEvent(cUIState* popup, unsigned int event)
{
    if (popup->miMiscData == 0x82F) {
        func_001C1B88(popup, event);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C1B88__25cFEStateNetQuickPlayPopupP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetQuickPlayPopup::func_001C1B88(cUIState* popup, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        Unknown6EC = false;
        Unknown6E4->setVisible(false);
        func_001C13E0(!Unknown6EC);
        Unknown6F4->setUnicodeStringByID(GetHashValue32("kT_BTNOK"));
        func_001C17F8(0);
        cFEStateNet::onPopupEvent(popup, event);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", __19cFEStateNetSSXWorldP9cUIEngine);
#ifdef SKIP_ASM
cFEStateNetSSXWorld::cFEStateNetSSXWorld(cUIEngine* engine) : cFEStateNet(engine, 0)
{
    mHashName = 0x4A;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onCreateScreen__19cFEStateNetSSXWorld);
#ifdef SKIP_ASM
void cFEStateNetSSXWorld::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("234SSXWorld"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    if (!LobbyMan::mLobbyMan->Unknown00) {
        func_001A9930();
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onUpdate__19cFEStateNetSSXWorld);
#ifdef SKIP_ASM
void cFEStateNetSSXWorld::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001DE868__19cFEStateNetSSXWorldP8cUIState);
#ifdef SKIP_ASM
void cFEStateNetSSXWorld::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(4);
    help->muiScreenName = GetHashValue32("kT_HELP234SSXWorld");
    help->setDescription(0, GetHashValue32("kT_HELP234SSXWorldMessage"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    help->setOption(1, GetHashValue32("kT_HELPCmnSelectHighlight"), 0);
    help->setOption(2, GetHashValue32("kT_BTNEAMessenger"), 2);
    help->setOption(3, GetHashValue32("kT_HELPCmnPrevious"), 1);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetCreate__19cFEStateNetSSXWorldP8cUIThing);
#ifdef SKIP_ASM
void cFEStateNetSSXWorld::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("TextServerNews")) {
        widget->mMiscData = 0;
    } else if (widget->getHashName() == GetHashValue32("TextQuickMessages")) {
        widget->mMiscData = 1;
    } else if (widget->getHashName() == GetHashValue32("TextOnline Agreement")) {
        widget->mMiscData = 2;
    } else if (widget->getHashName() == GetHashValue32("TextOptions")) {
        widget->mMiscData = 3;
    }
}
#endif

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465A38);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465A48);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465A60);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465A80);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465A90);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465AA8);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465AC0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465AD0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465AE0);

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetEvent__19cFEStateNetSSXWorldP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateNetSSXWorld::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (!widget) {
        return;
    }
    switch (event) {
    case 5:
        switch (widget->mMiscData) {
        case 0:
            func_001A8A40(new ("cFEStateNetNews", 0, 0) cFEStateNetNews(mpEngine));
            return;
        case 1:
            func_001A8A40(new ("cFEStateNetQuickMessages", 0, 0) cFEStateNetQuickMessages(mpEngine));
            return;
        case 2: {
            cFEStateOnlineAgreement* agreement =
                new ("cFEStateOnlineAgreement", 0x100, 0) cFEStateOnlineAgreement(mpEngine);
            agreement->miMiscData = 0x13;
            func_001A8A40(agreement);
            return;
        }
        case 3:
            if (!mAttrState.mHasPopup) {
                cFEStateOptions* options = new ("FEOptions", 0x100, 0) cFEStateOptions(mpEngine, false);
                options->setMode(cUIState::kPENDINGNEXT);
                mpEngine->mStateStack.pushSpecial(options, false, false);
            }
            return;
        default:
            return;
        }
    case 6:
        func_001A8A40(new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine));
        return;
    case 1:
        widget->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        return;
    case 2:
        widget->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        return;
    case 8:
        if (!mAttrState.mHasPopup) {
            func_001A9B58();
        }
        return;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        return;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", __24cFEStateNetQuickMessagesP9cUIEngine);
#ifdef SKIP_ASM
cFEStateNetQuickMessages::cFEStateNetQuickMessages(cUIEngine* engine) : cFEStateNet(engine, 0)
{
    mHashName = 0x4B;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onCreateScreen__24cFEStateNetQuickMessages);
#ifdef SKIP_ASM
void cFEStateNetQuickMessages::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("206QuickMessages"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    Unknown6D0 = 0;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onUpdate__24cFEStateNetQuickMessages);
#ifdef SKIP_ASM
void cFEStateNetQuickMessages::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001DE868__24cFEStateNetQuickMessagesP8cUIState);
#ifdef SKIP_ASM
void cFEStateNetQuickMessages::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(4);
    help->muiScreenName = GetHashValue32("kT_HELP206QuickMessages");
    help->setDescription(0, GetHashValue32("kT_HELP206QuickMessagesMessage"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    help->setOption(1, GetHashValue32("kT_HELP206EnterMessage"), 0);
    help->setOption(2, GetHashValue32("kT_HELPCmnPrevious"), 1);
    help->setOption(3, GetHashValue32("kT_206ResetMessages"), 7);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetCreate__24cFEStateNetQuickMessagesP8cUIThing);
#ifdef SKIP_ASM
void cFEStateNetQuickMessages::onWidgetCreate(cUIThing* widget)
{
    unsigned int hash = widget->mHashName;
    if (hash == GetHashValue32("username")) {
        static_cast<cUIText*>(widget)->setAsciiString(" ");
        widget->setVisible(true);
    } else {
        hash = widget->mHashName;
        if (hash == GetHashValue32("Menu")) {
            widget->mAttr.mOrientation = 1;
        } else {
            cUIText** slot = &Unknown6D4[0];
            for (int i = 0; i < 10; i++) {
                char name[0x20];
                sprintf(name, "message%02d", i);
                hash = widget->mHashName;
                if (hash == GetHashValue32(name)) {
                    static_cast<cUIText*>(widget)->setAsciiString(" ");
                    widget->setVisible(true);
                    widget->mMiscData = i;
                    *slot = static_cast<cUIText*>(widget);
                }
                slot++;
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onGainTransition__24cFEStateNetQuickMessagesb);
#ifdef SKIP_ASM
bool cFEStateNetQuickMessages::onGainTransition(bool firstTime)
{
    updateSkip();
    if (firstTime) {
        func_001C2418();
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C2418__24cFEStateNetQuickMessages);
#ifdef SKIP_ASM
void cFEStateNetQuickMessages::func_001C2418()
{
    for (int i = 0; i < 10; i++) {
        func_001C2468(i);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C2468__24cFEStateNetQuickMessagesi);
#ifdef SKIP_ASM
void cFEStateNetQuickMessages::func_001C2468(int index)
{
    cBEOptionInterface* option = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
    char label[16];
    sprintf(label, "Q%d: ", index + 1);
    cBXString text(label);
    char* message = option->getQuickKeyMessage(index);
    if (message == 0) {
        char buffer[0x40];
        unsigned short* defaultText =
            SSXApp->getFELocale()->getStringByHash(option->getDefaultQuickKeyMessageHashValue(index));
        USTR_strcpyW(buffer, defaultText);
        text += buffer;
    } else {
        text += message;
    }
    func_001C2578(Unknown6D4[index], text);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C2578__24cFEStateNetQuickMessagesP7cUITextPCc);
#ifdef SKIP_ASM
// Sets the text, cut short with an ellipsis if it is wider than the widget.
// 93.11%: register allocation differs. See docs/problematic_functions.md (fe/festatenetmainmenu func_001C2578).
void cFEStateNetQuickMessages::func_001C2578(cUIText* text, const char* string)
{
    bool truncated = false;
    t3Vector scale;
    text->getScale(scale);
    t3Vector size;
    text->getSize(size);
    text->getFont()->setScale(scale.x, scale.y);
    int last = strlen(string) - 1;
    char storage[0x50];
    char* buffer = storage;
    strcpy(buffer, string);
    char* result = buffer;
    const char* dots = "...";
    tRect rect;
    tRect ellipsis;
    cFont* font = text->getFont();
    font->textExtent(font->Scale.x, font->Scale.y, dots, &ellipsis, false);
    font = text->getFont();
    font->textExtent(font->Scale.x, font->Scale.y, buffer, &rect, false);
    if (size.x - ellipsis.W < rect.W) {
        truncated = true;
        do {
            buffer[last] = 0;
            last--;
            font = text->getFont();
            font->textExtent(font->Scale.x, font->Scale.y, buffer, &rect, false);
        } while (size.x - ellipsis.W < rect.W);
    }
    if (truncated) {
        strcat(result, dots);
        text->setAsciiString(result);
    } else {
        text->setAsciiString(string);
    }
}
#endif

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465B20);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465B38);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465B50);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465B70);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465B88);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465BA0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465BB0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465BC0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465BE0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465C00);

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetEvent__24cFEStateNetQuickMessagesP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateNetQuickMessages::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case cUIState::kONNEXT: {
        unsigned int index = widget->mMiscData;
        if (index < 10) {
            cBEOptionInterface* option = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
            char* message = option->getQuickKeyMessage(index);
            if (message == 0) {
                char buffer[0x40];
                unsigned short* defaultText =
                    SSXApp->getFELocale()->getStringByHash(option->getDefaultQuickKeyMessageHashValue(index));
                USTR_strcpyW(buffer, defaultText);
                func_001A9150(0, GetHashValue32("kT_POPUP206EditQuickMessage"), buffer, false, index, 0x3F);
            } else {
                func_001A9150(0, GetHashValue32("kT_POPUP206EditQuickMessage"), message, false, index, 0x3F);
            }
            static_cast<cKeyboardPopup*>(Unknown69C)->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
        }
        break;
    }
    case cUIState::kONPREV:
        if (Unknown6D0 != 0) {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(2);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP206SaveQuickMessage"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
            popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
            popup->info.setDefaultOption(0);
            popup->info.miMiscData = 0x83A;
            func_001A9BC0(popup);
        } else {
            func_001A8A40(new ("cFEStateNetSSXWorld", 0, 0) cFEStateNetSSXWorld(mpEngine));
        }
        break;
    case cUIState::kONMISC:
        if (mAttrState.mHasPopup == 0) {
            func_001A9B58();
        }
        break;
    case cUIState::kONKEYBOARDEND:
        func_001C2A18();
        break;
    case cUIState::kONSELECT: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(2);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP206CheckResetMessages"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
        popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
        popup->info.miMiscData = 0x83B;
        popup->info.setDefaultOption(1);
        func_001A9BC0(popup);
        break;
    }
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C2A18__24cFEStateNetQuickMessages);
#ifdef SKIP_ASM
// Stores the quick message the keyboard popup returned (the empty string resets it to the default).
void cFEStateNetQuickMessages::func_001C2A18()
{
    cUIState* keyboard = Unknown69C;
    unsigned int index = keyboard->miMiscData;
    const char* text = static_cast<cKeyboardPopup*>(keyboard)->mszEditString;
    if (index < 10) {
        cBEOptionInterface* option = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
        if (strlen(text) == 0) {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(1);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP206EmptyMessages"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
            popup->info.miMiscData = 0x83C;
            func_001A9BC0(popup);
            option->resetQuickKey(index);
        } else {
            const char* src = static_cast<cKeyboardPopup*>(Unknown69C)->mszEditString;
            strcpy(cBEOptionInterface::mOption.QuickKeyMessage[index], src);
        }
        Unknown6D0 = 1;
        option->submit();
        func_001C2468(index);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onPopupEvent__24cFEStateNetQuickMessagesP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetQuickMessages::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (popup->miMiscData) {
    case 0x83A:
        func_001C2C50(popup, event);
        break;
    case 0x83B:
        func_001C2BA8(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C2BA8__24cFEStateNetQuickMessagesP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetQuickMessages::func_001C2BA8(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cBEOptionInterface* option = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
        option->resetAllQuickKeys();
        Unknown6D0 = 1;
        option->submit();
        func_001C2418();
        cFEStateNet::onPopupEvent(popup, 0xF);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C2C50__24cFEStateNetQuickMessagesP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetQuickMessages::func_001C2C50(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
        cFEStateNet::onPopupEvent(popup, 0xF);
        func_001A8A40(new ("cFEStateOptionsDeviceSelect", 0, 0) cFEStateOptionsDeviceSelect(mpEngine, 2, true, true));
        break;
    case 0x10:
        cFEStateNet::onPopupEvent(popup, 0x10);
        func_001A8A40(new ("cFEStateNetSSXWorld", 0, 0) cFEStateNetSSXWorld(mpEngine));
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", __13cFEStateStatsP9cUIEngine);
#ifdef SKIP_ASM
cFEStateStats::cFEStateStats(cUIEngine* engine) : cFEStateNet(engine, 0)
{
    Unknown6EC = 1;
    mHashName = 0x42;
    Unknown6E0 = 0;
    Unknown6E4 = 0;
    Unknown6E8 = 0;
    for (int i = 3; i >= 0; i--) {
        Unknown6D0[i] = 0;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", __13cFEStateStats);
#ifdef SKIP_ASM
cFEStateStats::cFEStateStats() : cFEStateNet(0, 0)
{
    Unknown6E0 = 0;
    Unknown6E4 = 0;
    Unknown6E8 = 0;
    for (int i = 3; i >= 0; i--) {
        Unknown6D0[i] = 0;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onCreateScreen__13cFEStateStats);
#ifdef SKIP_ASM
void cFEStateStats::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("249Stats"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        func_001C3310();
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", updateSkip__13cFEStateStats);
#ifdef SKIP_ASM
void cFEStateStats::updateSkip()
{
    BuddyMan::func_unknownInstance()->func_00262768(1, 5, 0, 0, 0);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onUpdate__13cFEStateStats);
#ifdef SKIP_ASM
void cFEStateStats::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetCreate__13cFEStateStatsP8cUIThing);
#ifdef SKIP_ASM
void cFEStateStats::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("EventList") || widget->getHashName() == GetHashValue32("CourseList")) {
        widget->mAttr.mOrientation = 0;
        widget->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
    } else if (widget->getHashName() == GetHashValue32("EventLeftArrow")) {
        widget->setVisible(false);
    } else if (widget->getHashName() == GetHashValue32("rankhl")) {
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("EventRightArrow")) {
        widget->setVisible(false);
    } else if (widget->getHashName() == GetHashValue32("CourseLeftArrow")) {
        widget->setVisible(false);
    } else if (widget->getHashName() == GetHashValue32("CourseRightArrow")) {
        widget->setVisible(false);
    } else if (widget->getHashName() == GetHashValue32("sliderbox")) {
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("slider")) {
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("Txt_Overal")) {
        widget->setFocus(true);
    } else if (widget->getHashName() == GetHashValue32("Txt_Race")) {
        widget->setFocus(true);
    } else if (widget->getHashName() == GetHashValue32("Txt_FreeStyle")) {
        widget->setFocus(true);
    } else if (widget->getHashName() == GetHashValue32("Title")) {
        widget->setVisible(true);
    } else if (widget->getHashName() == GetHashValue32("HeadingsMenu")) {
        widget->mAttr.mOrientation = 0;
        widget->setFocus(true);
        Unknown6D0[0] = static_cast<cUIMenu*>(widget);
    } else if (widget->getHashName() == GetHashValue32("EventsMenu")) {
        Unknown6D0[1] = static_cast<cUIMenu*>(widget);
        Unknown6D0[1]->mDisableDirSound = 1;
    } else if (widget->getHashName() == GetHashValue32("CoursesMenu")) {
        Unknown6D0[2] = static_cast<cUIMenu*>(widget);
        Unknown6D0[2]->mDisableDirSound = 1;
    } else if (widget->getHashName() == GetHashValue32("ResultsMenu")) {
        static_cast<cUIMenu*>(widget)->setScrollableMenu(10);
        Unknown6D0[3] = static_cast<cUIMenu*>(widget);
        static_cast<cUIMenu*>(widget)->setInputMap(1);
        Unknown6D0[3]->setFocus(true);
    } else {
        char name[0x20];
        for (int i = 0; i < 10; i++) {
            sprintf(name, "resultsItem0%d", i);
            if (widget->getHashName() == GetHashValue32(name)) {
                widget->setVisible(true);
                break;
            }
            sprintf(name, "pointsItem0%d", i);
            if (widget->getHashName() == GetHashValue32(name)) {
                widget->setVisible(true);
                break;
            }
            sprintf(name, "personaItem0%d", i);
            if (widget->getHashName() == GetHashValue32(name)) {
                widget->setVisible(true);
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onGainTransition__13cFEStateStatsb);
#ifdef SKIP_ASM
bool cFEStateStats::onGainTransition(bool firstTime)
{
    updateSkip();
    if (firstTime) {
        func_001C3EE8(0);
    }
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C3310__13cFEStateStats);
#ifdef SKIP_ASM
extern char D_004A1390[2]; // an empty string

// Fills the ten visible rows of the results table (personaItem, resultsItem and pointsItem 0 to 9) from the
// lobby manager's list, scrolled to the item onWidgetMenu was given.
void cFEStateStats::func_001C3310()
{
    char name[0x20];
    char text[0x40];
    int value;
    int rank;
    if (mpScreen) {
        int count = LobbyMan::mLobbyMan->func_0025F338();
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("ResultsMenu")));
        if (menu) {
            if (menu->mScrollItemNum != count) {
                menu->setScrollableMenu(count);
                if (count == 0) {
                    menu->setScrollableMenu(1);
                }
            }
        }
        int first = Unknown6E8;
        if (count > 10) {
            if (count - first <= 9) {
                first = count - 10;
            }
        }
        for (int row = 0; row < 10; row++) {
            sprintf(name, "personaItem0%i", row);
            cUIText* persona = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            sprintf(name, "resultsItem0%i", row);
            cUIText* results = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            sprintf(name, "pointsItem0%i", row);
            cUIText* points = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            tUnknownListEntry* entry = LobbyMan::mLobbyMan->func_0025F388(first, &value, &rank);
            if (entry && count > 0) {
                if (points) {
                    if (Unknown6EC) {
                        func_001C4F58(text, value);
                    } else {
                        sprintf(text, "%d", value);
                    }
                    points->setAsciiString(text);
                }
                if (persona) {
                    persona->setAsciiString(entry->Name);
                }
                if (results) {
                    sprintf(text, "% 3d:", entry->Rank);
                    results->setAsciiString(text);
                }
            } else {
                results->setAsciiString(D_004A1390);
                points->setAsciiString(D_004A1390);
                persona->setAsciiString(D_004A1390);
            }
            first++;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001DE868__13cFEStateStatsP8cUIState);
#ifdef SKIP_ASM
void cFEStateStats::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(5);
    help->muiScreenName = GetHashValue32("kT_HELP249HighScore");
    help->setDescription(0, GetHashValue32("kT_HELP249HighScoreMessages"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), 3);
    help->setOption(1, GetHashValue32("kT_HELPCmnToggleHighlight"), 4);
    help->setOption(2, GetHashValue32("kT_BTNEAMessenger"), 2);
    help->setOption(3, GetHashValue32("kT_HELP249ScrollScore"), 8);
    help->setOption(4, GetHashValue32("kT_HELPCmnPrevious"), 1);
}
#endif

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465C48);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465C68);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465C78);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465C88);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465C98);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465CA8);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465CB8);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465CC8);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465CE0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465CF0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465D00);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465D10);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465D20);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465D30);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465D40);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465D50);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465D60);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465D70);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465D80);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465D90);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465DA0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465DB0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465DC0);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465DD8);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465DF8);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465E10);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465E20);

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetEvent__13cFEStateStatsP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateStats::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (!widget) {
        return;
    }
    cUIThing* thing;
    switch (event) {
    case cUIState::kONPREV:
        func_001A8A40(new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine));
        return;
    case cUIState::kONCHANGE:
        if (widget->getHashName() == GetHashValue32("EventList")) {
            func_001C49C8();
        } else if (widget->getHashName() == GetHashValue32("CourseList")) {
            func_001C4B78(reinterpret_cast<int>(static_cast<cUIListBox*>(widget)->getCurrentEntryData()));
            func_001C3310();
        }
        // fall through: the selection is handled like a focus gain
    case cUIState::kONGAINFOCUS:
        if (!mpScreen) {
            return;
        }
        {
            if (widget->getHashName() == GetHashValue32("Txt_Overal")) {
                func_001C3EE8(0);
            } else if (widget->getHashName() == GetHashValue32("Txt_FreeStyle")) {
                func_001C3EE8(2);
            } else if (widget->getHashName() == GetHashValue32("Txt_Race")) {
                func_001C3EE8(1);
            } else {
                if (widget->getHashName() == GetHashValue32("EventList")) {
                    widget->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
                    thing = mpScreen->getObjectByHashName(GetHashValue32("EventRightArrow"));
                    thing->setVisible(true);
                    thing = mpScreen->getObjectByHashName(GetHashValue32("EventLeftArrow"));
                    thing->setVisible(true);
                    thing = mpScreen->getObjectByHashName(GetHashValue32("event_hl"));
                    thing->setVisible(true);
                } else if (widget->getHashName() == GetHashValue32("CourseList")) {
                    widget->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
                    thing = mpScreen->getObjectByHashName(GetHashValue32("CourseRightArrow"));
                    thing->setVisible(true);
                    thing = mpScreen->getObjectByHashName(GetHashValue32("CourseLeftArrow"));
                    thing->setVisible(true);
                    thing = mpScreen->getObjectByHashName(GetHashValue32("course_hl"));
                    thing->setVisible(true);
                } else {
                    char name[0x20];
                    for (int i = 0; i < 10; i++) {
                        sprintf(name, "resultsItem0%d", i);
                        if (widget->getHashName() == GetHashValue32(name)) {
                            cUIThing* rank = mpScreen->getObjectByHashName(GetHashValue32("rankhl"));
                            t3Vector pos;
                            t3Vector size;
                            widget->getAbsPosition(pos);
                            widget->getSize(size);
                            pos.y = (pos.y - size.y) + 14.0f;
                            pos.x = pos.x + -40.0f;
                            rank->mPosition = pos;
                            rank->setVisible(true);
                            func_001C3D68(i + Unknown6E8, LobbyMan::mLobbyMan->func_0025F338());
                            break;
                        }
                    }
                    break;
                }
            }
        }
        break;
    case cUIState::kONLOSEFOCUS:
        if (widget->getHashName() == GetHashValue32("Txt_Overal")) {
            if (Unknown6E0 == 0) {
                widget->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            }
        } else if (widget->getHashName() == GetHashValue32("Txt_FreeStyle")) {
            if (Unknown6E0 == 2) {
                widget->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            }
        } else if (widget->getHashName() == GetHashValue32("Txt_Race")) {
            if (Unknown6E0 == 1) {
                widget->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            }
        } else if (widget->getHashName() == GetHashValue32("EventList")) {
            widget->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            thing = mpScreen->getObjectByHashName(GetHashValue32("EventRightArrow"));
            thing->setVisible(false);
            thing = mpScreen->getObjectByHashName(GetHashValue32("EventLeftArrow"));
            thing->setVisible(false);
            thing = mpScreen->getObjectByHashName(GetHashValue32("event_hl"));
            thing->setVisible(false);
        } else if (widget->getHashName() == GetHashValue32("CourseList")) {
            widget->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
            thing = mpScreen->getObjectByHashName(GetHashValue32("CourseRightArrow"));
            thing->setVisible(false);
            thing = mpScreen->getObjectByHashName(GetHashValue32("CourseLeftArrow"));
            thing->setVisible(false);
            thing = mpScreen->getObjectByHashName(GetHashValue32("course_hl"));
            thing->setVisible(false);
        }
        break;
    case cUIState::kONMISC:
        if (!mAttrState.mHasPopup) {
            func_001A9B58();
        }
        return;
    case cUIState::kONNEXT:
        return;
    default:
        goto other;
    }
    cFEStateNet::onWidgetEvent(widget, event);
    return;
other:
    cFEStateNet::onWidgetEvent(widget, event);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C3D68__13cFEStateStatsii);
#ifdef SKIP_ASM
// 84.58%: the float schedule differs. See docs/problematic_functions.md (fe/festatenetmainmenu func_001C3D68).
void cFEStateStats::func_001C3D68(int index, int count)
{
    if (mpScreen && index >= 0 && count >= index && count > 0) {
        cUIThing* box = mpScreen->getObjectByHashName(GetHashValue32("sliderbox"));
        cUIThing* slider = mpScreen->getObjectByHashName(GetHashValue32("slider"));
        if (slider && box) {
            t3Vector size;
            box->getSize(size);
            t3Vector boxPos = box->mPosition;
            if (count > 1) {
                count--;
            }
            float y = boxPos.y + index * ((size.y + -17.0f) / count) + 20.0f;
            t3Vector pos = slider->mPosition;
            pos.y = y;
            slider->mPosition = pos;
            slider->setVisible(true);
            box->setVisible(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C3EE8__13cFEStateStatsi);
#ifdef SKIP_ASM
// Switches the results screen to a mode (0 overall, 1 race, 2 freestyle): lights that tab's title and highlight and
// relabels the points column.
void cFEStateStats::func_001C3EE8(int mode)
{
    bool changed = Unknown6E0 != mode;
    Unknown6E0 = mode;
    cUIThing* thing;
    cUIText* text;
    if (mpScreen) {
        switch (mode) {
        case 2:
            Unknown6EC = 0;
            func_001C4538(true);
            thing = mpScreen->getObjectByHashName(GetHashValue32("Txt_FreeStyle"));
            if (thing) {
                thing->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("Txt_Overal"));
            if (thing) {
                thing->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("Txt_Race"));
            if (thing) {
                thing->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("Overal_hl"));
            if (thing) {
                thing->setVisible(false);
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("Race_hl"));
            if (thing) {
                thing->setVisible(false);
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("Freestyle_hl"));
            if (thing) {
                thing->setVisible(true);
            }
            text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Txt_TimePoints")));
            if (text) {
                text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNPoints"));
            }
            if (changed) {
                func_001C47A8();
            }
            break;
        case 0:
            Unknown6EC = 0;
            func_001C4538(false);
            thing = mpScreen->getObjectByHashName(GetHashValue32("Txt_Overal"));
            if (thing) {
                thing->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("Txt_FreeStyle"));
            if (thing) {
                thing->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("Txt_Race"));
            if (thing) {
                thing->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("Overal_hl"));
            if (thing) {
                thing->setVisible(true);
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("Race_hl"));
            if (thing) {
                thing->setVisible(false);
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("Freestyle_hl"));
            if (thing) {
                thing->setVisible(false);
            }
            text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Txt_TimePoints")));
            if (text) {
                text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNPoints"));
            }
            func_001C4B78(0);
            break;
        case 1:
            Unknown6EC = 1;
            func_001C4538(true);
            thing = mpScreen->getObjectByHashName(GetHashValue32("Txt_Race"));
            if (thing) {
                thing->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("Txt_Overal"));
            if (thing) {
                thing->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("Txt_FreeStyle"));
            if (thing) {
                thing->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("Overal_hl"));
            if (thing) {
                thing->setVisible(false);
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("Race_hl"));
            if (thing) {
                thing->setVisible(true);
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("Freestyle_hl"));
            if (thing) {
                thing->setVisible(false);
            }
            text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Txt_TimePoints")));
            if (text) {
                text->setUnicodeStringByID(GetHashValue32("kT_OVRCMNTime"));
            }
            if (changed) {
                func_001C47A8();
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C4538__13cFEStateStatsb);
#ifdef SKIP_ASM
void cFEStateStats::func_001C4538(bool visible)
{
    if (mpScreen) {
        if (cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("Txt_event"))) {
            thing->setVisible(visible);
        }
        if (cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("EventsMenu"))) {
            thing->setVisible(visible);
        }
        if (cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("EventList"))) {
            thing->setVisible(visible);
        }
        if (cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("txt_Course"))) {
            thing->setVisible(visible);
        }
        if (cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("CoursesMenu"))) {
            thing->setVisible(visible);
        }
        if (cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("CourseList"))) {
            thing->setVisible(visible);
        }
        if (cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("coursebox"))) {
            thing->setVisible(visible);
        }
        if (cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("eventbox"))) {
            thing->setVisible(visible);
        }
        if (!visible) {
            if (cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("event_hl"))) {
                thing->setVisible(false);
            }
            if (cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("course_hl"))) {
                thing->setVisible(false);
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C47A8__13cFEStateStats);
#ifdef SKIP_ASM
void cFEStateStats::func_001C47A8()
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("EventList")));
    if (list) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        switch (Unknown6E0) {
        case 0:
            list->deleteAllEntries();
            list->setStatic(true);
            break;
        case 1:
            list->deleteAllEntries();
            list->setStatic(false);
            for (int i = 0; i < 2; i++) {
                int mode = D_0046DB98[i];
                if (mode == 4) {
                    list->addEntryByStringID(GetHashValue32("kT_CMNBackCountry"), reinterpret_cast<void*>(4));
                } else {
                    list->addEntryByAsciiString(race->getModeName(mode), reinterpret_cast<void*>(mode));
                }
            }
            func_001C49C8();
            break;
        case 2:
            list->deleteAllEntries();
            list->setStatic(false);
            for (int i = 0; i < 4; i++) {
                int mode = D_0046DB88[i];
                if (mode == 4) {
                    list->addEntryByStringID(GetHashValue32("kT_CMNBackCountry"), reinterpret_cast<void*>(4));
                } else {
                    list->addEntryByAsciiString(race->getModeName(mode), reinterpret_cast<void*>(mode));
                }
            }
            func_001C49C8();
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C49C8__13cFEStateStats);
#ifdef SKIP_ASM
void cFEStateStats::func_001C49C8()
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("EventList")));
    if (list) {
        void* event = list->getCurrentEntryData();
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("CourseList")));
        if (list) {
            bool found = false;
            tUnknownStatsCourse first;
            list->deleteAllEntries();
            for (int i = 0; i < 0x1D; i++) {
                tUnknownStatsCourse course = D_0046D9B8[i];
                if (reinterpret_cast<void*>(course.Event) == event && course.Mode == Unknown6E0) {
                    list->addEntryByAsciiString(race->getLocationName(course.Location), reinterpret_cast<void*>(course.Id));
                    if (!found) {
                        found = true;
                        first = course;
                    }
                }
            }
            if (first.Id >= 0) {
                if (first.Id < 0x1D) {
                    func_001C4B78(first.Id);
                    list->setCurrentEntryByIndex(0);
                    static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("ResultsMenu")))->setSelectedByIndex(0);
                }
            }
            func_001C3310();
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C4B78__13cFEStateStatsi);
#ifdef SKIP_ASM
void cFEStateStats::func_001C4B78(int unknown)
{
    Unknown6E8 = 0;
    LobbyMan::mLobbyMan->func_0025E348(unknown);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetMenu__13cFEStateStatsP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateStats::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    if (event == cUIMenu::kSCROLLUPDATE) {
        Unknown6E8 = item;
        func_001C3310();
    } else if (event == cUIMenu::kONNEXT) {
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onInputAlways__13cFEStateStatsP8cUIInput);
#ifdef SKIP_ASM
void cFEStateStats::onInputAlways(cUIInput* input)
{
    cUIState::onInputAlways(input);
    if ((input->isUp() || input->isDown() || input->isRight() || input->isLeft()) && Unknown6E4 < 3) {
        if (input->isUp()) {
            func_001C4E40();
        } else if (input->isDown()) {
            func_001C4D28();
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001A8E40__13cFEStateStatsiPv);
#ifdef SKIP_ASM
int cFEStateStats::func_001A8E40(int event, void* data)
{
    if (event == 0xE1) {
        func_001C3310();
        Unknown6D0[3]->setSelectedByIndex(0);
        return 0;
    }
    return cFEStateNet::func_001A8E40(event, data);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C4D28__13cFEStateStats);
#ifdef SKIP_ASM
void cFEStateStats::func_001C4D28()
{
    cUISoundInterface* sound = &D_004A5A58;
    cUISoundInterface* engineSound = getEngine()->mpSound;
    if (engineSound) {
        sound = engineSound;
    }
    if (sound) {
        sound->playSound(1);
    }
    if (Unknown6E4 != 3) {
        Unknown6D0[Unknown6E4]->setFocus(false);
    }
    Unknown6E4 = Unknown6E4 + 1;
    if (Unknown6E4 > 3) {
        Unknown6E4 = 0;
    }
    if (Unknown6E4 == 3) {
        Unknown6D0[3]->setFocus(true);
        func_001C4D28();
    } else {
        cUIMenu* menu = Unknown6D0[Unknown6E4];
        if (menu->isVisible()) {
            menu->setFocus(true);
        } else {
            func_001C4D28();
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C4E40__13cFEStateStats);
#ifdef SKIP_ASM
void cFEStateStats::func_001C4E40()
{
    cUISoundInterface* sound = &D_004A5A58;
    cUISoundInterface* engineSound = getEngine()->mpSound;
    if (engineSound) {
        sound = engineSound;
    }
    if (sound) {
        sound->playSound(1);
    }
    if (Unknown6E4 != 3) {
        Unknown6D0[Unknown6E4]->setFocus(false);
    }
    Unknown6E4 = Unknown6E4 - 1;
    if (Unknown6E4 > 3) {
        Unknown6E4 = 3;
    }
    if (Unknown6E4 == 3) {
        Unknown6D0[3]->setFocus(true);
        func_001C4E40();
    } else {
        cUIMenu* menu = Unknown6D0[Unknown6E4];
        if (menu->isVisible()) {
            menu->setFocus(true);
        } else {
            func_001C4E40();
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001C4F58__13cFEStateStatsPci);
#ifdef SKIP_ASM
// (matches with the explicit float casts)
void cFEStateStats::func_001C4F58(char* buffer, int frames)
{
    float time = static_cast<float>(frames) * (1.0f / 60.0f);
    int total = static_cast<int>(time);
    int fraction = static_cast<int>((time - static_cast<float>(total)) * 1000.0f);
    int seconds = total;
    int minutes = seconds / 60;
    int hours = minutes / 60;
    seconds -= minutes * 60;
    minutes -= hours * 60;
    if (hours > 0) {
        sprintf(buffer, "%02d:%02d:%02d.%02d", hours, minutes, seconds, fraction);
    } else {
        sprintf(buffer, "%02d:%02d.%02d", minutes, seconds, fraction);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", __15cFEStateNetNewsP9cUIEngine);
#ifdef SKIP_ASM
cFEStateNetNews::cFEStateNetNews(cUIEngine* engine) : cFEStateNet(engine, 0)
{
    mHashName = 0x43;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", __15cFEStateNetNews);
#ifdef SKIP_ASM
cFEStateNetNews::cFEStateNetNews() : cFEStateNet(0, 0) {}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onCreateScreen__15cFEStateNetNews);
#ifdef SKIP_ASM
void cFEStateNetNews::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("252News"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        LobbyMan::mLobbyMan->func_0025E0C8(1);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", updateSkip__15cFEStateNetNews);
#ifdef SKIP_ASM
void cFEStateNetNews::updateSkip()
{
    BuddyMan::func_unknownInstance()->func_00262768(1, 4, 0, 0, 0);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onUpdate__15cFEStateNetNews);
#ifdef SKIP_ASM
void cFEStateNetNews::onUpdate()
{
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onGainTransition__15cFEStateNetNewsb);
#ifdef SKIP_ASM
bool cFEStateNetNews::onGainTransition(bool firstTime)
{
    if (firstTime) {
        cUIScrollBar* slider = static_cast<cUIScrollBar*>(mpScreen->getObjectByHashName(GetHashValue32("NewsSlider")));
        cUIThing* up = mpScreen->getObjectByHashName(GetHashValue32("ChatUpArrow"));
        cUIThing* down = mpScreen->getObjectByHashName(GetHashValue32("ChatDownArrow"));
        cUIThing* outline = mpScreen->getObjectByHashName(GetHashValue32("slideroutline2"));
        slider->mpUpArrow = up;
        slider->mpDownArrow = down;
        slider->setUpHighlight("top arrow");
        slider->setDownHighlight("bot arrow");
        slider->mpHideOnEmpty = outline;
        cUITextScroll* news = static_cast<cUITextScroll*>(mpScreen->getObjectByHashName(GetHashValue32("TextScroll_News")));
        news->mpScrollBar = slider;
        news->setFocus(true);
        if (slider) {
            slider->setVisible(true);
        }
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetCreate__15cFEStateNetNewsP8cUIThing);
#ifdef SKIP_ASM
void cFEStateNetNews::onWidgetCreate(cUIThing* widget)
{
    unsigned int hash = widget->mHashName;
    if (hash == GetHashValue32("NewsMenu")) {
        widget->setFocus(true);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetEvent__15cFEStateNetNewsP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateNetNews::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (!widget) {
        return;
    }
    switch (event) {
    case cUIState::kONNEXT:
        break;
    case cUIState::kONMISC:
        if (!mAttrState.mHasPopup) {
            func_001A9B58();
        }
        break;
    case cUIState::kONPREV:
        func_001A8A40(new ("cFEStateNetSSXWorld", 0, 0) cFEStateNetSSXWorld(mpEngine));
        break;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetMenu__15cFEStateNetNewsP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateNetNews::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    return event == cUIMenu::kSCROLLUPDATE ? 0 : 0x101;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001A8E40__15cFEStateNetNewsiPv);
#ifdef SKIP_ASM
int cFEStateNetNews::func_001A8E40(int event, void* data)
{
    switch (event) {
    case 0xE2: {
        cUITextScroll* scroll =
            static_cast<cUITextScroll*>(mpScreen->getObjectByHashName(GetHashValue32("TextScroll_News")));
        if (scroll) {
            // Each blank line becomes two carriage returns and each other line break a space.
            cBXString text(static_cast<online::NewsEvent*>(data)->Text);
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
            scroll->addAsciiString(text);
        }
        break;
    }
    default:
        return cFEStateNet::func_001A8E40(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", func_001DE868__15cFEStateNetNewsP8cUIState);
#ifdef SKIP_ASM
void cFEStateNetNews::func_001DE868(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(3);
    help->muiScreenName = GetHashValue32("kT_HELP252ServerNews");
    help->setDescription(0, GetHashValue32("kT_HELP252ServerNewsMessage"));
    help->setOption(0, GetHashValue32("kT_HELP252ScrollNews"), 3);
    help->setOption(1, GetHashValue32("kT_HELPCmnPrevious"), 1);
    help->setOption(2, GetHashValue32("kT_BTNEAMessenger"), 2);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", __10cPopupInfo);
#ifdef SKIP_ASM
cPopupInfo::cPopupInfo()
{
    clear();
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", clear__10cPopupInfo);
#ifdef SKIP_ASM
void cPopupInfo::clear()
{
    memset(&mtMessage, 0, sizeof(tPopupElement));
    memset(&mtTitle, 0, sizeof(tPopupElement));
    memset(&mtEntryBoxTitle, 0, sizeof(tPopupElement));
    memset(&mtEntryBoxInitial, 0, sizeof(tPopupElement));
    for (int i = 0; i < 5; i++) {
        memset(&mtOptionNames[i], 0, sizeof(tPopupElement));
        memset(&mtConfirmation[i], 0, sizeof(tConfirmElement));
    }
    memset(&mtPostPending, 0, sizeof(tPopupElement));
    mbPassUpdate = false;
    mbReceivePrev = true;
    mbCenterText = true;
    miMiscData = 0;
    mbCenterOptions = false;
    mfMinSize = 0.0f;
    meType = 0;
    miLayerOffset = 0;
    mvOffset = t3Vector::Zero;
    miDefaultOption = -1;
    meBackgroundType = ePopupBackground_Online;
    mbDeferEventsFlag = false;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", _$_10cPopupInfo);
#ifdef SKIP_ASM
cPopupInfo::~cPopupInfo()
{
}
#endif

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465E58);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465E68);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465E78);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465E88);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465E98);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465EA8);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465EB8);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465EC8);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465ED8);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465EE8);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465F00);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465F18);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465F28);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465F38);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465F48);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465F58);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465F70);

INCLUDE_RODATA("fe/festatenetmainmenu", D_00465F90);
