#include "common.h"
#include "fe/festatememcard.h"
#include "main/memcard.h"
#include "main/ssxapp.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithread.h"
#include "ui/uithing.h"
#include "ui/uitext.h"
#include "bx/hashname.h"
#include "be/be.h"
#include "be/beintsavefile.h"
#include "fe/felocale.h"
#include "fe/fepopup.h"
#include "util/bxustr.h"

cFEStateMemCard* cFEStateMemCard::mInstance = 0;
int cFEStateMemCard::mStage = 0;
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A14C0[] = "exclam";
#else
// Retail built fe as unity translation units: mProfileFile (0x004A14B4) shares 8 bytes with festateeventselect's
// "Map". The real build reaches it by its gp offset, and the zero padding after "Map" is its value.
int cFEStateMemCard::mProfileFile = 0;
#endif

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
    manager->RetryToInit(true);
    manager->PollForNoCard(true);
    manager->PollForUnformatted(true);
    manager->callbackLoadReady = callbackLoadReady;
    manager->callbackFileNotFound = callbackFileNotFound;
    manager->callbackFileChecked = callbackFileChecked;
    manager->callbackSysRecheckFile = callbackSysRecheckFile;
    manager->callbackCardsChecked = callbackCardsChecked;
    manager->callbackConfirmFormat = showNotFormatted;
    manager->callbackConfirmNoCards = showNoCardAtStart;
    manager->callbackAcknowledgeCardStatusChange = callbackAcknowledgeCardStatusChange;
    manager->callbackConfirmNoFreeBlocks = callbackConfirmNoFreeBlocks;
    manager->ShowCardChangeNotify(false);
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
    return cUIThing::kDEFAULTFRAMEJUMP;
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

INCLUDE_ASM("fe/festatememcard", showNotFormatted__15cFEStateMemCard);
#ifdef SKIP_ASM
// Reports that the selected card is not formatted, naming the card.
void cFEStateMemCard::showNotFormatted()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    unsigned short message[800];
    unsigned short deviceName[16];
    manager->getDeviceNumberString(deviceName, manager->mSelectedDevice);
    sprintf(message, SSXApp->getFELocale()->getString("kT_MEMOVNotFormattedPS2"), deviceName);
    mInstance->mPopupType = 4;
    mInstance->getPopup(message, true, true, 0, false, false);
}
#endif

INCLUDE_ASM("fe/festatememcard", showNoCardAtStart__15cFEStateMemCard);
#ifdef SKIP_ASM
// Reports that no memory card was found at start up, with the space a profile needs, and offers to continue or
// retry.
void cFEStateMemCard::showNoCardAtStart()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    unsigned short deviceName[16];
    unsigned short message[800];
    manager->getDeviceNumberString(deviceName, manager->mSelectedDevice);
    cBE::getBE()->getInterface(kInt_Save);
    int size = manager->mpMemCard->SpaceRequired(cBESaveInterface::getSaveProfileSize());
    sprintf(message, SSXApp->getFELocale()->getString("kT_MEMFENotDetectedStartUpPS2"), deviceName, size);
    mInstance->mPopupType = 9;
    mInstance->getPopup(message, false, false, 0, false, false);
    mInstance->mStatusPopup->setButtonText(SSXApp->getFELocale()->getString("kT_CMNYes"), 0);
    mInstance->mStatusPopup->setButtonText(SSXApp->getFELocale()->getString("kT_MEMOVRetry"), 1);
    mInstance->mStatusPopup->setDefaultButton(1);
}
#endif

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
        int freeSpace = manager->GetFreeSpace(manager->mSelectedDevice);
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
    mInstance->terminateFreeSpaceCheck();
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
    mInstance->updateFreeSpaceCheckState();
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

