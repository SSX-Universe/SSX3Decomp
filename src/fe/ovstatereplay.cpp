#include "common.h"
#include "fe/ovstatereplay.h"
#include "fe/ovstatepause.h"
#include "bx/hashname.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "ui/uithing.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"
#include <stdio.h>
#include "fe/felocale.h"
#include "ui/uitext.h"
#include "main/memcard.h"

INCLUDE_ASM("fe/ovstatereplay", __19cOVState_SAVEREPLAYP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
cOVState_SAVEREPLAY::cOVState_SAVEREPLAY(cUIEngine* pEngine, tOVStateEnum eOVState)
    : cFEMemCard(pEngine, 1, eOVState)
{
    mIsHidden = false;
}
#endif

INCLUDE_ASM("fe/ovstatereplay", onCreateScreen__19cOVState_SAVEREPLAY);
#ifdef SKIP_ASM
void cOVState_SAVEREPLAY::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("119Save Replay"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("1percentage")))->setAsciiString("");
        cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("title_Save Replay"));
        thing->setVisible(true);
        thing = mpScreen->getObjectByHashName(GetHashValue32("title_Save Records"));
        thing->setVisible(false);
        thing = mpScreen->getObjectByHashName(GetHashValue32("helptext01"));
        thing->setVisible(false);
        static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Memory card info")))->setAsciiString("");
        char name[32];
        for (int i = 1; i < 5; i++) {
            sprintf(name, "%dmemory card", i);
            mpScreen->getObjectByHashName(GetHashValue32(name))->setMiscData(i - 1);
        }
    }
    cUIScreen* background = getEngine()->addScreenByHashName(this, GetHashValue32("OV_darkblue"), 0);
    if (background) {
        background->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cPauseState::push(kPauseState_Menu);
    cOVState::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstatereplay", onDestroyScreen__19cOVState_SAVEREPLAY);
#ifdef SKIP_ASM
// Frees the replay's save buffer if it's still held, then goes back to playing the replay.
void cOVState_SAVEREPLAY::onDestroyScreen()
{
    if (mIsReplayAlloc == true) {
        SSXApp->getGame()->getReplay()->purgeSave();
        mIsReplayAlloc = false;
    }
    cPauseState::pop();
    cFEMemCard::onDestroyScreen();
    SSXApp->getGame()->getReplay()->startReplay(0, false, false);
}
#endif

INCLUDE_ASM("fe/ovstatereplay", updateDone__19cOVState_SAVEREPLAY);
#ifdef SKIP_ASM
void cOVState_SAVEREPLAY::updateDone()
{
    if (!mIsDone) {
        getEngine()->getStateStack()->popToStateInclusive();
    }
    mIsDone = true;
}
#endif

INCLUDE_ASM("fe/ovstatereplay", displayStatus__19cOVState_SAVEREPLAY);
#ifdef SKIP_ASM
// The four save slots: each card title, the first empty slot offered, the rest greyed out; then the arrows.
void cOVState_SAVEREPLAY::displayStatus()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    unsigned short display[800];
    if (displayFileOK()) {
        if (!manager->mpMemCard->IsAvailable()) {
            callbackDisplayNoCards();
        } else if (mScreenStatus != 3) {
            triggerDisplayState(3);
        }
    }
    if (displayFileOK()) {
        bool newSet = false;
        setMenuHighlight();
        manager->GetDeviceDisplayString(manager->mSelectedDevice, display, 800);
        static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Memory card info")))
            ->setUnicodeStringWrap(display);
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("1percentage")));
        manager->mpMemCard->GetStatus(display);
        text->setUnicodeString(display);
        text->setVisible(false);
        SSXApp->getFELocale()->getString("kT_MEMEmpty");
        for (int i = 1; i < 5; i++) {
            char name[64];
            sprintf(name, "%dmemory card", i);
            text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            manager->mpMemCard->GetTitleString(i - 1, mTitle);
            text->setUnicodeString(mTitle);
            if (!manager->mpMemCard->HasFileName(i - 1) && !manager->mpMemCard->IsFileSlotDisabled(i - 1)
                && manager->mpMemCard->IsFormatted()) {
                if (!newSet) {
                    newSet = true;
                    text->setUseStaticColour(false);
                    text->setStatic(false);
                } else {
                    text->setUseStaticColour(true);
                    text->setStatic(true);
                }
            } else if (manager->mpMemCard->IsUsable(manager->mSelectedDevice)) {
                if (manager->mpMemCard->IsFileSlotDisabled(i - 1)) {
                    text->setStatic(true);
                    text->setUseStaticColour(true);
                } else {
                    text->setStatic(false);
                    text->setUseStaticColour(false);
                }
            } else {
                text->setUseStaticColour(true);
                text->setStatic(true);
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
    if (mScreenStatus != 3) {
        for (int i = 1; i < 5;) {
            char name[64];
            sprintf(name, "%dmemory card", i);
            i++;
            cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
            text->setUseStaticColour(false);
            text->setStatic(true);
        }
    }
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
char D_004A2560[] = "";
#endif

INCLUDE_ASM("fe/ovstatereplay", hideActionButtons__19cOVState_SAVEREPLAYb);
#ifdef SKIP_ASM
void cOVState_SAVEREPLAY::hideActionButtons(bool bHide)
{
    if (mIsHidden != bHide) {
        bool visible = !bHide;
        mpScreen->getObjectByHashName(GetHashValue32("ps2x"))->setVisible(visible);
        mpScreen->getObjectByHashName(GetHashValue32("x_save"))->setVisible(visible);
        mpScreen->getObjectByHashName(GetHashValue32("o_delete"))->setVisible(visible);
        mpScreen->getObjectByHashName(GetHashValue32("ps2sq"))->setVisible(visible);
        mIsHidden = bHide;
    }
}
#endif

INCLUDE_ASM("fe/ovstatereplay", hideDeleteButton__19cOVState_SAVEREPLAYb);
#ifdef SKIP_ASM
void cOVState_SAVEREPLAY::hideDeleteButton(bool bHide)
{
    unsigned int hash = GetHashValue32("o_delete");
    bool visible = !bHide;
    mpScreen->getObjectByHashName(hash)->setVisible(visible);
    mpScreen->getObjectByHashName(GetHashValue32("ps2sq"))->setVisible(visible);
    mDeleteButtonActive = visible;
}
#endif

INCLUDE_ASM("fe/ovstatereplay", hideMainButton__19cOVState_SAVEREPLAYbT1);
#ifdef SKIP_ASM
// Only the second flag is used.
void cOVState_SAVEREPLAY::hideMainButton(bool bLoadHide, bool bSaveHide)
{
    unsigned int hash = GetHashValue32("ps2x");
    bool visible = !bSaveHide;
    cUIThing* button = mpScreen->getObjectByHashName(hash);
    mpScreen->getObjectByHashName(GetHashValue32("x_save"))->setVisible(visible);
    mMainButtonActive = visible;
    button->setVisible(visible);
}
#endif

INCLUDE_ASM("fe/ovstatereplay", onWidgetEvent__19cOVState_SAVEREPLAYP8cUIThingUi);
#ifdef SKIP_ASM
// 5 saves into the chosen slot, 6 cancels and 7 deletes the highlighted file.
void cOVState_SAVEREPLAY::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (pWidget == 0) {
        return;
    }
    if (mIsProcessing) {
        return;
    }
    switch (Event) {
    case cUIState::kONNEXT: {
        int one = 1;
        if (mState == 6) {
            return;
        }
        cMCOverlayManager* manager = SSXApp->getMCManager();
        int status = mScreenStatus;
        if (status != 3) {
            return;
        }
        int slot = pWidget->getMiscData();
        mSlot = slot;
        manager->mFileCursor = slot;
        mIsProcessing = one;
        if (mIsReplayAlloc == one) {
            SSXApp->getGame()->getReplay()->purgeSave();
            mIsReplayAlloc = false;
        }
        manager->writeSetFileType(kMCFileType_Replay, -1);
        mIsSavePressed = one;
        mIsProcessing = one;
        mState = status;
        break;
    }
    case cUIState::kONPREV: {
        cMCOverlayManager* manager = SSXApp->getMCManager();
        if (mIsProcessing == true) {
            return;
        }
        int state = mState;
        if (state == 6) {
            return;
        }
        mIsCancelPressed = true;
        if (state == 0 || state == 2 || state == 1) {
            manager->SetState(kMCOverlay_Idle);
        }
        mState = 6;
        break;
    }
    case cUIState::kONOPTION: {
        int one = 1;
        if (mState == 6) {
            return;
        }
        cMCOverlayManager* manager = SSXApp->getMCManager();
        if (!manager->mpMemCard->IsUsable(manager->mSelectedDevice)) {
            return;
        }
        int slot = pWidget->getMiscData();
        mSlot = slot;
        manager->mFileCursor = slot;
        int state = mState;
        if (state != one) {
            return;
        }
        if (!manager->mpMemCard->HasFileName(mSlot)) {
            return;
        }
        mIsProcessing = state;
        mState = 4;
        manager->SetAction(kMCOVAction_LoadSave);
        manager->SetState(kMCOverlay_DeleteConfirm);
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/ovstatereplay", onPopupEvent__19cOVState_SAVEREPLAYP8cUIStateUi);
#ifdef SKIP_ASM
void cOVState_SAVEREPLAY::onPopupEvent(cUIState* pPopup, unsigned int Event)
{
    if (Event == 0x16 && mPopupType == 5) {
        SSXApp->getGame()->getReplay()->purgeSave();
        mIsReplayAlloc = false;
    }
    cFEMemCard::onPopupEvent(pPopup, Event);
}
#endif

INCLUDE_ASM("fe/ovstatereplay", __20cOVState_SAVEOPTIONSP9cUIEngine12tOVStateEnum);
#ifdef SKIP_ASM
cOVState_SAVEOPTIONS::cOVState_SAVEOPTIONS(cUIEngine* pEngine, tOVStateEnum eOVState)
    : cFEMemCard(pEngine, 2, eOVState)
{
    mIsHidden = false;
}
#endif

INCLUDE_ASM("fe/ovstatereplay", onCreateScreen__20cOVState_SAVEOPTIONS);
#ifdef SKIP_ASM
// Shares the save replay screen: only the first slot is offered, the other three are disabled and hidden.
void cOVState_SAVEOPTIONS::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("119Save Replay"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
        static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("1percentage")))->setAsciiString("");
        cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("title_Save Replay"));
        thing->setVisible(false);
        thing = mpScreen->getObjectByHashName(GetHashValue32("title_Save Records"));
        thing->setVisible(true);
        thing = mpScreen->getObjectByHashName(GetHashValue32("helptext01"));
        thing->setVisible(true);
        static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Memory card info")))->setAsciiString("");
        char name[32];
        for (int i = 1; i < 5; i++) {
            sprintf(name, "%dmemory card", i);
            thing = mpScreen->getObjectByHashName(GetHashValue32(name));
            if (i == 1) {
                thing->setMiscData(0);
            } else {
                thing->setStatic(true);
                thing->setVisible(false);
            }
            sprintf(name, "%d", i);
            thing = mpScreen->getObjectByHashName(GetHashValue32(name));
            if (i >= 2) {
                thing->setVisible(false);
            }
        }
    }
    cUIScreen* background = getEngine()->addScreenByHashName(this, GetHashValue32("OV_darkblue"), 0);
    if (background) {
        background->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cOVState::onCreateScreen();
}
#endif

INCLUDE_ASM("fe/ovstatereplay", onDestroyScreen__20cOVState_SAVEOPTIONS);
#ifdef SKIP_ASM
void cOVState_SAVEOPTIONS::onDestroyScreen()
{
    cFEMemCard::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/ovstatereplay", updateDone__20cOVState_SAVEOPTIONS);
#ifdef SKIP_ASM
void cOVState_SAVEOPTIONS::updateDone()
{
    if (!mIsDone) {
        getEngine()->getStateStack()->popToStateInclusive();
    }
    mIsDone = true;
}
#endif

INCLUDE_ASM("fe/ovstatereplay", displayStatus__20cOVState_SAVEOPTIONS);
#ifdef SKIP_ASM
// The single save slot's line: the card's title for it, greyed out unless it can be used, and the arrows to
// the other cards.
void cOVState_SAVEOPTIONS::displayStatus()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    unsigned short display[800];
    if (displayFileOK()) {
        if (!manager->mpMemCard->IsAvailable()) {
            callbackDisplayNoCards();
        } else if (mScreenStatus != 3) {
            triggerDisplayState(3);
        }
    }
    if (displayFileOK()) {
        setMenuHighlight();
        manager->GetDeviceDisplayString(manager->mSelectedDevice, display, 800);
        static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("Memory card info")))
            ->setUnicodeStringWrap(display);
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("1percentage")));
        manager->mpMemCard->GetStatus(display);
        text->setUnicodeString(display);
        text->setVisible(false);
        SSXApp->getFELocale()->getString("kT_MEMEmpty");
        char name[64];
        sprintf(name, "%dmemory card", 1);
        text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        manager->mpMemCard->GetTitleString(0, mTitle);
        text->setUnicodeString(mTitle);
        if (!manager->mpMemCard->HasFileName(0) && !manager->mpMemCard->IsFileSlotDisabled(0)
            && manager->mpMemCard->IsFormatted()) {
            text->setUseStaticColour(false);
            text->setStatic(false);
        } else if (manager->mpMemCard->IsUsable(manager->mSelectedDevice)) {
            if (manager->mpMemCard->IsFileSlotDisabled(0)) {
                text->setStatic(true);
                text->setUseStaticColour(true);
            } else {
                text->setStatic(false);
                text->setUseStaticColour(false);
            }
        } else {
            text->setUseStaticColour(true);
            text->setStatic(true);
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
    if (mScreenStatus != 3) {
        char name[64];
        sprintf(name, "%dmemory card", 1);
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(name)));
        text->setUseStaticColour(false);
        text->setStatic(true);
    }
}
#endif

