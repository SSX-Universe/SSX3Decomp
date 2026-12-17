#include "common.h"
#include "fe/festatemainmenu.h"
#include "fe/ovstatepause.h"
#include "fe/fepopupmultiplayermode.h"
#include "fe/festateoptions.h"
#include "fe/festatenetbase.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "network/commsystem.h"
#include "online/lobbyman.h"
#include "online/voipman.h"
#include "ui/uistatestack.h"
#include "bx/hashname.h"
#include "main/ssxapp.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"
#include "ui/uiengine.h"
#include "ui/uiinput.h"
#include "ui/uimenu.h"
#include "ui/uithing.h"
#include "ui/uithread.h"
#include "be/berules.h"
#include "be/beintnetwork.h"
#include "network/gamecomm.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "realmem.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A17D8[] = "5online";
char D_004A17E0[] = "hl";
char D_004A17E8[] = "4online";
#endif

INCLUDE_ASM("fe/festatemainmenu", __16cFEStateMainMenuP9cUIEngine);
#ifdef SKIP_ASM
cFEStateMainMenu::cFEStateMainMenu(cUIEngine* engine) : cFEState(engine)
{
    mHashName = 2;
    mGoToNextState = false;
    mpSelectMultiModeWidget = 0;
}
#endif

INCLUDE_ASM("fe/festatemainmenu", onCreateScreen__16cFEStateMainMenu);
#ifdef SKIP_ASM
// Back at the main menu: clears the rules and shuts down everything online, then counts the pads plugged in.
void cFEStateMainMenu::onCreateScreen()
{
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("07main_men"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    MEM_fill(&cBERules::mRules, 0, sizeof(cBERules::mRules));
    mGoToNextState = false;
    mHackCheatTotal = 0;
    destroyVoipMan();
    BuddyMan::destroy();
    LobbyMan::destroy();
    cGameComm::destroy();
    cCommSystem::destroy();
    cBENetworkInterface* network = static_cast<cBENetworkInterface*>(SSXApp->BE->getInterface(kInt_Network));
    cBENetworkInterface::networkOpt.bIsNetworkGame = false;
    network->submit();
    cAudioInterface::bxAudio()->SetFrontEndMusicState(1);
    cUIInput* input = mpEngine->mpInput;
    mNumOfCtrl = 0;
    for (int i = 0; i < 2; i++) {
        input->setPadNum(i);
        if (input->isActive()) {
            mNumOfCtrl++;
        }
    }
}
#endif

INCLUDE_ASM("fe/festatemainmenu", onPreRender2D__16cFEStateMainMenu);
#ifdef SKIP_ASM
// Greys out multiplayer with fewer than two pads (and lights it fully in mode 5), and online when it's unavailable.
void cFEStateMainMenu::onPreRender2D()
{
    cUIText* multi = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("3multi play")));
    if (multi) {
        if (mNumOfCtrl < 2) {
            DisableTextWidget(multi);
        } else if (getMode() == cUIState::kUPDATE) {
            multi->setUseStaticColour(false);
            multi->setStatic(false);
            tARGB colour = multi->mColour;
            colour.A = 1.0f;
            multi->setColour(colour);
        }
    }
    if (!EnableOnline) {
        cUIThing* online = mpScreen->getObjectByHashName(GetHashValue32("5online"));
        if (online) {
            DisableTextWidget(online);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatemainmenu", onWidgetCreate__16cFEStateMainMenuP8cUIThing);
#ifdef SKIP_ASM
// Tags each of the five main menu options with the value it selects.
void cFEStateMainMenu::onWidgetCreate(cUIThing* widget)
{
    if (widget->getHashName() == GetHashValue32("1conquer")) {
        widget->setMiscData(0xB);
    } else if (widget->getHashName() == GetHashValue32("2quick play")) {
        widget->setMiscData(9);
    } else if (widget->getHashName() == GetHashValue32("3multi play")) {
        widget->setMiscData(0x16);
    } else if (widget->getHashName() == GetHashValue32("4bonus material")) {
        widget->setMiscData(5);
    } else if (widget->getHashName() == GetHashValue32("5online")) {
        widget->setMiscData(0x31);
    }
}
#endif

INCLUDE_ASM("fe/festatemainmenu", onUpdate__16cFEStateMainMenu);
#ifdef SKIP_ASM
// Counts the pads plugged in; with fewer than two, the menu moves off item 2.
void cFEStateMainMenu::onUpdate()
{
    cUIState::onUpdate();
    cUIInput* input = getEngine()->mpInput;
    mNumOfCtrl = 0;
    for (int i = 0; i < 2; i++) {
        input->setPadNum(i);
        if (input->isActive()) {
            mNumOfCtrl++;
        }
    }
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("Menu")));
    if (menu && menu->mScrollItemCurrent == 2 && mNumOfCtrl < 2) {
        menu->setSelectedByIndex(1);
    }
}
#endif

INCLUDE_RODATA("fe/festatemainmenu", D_00460030);

INCLUDE_RODATA("fe/festatemainmenu", D_00460040);

INCLUDE_RODATA("fe/festatemainmenu", D_00460050);

INCLUDE_RODATA("fe/festatemainmenu", D_00460060);

INCLUDE_RODATA("fe/festatemainmenu", D_00460070);

INCLUDE_RODATA("fe/festatemainmenu", D_00460080);

INCLUDE_RODATA("fe/festatemainmenu", D_004600A0);