INCLUDE_ASM("fe/festatememcard", terminateFreeSpaceCheck__15cFEStateMemCard);
#ifdef SKIP_ASM
// With the card checks done, goes to whichever of card 1's two missing files is next, or finishes.
void cFEStateMemCard::terminateFreeSpaceCheck()
{
    mFreespaceCheckDone = true;
    cMCOverlayManager* manager = SSXApp->getMCManager();
    if (!(mCard1MissingSavedFileTypeFlags & 2)) {
        manager->selectDevice(0);
        manager->setSelectedDevice();
        startSettingsRead();
    } else if (!(mCard1MissingSavedFileTypeFlags & 1)) {
        manager->selectDevice(0);
        manager->setSelectedDevice();
        startProfileRead();
    } else {
        exitScreen();
    }
}
#endif

INCLUDE_ASM("fe/festatememcard", exitScreen__15cFEStateMemCard);
#ifdef SKIP_ASM
// Ends the screen (state 6), starting the front end load the first time.
void cFEStateMemCard::exitScreen()
{
    mState = 6;
    if (!mIsDone) {
        SSXApp->startFELoad();
    }
    mIsDone = true;
}
#endif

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
#ifdef SKIP_ASM
void cFEStateMemCard::updateDone()
{
    if (!mIsDone) {
        cMCOverlayManager* manager = SSXApp->getMCManager();
        if (!manager->isCardStatusErrorUnacknowledged()) {
            if (mStage == 4 && !(mCard1MissingSavedFileTypeFlags & 1)) {
                manager->ReturnToDevSelectScreen();
                startProfileRead();
            } else {
                exitScreen();
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatememcard", onPopupEvent__15cFEStateMemCardP8cUIStateUi);
#ifdef SKIP_ASM
// The popup type local is reused for the retry flag's 1, as in DevvyDont's body.
void cFEStateMemCard::onPopupEvent(cUIState* popup, unsigned int event)
{
    cFEMemCard::onPopupEvent(popup, event);
    int type = mPopupType;
    if (type == 0x15) {
        cMCOverlayManager* manager = SSXApp->getMCManager();
        manager->selectDevice(0);
        manager->setSelectedDevice();
        if (!(mCard1MissingSavedFileTypeFlags & 2)) {
            startSettingsRead();
            return;
        }
        if (!(mCard1MissingSavedFileTypeFlags & 1)) {
            startProfileRead();
            return;
        }
        exitScreen();
    } else {
        if (type == 0xA && event == 0xF) {
            exitScreen();
            return;
        }
        if (mPopupType == 4) {
            exitScreen();
        } else if (event - 0xF < 2 && mPopupType == 0x14) {
            bool cancelled = event != 0x10;
            if (cancelled) {
                cancel();
                SSXApp->getMCManager()->update();
                terminateFreeSpaceCheck();
            } else {
                type = 1;
                mIsRetryPressed = type;
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatememcard", displayStatus__15cFEStateMemCard);
#ifdef SKIP_ASM
// Shows the manager's message while it is loading or checking the card, and hides the text otherwise.
void cFEStateMemCard::displayStatus()
{
    cUIText* text = static_cast<cUIText*>(mInstance->mpScreen->getObjectByHashName(GetHashValue32("mc messages")));
    cMCOverlayManager* manager = SSXApp->getMCManager();
    tMCOverlayManagerState state = manager->GetState();

    if (state == kMCOverlay_LoadStart || state == kMCOverlay_LoadClosing || state == kMCOverlay_LoadProgress ||
        state == kMCOverlay_LoadDoneWait || state == kMCOverlay_InitCardsCheck ||
        state == kMCOverlay_InitCardsCheckDone || state == kMCOverlay_InitFileCheck ||
        state == kMCOverlay_InitFileCheckWait || state == kMCOverlay_InitFileCheckDevice ||
        state == kMCOverlay_InitFileCheckDone || state == kMCOverlay_CheckCardsWait ||
        state == kMCOverlay_CheckCards || state == kMCOverlay_ReadingCard) {
        unsigned short message[800];
        manager->GetMessage(message, 800);
        text->setUnicodeStringWrap(message);
        text->setVisible(true);
    } else {
        text->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/festatememcard", startProfileRead__15cFEStateMemCard);
#ifdef SKIP_ASM
// Starts loading the chosen profile file (stage 5), with the loading animation.
void cFEStateMemCard::startProfileRead()
{
    mStage = 5;
    mInstance->mState = 5;
    cBE::getBE()->getInterface(kInt_Save);
    cMCOverlayManager* manager = SSXApp->getMCManager();
    mInstance->mType = 0;
    mStage = 5;
    manager->readSetSize(cBESaveInterface::getSaveProfileSize());
    manager->readSetFileType(kMCFileType_Profile);
    manager->mFileCursor = mProfileFile;
    mInstance->mSlot = mProfileFile;
    mInstance->mType = 0;
    manager->SetState(kMCOverlay_InitFileCheckWait);
    unsigned short fileName[20];
    unsigned short deviceName[16];
    unsigned short format[8];
    manager->getFileName(kMCFileType_Profile, fileName, 20);
    strcpy(format, "%s-%s*");
    getProductCode(deviceName, 16);
    sprintf(mInstance->mFileName, format, deviceName, fileName);
    mInstance->SetLoadPressed(true);
    mInstance->mIsProcessing = true;
    cUIThing* exclam = mInstance->mpScreen->getObjectByHashName(GetHashValue32("exclam"));
    if (exclam) {
        cUIAnimation* anim = mInstance->mpEngine->getAnimBank()->getAnimationByHashName(GetHashValue32("@loadanim"));
        if (anim) {
            exclam->playAnimation(anim, 9, 0, false);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatememcard", startSettingsRead__15cFEStateMemCard);
#ifdef SKIP_ASM
// Starts loading the save game file (stage 4), with the loading animation.
void cFEStateMemCard::startSettingsRead()
{
    mStage = 4;
    mInstance->mState = 5;
    cBE::getBE()->getInterface(kInt_Save);
    cMCOverlayManager* manager = SSXApp->getMCManager();
    mInstance->mType = 2;
    mInstance->mSlot = 0;
    manager->readSetSize(cBESaveInterface::getSaveGameSize());
    manager->readSetFileType(kMCFileType_Settings);
    manager->SetState(kMCOverlay_InitFileCheckWait);
    mInstance->mType = 2;
    cUIThing* exclam = mInstance->mpScreen->getObjectByHashName(GetHashValue32("exclam"));
    if (exclam) {
        cUIAnimation* anim = mInstance->mpEngine->getAnimBank()->getAnimationByHashName(GetHashValue32("@loadanim"));
        if (anim) {
            exclam->playAnimation(anim, 9, 0, false);
        }
    }
    mInstance->SetLoadPressed(true);
    mInstance->mIsProcessing = true;
}
#endif

INCLUDE_ASM("fe/festatememcard", updateFreeSpaceCheckState__15cFEStateMemCard);
#ifdef SKIP_ASM
// Steps the card's file checks (settings, profile, replay), clearing each file's missing flag when the card has
// one, and keeps card 1's result.
void cFEStateMemCard::updateFreeSpaceCheckState()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    cMemCard* memCard = manager->mpMemCard;
    if (manager->hasCardStatusCriticalError()) {
        mStage = 3;
    }
    switch (mStage) {
    case 0:
        if (memCard->GetNumFiles()) {
            mMissingSavedFileTypeFlags &= ~2;
        }
        manager->readSetFileType(kMCFileType_Profile);
        manager->SetState(kMCOverlay_InitFileCheck);
        mStage++;
        mType = 0;
        break;
    case 1:
        if (memCard->GetNumFiles()) {
            mMissingSavedFileTypeFlags &= ~1;
        }
        if (manager->mSelectedDevice == 0) {
            mProfileFile = manager->mpMemCard->GetLastSavedFile();
            if (mProfileFile == -1) {
                mProfileFile = 0;
            }
        }
        manager->readSetFileType(kMCFileType_Replay);
        manager->SetState(kMCOverlay_InitFileCheck);
        mStage++;
        mType = 1;
        break;
    case 2:
        if (memCard->GetNumFiles()) {
            mMissingSavedFileTypeFlags &= ~4;
        }
        mStage++;
    case 3:
        if (manager->mSelectedDevice == 0) {
            mCard1MissingSavedFileTypeFlags = mMissingSavedFileTypeFlags;
        }
        mFreespaceCheckDone = false;
        break;
    }
}
#endif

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