INCLUDE_ASM("fe/ovstatereplay", hideActionButtons__20cOVState_SAVEOPTIONSb);
#ifdef SKIP_ASM
void cOVState_SAVEOPTIONS::hideActionButtons(bool bHide)
{
    if (mIsHidden != bHide) {
        bool visible = !bHide;
        mpScreen->getObjectByHashName(GetHashValue32("ps2x"))->setVisible(visible);
        mpScreen->getObjectByHashName(GetHashValue32("x_save"))->setVisible(visible);
        mpScreen->getObjectByHashName(GetHashValue32("o_delete"))->setVisible(visible);
        mpScreen->getObjectByHashName(GetHashValue32("ps2sq"))->setVisible(visible);
        mIsHidden = bHide;
    }
}
#endif

INCLUDE_ASM("fe/ovstatereplay", hideDeleteButton__20cOVState_SAVEOPTIONSb);
#ifdef SKIP_ASM
void cOVState_SAVEOPTIONS::hideDeleteButton(bool bHide)
{
    unsigned int hash = GetHashValue32("o_delete");
    bool visible = !bHide;
    mpScreen->getObjectByHashName(hash)->setVisible(visible);
    mpScreen->getObjectByHashName(GetHashValue32("ps2sq"))->setVisible(visible);
    mDeleteButtonActive = visible;
}
#endif