INCLUDE_ASM("fe/festatemainmenu", onWidgetEvent__16cFEStateMainMenuP8cUIThingUi);
#ifdef SKIP_ASM
// Event 5 picks the option (multiplayer first asks for the mode), 6 goes back, 7 opens the options and 8 counts
// towards lighting the locked options.
void cFEStateMainMenu::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (!widget) {
        return;
    }
    switch (event) {
    case cUIState::kONNEXT: {
        setFEPath(0);
        cBENewRaceInterface* newRace = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        switch (widget->getMiscData()) {
        case 0xB:
            newRace->setGamePath(kGAMEPATH_WORLDCIRCUIT);
            mGoToNextState = true;
            break;
        case 9:
            newRace->setGamePath(kGAMEPATH_SINGLEEVENT);
            mGoToNextState = true;
            // The second store never changes anything; retail still has the test.
            if (mHackCheatTotal < 7) {
                mGoToNextState = true;
            }
            break;
        case 0x16:
            newRace->setGamePath(kGAMEPATH_MULTIPLAYER);
            mGoToNextState = true;
            break;
        case 0x31:
            newRace->setGamePath(kGAMEPATH_MULTIPLAYER);
            cCommSystem::construct();
            LobbyMan::construct();
            BuddyMan::construct();
            createVoipMan();
        case 5:
            mGoToNextState = true;
            break;
        }
        newRace->submit();
        if (widget->getMiscData() == 0x16 && !mGoToNextState) {
            mSaveCurrentCtrl = getCurrentCtrl();
            cFEPopupSelectMultiplayerMode* popup =
                new ("cFEPopupSelectMultiplayerMode", 0, 0) cFEPopupSelectMultiplayerMode(getEngine(), this);
            int bits = 1;
            bits <<= mSaveCurrentCtrl;
            popup->mCtrlBits = bits;
            getEngine()->getStateStack()->pushPopup(popup);
            mpSelectMultiModeWidget = widget;
            cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("hl"));
            if (thing) {
                thing->setVisible(false);
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("3 help multi"));
            if (thing) {
                thing->setVisible(false);
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("btext5"));
            if (thing) {
                thing->setVisible(false);
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("ps2sq"));
            if (thing) {
                thing->setVisible(false);
            }
        } else {
            cUIState* next = getEngine()->mpCustomInterface->getNextState(this, widget->getMiscData());
            if (next) {
                getEngine()->getStateStack()->push(next);
            }
        }
        break;
    }
    case cUIState::kONPREV: {
        cUIState* prev = getEngine()->mpCustomInterface->getPrevState(this, widget->getMiscData());
        if (prev) {
            getEngine()->getStateStack()->push(prev);
        }
        break;
    }
    case cUIState::kONOPTION: {
        cFEStateOptions* options = new ("FEOptions", 0x100, 0) cFEStateOptions(getEngine(), true);
        options->setMode(cUIState::kPENDINGNEXT);
        getEngine()->getStateStack()->pushSpecial(options, false, false);
        break;
    }
    case cUIState::kONMISC:
        if (++mHackCheatTotal >= 7) {
            cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("2quick play"));
            if (thing) {
                thing->setStatic(false);
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("3multi play"));
            if (thing) {
                thing->setStatic(false);
            }
            thing = mpScreen->getObjectByHashName(GetHashValue32("4online"));
            if (thing) {
                thing->setStatic(false);
            }
        }
        break;
    }
}
#endif

INCLUDE_ASM("fe/festatemainmenu", onWidgetMenu__16cFEStateMainMenuP7cUIMenuUiUi);
#ifdef SKIP_ASM
// Message 6 is swallowed once the menu is moving on to the next state.
int cFEStateMainMenu::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    switch (message) {
    case cUIMenu::kONNEXT:
        return !mGoToNextState ? cUIThing::kDEFAULTSOUND : cUIThing::kDEFAULTFRAMEJUMP | cUIThing::kDEFAULTSOUND;
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return cUIThing::kDODEFAULT;
}
#endif

INCLUDE_ASM("fe/festatemainmenu", onPopupEvent__16cFEStateMainMenuP8cUIStateUi);
#ifdef SKIP_ASM
// Event 0x16 is the multiplayer popup closing: if it was accepted, carry on into multiplayer; either way show
// the menu's highlight, help and button widgets again.
void cFEStateMainMenu::onPopupEvent(cUIState* popup, unsigned int event)
{
    switch (event) {
    case 0x15:
        break;
    case 0x16:
        if (popup->getData(0)) {
            char ctrl = mSaveCurrentCtrl;
            mGoToNextState = true;
            mCurrentCtrl = ctrl;
            mpSelectMultiModeWidget->playKeyframerEvent(2);
            onWidgetEvent(mpSelectMultiModeWidget, cUIState::kONNEXT);
        }
        cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("hl"));
        if (thing) {
            thing->setVisible(true);
        }
        thing = mpScreen->getObjectByHashName(GetHashValue32("3 help multi"));
        if (thing) {
            thing->setVisible(true);
        }
        thing = mpScreen->getObjectByHashName(GetHashValue32("btext5"));
        if (thing) {
            thing->setVisible(true);
        }
        thing = mpScreen->getObjectByHashName(GetHashValue32("ps2sq"));
        if (thing) {
            thing->setVisible(true);
        }
        break;
    }
}
#endif
