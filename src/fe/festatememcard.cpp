#include "common.h"
#include "fe/festatememcard.h"
#include "main/memcard.h"
#include "main/ssxapp.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithread.h"
#include "ui/uithing.h"
#include "bx/hashname.h"
#include "be/be.h"
#include "be/beintsavefile.h"
#include "fe/felocale.h"
#include "fe/fepopup.h"
#include "util/bxustr.h"

INCLUDE_ASM("fe/festatememcard", __15cFEStateMemCardP9cUIEngine);

#ifdef SKIP_ASM
cFEStateMemCard::cFEStateMemCard(cUIEngine* engine) : cFEMemCard(engine, 2)
{
    mInstance = this;
    mProfileFile = 0;
    mStage = 0;
    mAutoLoadOn = true;
    mHashName = 1;
    mCard1Available = true;
    mTotalSpaceRequired = 0;
    mFreespaceCheckDone = false;
    mCard1Full = false;
    mCard1Error = false;
    mPopupType = 26;
    mMissingSavedFileTypeFlags = -1;
    mCard1MissingSavedFileTypeFlags = -1;
    cMCOverlayManager* manager = SSXApp->getMCManager();
    manager->func_00244858(true);
    manager->func_00244848(true);
    manager->func_00244840(true);
    manager->callbackLoadReady = callbackLoadReady;
    manager->callbackFileNotFound = callbackFileNotFound;
    manager->callbackFileChecked = callbackFileChecked;
    manager->callbackSysRecheckFile = callbackSysRecheckFile;
    manager->callbackCardsChecked = callbackCardsChecked;
    manager->callbackConfirmFormat = func_00186C98;
    manager->callbackConfirmNoCards = func_00186D60;
    manager->callbackAcknowledgeCardStatusChange = callbackAcknowledgeCardStatusChange;
    manager->callbackConfirmNoFreeBlocks = callbackConfirmNoFreeBlocks;
    manager->func_00244850(false);
    manager->PollForFullCard(false);
}
#endif

INCLUDE_ASM("fe/festatememcard", _$_15cFEStateMemCard);
#ifdef SKIP_ASM
cFEStateMemCard::~cFEStateMemCard()
{
    mInstance = 0;
}
#endif

INCLUDE_ASM("fe/festatememcard", onWidgetMenu__15cFEStateMemCardP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateMemCard::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    return 0x100;
}
#endif

