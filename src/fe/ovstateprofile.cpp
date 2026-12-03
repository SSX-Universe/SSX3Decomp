#include "common.h"
#include "fe/ovstateprofile.h"
#include "be/be.h"
#include "be/beintplayer.h"
#include "be/beintnewrace.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "ui/uitext.h"
#include "stdio.h"
#include "main/ssxapp.h"
#include "ui/uistatestack.h"
#include "main/game.h"
#include "main/memcard.h"
#include "ui/uithing.h"

INCLUDE_ASM("fe/ovstateprofile", __16cOVState_PROFILEP9cUIEngineUc12tOVStateEnum);
#ifdef SKIP_ASM
// The player whose controller is the first one set in ctrlBits owns the screen.
cOVState_PROFILE::cOVState_PROFILE(cUIEngine* engine, unsigned char ctrlBits, tOVStateEnum parentOV)
    : cFEMemCard(engine, 0)
{
    setHashName(0x24);
    mPlayerIdx = 0;
    mIsOn = false;
    mIsHidden = false;
    mParentOV = parentOV;

    int ctrlID = 0;
    for (int i = 1; i < 9; i++) {
        ctrlBits >>= i;
        if (!ctrlBits) {
            ctrlID = i - 1;
            break;
        }
    }

    cBENewPlayerInterface* players = static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    int numPlayers = 1;
    if (race->getGamePath() == 2) {
        numPlayers = 2;
    }
    for (int i = 0; i < numPlayers; i++) {
        if (players->getPlayerCtrlID(i) == ctrlID) {
            mPlayerIdx = i;
            break;
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstateprofile", onCreateScreen__16cOVState_PROFILE);
#ifdef SKIP_ASM
void cOVState_PROFILE::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("121Profilesave_pda"), 0);
    if (mpScreen)
    {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVStateManager::addPDATemplate();
    initGeneral();
    cOVState::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstateprofile", displayStatus__16cOVState_PROFILE);
#ifdef SKIP_ASM
void cOVState_PROFILE::displayStatus()
{
    if (mState != 0) {
        mIsOn = true;
    }
    if (mScreenStatus == 3) {
        displayOn();
    } else {
        displayOff();
    }
}
#endif

INCLUDE_ASM("fe/ovstateprofile", displayOff__16cOVState_PROFILE);
#ifdef SKIP_ASM
// Turns the display back on if the card is usable again; otherwise greys out the six player entries.
void cOVState_PROFILE::displayOff()
{
    if (displayFileOK() && SSXApp->getMCManager()->mpMemCard->IsAvailable()) {
        triggerDisplayState(3);
        displayOn();
    } else {
        char name[64];
        for (int i = 1; i < 7; i++) {
            sprintf(name, "player%d", i);
            cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            text->setUseStaticColour(false);
            text->setStatic(true);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstateprofile", displayOn__16cOVState_PROFILE);
#ifdef SKIP_ASM
// Lists the six file slots of the selected card: the first empty slot stays selectable, slots in use or
// disabled are greyed out. The arrows show when there is another card to switch to.
void cOVState_PROFILE::displayOn()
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
    unsigned short text[800];
    manager->GetDeviceDisplayString(manager->mSelectedDevice, text, 800);
    bool firstEmpty = false;
    static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Memory card text")))->setUnicodeStringWrap(text);
    mLastSelectedDevice = manager->mSelectedDevice;
    setMenuHighlight();
    cUIText* status = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("1percentage")));
    status->mStaticColour = D_004C66C8;
    manager->mpMemCard->GetStatus(text);
    status->setUnicodeString(text);
    status->setVisible(false);
    char name[64];
    for (int i = 1, slot = 0; i < 7; i++, slot++) {
        sprintf(name, "player%d", i);
        cUIText* player = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        manager->mpMemCard->GetTitleString(slot, mTitle);
        player->setUnicodeString(mTitle);
        if (!manager->mpMemCard->HasFileName(slot) && !manager->mpMemCard->IsFileSlotDisabled(slot) &&
            manager->mpMemCard->IsFormatted()) {
            if (!firstEmpty) {
                firstEmpty = true;
                player->setStatic(false);
            } else {
                player->setUseStaticColour(true);
                player->setStatic(true);
            }
        } else if (manager->mpMemCard->unknownSlot54(manager->mSelectedDevice)) {
            if (manager->mpMemCard->IsFileSlotDisabled(slot)) {
                player->setStatic(true);
                player->setUseStaticColour(true);
            } else {
                player->setStatic(false);
                player->setUseStaticColour(false);
            }
        } else {
            player->setUseStaticColour(true);
            player->setStatic(true);
        }
    }
    if (checkNextAvailableDevice(manager, manager->mSelectedDevice, true) == -1) {
        mpScreen->getObjectByHashName(GetHashValue32("arrowleft"))->setVisible(false);
    } else {
        mpScreen->getObjectByHashName(GetHashValue32("arrowleft"))->setVisible(true);
    }
    if (checkNextAvailableDevice(manager, manager->mSelectedDevice, false) == -1) {
        mpScreen->getObjectByHashName(GetHashValue32("arrowright"))->setVisible(false);
    } else {
        mpScreen->getObjectByHashName(GetHashValue32("arrowright"))->setVisible(true);
    }
}
#endif

INCLUDE_ASM("fe/ovstateprofile", hideActionButtons__16cOVState_PROFILEb);
#ifdef SKIP_ASM
// The action button prompts stay hidden until the overlay is on.
void cOVState_PROFILE::hideActionButtons(bool hide)
{
    bool hidden = true;
    if (mIsOn) {
        hidden = hide;
    }
    if (mIsHidden != hidden) {
        cUIThing* button = mpScreen->getObjectByHashName(GetHashValue32("ps2x"));
        if (button) {
            button->setVisible(!hidden);
        }
        mpScreen->getObjectByHashName(GetHashValue32("x_save"))->setVisible(!hidden);
        mpScreen->getObjectByHashName(GetHashValue32("delete text"))->setVisible(!hidden);
        button = mpScreen->getObjectByHashName(GetHashValue32("ps2sq"));
        if (button) {
            button->setVisible(!hidden);
        }
        mIsHidden = hidden;
    }
}
#endif

INCLUDE_ASM("fe/ovstateprofile", hideDeleteButton__16cOVState_PROFILEb);
#ifdef SKIP_ASM
void cOVState_PROFILE::hideDeleteButton(bool hide)
{
    unsigned int hash = GetHashValue32("delete text");
    bool visible = !hide;
    mpScreen->getObjectByHashName(hash)->setVisible(visible);
    mpScreen->getObjectByHashName(GetHashValue32("ps2sq"))->setVisible(visible);
    mDeleteButtonActive = visible;
}
#endif

INCLUDE_ASM("fe/ovstateprofile", hideMainButton__16cOVState_PROFILEbT1);
#ifdef SKIP_ASM
// Only the second flag is used.
void cOVState_PROFILE::hideMainButton(bool hide, bool other)
{
    unsigned int hash = GetHashValue32("ps2x");
    bool visible = !other;
    cUIThing* button = mpScreen->getObjectByHashName(hash);
    mpScreen->getObjectByHashName(GetHashValue32("x_save"))->setVisible(visible);
    mMainButtonActive = visible;
    button->setVisible(visible);
}
#endif

INCLUDE_ASM("fe/ovstateprofile", updateDone__16cOVState_PROFILE);
#ifdef SKIP_ASM
// On the first call, leaves the profile screen.
void cOVState_PROFILE::updateDone()
{
    if (!mIsDone) {
        if (mParentOV == static_cast<tOVStateEnum>(0x18)) { // quits the game (0x11 in the PSP build)
            SSXApp->getGame()->exit(false);
        } else {
            getEngine()->getStateStack()->popToStateInclusive();
        }
    }
    mIsDone = true;
}
#endif

INCLUDE_ASM("fe/ovstateprofile", onDestroyScreen__16cOVState_PROFILE);
#ifdef SKIP_ASM
void cOVState_PROFILE::onDestroyScreen()
{
    cFEMemCard::onDestroyScreen();
    mpKeyboard = 0;
}
#endif

INCLUDE_ASM("fe/ovstateprofile", onWidgetMenu__16cOVState_PROFILEP7cUIMenuUiUi);
#ifdef SKIP_ASM
// 0x101 is cUIState::onWidgetMenu's result.
int cOVState_PROFILE::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    switch (event) {
    case 6:
    case 8:
        if (!manager->mpMemCard->unknownSlot54(manager->mSelectedDevice)) {
            return 0x100;
        }
        break;
    case 9:
        return 0x100;
    }
    return 0x101;
}
#endif

INCLUDE_ASM("fe/ovstateprofile", onWidgetEvent__16cOVState_PROFILEP8cUIThingUi);

INCLUDE_ASM("fe/ovstateprofile", initGeneral__16cOVState_PROFILE);
#ifdef SKIP_ASM
void cOVState_PROFILE::initGeneral()
{
    char name[16];
    for (int i = 1; i < 7; i++) {
        sprintf(name, "%d", i);
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        text->setAsciiString(name);
        sprintf(name, "player%d", i);
        mpScreen->getObjectByHashName(GetHashValue32(name))->setMiscData(i - 1);
    }
}
#endif

