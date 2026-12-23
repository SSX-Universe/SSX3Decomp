#include "common.h"
#include "ui/uithing.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "fe/festateprofile.h"
#include "ui/uiengine.h"
#include "main/memcard.h"
#include "main/ssxapp.h"
#include "bx/memman.h"
#include "ui/uitext.h"
#include <stdio.h>
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "ui/uistatestack.h"
#include "main/loadscreens.h"
#include "fe/festatetitle.h"
#include "fe/fefullkeyboard.h"
#include "fe/felocale.h"
#include "util/bxustr.h"
#include "string.h"

int cFEStateProfileLoad::mScreenAction = 0;
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A15F0[] = "date%d";
char D_004A15F8[] = "time%d";
#endif

INCLUDE_ASM("fe/festateprofile", __19cFEStateProfileLoadP9cUIEngineiUc);
#ifdef SKIP_ASM
cFEStateProfileLoad::cFEStateProfileLoad(cUIEngine* pEngine, int iType, unsigned char ucActiveControl)
    : cFEMemCard(pEngine, 0)
{
    setHashName(0x23);
    mScreenAction = iType;
    mPlayerIdx = 0;
    mIsOn = false;
    mIsHidden = false;
    mTypeOfQuit = 0;
    mCtrlBits = ucActiveControl;

    miCntrlID = 0;
    for (int i = 0; i < 3; i++) {
        if (ucActiveControl & 1) {
            break;
        }
        ucActiveControl >>= 1;
        miCntrlID++;
    }

    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    int numPlayers = 1;
    if (race->getGamePath() == kGAMEPATH_MULTIPLAYER) {
        numPlayers = 2;
    }
    for (int j = 0; j < numPlayers; j++) {
        if (players->getPlayerCtrlID(j) == miCntrlID) {
            mPlayerIdx = j;
            break;
        }
    }
    signed char userNum = mPlayerIdx; // signed: retail loads the byte with lb
    mUserNum = userNum;
}
#endif

INCLUDE_ASM("fe/festateprofile", onCreateScreen__19cFEStateProfileLoad);
#ifdef SKIP_ASM
void cFEStateProfileLoad::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("93profile_load"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    initGeneral();
    switch (mScreenAction) {
    case 1:
        initCreateScreen();
        break;
    case 2:
        initLoadScreen();
        break;
    case 3:
        initSaveScreen();
        break;
    }
}
#endif

INCLUDE_ASM("fe/festateprofile", onRender2D__19cFEStateProfileLoad);
#ifdef SKIP_ASM
void cFEStateProfileLoad::onRender2D()
{
    cUIState::onRender2D();
}
#endif

