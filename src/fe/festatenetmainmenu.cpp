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
    case cUIState::kONNEXT: {
        switch (widget->mMiscData) {
        case 1: {
            gNetChallengePending.mPending = 1;
            cFEStateNetQuickPlayPopup* popup =
                new ("cFEStateNetQuickPlayPopup", 0, 0) cFEStateNetQuickPlayPopup(mpEngine, this);
            popup->miMiscData = 0x82E;
            mpScreen->getEngine()->getStateStack()->pushPopup(popup);
            return;
        }
        case 2:
            gotoState(new ("cFEStateLobbyMenu", 0, 0) cFEStateLobbyMenu(mpEngine));
            return;
        case 3:
            gotoState(new ("cFEStateStats", 0, 0) cFEStateStats(mpEngine));
            return;
        case 0: {
            cUIState* next = mpEngine->mpCustomInterface->getNextState(this, 0);
            if (!next) {
                return;
            }
            gotoState(next);
            return;
        }
        case 4:
            gotoState(new ("cFEStateNetSSXWorld", 0, 0) cFEStateNetSSXWorld(mpEngine));
            return;
        case 5: {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(ePopupType_2Option);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP230WarningLeaving"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
            popup->info.setPopupOptionNames(1, GetHashValue32("kT_BTNCancel"));
            popup->info.miMiscData = 0x82D;
            showPopup(popup);
            return;
        }
        default:
            return;
        }
    }
    case cUIState::kONPREV: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_2Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUPCMNDisconnectServer"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
        popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
        popup->info.miMiscData = 0x846;
        showPopup(popup);
        return;
    }
    case cUIState::kONMISC:
        if (!mAttrState.mHasPopup) {
            openMessenger();
        }
        return;
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        return;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onQuitOnlinePopupEvent__22cFEStateOnlineMainMenuP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateOnlineMainMenu::onQuitOnlinePopupEvent(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cFEStateNet::onPopupEvent(popup, 0xF);
        Unknown6B0 = 1;
        if (gotoState(new ("cFEStateMainMenu", 0, 0) cFEStateMainMenu(mpEngine))) {
            BuddyMan::func_unknownInstance()->disconnect();
            LobbyMan::mLobbyMan->disconnect();
            getConnMan()->disconnect(0);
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

INCLUDE_ASM("fe/festatenetmainmenu", onLogoutPopupEvent__22cFEStateOnlineMainMenuP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateOnlineMainMenu::onLogoutPopupEvent(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cFEStateNet::onPopupEvent(popup, 0xF);
        BuddyMan::mBuddyMan->disconnect();
        BuddyMan::mBuddyMan->purgeMessages();
        BuddyMan::mBuddyMan->resetServer();
        LobbyMan::mLobbyMan->disconnect();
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
        onQuitOnlinePopupEvent(popup, event);
        break;
    case 0x846:
        onLogoutPopupEvent(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onNetEvent__22cFEStateOnlineMainMenuiPv);
#ifdef SKIP_ASM
int cFEStateOnlineMainMenu::onNetEvent(int event, void* data)
{
    if (event == 0xEF) {
    } else if (event == 0xF3) {
        gotoState(new ("cFEStateOnlineCharacterSelect", 0x100, 0) cFEStateOnlineCharacterSelect(mpEngine));
    } else {
        return cFEStateNet::onNetEvent(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", __23cFEStateOnlineAgreementP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cFEStateOnlineAgreement::cFEStateOnlineAgreement(cUIEngine* engine, cUIState* parent) : cFEStateNet(engine, parent)
{
    mHashName = 0x43;
    mpStringIDs = 0;
    mNumShown = 0;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", __23cFEStateOnlineAgreementP9cUIEngine);
#ifdef SKIP_ASM
cFEStateOnlineAgreement::cFEStateOnlineAgreement(cUIEngine* engine) : cFEStateNet(engine, 0)
{
    mHashName = 0x43;
    mpStringIDs = 0;
    mNumShown = 0;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", __23cFEStateOnlineAgreement);
#ifdef SKIP_ASM
cFEStateOnlineAgreement::cFEStateOnlineAgreement() : cFEStateNet(0, 0)
{
    mpStringIDs = 0;
    mNumShown = 0;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onCreateScreen__23cFEStateOnlineAgreement);
#ifdef SKIP_ASM
void cFEStateOnlineAgreement::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("259Online_Agreement"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        fillAgreementText();
    }
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("AgreementMenu")));
    if (menu) {
        menu->mDisableDirSound = 1;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", fillAgreementText__23cFEStateOnlineAgreement);
#ifdef SKIP_ASM
// Fills mpStringIDs with the string IDs of the agreement, kT_TOS000 to kT_TOS165 with the lettered parts of some
// clauses between them.
void cFEStateOnlineAgreement::fillAgreementText()
{
    mNumStrings = 0xB2;
    if (mpStringIDs) {
        delete[] mpStringIDs;
        mpStringIDs = 0;
    }
    if (mNumStrings) {
        char name[0x20];
        int n = 0;
        mpStringIDs = new ("cFEStateOnlineAgreement", 0x100, 0) unsigned int[mNumStrings];
            for (int i = 0x0; i < 0x74; i++) {
                sprintf(name, "kT_TOS%03d", i);
                mpStringIDs[n++] = GetHashValue32(name);
            }
            mpStringIDs[n++] = GetHashValue32("kT_TOS115a");
            for (int i = 0x74; i < 0x76; i++) {
                sprintf(name, "kT_TOS%03d", i);
                mpStringIDs[n++] = GetHashValue32(name);
            }
            mpStringIDs[n++] = GetHashValue32("kT_TOS117a");
            mpStringIDs[n++] = GetHashValue32("kT_TOS117b");
            mpStringIDs[n++] = GetHashValue32("kT_TOS117c");
            mpStringIDs[n++] = GetHashValue32("kT_TOS117d");
            mpStringIDs[n++] = GetHashValue32("kT_TOS117e");
            for (int i = 0x7A; i < 0x7D; i++) {
                sprintf(name, "kT_TOS%03d", i);
                mpStringIDs[n++] = GetHashValue32(name);
            }
            mpStringIDs[n++] = GetHashValue32("kT_TOS124a");
            mpStringIDs[n++] = GetHashValue32("kT_TOS125");
            mpStringIDs[n++] = GetHashValue32("kT_TOS125a");
            mpStringIDs[n++] = GetHashValue32("kT_TOS125b");
            for (int i = 0x7E; i < 0x81; i++) {
                sprintf(name, "kT_TOS%03d", i);
                mpStringIDs[n++] = GetHashValue32(name);
            }
            mpStringIDs[n++] = GetHashValue32("kT_TOS128a");
            mpStringIDs[n++] = GetHashValue32("kT_TOS128b");
            mpStringIDs[n++] = GetHashValue32("kT_TOS128c");
            mpStringIDs[n++] = GetHashValue32("kT_TOS128d");
            mpStringIDs[n++] = GetHashValue32("kT_TOS128e");
            mpStringIDs[n++] = GetHashValue32("kT_TOS129");
            mpStringIDs[n++] = GetHashValue32("kT_TOS130");
            mpStringIDs[n++] = GetHashValue32("kT_TOS130a");
            mpStringIDs[n++] = GetHashValue32("kT_TOS130b");
            mpStringIDs[n++] = GetHashValue32("kT_TOS130c");
            mpStringIDs[n++] = GetHashValue32("kT_TOS130d");
            for (int i = 0x83; i < 0x9A; i++) {
                sprintf(name, "kT_TOS%03d", i);
                mpStringIDs[n++] = GetHashValue32(name);
            }
            mpStringIDs[n++] = GetHashValue32("kT_TOS153a");
            mpStringIDs[n++] = GetHashValue32("kT_TOS153b");
            for (int i = 0x9E; i < 0xA6; i++) {
                sprintf(name, "kT_TOS%03d", i);
                mpStringIDs[n++] = GetHashValue32(name);
            }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", _$_23cFEStateOnlineAgreement);
#ifdef SKIP_ASM
cFEStateOnlineAgreement::~cFEStateOnlineAgreement()
{
    if (mpStringIDs) {
        delete[] mpStringIDs;
        mpStringIDs = 0;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onUpdate__23cFEStateOnlineAgreement);
#ifdef SKIP_ASM
void cFEStateOnlineAgreement::onUpdate()
{
    if (mNumShown < mNumStrings && mpStringIDs) {
        cUITextScroll* scroll =
            static_cast<cUITextScroll*>(mpScreen->getObjectByHashName(GetHashValue32("AgTextScroll")));
        if (scroll) {
            scroll->addUnicodeStringByID(mpStringIDs[mNumShown++]);
        }
    }
    cFEStateNet::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetMenu__23cFEStateOnlineAgreementP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateOnlineAgreement::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    return event != cUIMenu::kONMISC ? cUIThing::kDEFAULTFRAMEJUMP | cUIThing::kDEFAULTSOUND : cUIThing::kDEFAULTFRAMEJUMP;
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
                gotoState(next);
                return;
            }
        }
        cFEStateNet::onWidgetEvent(widget, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onNetEvent__23cFEStateOnlineAgreementiPv);
#ifdef SKIP_ASM
int cFEStateOnlineAgreement::onNetEvent(int event, void* data)
{
    return cFEStateNet::onNetEvent(event, data);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", setupHelp__23cFEStateOnlineAgreementP8cUIState);
#ifdef SKIP_ASM
void cFEStateOnlineAgreement::setupHelp(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(2);
    help->muiScreenName = GetHashValue32("kT_HELP259MembershipAgreement");
    help->setDescription(0, GetHashValue32("kT_HELP259MembershipAgreementMessage"));
    help->setOption(0, GetHashValue32("kT_HELP259ScrollAgreement"), cFEStateNetHelpPopup::eHelpObjectType_Analog);
    help->setOption(1, GetHashValue32("kT_HELPCmnPrevious"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", __25cFEStateNetQuickPlayPopupP9cUIEngineP8cUIState);
#ifdef SKIP_ASM
cFEStateNetQuickPlayPopup::cFEStateNetQuickPlayPopup(cUIEngine* engine, cUIState* parent) : cFEStateNet(engine, parent)
{
    mHashName = 0x48;
    mCountingDown = 0;
    mpPairs[0] = 0;
    mpPairs[1] = 0;
    mpPairs[2] = 0;
    mpPairs[3] = 0;
    mpPairs[4] = 0;
    mpOptionWidgets[0] = 0;
    mpOptionWidgets[1] = 0;
    mpOptionWidgets[2] = 0;
    mpOptionWidgets[3] = 0;
    mpOptionWidgets[4] = 0;
    mpOptionWidgets[5] = 0;
    mpOptionWidgets[6] = 0;
    mpOptionWidgets[7] = 0;
    mpOptionWidgets[8] = 0;
    mpOptionWidgets[9] = 0;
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
    if (mCountingDown) {
        int count = mCountdown--;
        if (count == 0) {
            mCountdown = 30;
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
        mpButtonText = static_cast<cUIText*>(widget);
        mpButtonText->setUseStaticColour(true);
    } else if (hash == GetHashValue32("LBRanked")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        fillOnOffList(list, 1);
        list->setUseStaticColour(true);
        mpOptionWidgets[5] = widget;
    } else if (hash == GetHashValue32("LBRace")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        fillOnOffList(list, 1);
        list->setUseStaticColour(true);
        mpOptionWidgets[6] = widget;
    } else if (hash == GetHashValue32("LBBigAir")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        fillOnOffList(list, 1);
        list->setUseStaticColour(true);
        mpOptionWidgets[7] = widget;
    } else if (hash == GetHashValue32("LBSuperpipe")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        fillOnOffList(list, 1);
        list->setUseStaticColour(true);
        mpOptionWidgets[8] = widget;
    } else if (hash == GetHashValue32("LBSlopeStyle")) {
        cUIListBox* list = static_cast<cUIListBox*>(widget);
        fillOnOffList(list, 1);
        list->setUseStaticColour(true);
        mpOptionWidgets[9] = widget;
    } else if (hash == GetHashValue32("StaticRanked")) {
        static_cast<cUIText*>(widget)->setUseStaticColour(true);
        mpOptionWidgets[0] = widget;
    } else if (hash == GetHashValue32("StaticRace")) {
        static_cast<cUIText*>(widget)->setUseStaticColour(true);
        mpOptionWidgets[1] = widget;
    } else if (hash == GetHashValue32("StaticBigAir")) {
        static_cast<cUIText*>(widget)->setUseStaticColour(true);
        mpOptionWidgets[2] = widget;
    } else if (hash == GetHashValue32("StaticSuperpipe")) {
        static_cast<cUIText*>(widget)->setUseStaticColour(true);
        mpOptionWidgets[3] = widget;
    } else if (hash == GetHashValue32("StaticSlopeStyle")) {
        static_cast<cUIText*>(widget)->setUseStaticColour(true);
        mpOptionWidgets[4] = widget;
    } else if (hash == GetHashValue32("RankedPair")) {
        mpPairs[0] = widget;
    } else if (hash == GetHashValue32("RacePair")) {
        mpPairs[1] = widget;
    } else if (hash == GetHashValue32("BigAirPair")) {
        mpPairs[2] = widget;
    } else if (hash == GetHashValue32("SuperpipePair")) {
        mpPairs[3] = widget;
    } else if (hash == GetHashValue32("SlopestylePair")) {
        mpPairs[4] = widget;
    } else if (hash == GetHashValue32("TextSearching")) {
        Unknown6E4 = widget;
        widget->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", showOptions__25cFEStateNetQuickPlayPopupb);
#ifdef SKIP_ASM
void cFEStateNetQuickPlayPopup::showOptions(bool visible)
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

INCLUDE_ASM("fe/festatenetmainmenu", setupHelp__25cFEStateNetQuickPlayPopupP8cUIState);
#ifdef SKIP_ASM
void cFEStateNetQuickPlayPopup::setupHelp(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(4);
    help->muiScreenName = GetHashValue32("kT_HELP233QuickMatchup");
    help->setDescription(0, GetHashValue32("kT_HELP233QuickMatchupMessage"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
    help->setOption(1, GetHashValue32("kT_HELPCmnToggleHighlight"), cFEStateNetHelpPopup::eHelpObjectType_HArrows);
    help->setOption(2, GetHashValue32("kT_HELPCmnSelectHighlight"), cFEStateNetHelpPopup::eHelpObjectType_X);
    help->setOption(3, GetHashValue32("kT_HELPCmnPrevious"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetEvent__25cFEStateNetQuickPlayPopupP8cUIThingUi);
#ifdef SKIP_ASM
void cFEStateNetQuickPlayPopup::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    switch (event) {
    case cUIState::kONOPTION:
        if (mCountingDown == 0) {
            cFEStateNet::onWidgetEvent(widget, cUIState::kONOPTION);
        }
        return;
    case cUIState::kONNEXT: {
        if (mpButtonText != widget) {
            return;
        }
        if (mCountingDown != 0) {
            static_cast<cUIText*>(Unknown6E4)->setUnicodeStringByID(GetHashValue32("kT_233AbortingQuickmatch"));
            mpButtonText->setStatic(true);
            showOptions(!mCountingDown);
            LobbyMan::mLobbyMan->leaveRoom();
            return;
        }
        Unknown6F0 = 0;
        mCountingDown = 1;
        showOptions(false);
        cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
        cBENetworkInterface::networkOpt.bIsRankedGame =
            static_cast<cUIListBox*>(mpOptionWidgets[5])->getCurrentEntryData() != 0;
        network->submit();
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(SSXApp->BE->getInterface(kInt_Newrace));
        race->setNumberAI(0);
        mpPicked[0] = static_cast<cUIListBox*>(mpOptionWidgets[5])->getCurrentEntryData();
        mpPicked[1] = static_cast<cUIListBox*>(mpOptionWidgets[6])->getCurrentEntryData();
        mpPicked[2] = static_cast<cUIListBox*>(mpOptionWidgets[7])->getCurrentEntryData();
        mpPicked[3] = static_cast<cUIListBox*>(mpOptionWidgets[8])->getCurrentEntryData();
        mpPicked[4] = static_cast<cUIListBox*>(mpOptionWidgets[9])->getCurrentEntryData();
        LobbyMan::mLobbyMan->requestQuickMatch(mpPicked, mCurrentCtrl);
        Unknown6E4->setVisible(true);
        mpButtonText->setUnicodeStringByID(GetHashValue32("kT_BTNCancel"));
        mCountdown = 0x1E;
        lockOptions(true);
        return;
    }
    case cUIState::kONPREV:
        showOptions(!mCountingDown);
        if (mCountingDown != 0) {
            static_cast<cUIText*>(Unknown6E4)->setUnicodeStringByID(GetHashValue32("kT_233AbortingQuickmatch"));
            mpButtonText->setStatic(true);
            LobbyMan::mLobbyMan->leaveRoom();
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
    return cUIThing::kDEFAULTFRAMEJUMP | cUIThing::kDEFAULTSOUND;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetMenu__25cFEStateNetQuickPlayPopupP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateNetQuickPlayPopup::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    return event != cUIMenu::kONMISC ? cUIThing::kDEFAULTFRAMEJUMP | cUIThing::kDEFAULTSOUND : cUIThing::kDEFAULTFRAMEJUMP;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", lockOptions__25cFEStateNetQuickPlayPopupb);
#ifdef SKIP_ASM
// Sets the static flag of the five static texts, the five list boxes and the five pairs.
void cFEStateNetQuickPlayPopup::lockOptions(bool unknown)
{
    mpOptionWidgets[0]->setStatic(unknown);
    mpOptionWidgets[1]->setStatic(unknown);
    mpOptionWidgets[2]->setStatic(unknown);
    mpOptionWidgets[3]->setStatic(unknown);
    mpOptionWidgets[4]->setStatic(unknown);
    mpOptionWidgets[5]->setStatic(unknown);
    mpOptionWidgets[6]->setStatic(unknown);
    mpOptionWidgets[7]->setStatic(unknown);
    mpOptionWidgets[8]->setStatic(unknown);
    mpOptionWidgets[9]->setStatic(unknown);
    mpPairs[0]->setStatic(unknown);
    mpPairs[1]->setStatic(unknown);
    mpPairs[2]->setStatic(unknown);
    mpPairs[3]->setStatic(unknown);
    mpPairs[4]->setStatic(unknown);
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

INCLUDE_ASM("fe/festatenetmainmenu", onNetEvent__25cFEStateNetQuickPlayPopupiPv);
#ifdef SKIP_ASM
int cFEStateNetQuickPlayPopup::onNetEvent(int event, void* data)
{
    switch (event) {
    case 0xE6:
        Unknown6F0 = 1;
        break;
    case 0x10C:
    case 0x112:
        mpEngine->getStateStack()->popToState();
        showChallengeErrorPopup(event);
        break;
    case 0xE7:
        if (Unknown6F0 != 0) {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(ePopupType_1Option);
            unsigned int ok = GetHashValue32("kT_BTNOK");
            popup->info.setPopupOptionNames(0, ok);
            unsigned int message = GetHashValue32("kT_POPUP233QuickMatchTimeout");
            popup->info.mtMessage.Data = message;
            popup->info.mtMessage.eType = ePopupStringType_ID;
            popup->info.miMiscData = 0x82F;
            popup->info.setLayerOffset(6);
            showPopup(popup);
        } else {
            mCountingDown = 0;
            mpParentState->onPopupEvent(this, 0x14);
        }
        break;
    case 0xF3:
        gotoState(new ("cFEStateOnlineCharacterSelect", 0x100, 0) cFEStateOnlineCharacterSelect(mpEngine));
        break;
    default:
        return cFEStateNet::onNetEvent(event, data);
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
        onOptionsPopupEvent(popup, event);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onOptionsPopupEvent__25cFEStateNetQuickPlayPopupP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetQuickPlayPopup::onOptionsPopupEvent(cUIState* popup, unsigned int event)
{
    if (event == 0xF || event == 0x14) {
        mCountingDown = false;
        Unknown6E4->setVisible(false);
        showOptions(!mCountingDown);
        mpButtonText->setUnicodeStringByID(GetHashValue32("kT_BTNOK"));
        lockOptions(0);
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
    if (!LobbyMan::mLobbyMan->state) {
        showConnectionLost();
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

INCLUDE_ASM("fe/festatenetmainmenu", setupHelp__19cFEStateNetSSXWorldP8cUIState);
#ifdef SKIP_ASM
void cFEStateNetSSXWorld::setupHelp(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(4);
    help->muiScreenName = GetHashValue32("kT_HELP234SSXWorld");
    help->setDescription(0, GetHashValue32("kT_HELP234SSXWorldMessage"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
    help->setOption(1, GetHashValue32("kT_HELPCmnSelectHighlight"), cFEStateNetHelpPopup::eHelpObjectType_X);
    help->setOption(2, GetHashValue32("kT_BTNEAMessenger"), cFEStateNetHelpPopup::eHelpObjectType_Circle);
    help->setOption(3, GetHashValue32("kT_HELPCmnPrevious"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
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
    case cUIState::kONNEXT:
        switch (widget->mMiscData) {
        case 0:
            gotoState(new ("cFEStateNetNews", 0, 0) cFEStateNetNews(mpEngine));
            return;
        case 1:
            gotoState(new ("cFEStateNetQuickMessages", 0, 0) cFEStateNetQuickMessages(mpEngine));
            return;
        case 2: {
            cFEStateOnlineAgreement* agreement =
                new ("cFEStateOnlineAgreement", 0x100, 0) cFEStateOnlineAgreement(mpEngine);
            agreement->miMiscData = 0x13;
            gotoState(agreement);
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
    case cUIState::kONPREV:
        gotoState(new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine));
        return;
    case cUIState::kONGAINFOCUS:
        widget->setColour(tARGB(1.0f, 1.0f, 1.0f, 1.0f));
        return;
    case cUIState::kONLOSEFOCUS:
        widget->setColour(tARGB(1.0f, 0.0f, 0.0f, 0.0f));
        return;
    case cUIState::kONMISC:
        if (!mAttrState.mHasPopup) {
            openMessenger();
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

INCLUDE_ASM("fe/festatenetmainmenu", setupHelp__24cFEStateNetQuickMessagesP8cUIState);
#ifdef SKIP_ASM
void cFEStateNetQuickMessages::setupHelp(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(4);
    help->muiScreenName = GetHashValue32("kT_HELP206QuickMessages");
    help->setDescription(0, GetHashValue32("kT_HELP206QuickMessagesMessage"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
    help->setOption(1, GetHashValue32("kT_HELP206EnterMessage"), cFEStateNetHelpPopup::eHelpObjectType_X);
    help->setOption(2, GetHashValue32("kT_HELPCmnPrevious"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
    help->setOption(3, GetHashValue32("kT_206ResetMessages"), cFEStateNetHelpPopup::eHelpObjectType_Sel);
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
            cUIText** slot = &mpMessageTexts[0];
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
        fillMessages();
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", fillMessages__24cFEStateNetQuickMessages);
#ifdef SKIP_ASM
void cFEStateNetQuickMessages::fillMessages()
{
    for (int i = 0; i < 10; i++) {
        fillMessage(i);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", fillMessage__24cFEStateNetQuickMessagesi);
#ifdef SKIP_ASM
void cFEStateNetQuickMessages::fillMessage(int index)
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
    setClippedText(mpMessageTexts[index], text);
}
#endif

// The extent of str in the text's font at its current scale.
static inline void measureText(cUIText* text, const char* str, tRect* rect)
{
    cFont* font = text->getFont();
    font->textExtent(font->Scale.Vector.X, font->Scale.Vector.Y, str, rect, false);
}

INCLUDE_ASM("fe/festatenetmainmenu", setClippedText__24cFEStateNetQuickMessagesP7cUITextPCc);
#ifdef SKIP_ASM
// Sets the text, cut short with an ellipsis if it is wider than the widget.
void cFEStateNetQuickMessages::setClippedText(cUIText* text, const char* string)
{
    int truncated = 0;
    t3Vector scale;
    text->getScale(scale);
    t3Vector size;
    text->getSize(size);
    text->getFont()->setScale(scale.Vector.X, scale.Vector.Y);
    int last = strlen(string) - 1;
    char buffer[0x50];
    strcpy(buffer, string);
    const char* dots = "...";
    tRect rect;
    tRect ellipsis;
    measureText(text, dots, &ellipsis);
    measureText(text, buffer, &rect);
    while (size.Vector.X - ellipsis.W < rect.W) {
        truncated = 1;
        buffer[last--] = 0;
        measureText(text, buffer, &rect);
    }
    if (truncated) {
        strcat(buffer, dots);
        text->setAsciiString(buffer);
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
                openKeyboard(0, GetHashValue32("kT_POPUP206EditQuickMessage"), buffer, false, index, 0x3F);
            } else {
                openKeyboard(0, GetHashValue32("kT_POPUP206EditQuickMessage"), message, false, index, 0x3F);
            }
            static_cast<cKeyboardPopup*>(KeyboardPopup)->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
        }
        break;
    }
    case cUIState::kONPREV:
        if (Unknown6D0 != 0) {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(ePopupType_2Option);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP206SaveQuickMessage"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
            popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
            popup->info.setDefaultOption(0);
            popup->info.miMiscData = 0x83A;
            showPopup(popup);
        } else {
            gotoState(new ("cFEStateNetSSXWorld", 0, 0) cFEStateNetSSXWorld(mpEngine));
        }
        break;
    case cUIState::kONMISC:
        if (mAttrState.mHasPopup == 0) {
            openMessenger();
        }
        break;
    case cUIState::kONKEYBOARDEND:
        onKeyboardDone();
        break;
    case cUIState::kONSELECT: {
        cScreenPopup* popup = createPopup();
        popup->info.setPopupType(ePopupType_2Option);
        popup->info.setPopupMessage(GetHashValue32("kT_POPUP206CheckResetMessages"));
        popup->info.setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
        popup->info.setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
        popup->info.miMiscData = 0x83B;
        popup->info.setDefaultOption(1);
        showPopup(popup);
        break;
    }
    default:
        cFEStateNet::onWidgetEvent(widget, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onKeyboardDone__24cFEStateNetQuickMessages);
#ifdef SKIP_ASM
// Stores the quick message the keyboard popup returned (the empty string resets it to the default).
void cFEStateNetQuickMessages::onKeyboardDone()
{
    cUIState* keyboard = KeyboardPopup;
    unsigned int index = keyboard->miMiscData;
    const char* text = static_cast<cKeyboardPopup*>(keyboard)->mszEditString;
    if (index < 10) {
        cBEOptionInterface* option = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
        if (strlen(text) == 0) {
            cScreenPopup* popup = createPopup();
            popup->info.setPopupType(ePopupType_1Option);
            popup->info.setPopupMessage(GetHashValue32("kT_POPUP206EmptyMessages"));
            popup->info.setPopupOptionNames(0, GetHashValue32("kT_BTNOK"));
            popup->info.miMiscData = 0x83C;
            showPopup(popup);
            option->resetQuickKey(index);
        } else {
            const char* src = static_cast<cKeyboardPopup*>(KeyboardPopup)->mszEditString;
            strcpy(cBEOptionInterface::mOption.QuickKeyMessage[index], src);
        }
        Unknown6D0 = 1;
        option->submit();
        fillMessage(index);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onPopupEvent__24cFEStateNetQuickMessagesP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetQuickMessages::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (popup->miMiscData) {
    case 0x83A:
        onSaveQuickMessagePopupEvent(popup, event);
        break;
    case 0x83B:
        onResetKeysPopupEvent(popup, event);
        break;
    default:
        cFEStateNet::onPopupEvent(popup, event);
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onResetKeysPopupEvent__24cFEStateNetQuickMessagesP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetQuickMessages::onResetKeysPopupEvent(cUIState* popup, unsigned int event)
{
    if (event == 0xF) {
        cBEOptionInterface* option = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
        option->resetAllQuickKeys();
        Unknown6D0 = 1;
        option->submit();
        fillMessages();
        cFEStateNet::onPopupEvent(popup, 0xF);
    } else {
        cFEStateNet::onPopupEvent(popup, event);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onSaveQuickMessagePopupEvent__24cFEStateNetQuickMessagesP8cUIStateUi);
#ifdef SKIP_ASM
void cFEStateNetQuickMessages::onSaveQuickMessagePopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0xF:
        cFEStateNet::onPopupEvent(popup, 0xF);
        gotoState(new ("cFEStateOptionsDeviceSelect", 0, 0) cFEStateOptionsDeviceSelect(mpEngine, 2, true, true));
        break;
    case 0x10:
        cFEStateNet::onPopupEvent(popup, 0x10);
        gotoState(new ("cFEStateNetSSXWorld", 0, 0) cFEStateNetSSXWorld(mpEngine));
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
    mMenuItem = 0;
    for (int i = 3; i >= 0; i--) {
        mpMenus[i] = 0;
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", __13cFEStateStats);
#ifdef SKIP_ASM
cFEStateStats::cFEStateStats() : cFEStateNet(0, 0)
{
    Unknown6E0 = 0;
    Unknown6E4 = 0;
    mMenuItem = 0;
    for (int i = 3; i >= 0; i--) {
        mpMenus[i] = 0;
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
        fillResultsRows();
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", updateSkip__13cFEStateStats);
#ifdef SKIP_ASM
void cFEStateStats::updateSkip()
{
    BuddyMan::func_unknownInstance()->setPresence(1, 5, 0, 0, 0);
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
        mpMenus[0] = static_cast<cUIMenu*>(widget);
    } else if (widget->getHashName() == GetHashValue32("EventsMenu")) {
        mpMenus[1] = static_cast<cUIMenu*>(widget);
        mpMenus[1]->mDisableDirSound = 1;
    } else if (widget->getHashName() == GetHashValue32("CoursesMenu")) {
        mpMenus[2] = static_cast<cUIMenu*>(widget);
        mpMenus[2]->mDisableDirSound = 1;
    } else if (widget->getHashName() == GetHashValue32("ResultsMenu")) {
        static_cast<cUIMenu*>(widget)->setScrollableMenu(10);
        mpMenus[3] = static_cast<cUIMenu*>(widget);
        static_cast<cUIMenu*>(widget)->setInputMap(1);
        mpMenus[3]->setFocus(true);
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
        setMode(0);
    }
    return true;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", fillResultsRows__13cFEStateStats);
#ifdef SKIP_ASM
extern char D_004A1390[2]; // " ", read gp-relative (defined in fe/all_in_one_fe)

// Fills the ten visible rows of the results table (personaItem, resultsItem and pointsItem 0 to 9) from the
// lobby manager's list, scrolled to the item onWidgetMenu was given.
void cFEStateStats::fillResultsRows()
{
    char name[0x20];
    char text[0x40];
    int value;
    int rank;
    if (mpScreen) {
        int count = LobbyMan::mLobbyMan->getRankCount();
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("ResultsMenu")));
        if (menu) {
            if (menu->mScrollItemNum != count) {
                menu->setScrollableMenu(count);
                if (count == 0) {
                    menu->setScrollableMenu(1);
                }
            }
        }
        int first = mMenuItem;
        if (count > 10) {
            if (count - first <= 9) {
                first = count - 10;
            }
        }
        int row;
        int* pb;
        int* pa;
        pa = &value;
        pb = &rank;
        for (row = 0; row < 10; row++, first++) {
            sprintf(name, "personaItem0%i", row);
            cUIText* persona = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            sprintf(name, "resultsItem0%i", row);
            cUIText* results = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            sprintf(name, "pointsItem0%i", row);
            cUIText* points = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            tListEntry* entry = LobbyMan::mLobbyMan->getRankEntry(first, pa, pb);
            if (entry && count > 0) {
                if (points) {
                    if (Unknown6EC) {
                        formatTime(text, value);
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
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", setupHelp__13cFEStateStatsP8cUIState);
#ifdef SKIP_ASM
void cFEStateStats::setupHelp(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(5);
    help->muiScreenName = GetHashValue32("kT_HELP249HighScore");
    help->setDescription(0, GetHashValue32("kT_HELP249HighScoreMessages"));
    help->setOption(0, GetHashValue32("kT_HELPCmnChangeHighlight"), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
    help->setOption(1, GetHashValue32("kT_HELPCmnToggleHighlight"), cFEStateNetHelpPopup::eHelpObjectType_HArrows);
    help->setOption(2, GetHashValue32("kT_BTNEAMessenger"), cFEStateNetHelpPopup::eHelpObjectType_Circle);
    help->setOption(3, GetHashValue32("kT_HELP249ScrollScore"), cFEStateNetHelpPopup::eHelpObjectType_Analog);
    help->setOption(4, GetHashValue32("kT_HELPCmnPrevious"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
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
// The gain-focus case and its results-row hit each pass the event on and return themselves; the lose-focus case's
// copy of that call is cross-jumped into theirs, and only the default reaches the call after the switch.
void cFEStateStats::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (!widget) {
        return;
    }
    cUIThing* thing;
    switch (event) {
    case cUIState::kONPREV:
        gotoState(new ("cFEStateOnlineMainMenu", 0, 0) cFEStateOnlineMainMenu(mpEngine));
        return;
    case cUIState::kONCHANGE:
        if (widget->getHashName() == GetHashValue32("EventList")) {
            fillCourseList();
        } else if (widget->getHashName() == GetHashValue32("CourseList")) {
            requestStats(reinterpret_cast<int>(static_cast<cUIListBox*>(widget)->getCurrentEntryData()));
            fillResultsRows();
        }
        // fall through: the selection is handled like a focus gain
    case cUIState::kONGAINFOCUS:
        if (!mpScreen) {
            return;
        }
        {
            if (widget->getHashName() == GetHashValue32("Txt_Overal")) {
                setMode(0);
            } else if (widget->getHashName() == GetHashValue32("Txt_FreeStyle")) {
                setMode(2);
            } else if (widget->getHashName() == GetHashValue32("Txt_Race")) {
                setMode(1);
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
                            pos.Vector.Y = (pos.Vector.Y - size.Vector.Y) + 14.0f;
                            pos.Vector.X = pos.Vector.X + -40.0f;
                            rank->mPosition = pos;
                            rank->setVisible(true);
                            setSlider(i + mMenuItem, LobbyMan::mLobbyMan->getRankCount());
                            cFEStateNet::onWidgetEvent(widget, event);
                            return;
                        }
                    }
                }
            }
        }
        cFEStateNet::onWidgetEvent(widget, event);
        return;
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
        cFEStateNet::onWidgetEvent(widget, event);
        return;
    case cUIState::kONMISC:
        if (!mAttrState.mHasPopup) {
            openMessenger();
        }
        return;
    case cUIState::kONNEXT:
        return;
    default:
        break;
    }
    cFEStateNet::onWidgetEvent(widget, event);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", setSlider__13cFEStateStatsii);
#ifdef SKIP_ASM
// Places the slider for row index of count rows on its track ("sliderbox") and shows both.
void cFEStateStats::setSlider(int index, int count)
{
    if (!mpScreen) {
        return;
    }
    if (index < 0) {
        return;
    }
    if (count < index) {
        return;
    }
    if (count <= 0) {
        return;
    }
    cUIThing* box = mpScreen->getObjectByHashName(GetHashValue32("sliderbox"));
    cUIThing* slider = mpScreen->getObjectByHashName(GetHashValue32("slider"));
    if (!slider) {
        return;
    }
    if (!box) {
        return;
    }
    t3Vector size;
    box->getSize(size);
    t3Vector boxPos = box->mPosition;
    float row = index;
    if (count >= 2) {
        count--;
    }
    float step = (size.Vector.Y + -17.0f) / count;
    t3Vector pos = slider->mPosition;
    pos.Vector.Y = boxPos.Vector.Y + row * step + 20.0f;
    slider->mPosition = pos;
    slider->setVisible(true);
    box->setVisible(true);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", setMode__13cFEStateStatsi);
#ifdef SKIP_ASM
// Switches the results screen to a mode (0 overall, 1 race, 2 freestyle): lights that tab's title and highlight and
// relabels the points column.
void cFEStateStats::setMode(int mode)
{
    bool changed = Unknown6E0 != mode;
    Unknown6E0 = mode;
    cUIThing* thing;
    cUIText* text;
    if (mpScreen) {
        switch (mode) {
        case 2:
            Unknown6EC = 0;
            showEventMenu(true);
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
                fillEventList();
            }
            break;
        case 0:
            Unknown6EC = 0;
            showEventMenu(false);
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
            requestStats(0);
            break;
        case 1:
            Unknown6EC = 1;
            showEventMenu(true);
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
                fillEventList();
            }
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", showEventMenu__13cFEStateStatsb);
#ifdef SKIP_ASM
void cFEStateStats::showEventMenu(bool visible)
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

INCLUDE_ASM("fe/festatenetmainmenu", fillEventList__13cFEStateStats);
#ifdef SKIP_ASM
void cFEStateStats::fillEventList()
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
                int mode = kStatsRaceModes[i];
                if (mode == 4) {
                    list->addEntryByStringID(GetHashValue32("kT_CMNBackCountry"), reinterpret_cast<void*>(4));
                } else {
                    list->addEntryByAsciiString(race->getModeName(mode), reinterpret_cast<void*>(mode));
                }
            }
            fillCourseList();
            break;
        case 2:
            list->deleteAllEntries();
            list->setStatic(false);
            for (int i = 0; i < 4; i++) {
                int mode = kStatsFreestyleModes[i];
                if (mode == 4) {
                    list->addEntryByStringID(GetHashValue32("kT_CMNBackCountry"), reinterpret_cast<void*>(4));
                } else {
                    list->addEntryByAsciiString(race->getModeName(mode), reinterpret_cast<void*>(mode));
                }
            }
            fillCourseList();
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", fillCourseList__13cFEStateStats);
#ifdef SKIP_ASM
void cFEStateStats::fillCourseList()
{
    cUIListBox* list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("EventList")));
    if (list) {
        void* event = list->getCurrentEntryData();
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        list = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("CourseList")));
        if (list) {
            bool found = false;
            tStatsCourse first;
            list->deleteAllEntries();
            for (int i = 0; i < 0x1D; i++) {
                tStatsCourse course = kStatsCourses[i];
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
                    requestStats(first.Id);
                    list->setCurrentEntryByIndex(0);
                    static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("ResultsMenu")))->setSelectedByIndex(0);
                }
            }
            fillResultsRows();
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", requestStats__13cFEStateStatsi);
#ifdef SKIP_ASM
void cFEStateStats::requestStats(int unknown)
{
    mMenuItem = 0;
    LobbyMan::mLobbyMan->setRankList(unknown);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onWidgetMenu__13cFEStateStatsP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateStats::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    if (event == cUIMenu::kSCROLLUPDATE) {
        mMenuItem = item;
        fillResultsRows();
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
            scrollUp();
        } else if (input->isDown()) {
            scrollDown();
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onNetEvent__13cFEStateStatsiPv);
#ifdef SKIP_ASM
int cFEStateStats::onNetEvent(int event, void* data)
{
    if (event == 0xE1) {
        fillResultsRows();
        mpMenus[3]->setSelectedByIndex(0);
        return 0;
    }
    return cFEStateNet::onNetEvent(event, data);
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", scrollDown__13cFEStateStats);
#ifdef SKIP_ASM
void cFEStateStats::scrollDown()
{
    cUISoundInterface* sound = &gUISoundNull;
    cUISoundInterface* engineSound = getEngine()->mpSound;
    if (engineSound) {
        sound = engineSound;
    }
    if (sound) {
        sound->playSound(1);
    }
    if (Unknown6E4 != 3) {
        mpMenus[Unknown6E4]->setFocus(false);
    }
    Unknown6E4 = Unknown6E4 + 1;
    if (Unknown6E4 > 3) {
        Unknown6E4 = 0;
    }
    if (Unknown6E4 == 3) {
        mpMenus[3]->setFocus(true);
        scrollDown();
    } else {
        cUIMenu* menu = mpMenus[Unknown6E4];
        if (menu->isVisible()) {
            menu->setFocus(true);
        } else {
            scrollDown();
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", scrollUp__13cFEStateStats);
#ifdef SKIP_ASM
void cFEStateStats::scrollUp()
{
    cUISoundInterface* sound = &gUISoundNull;
    cUISoundInterface* engineSound = getEngine()->mpSound;
    if (engineSound) {
        sound = engineSound;
    }
    if (sound) {
        sound->playSound(1);
    }
    if (Unknown6E4 != 3) {
        mpMenus[Unknown6E4]->setFocus(false);
    }
    Unknown6E4 = Unknown6E4 - 1;
    if (Unknown6E4 > 3) {
        Unknown6E4 = 3;
    }
    if (Unknown6E4 == 3) {
        mpMenus[3]->setFocus(true);
        scrollUp();
    } else {
        cUIMenu* menu = mpMenus[Unknown6E4];
        if (menu->isVisible()) {
            menu->setFocus(true);
        } else {
            scrollUp();
        }
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", formatTime__13cFEStateStatsPci);
#ifdef SKIP_ASM
// (matches with the explicit float casts)
void cFEStateStats::formatTime(char* buffer, int frames)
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
        LobbyMan::mLobbyMan->requestNews(1);
    }
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", updateSkip__15cFEStateNetNews);
#ifdef SKIP_ASM
void cFEStateNetNews::updateSkip()
{
    BuddyMan::func_unknownInstance()->setPresence(1, 4, 0, 0, 0);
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
            openMessenger();
        }
        break;
    case cUIState::kONPREV:
        gotoState(new ("cFEStateNetSSXWorld", 0, 0) cFEStateNetSSXWorld(mpEngine));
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
    return event == cUIMenu::kSCROLLUPDATE ? 0 : cUIThing::kDEFAULTFRAMEJUMP | cUIThing::kDEFAULTSOUND;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", onNetEvent__15cFEStateNetNewsiPv);
#ifdef SKIP_ASM
int cFEStateNetNews::onNetEvent(int event, void* data)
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
        return cFEStateNet::onNetEvent(event, data);
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/festatenetmainmenu", setupHelp__15cFEStateNetNewsP8cUIState);
#ifdef SKIP_ASM
void cFEStateNetNews::setupHelp(cUIState* popup)
{
    cFEStateNetHelpPopup* help = static_cast<cFEStateNetHelpPopup*>(popup);
    help->setNumHelpOptions(3);
    help->muiScreenName = GetHashValue32("kT_HELP252ServerNews");
    help->setDescription(0, GetHashValue32("kT_HELP252ServerNewsMessage"));
    help->setOption(0, GetHashValue32("kT_HELP252ScrollNews"), cFEStateNetHelpPopup::eHelpObjectType_VArrows);
    help->setOption(1, GetHashValue32("kT_HELPCmnPrevious"), cFEStateNetHelpPopup::eHelpObjectType_Tri);
    help->setOption(2, GetHashValue32("kT_BTNEAMessenger"), cFEStateNetHelpPopup::eHelpObjectType_Circle);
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