INCLUDE_ASM("fe/ovstatereplay", hideMainButton__20cOVState_SAVEOPTIONSbT1);
#ifdef SKIP_ASM
// Only the second flag is used.
void cOVState_SAVEOPTIONS::hideMainButton(bool bLoadHide, bool bSaveHide)
{
    unsigned int hash = GetHashValue32("ps2x");
    bool visible = !bSaveHide;
    cUIThing* button = mpScreen->getObjectByHashName(hash);
    mpScreen->getObjectByHashName(GetHashValue32("x_save"))->setVisible(visible);
    mMainButtonActive = visible;
    button->setVisible(visible);
}
#endif

INCLUDE_ASM("fe/ovstatereplay", onWidgetEvent__20cOVState_SAVEOPTIONSP8cUIThingUi);
#ifdef SKIP_ASM
// 5 saves the options into the slot, 6 cancels and 7 deletes the highlighted file.
void cOVState_SAVEOPTIONS::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
    if (pWidget == 0) {
        return;
    }
    if (mIsProcessing) {
        return;
    }
    switch (Event) {
    case cUIState::kONNEXT: {
        int one = 1;
        if (mState == 6) {
            return;
        }
        cMCOverlayManager* manager = SSXApp->getMCManager();
        int status = mScreenStatus;
        if (status != 3) {
            return;
        }
        int slot = pWidget->getMiscData();
        mSlot = slot;
        manager->mFileCursor = slot;
        mIsProcessing = one;
        manager->writeSetFileType(kMCFileType_Settings, -1);
        mIsSavePressed = one;
        mIsProcessing = one;
        mState = status;
        break;
    }
    case cUIState::kONPREV: {
        cMCOverlayManager* manager = SSXApp->getMCManager();
        if (mIsProcessing == true) {
            return;
        }
        int state = mState;
        if (state == 6) {
            return;
        }
        mIsCancelPressed = true;
        if (state == 0 || state == 2 || state == 1) {
            manager->SetState(kMCOverlay_Idle);
        }
        mState = 6;
        break;
    }
    case cUIState::kONOPTION: {
        int one = 1;
        if (mState == 6) {
            return;
        }
        cMCOverlayManager* manager = SSXApp->getMCManager();
        if (!manager->mpMemCard->IsUsable(manager->mSelectedDevice)) {
            return;
        }
        int slot = pWidget->getMiscData();
        mSlot = slot;
        manager->mFileCursor = slot;
        int state = mState;
        if (state != one) {
            return;
        }
        if (!manager->mpMemCard->HasFileName(mSlot)) {
            return;
        }
        mIsProcessing = state;
        mState = 4;
        manager->SetAction(kMCOVAction_LoadSave);
        manager->SetState(kMCOverlay_DeleteConfirm);
        break;
    }
    }
}
#endif

INCLUDE_RODATA("fe/ovstatereplay", D_004700E0);

INCLUDE_RODATA("fe/ovstatereplay", D_004700F0);

INCLUDE_RODATA("fe/ovstatereplay", D_00470100);

INCLUDE_RODATA("fe/ovstatereplay", D_00470118);

INCLUDE_RODATA("fe/ovstatereplay", D_00470130);

INCLUDE_RODATA("fe/ovstatereplay", D_00470148);

INCLUDE_RODATA("fe/ovstatereplay", D_00470158);

INCLUDE_RODATA("fe/ovstatereplay", D_00470168);

INCLUDE_RODATA("fe/ovstatereplay", D_00470178);

INCLUDE_RODATA("fe/ovstatereplay", D_00470188);