INCLUDE_ASM("fe/festateprofile", onWidgetMenu__19cFEStateProfileLoadP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateProfileLoad::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    cMCOverlayManager* pMC = SSXApp->getMCManager();
    switch (Event) {
    case cUIMenu::kONNEXT:
        if (!pMC->mpMemCard->IsUsable(pMC->mSelectedDevice)) {
            return cUIThing::kDEFAULTFRAMEJUMP;
        }
        break;
    case cUIMenu::kONOPTION:
        if (mScreenAction == 2 || !mDeleteButtonActive) {
            return cUIThing::kDEFAULTFRAMEJUMP;
        }
        break;
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festateprofile", hideActionButtons__19cFEStateProfileLoadb);
#ifdef SKIP_ASM
// Shows or hides the screen's button prompts; does nothing if that is already the state.
void cFEStateProfileLoad::hideActionButtons(bool bHide)
{
    if (mIsHidden != bHide) {
        bool show = !bHide;
        mpScreen->getObjectByHashName(GetHashValue32("ps2x"))->setVisible(show);
        if (mScreenAction != 2) {
            mpScreen->getObjectByHashName(GetHashValue32("btext3"))->setVisible(show);
            mpScreen->getObjectByHashName(GetHashValue32("btext5"))->setVisible(show);
            mpScreen->getObjectByHashName(GetHashValue32("ps2sq"))->setVisible(show);
        } else {
            mpScreen->getObjectByHashName(GetHashValue32("btext3a"))->setVisible(show);
        }
        mIsHidden = bHide;
    }
}
#endif

INCLUDE_ASM("fe/festateprofile", hideDeleteButton__19cFEStateProfileLoadb);
#ifdef SKIP_ASM
// When it's 2, the screen has no delete button to show or hide (see docs/unnamed_symbols.md).
void cFEStateProfileLoad::hideDeleteButton(bool bHide)
{
    if (mScreenAction != 2) {
        mpScreen->getObjectByHashName(GetHashValue32("btext5"))->setVisible(!bHide);
        mpScreen->getObjectByHashName(GetHashValue32("ps2sq"))->setVisible(!bHide);
    }
    mDeleteButtonActive = !bHide;
}
#endif

INCLUDE_ASM("fe/festateprofile", hideMainButton__19cFEStateProfileLoadbT1);
#ifdef SKIP_ASM
void cFEStateProfileLoad::hideMainButton(bool bLoadHide, bool bSaveHide)
{
    cUIThing* icon = mpScreen->getObjectByHashName(GetHashValue32("ps2x"));
    if (mScreenAction != 2) {
        bool show = !bSaveHide;
        mpScreen->getObjectByHashName(GetHashValue32("btext3"))->setVisible(show);
        mMainButtonActive = show;
        icon->setVisible(show);
    } else {
        bool show = !bLoadHide;
        mpScreen->getObjectByHashName(GetHashValue32("btext3a"))->setVisible(show);
        mMainButtonActive = show;
        icon->setVisible(show);
    }
}
#endif

INCLUDE_ASM("fe/festateprofile", displayStatus__19cFEStateProfileLoad);
#ifdef SKIP_ASM
void cFEStateProfileLoad::displayStatus()
{
    if (mScreenStatus == 3) {
        displayOn();
    } else {
        displayOff();
    }
}
#endif

INCLUDE_ASM("fe/festateprofile", displayOn__19cFEStateProfileLoad);
#ifdef SKIP_ASM
// Lists the six file slots of the selected card. Outside the load screen the first empty slot stays
// selectable; files in use show their date and time; the arrows show when there is another card to switch to.
void cFEStateProfileLoad::displayOn()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    if (displayFileOK()) {
        if (!manager->mpMemCard->IsAvailable()) {
            callbackDisplayNoCards();
            displayOff();
            return;
        }
        if (mScreenStatus != 3) {
            triggerDisplayState(3);
        }
    }
    if (!displayFileOK()) {
        return;
    }
    unsigned short string[800];
    manager->GetDeviceDisplayString(manager->mSelectedDevice, string, 800);
    bool firstEmpty = false;
    static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Memory card text")))->setUnicodeStringWrap(string);
    mLastSelectedDevice = manager->mSelectedDevice;
    setMenuHighlight();
    cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("1percentage")));
    text->setVisible(false);
    char name[64];
    for (int i = 1; i < 7; i++) {
        sprintf(name, "player%d", i);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        text->mStaticColour = gStaticColour;
        if (!manager->mpMemCard->HasFileName(i - 1) && !manager->mpMemCard->IsFileSlotDisabled(i - 1) &&
            manager->mpMemCard->IsFormatted()) {
            manager->mpMemCard->GetTitleString(i - 1, mTitle);
            text->setUnicodeString(mTitle);
            if (mScreenAction != 2 && !firstEmpty) {
                firstEmpty = true;
                text->setStatic(false);
                text->setUseStaticColour(false);
            } else {
                text->setUseStaticColour(true);
                text->setStatic(true);
            }
            sprintf(name, "date%d", i);
            text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            text->setVisible(false);
            sprintf(name, "time%d", i);
            text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            text->setVisible(false);
        } else if (manager->mpMemCard->IsUsable(manager->mSelectedDevice)) {
            manager->mpMemCard->GetTitleString(i - 1, mTitle);
            text->setUnicodeString(mTitle);
            if (manager->mpMemCard->IsFileSlotDisabled(i - 1)) {
                text->setStatic(true);
                text->setUseStaticColour(true);
            } else {
                text->setStatic(false);
                text->setUseStaticColour(false);
            }
            sprintf(name, "date%d", i);
            text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            manager->mpMemCard->GetFileDate(i - 1, string);
            text->setUnicodeString(string);
            text->setVisible(true);
            sprintf(name, "time%d", i);
            text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            manager->mpMemCard->GetFileTime(i - 1, string);
            text->setUnicodeString(string);
            text->setVisible(true);
        } else {
            manager->mpMemCard->GetTitleString(i - 1, mTitle);
            text->setUnicodeString(mTitle);
            text->setUseStaticColour(true);
            text->setStatic(true);
            sprintf(name, "date%d", i);
            text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            text->setVisible(false);
            sprintf(name, "time%d", i);
            text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            text->setVisible(false);
        }
    }
    if (checkNextAvailableDevice(manager, manager->mSelectedDevice, true) == -1) {
        mpScreen->getObjectByHashName(GetHashValue32("arrw_left"))->setVisible(false);
    } else {
        mpScreen->getObjectByHashName(GetHashValue32("arrw_left"))->setVisible(true);
    }
    if (checkNextAvailableDevice(manager, manager->mSelectedDevice, false) == -1) {
        mpScreen->getObjectByHashName(GetHashValue32("arrw_right"))->setVisible(false);
    } else {
        mpScreen->getObjectByHashName(GetHashValue32("arrw_right"))->setVisible(true);
    }
}
#endif