INCLUDE_ASM("fe/festatememcard", onCreateScreen__15cFEStateMemCard);
#ifdef SKIP_ASM
void cFEStateMemCard::onCreateScreen() {
    cUIEngine* engine = mpEngine;
    mpScreen = engine->addScreenByHashName(this, GetHashValue32("06cAutoload"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    SSXApp->getMCManager();
    mpScreen->getObjectByHashName(GetHashValue32("mc messages"))->setVisible(false);
}
#endif

INCLUDE_ASM("fe/festatememcard", onUpdate__15cFEStateMemCard);
#ifdef SKIP_ASM
// Once the memory card manager is done (or in state 6), stops the warning icon and hides the messages.
void cFEStateMemCard::onUpdate()
{
    cFEMemCard::onUpdate();
    if (SSXApp->getMCManager()->isManagerDone() || mState == 6) {
        cUIThing* exclam = mpScreen->getObjectByHashName(GetHashValue32("exclam"));
        if (exclam) {
            exclam->deleteAnimation();
        }
        mpScreen->getObjectByHashName(GetHashValue32("mc messages"))->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/festatememcard", func_00186C98__15cFEStateMemCard);

INCLUDE_ASM("fe/festatememcard", func_00186D60__15cFEStateMemCard);

INCLUDE_ASM("fe/festatememcard", callbackAcknowledgeCardStatusChange__15cFEStateMemCard);
#ifdef SKIP_ASM
// Whether the memory card manager reports a critical error (once mStage is at least 4). The constructor installs it
// as the manager's callbackAcknowledgeCardStatusChange.
bool cFEStateMemCard::callbackAcknowledgeCardStatusChange()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    if (mStage >= 4 && manager->hasCardStatusCriticalError()) {
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatememcard", callbackLoadReady__15cFEStateMemCard);
#ifdef SKIP_ASM
// The card's file list is loaded. The first time through it checks the card has room for the profile (when that
// is missing) and a free directory entry, and reports a full card; later, from stage 4 on, it fetches the title of
// the file at the cursor.
void cFEStateMemCard::callbackLoadReady()
{
    if (mInstance->mFreespaceCheckDone) {
        if (mStage >= 4) {
            cMCOverlayManager* manager = SSXApp->getMCManager();
            manager->mpMemCard->GetTitleString(manager->mFileCursor, mInstance->mTitleString);
        }
        return;
    }
    cMCOverlayManager* manager = SSXApp->getMCManager();
    if (!manager->hasCardStatusCriticalError()) {
        bool noSpace = false;
        cBE::getBE()->getInterface(kInt_Save);
        int filesNeeded = 0;
        int freeSpace = manager->func_002419D8(manager->mSelectedDevice);
        mInstance->mTotalSpaceRequired = 0;
        if (mInstance->mMissingSavedFileTypeFlags & 1) {
            filesNeeded = 1;
            mInstance->mTotalSpaceRequired += manager->mpMemCard->SpaceRequired(cBESaveInterface::getSaveProfileSize());
        }
        if (freeSpace < mInstance->mTotalSpaceRequired ||
            (manager->mpMemCard->GetFreeDirEntries() != -1 && manager->mpMemCard->GetFreeDirEntries() < filesNeeded)) {
            noSpace = true;
        }
        if (noSpace) {
            mInstance->mFreespaceCheckDone = true;
            manager->SetState(kMCOverlay_NoFreeBlocks);
            return;
        }
    }
    mInstance->func_00187270();
}
#endif

INCLUDE_ASM("fe/festatememcard", callbackFileNotFound__15cFEStateMemCard);
#ifdef SKIP_ASM
void cFEStateMemCard::callbackFileNotFound()
{
    mInstance->cancel();
    mInstance->mState = 6;
}
#endif

INCLUDE_ASM("fe/festatememcard", callbackFileChecked__15cFEStateMemCard);
#ifdef SKIP_ASM
void cFEStateMemCard::callbackFileChecked()
{
    cFEMemCard::callbackFileChecked();
    mInstance->func_00187A38();
}
#endif

INCLUDE_ASM("fe/festatememcard", callbackCardsChecked__15cFEStateMemCard);
#ifdef SKIP_ASM
// The card check is done: picks the first device, starts its file check and reads the settings file first.
void cFEStateMemCard::callbackCardsChecked()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    manager->selectDevice(0);
    manager->setSelectedDevice();
    manager->SetState(kMCOverlay_InitFileCheckDevice);
    mStage = 0;
    mInstance->mMissingSavedFileTypeFlags = -1;
    mInstance->mFreespaceCheckDone = false;
    manager->readSetFileType(kMCFileType_Settings);
    mInstance->mType = 2;
}
#endif

INCLUDE_ASM("fe/festatememcard", callbackSysRecheckFile__15cFEStateMemCard);
#ifdef SKIP_ASM
// Starts the file checks over: clears the stage and the missing-file and free-space results, then reads the
// settings file again.
void cFEStateMemCard::callbackSysRecheckFile()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    mStage = 0;
    mInstance->mMissingSavedFileTypeFlags = -1;
    mInstance->mFreespaceCheckDone = false;
    manager->readSetFileType(kMCFileType_Settings);
}
#endif

INCLUDE_ASM("fe/festatememcard", func_00187270__15cFEStateMemCard);

INCLUDE_ASM("fe/festatememcard", func_00187318__15cFEStateMemCard);

INCLUDE_ASM("fe/festatememcard", callbackConfirmNoFreeBlocks__15cFEStateMemCard);
#ifdef SKIP_ASM
// Reports that the memory card has no room for a profile, with the space needed and the card it is for, and offers
// a retry.
void cFEStateMemCard::callbackConfirmNoFreeBlocks()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    cBE::getBE()->getInterface(kInt_Save);
    mInstance->mPopupType = 20;
    int size = manager->mpMemCard->SpaceRequired(cBESaveInterface::getSaveProfileSize());
    unsigned short message[800];
    unsigned short deviceName[16];
    manager->getDeviceNumberString(deviceName, manager->mSelectedDevice);
    sprintf(message, SSXApp->getFELocale()->getString("kT_MEMNoSpaceStartPS2"), deviceName, size);
    mInstance->getPopup(message, false, false, 0, false, false);
    mInstance->mStatusPopup->setButtonText(SSXApp->getFELocale()->getString("kT_MEMOVRetry"), 1);
    mInstance->mStatusPopup->setDefaultButton(1);
}
#endif

INCLUDE_ASM("fe/festatememcard", updateDone__15cFEStateMemCard);

INCLUDE_ASM("fe/festatememcard", onPopupEvent__15cFEStateMemCardP8cUIStateUi);
#ifdef SKIP_ASM
// 99.84%, see docs/problematic_functions.md.
void cFEStateMemCard::onPopupEvent(cUIState* popup, unsigned int event)
{
    cFEMemCard::onPopupEvent(popup, event);
    if (mPopupType == 0x15) {
        cMCOverlayManager* manager = SSXApp->getMCManager();
        manager->selectDevice(0);
        manager->setSelectedDevice();
        if (!(mCard1MissingSavedFileTypeFlags & 2)) {
            func_00187920();
            return;
        }
        if (!(mCard1MissingSavedFileTypeFlags & 1)) {
            func_001877B0();
            return;
        }
        func_00187318();
    } else {
        if (mPopupType == 0xA && event == 0xF) {
            func_00187318();
            return;
        }
        if (mPopupType == 4) {
            func_00187318();
        } else if (event - 0xF < 2 && mPopupType == 0x14) {
            bool cancelled = event != 0x10;
            if (cancelled) {
                cancel();
                SSXApp->getMCManager()->update();
                func_00187270();
            } else {
                mIsRetryPressed = true;
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatememcard", displayStatus__15cFEStateMemCard);

INCLUDE_ASM("fe/festatememcard", func_001877B0__15cFEStateMemCard);

INCLUDE_ASM("fe/festatememcard", func_00187920__15cFEStateMemCard);

INCLUDE_ASM("fe/festatememcard", func_00187A38__15cFEStateMemCard);

INCLUDE_ASM("fe/festatememcard", onInputBegin__15cFEStateMemCardP8cUIInput);
#ifdef SKIP_ASM
bool cFEStateMemCard::onInputBegin(cUIInput* input)
{
    return false;
}
#endif

INCLUDE_RODATA("fe/festatememcard", D_0045DC70);

INCLUDE_RODATA("fe/festatememcard", D_0045DC80);

INCLUDE_RODATA("fe/festatememcard", D_0045DC90);

INCLUDE_RODATA("fe/festatememcard", D_0045DCA8);

INCLUDE_RODATA("fe/festatememcard", D_0045DCC8);

INCLUDE_RODATA("fe/festatememcard", D_0045DCD8);

INCLUDE_RODATA("fe/festatememcard", D_0045DCE8);

INCLUDE_RODATA("fe/festatememcard", D_0045DD00);