INCLUDE_ASM("fe/festateprofile", displayOff__19cFEStateProfileLoad);
#ifdef SKIP_ASM
// Goes back to the file view when the card still has one; otherwise greys out the six player rows.
void cFEStateProfileLoad::displayOff()
{
    cMCOverlayManager* pMC = SSXApp->getMCManager();
    if (displayFileOK() && pMC->mpMemCard->IsAvailable()) {
        triggerDisplayState(3);
        displayOn();
    } else {
        for (int i = 1; i < 7; i++) {
            char name[64];
            sprintf(name, "player%d", i);
            cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            text->setUseStaticColour(false);
            text->setStatic(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/festateprofile", updateDone__19cFEStateProfileLoad);
#ifdef SKIP_ASM
// Set to 0 before going back to the title screen (fe/fereal.h declares it; that header isn't included here, as it
// would add references to other units' vtables to this unit's objects).
extern bool gInLodge;
// Leaves the screen, once, in the way mTypeOfQuit asks for: back through the menus, into a Peak 3 points run,
// or to the title screen.
void cFEStateProfileLoad::updateDone()
{
    if (!mIsDone) {
        if (mTypeOfQuit == 0) {
            cUIState* next = getEngine()->getCustomInterface()->getPrevState(this, mType);
            if (next) {
                getEngine()->getStateStack()->pushCheck(next);
            }
        } else if (mTypeOfQuit == 1) {
            cBENewRaceInterface* race =
                static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
            cBENewPlayerInterface* players =
                static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
            race->setGameMode(kGAMEMODE_FREERIDE);
            race->setGameEvent(kGAMEEVENT_FREERIDE);
            race->setLocationID(players->getLastHub(0));
            race->submit();
            SSXApp->setNextModule(new ("cPreGameLoadScreen", 0x100, 0) cPreGameLoadScreen);
        } else if (mTypeOfQuit == 2) {
            gInLodge = 0;
            cFEStateTitle* title = new ("cFEStateTitle", 0, 0) cFEStateTitle(getEngine());
            getEngine()->getStateStack()->push(title);
        }
    }
    mIsDone = true;
}
#endif

INCLUDE_ASM("fe/festateprofile", onDestroyScreen__19cFEStateProfileLoad);
#ifdef SKIP_ASM
void cFEStateProfileLoad::onDestroyScreen()
{
    cFEMemCard::onDestroyScreen();
    mpKeyboard = 0;
}
#endif

INCLUDE_ASM("fe/festateprofile", startSave__19cFEStateProfileLoad);
#ifdef SKIP_ASM
void cFEStateProfileLoad::startSave()
{
    if (mMainButtonActive) {
        SSXApp->getMCManager()->writeSetFileType(kMCFileType_Profile, mPlayerIdx);
        mIsProcessing = true;
        mIsSavePressed = true;
        mState = 3;
        if (!mIsStatusPopupOn && !mAutoLoadOn) {
            mPopupType = 0x16;
            unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[0x320];
            SSXApp->getMCManager()->GetMessage(message, 0x320);
            getPopup(message, true, true, 0, false, true);
            mIsStatusPopupOn = true;
            delete[] message;
        }
    }
}
#endif

INCLUDE_RODATA("fe/festateprofile", D_0045E250);

INCLUDE_RODATA("fe/festateprofile", D_0045E260);

INCLUDE_RODATA("fe/festateprofile", D_0045E270);

INCLUDE_RODATA("fe/festateprofile", D_0045E280);

INCLUDE_RODATA("fe/festateprofile", D_0045E290);

INCLUDE_RODATA("fe/festateprofile", D_0045E2A0);

INCLUDE_RODATA("fe/festateprofile", D_0045E2B0);

INCLUDE_RODATA("fe/festateprofile", D_0045E2C8);

INCLUDE_RODATA("fe/festateprofile", D_0045E2D8);

INCLUDE_ASM("fe/festateprofile", onWidgetEvent__19cFEStateProfileLoadP8cUIThingUi);
#ifdef SKIP_ASM
// 5 picks a slot: on the create and save screens it asks for the player's name on the keyboard (up to eight
// characters, no space or punctuation); on the load screen it loads the file. 13 is the keyboard's result:
// names the player ("Player n" if left empty) and saves. 6 cancels. 7 deletes the picked file.
void cFEStateProfileLoad::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    switch (Event) {
    case cUIState::kONKEYBOARDEND: {
        const char* name = mpKeyboard->mszEditString;
        cMCOverlayManager* manager = SSXApp->getMCManager();
        cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        if (strlen(name)) {
            players->setPlayerName(mPlayerIdx, name);
            strcpy(manager->mNewFileName, name);
        } else {
            char defaultName[100];
            char format[100];
            strcpy(format, SSXApp->FELocale->getStringByHash(GetHashValue32("kT_MEMPlayerName")));
            sprintf(defaultName, format, mPlayerIdx + 1);
            players->setPlayerName(mPlayerIdx, defaultName);
            strcpy(manager->mNewFileName, defaultName);
        }
        players->submit();
        startSave();
        break;
    }
    case cUIState::kONNEXT: {
        if (pWidget == 0 || mIsProcessing) {
            break;
        }
        cMCOverlayManager* manager = SSXApp->getMCManager();
        if (mScreenStatus != 3) {
            break;
        }
        manager->mFileCursor = mSlot = pWidget->getMiscData();
        switch (mScreenAction) {
        case 1:
        case 3:
            if (mState != 1 || !mMainButtonActive) {
                break;
            }
            if (!mpKeyboard) {
                mpKeyboard = new ("Keyboard", 0x100, 0) cKeyboardPopup(mpEngine, this, false, mCtrlBits);
                mpKeyboard->miCurrentKey = 0x37;
                mpKeyboard->setMaxCharacters(8);
                mpKeyboard->setIncludeKey(eKeyboard_SPACE, true, eKeyStateType_Both);
                mpKeyboard->mbDisableForFirst = true;
                mpKeyboard->setDisableShiftNumbers(true);
                mpKeyboard->setIncludeKey(eKeyboard_TILDA, false, eKeyStateType_Both);
                mpKeyboard->setIncludeKey(eKeyboard_OPEN, false, eKeyStateType_Both);
                mpKeyboard->setIncludeKey(eKeyboard_CLOSE, false, eKeyStateType_Both);
                mpKeyboard->setIncludeKey(eKeyboard_SEMI, false, eKeyStateType_Both);
                mpKeyboard->setIncludeKey(eKeyboard_EQUALS, false, eKeyStateType_Both);
                mpKeyboard->setIncludeKey(eKeyboard_MINUS, false, eKeyStateType_Both);
                mpKeyboard->setIncludeKey(eKeyboard_APOS, false, eKeyStateType_Both);
                mpKeyboard->setIncludeKey(eKeyboard_COMA, false, eKeyStateType_Both);
                mpKeyboard->setIncludeKey(eKeyboard_PERIOD, false, eKeyStateType_Both);
                mpKeyboard->setIncludeKey(eKeyboard_FORWARDSLASH, false, eKeyStateType_Both);
                mpKeyboard->setMinCharacters(1);
            }
            mpKeyboard->setStatic(SSXApp->FELocale->getStringByHash(GetHashValue32("kT_KEYUserName")));
            mpKeyboard->mbClearOnFirst = true;
            mpKeyboard->setInputText(static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))
                                         ->getPlayerName(mPlayerIdx));
            mpScreen->getEngine()->getStateStack()->pushPopup(mpKeyboard);
            mProcessingKeyboard = true;
            mPopupType = 0;
            break;
        case 2:
            if (mMainButtonActive) {
                manager->readSetFileType(kMCFileType_Profile);
                confirmLoad();
            }
            break;
        }
        break;
    }
    case cUIState::kONPREV: {
        cMCOverlayManager* manager = SSXApp->getMCManager();
        if (mIsProcessing == true || mState == 6) {
            break;
        }
        mIsCancelPressed = true;
        if (mState == 0 || mState == 2 || mState == 1) {
            manager->SetState(kMCOverlay_Idle);
        }
        mState = 6;
        break;
    }
    case cUIState::kONOPTION: {
        if (mIsProcessing == true || mState == 6 || mScreenAction == 2 || !mDeleteButtonActive) {
            break;
        }
        cMCOverlayManager* manager = SSXApp->getMCManager();
        if (!manager->mpMemCard->IsUsable(manager->mSelectedDevice)) {
            break;
        }
        manager->mFileCursor = mSlot = pWidget->getMiscData();
        if (mState != 1) {
            break;
        }
        if (manager->mpMemCard->HasFileName(mSlot)) {
            mIsProcessing = true;
            mState = 4;
            manager->SetAction(kMCOVAction_LoadSave);
            manager->SetState(kMCOverlay_DeleteConfirm);
        }
        break;
    }
    case cUIState::kONKEYBOARDCANCEL:
        break;
    }
}
#endif

INCLUDE_ASM("fe/festateprofile", initGeneral__19cFEStateProfileLoad);
#ifdef SKIP_ASM
void cFEStateProfileLoad::initGeneral()
{
    cUIThing* thing;
    thing = mpScreen->getObjectByHashName(GetHashValue32("Title_SaveProfile"));
    thing->setVisible(false);
    thing = mpScreen->getObjectByHashName(GetHashValue32("Title_LoadProfile"));
    thing->setVisible(false);
    thing = mpScreen->getObjectByHashName(GetHashValue32("helptext_save"));
    thing->setVisible(false);
    thing = mpScreen->getObjectByHashName(GetHashValue32("helptext_load"));
    thing->setVisible(false);
    thing = mpScreen->getObjectByHashName(GetHashValue32("btext3"));
    thing->setVisible(false);
    thing = mpScreen->getObjectByHashName(GetHashValue32("btext3a"));
    thing->setVisible(false);
    thing = mpScreen->getObjectByHashName(GetHashValue32("btext5"));
    thing->setVisible(false);
    char name[16];
    for (int i = 1; i < 7; i++) {
        sprintf(name, "%d", i);
        static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)))->setAsciiString(name);
        sprintf(name, "player%d", i);
        mpScreen->getObjectByHashName(GetHashValue32(name))->setMiscData(i - 1);
    }
    mpScreen->getObjectByHashName(GetHashValue32("onmenu"))->setFocus(false);
    mpScreen->getObjectByHashName(GetHashValue32("offmenu"))->setFocus(true);
}
#endif

INCLUDE_ASM("fe/festateprofile", initCreateScreen__19cFEStateProfileLoad);
#ifdef SKIP_ASM
// Sets up the screen's texts and buttons for saving a new profile.
void cFEStateProfileLoad::initCreateScreen()
{
    cUIText* title = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Title_SaveProfile")));
    title->setVisible(true);
    title->setUnicodeStringByID(GetHashValue32("kT_FEProfileNew"));
    cUIText* helpText = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("helptext_save")));
    helpText->setVisible(true);
    helpText->setUnicodeStringByID(GetHashValue32("kT_HELPCreateSaveNewFile"));
    mpScreen->getObjectByHashName(GetHashValue32("btext3"))->setVisible(true);
    mpScreen->getObjectByHashName(GetHashValue32("btext5"))->setVisible(true);
    mDeleteButtonActive = true;
    mMainButtonActive = true;
}
#endif

INCLUDE_ASM("fe/festateprofile", initLoadScreen__19cFEStateProfileLoad);
#ifdef SKIP_ASM
void cFEStateProfileLoad::initLoadScreen()
{
    mpScreen->getObjectByHashName(GetHashValue32("Title_LoadProfile"))->setVisible(true);
    mpScreen->getObjectByHashName(GetHashValue32("helptext_load"))->setVisible(true);
    mpScreen->getObjectByHashName(GetHashValue32("btext3a"))->setVisible(true);
    mpScreen->getObjectByHashName(GetHashValue32("ps2sq"))->setVisible(false);
    mDeleteButtonActive = false;
    mMainButtonActive = true;
    SSXApp->getMCManager()->PollForFullCard(false);
}
#endif

INCLUDE_ASM("fe/festateprofile", initSaveScreen__19cFEStateProfileLoad);
#ifdef SKIP_ASM
void cFEStateProfileLoad::initSaveScreen()
{
    mpScreen->getObjectByHashName(GetHashValue32("Title_SaveProfile"))->setVisible(true);
    mpScreen->getObjectByHashName(GetHashValue32("helptext_save"))->setVisible(true);
    mpScreen->getObjectByHashName(GetHashValue32("btext3"))->setVisible(true);
    mpScreen->getObjectByHashName(GetHashValue32("btext5"))->setVisible(true);
    mDeleteButtonActive = true;
    mMainButtonActive = true;
}
#endif

INCLUDE_RODATA("fe/festateprofile", D_0045E318);

INCLUDE_RODATA("fe/festateprofile", D_0045E330);

INCLUDE_RODATA("fe/festateprofile", D_0045E348);

INCLUDE_RODATA("fe/festateprofile", D_0045E358);

INCLUDE_RODATA("fe/festateprofile", D_0045E368);

INCLUDE_RODATA("fe/festateprofile", D_0045E378);

