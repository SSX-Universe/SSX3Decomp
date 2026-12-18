#include "common.h"
#include "bx/memman.h"
#include "main/ssxapp.h"
#include "main/memcard.h"
#include "fe/fememcard.h"
#include "ui/uitext.h"
#include "ui/uimenu.h"
#include "ui/uistatestack.h"
#include "util/bxustr.h"
#include "ui/uiinput.h"
#include "ui/uithread.h"
#include "fe/fepopup.h"
#include "fe/felocale.h"
#include "bx/hashname.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "main/game.h"
#include "replay/replay.h"
#include "be/be.h"
#include "be/beintsavefile.h"
#include "be/beintoption.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"
#include "sound/musicsys.h"
#include "sound/bankmanager.h"
#include "realmem.h"
#include "util/bxustr.h"
#include "fe/felocale.h"

cFEMemCard* cFEMemCard::mInstance = 0;
#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2030[] = "off";
char D_004A2038[] = "on";
#endif

INCLUDE_ASM("fe/fememcard", __10cFEMemCardP9cUIEnginei12tOVStateEnum);
#ifdef SKIP_ASM
cFEMemCard::cFEMemCard(cUIEngine* pEngine, int iType, tOVStateEnum eOVState) : cOVState(pEngine, eOVState)
{
    initFEMemCard(iType);
}
#endif

INCLUDE_ASM("fe/fememcard", __10cFEMemCardP9cUIEnginei);
#ifdef SKIP_ASM
cFEMemCard::cFEMemCard(cUIEngine* pEngine, int iType) : cOVState(pEngine, kOVSTATE_NULL)
{
    initFEMemCard(iType);
}
#endif

INCLUDE_ASM("fe/fememcard", _$_10cFEMemCard);
#ifdef SKIP_ASM
cFEMemCard::~cFEMemCard()
{
    mInstance = 0;
}
#endif

INCLUDE_ASM("fe/fememcard", onWidgetMenu__10cFEMemCardP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEMemCard::onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index)
{
    switch (Event) {
    case cUIMenu::kONOPTION:
    case cUIMenu::kONMISC:
        return cUIThing::kDEFAULTFRAMEJUMP;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/fememcard", initFEMemCard__10cFEMemCardi);
#ifdef SKIP_ASM
// Hooks the screen up to the memory card manager, resets its state and builds the name for a new file.
void cFEMemCard::initFEMemCard(int iType)
{
    mInstance = this;
    mState = 0;
    mScreenStatus = 0;
    cMCOverlayManager* manager = SSXApp->getMCManager();
    manager->callbackWriteStart = writeStart;
    manager->callbackReadStart = readStart;
    manager->callbackWriteEnd = writeDone;
    manager->callbackReadEnd = readDone;
    manager->callbackIsCancelPressed = isCancelPressed;
    manager->callbackIsDeletePressed = isDeletePressed;
    manager->callbackIsSavePressed = isSavePressed;
    manager->callbackIsOverwritePressed = isOWPressed;
    manager->callbackIsDeviceSelected = isDeviceSelected;
    manager->callbackIsLoadPressed = isLoadPressed;
    manager->callbackIsNextDevicePressed = isNextMCPressed;
    manager->callbackIsPrevDevicePressed = isPrevMCPressed;
    manager->callbackIsRetryPressed = callbackIsRetryPressed;
    manager->callbackWriteUpdate = callbackWriteUpdate;
    manager->callbackConfirmOverwrite = cFEMemCard::callbackConfirmOverwrite;
    manager->callbackFileCorrupt = callbackFileCorrupt;
    manager->callbackReadUpdate = callbackReadUpdate;
    manager->callbackIsFormatPressed = isFormatPressed;
    manager->callbackConfirmFormat = callbackConfirmFormat;
    manager->callbackConfirmFormatDone = callbackConfirmFormatDone;
    manager->callbackConfirmFormatFail = callbackConfirmFormatFail;
    manager->callbackConfirmDelete = callbackConfirmDelete;
    manager->callbackFileNotFound = callbackFileNotFound;
    manager->callbackReadSuccess = callbackReadSuccess;
    manager->callbackConfirmLoadFailed = callbackConfirmLoadFailed;
    manager->callbackConfirmNoCards = callbackConfirmNoCards;
    manager->callbackConfirmInvalidCard = callbackConfirmInvalidCard;
    manager->callbackConfirmSaveFailed = callbackConfirmSaveFailed;
    manager->callbackSaveSuccess = callbackSaveSuccess;
    manager->callbackConfirmSaveTooBig = callbackConfirmSaveTooBig;
    manager->callbackDeleteDone = callbackDeleteDone;
    manager->callbackDeleteFailed = callbackDeleteFailed;
    manager->callbackSaveFileCorrupt = callbackSaveFileCorrupt;
    manager->callbackCardsChecked = callbackCardsChecked;
    manager->callbackFileChecked = callbackFileChecked;
    manager->callbackDisplayNoFiles = callbackDisplayNoFiles;
    manager->callbackDisplayNoCards = callbackDisplayNoCards;
    manager->callbackConfirmNoFreeBlocks = callbackConfirmNoFreeBlocks;
    manager->callbackFileExists = callbackFileExists;
    manager->callbackCardChanged = callbackCardChanged;
    mPopupType = 25;
    mIsProcessing = false;
    mIsDone = false;
    mIsLoadWait = false;
    mIsLoadDoneOK = false;
    mIsInvalidConfirmed = false;
    mType = iType;
    mSlot = 0;
    mPlayerIdx = 0;
    mIsManagerStarted = false;
    mIsSavePressed = false;
    mIsDeletePressed = false;
    mIsCancelPressed = false;
    mIsFormatPressed = false;
    mIsRetryPressed = false;
    mIsOverwriteOK = false;
    mIsLoadPressed = false;
    mDoNextMemCard = false;
    mDoPrevMemCard = false;
    mLoadBEData = false;
    mAutoLoadOn = false;
    mAutoSaveOn = false;
    mFirstCheck = false;
    mIsStatusPopupOn = false;
    mStatusPopup = 0;
    mLastSelectedDevice = 0;
    mProcessingKeyboard = false;
    mpKeyboard = 0;
    mDeleteButtonActive = false;
    mMainButtonActive = false;
    mBufferState = keBufferState_Invalid;
    mpStartReadBuffer = 0;
    mpReadBuffer = 0;
    mIsReplayAlloc = false;
    mTitleString[0] = 0;
    manager->ManagerGainState();
    cBE::getBE()->getInterface(kInt_Save);
    if (mType == 2) {
        int size = cBESaveInterface::getSaveGameSize();
        manager->writeSetSize(size);
        manager->readSetSize(size);
        manager->readSetFileType(kMCFileType_Settings);
    } else if (mType == 1) {
        manager->writeSetSize(0x80000);
        manager->readSetSize(0x80000);
        manager->readSetFileType(kMCFileType_Replay);
    } else {
        int size = cBESaveInterface::getSaveProfileSize();
        manager->writeSetSize(size);
        manager->readSetSize(size);
        manager->readSetFileType(kMCFileType_Profile);
    }
    unsigned short name[256];
    unsigned short prefix[256];
    unsigned short format[256];
    manager->getFileName(manager->mFileType, name, 256);
    strcpy(format, "%s-%s*");
    getProductCode(prefix, 256);
    sprintf(mFileName, format, prefix, name);
}
#endif

INCLUDE_ASM("fe/fememcard", onDestroyScreen__10cFEMemCard);
#ifdef SKIP_ASM
// Releases the save buffers and shuts down the memory card overlay.
void cFEMemCard::onDestroyScreen()
{
    cBESaveInterface* save = static_cast<cBESaveInterface*>(cBE::getBE()->getInterface(kInt_Save));
    if (mType == 1 && mBufferState == keBufferState_ReplayExternal && !mIsLoadDoneOK) {
        save->releaseReplayBuffer();
        mpStartReadBuffer = 0;
        mpReadBuffer = 0;
        mBufferState = keBufferState_Invalid;
    }
    save->releaseBuffer();
    cMCOverlayManager* manager = SSXApp->getMCManager();
    if (manager->mpMemCard) {
        manager->cleanUp();
        manager->ManagerLoseState();
        manager->purge();
    }
    if (mBufferState == keBufferState_Valid) {
        mBufferState = keBufferState_Invalid;
        delete[] mpStartReadBuffer;
        mpStartReadBuffer = 0;
        mpReadBuffer = 0;
    }
    cOVState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/fememcard", writeStart__10cFEMemCard);
#ifdef SKIP_ASM
// Writes the settings, replay or profile file, then shows the memory card manager message.
void cFEMemCard::writeStart()
{
    unsigned short name[65];
    unsigned short path[65];
    unsigned short prefix[256];
    unsigned short replayFormat[256];
    unsigned short profileFormat[256];
    cMCOverlayManager* manager = SSXApp->getMCManager();
    if (mInstance->mType == 2) {
        manager->SettingsWriteStart();
    } else if (mInstance->mType == 1) {
        cReplay* replay = SSXApp->getGame()->getReplay();
        mInstance->mIsReplayAlloc = true;
        replay->initSave();
        int size = cBE::getBE()->getDataSize();
        mInstance->createReadBuffer(size);
        cBE::getBE()->writeToData(mInstance->mpStartReadBuffer);
        manager->getFileName(kMCFileType_Replay, name, 65);
        strcpy(replayFormat, "%s-%s%04d");
        getProductCode(prefix, 256);
        sprintf(path, replayFormat, prefix, name, manager->mFileCursor + 1);
        manager->WriteFile(path, mInstance->mpStartReadBuffer, size);
    } else {
        cMCOverlayManager* profileManager = SSXApp->getMCManager();
        cBESaveInterface* save = static_cast<cBESaveInterface*>(cBE::getBE()->getInterface(kInt_Save));
        char* data = save->generateSaveProfile(mInstance->mPlayerIdx);
        int size = cBESaveInterface::getSaveProfileSize();
        profileManager->getFileName(kMCFileType_Profile, name, 65);
        strcpy(profileFormat, "%s-%s%04d");
        getProductCode(prefix, 256);
        sprintf(path, profileFormat, prefix, name, profileManager->mFileCursor + 1);
        profileManager->WriteFile(path, data, size);
    }
    if (!mInstance->mIsStatusPopupOn && !mInstance->mAutoSaveOn) {
        mInstance->mPopupType = 22;
        unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[800];
        manager->GetMessage(message, 800);
        mInstance->getPopup(message, true, true, 0, false, true);
        mInstance->mIsStatusPopupOn = true;
        if (message != 0) {
            delete[] message;
        }
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackReadUpdate__10cFEMemCardi);
#ifdef SKIP_ASM
// Checks a loaded replay file back end data, then hands the memory card manager the next block (type 1).
bool cFEMemCard::callbackReadUpdate(int size)
{
    if (mInstance->mType == 1) {
        if (mInstance->mLoadBEData) {
            mInstance->mLoadBEData = false;
            char* data = mInstance->mpReadBuffer;
            int crc = MEM_crc16(mInstance->mpReadBuffer, cBE::getBE()->getDataSize() - 4, 0xFBEA);
            mInstance->mpReadBuffer += cBE::getBE()->getDataSize() - 4;
            int savedCrc = 0;
            memcpy(&savedCrc, mInstance->mpReadBuffer, sizeof(savedCrc));
            mInstance->mpReadBuffer += 4;
            if (crc != savedCrc) {
                cBESaveInterface* save = static_cast<cBESaveInterface*>(cBE::getBE()->getInterface(kInt_Save));
                save->releaseReplayBuffer();
                mInstance->mpStartReadBuffer = 0;
                mInstance->mpReadBuffer = 0;
                mInstance->mBufferState = keBufferState_Invalid;
                return false;
            }
            gResetProfilesOnGainFocus = true;
            cBE::getBE()->readFromData(data);
        }
        if (size > 0) {
            if (size > 0x4000) {
                size = 0x4000;
            }
            SSXApp->getMCManager()->ReadData(mInstance->mpReadBuffer, size);
            mInstance->mpReadBuffer += size;
        }
    }
    return true;
}
#endif

INCLUDE_ASM("fe/fememcard", callbackWriteUpdate__10cFEMemCardi);
#ifdef SKIP_ASM
// Hands the memory card manager the next block of a replay being saved (type 1).
bool cFEMemCard::callbackWriteUpdate(int size)
{
    if (mInstance->mType == 1) {
        cMCOverlayManager* manager = SSXApp->getMCManager();
        tReplayMemCardBlock* block;
        if (SSXApp->getGame()->getReplay()->getSaveData(&block, size)) {
            manager->WriteData(reinterpret_cast<char*>(block), size);
            return true;
        }
        return false;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/fememcard", readStart__10cFEMemCard);
#ifdef SKIP_ASM
// Starts reading the highlighted file into the buffer that matches the screen's type.
void cFEMemCard::readStart()
{
    cBESaveInterface* save = static_cast<cBESaveInterface*>(cBE::getBE()->getInterface(kInt_Save));
    cMCOverlayManager* manager = SSXApp->getMCManager();
    mInstance->mIsLoadWait = true;
    mInstance->mIsLoadDoneOK = false;
    manager->mFileCursor = mInstance->mSlot;
    switch (mInstance->mType) {
    case 2: {
        int size = cBESaveInterface::getSaveGameSize();
        mInstance->createReadBuffer(size);
        manager->readFile(mInstance->mSlot, mInstance->mpReadBuffer, size);
        break;
    }
    case 1:
        mInstance->mBufferState = keBufferState_ReplayExternal;
        mInstance->mpStartReadBuffer = mInstance->mpReadBuffer = save->getReplayBuffer();
        manager->readFile(mInstance->mSlot, mInstance->mpReadBuffer, cBE::getBE()->getDataSize());
        mInstance->mLoadBEData = true;
        break;
    case 0: {
        int size = cBESaveInterface::getSaveProfileSize();
        mInstance->createReadBuffer(size);
        manager->readFile(mInstance->mSlot, mInstance->mpReadBuffer, size);
        break;
    }
    }
}
#endif

INCLUDE_ASM("fe/fememcard", writeDone__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::writeDone() {}
#endif

INCLUDE_ASM("fe/fememcard", readDone__10cFEMemCard);
#ifdef SKIP_ASM
// Unpacks a loaded file, applying the saved sound settings, then frees the read buffer.
bool cFEMemCard::readDone()
{
    cBESaveInterface* save = static_cast<cBESaveInterface*>(cBE::getBE()->getInterface(kInt_Save));
    switch (mInstance->mType) {
    case 2:
        if (!save->loadSaveGame(mInstance->mpReadBuffer)) {
            return false;
        }
        if (cAudioInterface::bxAudio()) {
            cBEOptionInterface* options = static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(kInt_Option));
            setSoundMode(options->getOptions().iSoundMode);
            cAudioInterface::bxAudio()->SetMusicVolume(options->getOptions().iRadioBigVolume);
            cAudioInterface::bxAudio()->SetSFXVolume(options->getOptions().iSFXVolume);
            cAudioInterface::bxAudio()->SetCharacterVolume(options->getOptions().iCharVolume);
            cAudioInterface::bxAudio()->SetUseDJSpeech(options->getOptions().iUseDJSpeech);
            cAudioInterface::bxAudio()->SetArcadeSFX(options->getOptions().iUseArcadeSFX);
        }
        break;
    case 0:
        if (!save->loadSaveProfile(mInstance->mpReadBuffer, mInstance->mPlayerIdx)) {
            return false;
        }
        break;
    case 1:
        break;
    }
    if (mInstance->mBufferState == keBufferState_Valid) {
        delete[] mInstance->mpStartReadBuffer;
        mInstance->mpReadBuffer = 0;
        mInstance->mpStartReadBuffer = 0;
        mInstance->mBufferState = keBufferState_Invalid;
    }
    return true;
}
#endif

INCLUDE_ASM("fe/fememcard", setSoundMode__10cFEMemCardUi);
#ifdef SKIP_ASM
// Same speaker-mode switch as cFEStateOptionsSound::setSoundMode.
void cFEMemCard::setSoundMode(unsigned int mode)
{
    int audioMode;
    switch (mode) {
    case 1:
        audioMode = 2;
        break;
    case 2:
        audioMode = 0;
        break;
    case 3:
        audioMode = 3;
        break;
    case 0:
    default:
        audioMode = 1;
        break;
    }
    if (cAudioInterface::bxAudio()->GetStreamSys()->SetMode(static_cast<eSOUNDDEF_MODE>(audioMode))
        == keSOUNDMANAGER_SETMODE_RESTART) {
        float music = cAudioInterface::bxAudio()->GetMusicVolume();
        float sfx = cAudioInterface::bxAudio()->GetSFXVolume();
        float character = cAudioInterface::bxAudio()->GetCharacterVolume();
        bool useDJSpeech = cAudioInterface::bxAudio()->mUseDJSpeech;
        bool arcade = cAudioInterface::bxAudio()->mArcadeSFX;
        int unknown = cAudioInterface::bxAudio()->GetMusicSys()->mLastEvent;
        cAudioInterface::bxAudio()->FrontEndPurge();
        SSXAUDIO_DeInit();
        SSXAUDIO_Init(audioMode);
        cAudioInterface::bxAudio()->SetMusicVolume(static_cast<int>(music));
        cAudioInterface::bxAudio()->SetSFXVolume(static_cast<int>(sfx));
        cAudioInterface::bxAudio()->SetCharacterVolume(static_cast<int>(character));
        cAudioInterface::bxAudio()->SetUseDJSpeech(useDJSpeech);
        cAudioInterface::bxAudio()->SetArcadeSFX(arcade);
        cAudioInterface::bxAudio()->FrontEndLoad();
        cAudioInterface::bxAudio()->GetMusicSys()->MUSIC_EventIfChanged(unknown);
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackSaveSuccess__10cFEMemCard);
#ifdef SKIP_ASM
// After a save: says it's done and offers to continue, or just leaves during an auto save.
void cFEMemCard::callbackSaveSuccess()
{
    mInstance->exitSave();
    mInstance->mIsOverwriteOK = false;
    if (!mInstance->mAutoSaveOn) {
        unsigned short* message = SSXApp->getFELocale()->getString("kT_MEMOVSaveDone");
        mInstance->mPopupType = 5;
        mInstance->getPopup(message, true, false, 0, false, false);
        unsigned short* button = SSXApp->getFELocale()->getString("kT_CMNContinue");
        mInstance->mStatusPopup->setButtonText(button, 0);
    } else {
        mInstance->exit();
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackReadSuccess__10cFEMemCard);
#ifdef SKIP_ASM
// After a load: says it is done and offers to continue, or just leaves during an auto load.
void cFEMemCard::callbackReadSuccess()
{
    mInstance->SetLoadPressed(false);
    mInstance->mIsLoadDoneOK = true;
    mInstance->mIsProcessing = false;
    if (!mInstance->mAutoLoadOn) {
        unsigned short* message = SSXApp->getFELocale()->getString("kT_MEMOVLoadDone");
        mInstance->mPopupType = 6;
        mInstance->getPopup(message, true, false, 0, false, false);
        unsigned short* button = SSXApp->getFELocale()->getString("kT_CMNContinue");
        mInstance->mStatusPopup->setButtonText(button, 0);
    } else {
        mInstance->exit();
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackConfirmOverwrite__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::callbackConfirmOverwrite()
{
    unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[800];
    cMCOverlayManager* manager = SSXApp->getMCManager();
    unsigned short title[40];
    manager->mpMemCard->GetTitleString(manager->mFileCursor, title);
    sprintf(message, SSXApp->getFELocale()->getString("kT_MEMOVOverWriteFile"), title);
    mInstance->mPopupType = 1;
    mInstance->getPopup(message, false, false, 0, true, false);
    if (message != 0) {
        delete[] message;
    }
}
#endif

INCLUDE_ASM("fe/fememcard", confirmLoad__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::confirmLoad()
{
    unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[1000];
    strcpy(message, SSXApp->getFELocale()->getString("kT_POPUP200CreateEdit"));
    mInstance->mPopupType = 2;
    mInstance->getPopup(message, false, false, 0, false, false);
    mInstance->mStatusPopup->setDefaultButton(1);
    if (message != 0) {
        delete[] message;
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackConfirmLoadFailed__10cFEMemCard);
#ifdef SKIP_ASM
// Reports that loading failed, naming the memory card.
void cFEMemCard::callbackConfirmLoadFailed()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[1000];
    unsigned short deviceName[256];
    manager->getDeviceNumberString(deviceName, manager->mSelectedDevice);
    sprintf(message, SSXApp->getFELocale()->getString("kT_MEMOVLoadFailedPS2NGC"), deviceName);
    mInstance->mPopupType = 10;
    mInstance->getPopup(message, true, false, 0, false, false);
    mInstance->mStatusPopup->setButtonText(SSXApp->getFELocale()->getString("kT_CMNContinue"), 0);
    if (message != 0) {
        delete[] message;
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackConfirmSaveFailed__10cFEMemCard);
#ifdef SKIP_ASM
// Reports that saving failed, naming the memory card.
void cFEMemCard::callbackConfirmSaveFailed()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[1000];
    mInstance->mPopupType = 11;
    unsigned short deviceName[256];
    manager->getDeviceNumberString(deviceName, manager->mSelectedDevice);
    sprintf(message, SSXApp->getFELocale()->getString("kT_MEMOVSaveFailed"), deviceName);
    mInstance->getPopup(message, true, false, 0, false, false);
    mInstance->mStatusPopup->setButtonText(SSXApp->getFELocale()->getString("kT_CMNContinue"), 0);
    if (message != 0) {
        delete[] message;
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackConfirmNoCards__10cFEMemCard);
#ifdef SKIP_ASM
// Reports that there is no memory card: a continue button during a save, delete or load, else retry and cancel.
void cFEMemCard::callbackConfirmNoCards()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[1000];
    unsigned short deviceName[256];
    manager->getDeviceNumberString(deviceName, manager->mSelectedDevice);
    sprintf(message, SSXApp->getFELocale()->getString("kT_MEMOVNotDetectedPS2"), deviceName);
    mInstance->mPopupType = 9;
    if (!manager->isInSaveOperation() && !manager->isInDeleteOperation() && !manager->isInLoadOperation()) {
        mInstance->getPopup(message, false, false, 0, false, false);
        mInstance->mStatusPopup->setButtonText(SSXApp->getFELocale()->getString("kT_MEMOVRetry"), 1);
        mInstance->mStatusPopup->setDefaultButton(1);
        mInstance->mStatusPopup->setButtonText(SSXApp->getFELocale()->getString("kT_BTNCancel"), 0);
    } else {
        mInstance->getPopup(message, true, false, 0, false, false);
        mInstance->mStatusPopup->setButtonText(SSXApp->getFELocale()->getString("kT_CMNContinue"), 0);
    }
    if (message != 0) {
        delete[] message;
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackFileCorrupt__10cFEMemCard);
#ifdef SKIP_ASM
// Reports a corrupt file, naming the memory card.
void cFEMemCard::callbackFileCorrupt()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[1000];
    unsigned short deviceName[256];
    manager->getDeviceNumberString(deviceName, manager->mSelectedDevice);
    unsigned short title[256];
    manager->mpMemCard->GetTitleString(manager->mFileCursor, title);
    mInstance->mPopupType = 12;
    sprintf(message, SSXApp->getFELocale()->getString("kT_MEMOVGameCorruptPS2"), deviceName);
    mInstance->getPopup(message, true, false, 0, true, false);
    mInstance->mStatusPopup->setButtonText(SSXApp->getFELocale()->getString("kT_CMNContinue"), 0);
    if (message != 0) {
        delete[] message;
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackSaveFileCorrupt__10cFEMemCard);
#ifdef SKIP_ASM
// Shows the "corrupt save file" message, naming the memory card it is on.
void cFEMemCard::callbackSaveFileCorrupt()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[1000];
    unsigned short deviceName[256];
    manager->getDeviceNumberString(deviceName, manager->mSelectedDevice);
    mInstance->mPopupType = 13;
    sprintf(message, SSXApp->getFELocale()->getString("kT_MEMCorruptSavePS2"), deviceName);
    mInstance->getPopup(message, false, false, 0, true, false);
    mInstance->mStatusPopup->setDefaultButton(1);
    if (message != 0) {
        delete[] message;
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackFileNotFound__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::callbackFileNotFound()
{
    mInstance->cancel();
    mInstance->mIsCancelPressed = false;
    cMCOverlayManager* manager = SSXApp->getMCManager();
    manager->SetState(kMCOverlay_LoadFailed);
    manager->SetAction(kMCOVAction_LoadSave);
}
#endif

INCLUDE_ASM("fe/fememcard", callbackConfirmFormat__10cFEMemCard);
#ifdef SKIP_ASM
// Asks whether to format the memory card, naming it.
void cFEMemCard::callbackConfirmFormat()
{
    unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[1000];
    unsigned short deviceName[256];
    cMCOverlayManager* manager = SSXApp->getMCManager();
    manager->getDeviceNumberString(deviceName, manager->mSelectedDevice);
    sprintf(message, SSXApp->getFELocale()->getString("kT_MEMFormatCardPS2"), deviceName);
    mInstance->mPopupType = 14;
    mInstance->getPopup(message, false, false, 0, true, false);
    mInstance->mStatusPopup->setDefaultButton(1);
    if (message != 0) {
        delete[] message;
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackConfirmFormatDone__10cFEMemCard);
#ifdef SKIP_ASM
// Tells the player the format worked.
void cFEMemCard::callbackConfirmFormatDone()
{
    unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[1000];
    SSXApp->getMCManager();
    strcpy(message, SSXApp->getFELocale()->getString("kT_MEMOVFormatComplete"));
    mInstance->mPopupType = 16;
    mInstance->getPopup(message, true, false, 0, false, false);
    unsigned short* text = SSXApp->getFELocale()->getString("kT_CMNContinue");
    mInstance->mStatusPopup->setButtonText(text, 0);
    if (message != 0) {
        delete[] message;
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackConfirmFormatFail__10cFEMemCard);
#ifdef SKIP_ASM
// Reports that the format failed, naming the memory card.
void cFEMemCard::callbackConfirmFormatFail()
{
    unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[1000];
    cMCOverlayManager* manager = SSXApp->getMCManager();
    unsigned short deviceName[256];
    manager->getDeviceNumberString(deviceName, manager->mSelectedDevice);
    unsigned short* format = SSXApp->getFELocale()->getString("kT_MEMFEFormatFailed");
    sprintf(message, format, deviceName);
    mInstance->mPopupType = 17;
    mInstance->getPopup(message, true, false, 0, false, false);
    unsigned short* continueText = SSXApp->getFELocale()->getString("kT_CMNContinue");
    mInstance->mStatusPopup->setButtonText(continueText, 0);
    if (message != 0) {
        delete[] message;
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackConfirmDelete__10cFEMemCard);
#ifdef SKIP_ASM
// Asks whether to delete the highlighted file, or backs out if there are no files.
void cFEMemCard::callbackConfirmDelete()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    if (manager->mpMemCard->GetNumFiles() > 0) {
        unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[1000];
        mInstance->mPopupType = 3;
        unsigned short title[256];
        manager->mpMemCard->GetTitleString(manager->mFileCursor, title);
        sprintf(message, SSXApp->getFELocale()->getString("kT_MEMConfirmDeletePS2"), title);
        mInstance->getPopup(message, false, false, 0, true, false);
        mInstance->mStatusPopup->setDefaultButton(1);
        if (message != 0) {
            delete[] message;
        }
    } else {
        if (mInstance->mState == 4) {
            mInstance->mIsProcessing = false;
            mInstance->mIsDeletePressed = false;
        }
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackConfirmInvalidCard__10cFEMemCard);
#ifdef SKIP_ASM
// Reports that the memory card can't be found, with retry and cancel buttons.
void cFEMemCard::callbackConfirmInvalidCard()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[1000];
    unsigned short deviceName[256];
    manager->getDeviceNumberString(deviceName, manager->mSelectedDevice);
    sprintf(message, SSXApp->getFELocale()->getString("kT_MEMOVNotDetectedPS2"), deviceName);
    mInstance->mPopupType = 18;
    mInstance->getPopup(message, false, false, 0, false, false);
    mInstance->mStatusPopup->setButtonText(SSXApp->getFELocale()->getString("kT_MEMOVRetry"), 0);
    mInstance->mStatusPopup->setButtonText(SSXApp->getFELocale()->getString("kT_BTNCancel"), 1);
    if (message != 0) {
        delete[] message;
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackConfirmSaveTooBig__10cFEMemCard);
#ifdef SKIP_ASM
// Reports that the file is too big to save, with the space it needs.
void cFEMemCard::callbackConfirmSaveTooBig()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[1000];
    mInstance->mPopupType = 19;
    unsigned short deviceName[256];
    manager->getDeviceNumberString(deviceName, manager->mSelectedDevice);
    sprintf(message, SSXApp->getFELocale()->getString("kT_MEMFETooBigPS2"), deviceName,
            manager->mpMemCard->SpaceRequired());
    mInstance->getPopup(message, true, false, 3, true, false);
    mInstance->mStatusPopup->setButtonText(SSXApp->getFELocale()->getString("kT_CMNContinue"), 0);
    if (message != 0) {
        delete[] message;
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackConfirmNoFreeBlocks__10cFEMemCard);
#ifdef SKIP_ASM
// Reports that there isn't room for the file, with the space it needs and the memory card it is for.
void cFEMemCard::callbackConfirmNoFreeBlocks()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    mInstance->mPopupType = 19;
    unsigned short message[800];
    unsigned short deviceName[16];
    manager->getDeviceNumberString(deviceName, manager->mSelectedDevice);
    sprintf(message, SSXApp->getFELocale()->getString("kT_MEMFETooBigPS2"), deviceName,
            manager->mpMemCard->SpaceRequired());
    mInstance->getPopup(message, true, false, 3, true, false);
    mInstance->mStatusPopup->setButtonText(SSXApp->getFELocale()->getString("kT_CMNContinue"), 0);
}
#endif

INCLUDE_ASM("fe/fememcard", callbackFileExists__10cFEMemCard);
#ifdef SKIP_ASM
// Shows the "name already exists" message with a single continue button.
void cFEMemCard::callbackFileExists()
{
    mInstance->mPopupType = 23;
    mInstance->getPopup(SSXApp->getFELocale()->getString("kT_FENameAlreadyExists"), true, false, 0, false, false);
    mInstance->mStatusPopup->setButtonText(SSXApp->getFELocale()->getString("kT_CMNContinue"), 0);
    mInstance->mState = 1;
}
#endif

INCLUDE_ASM("fe/fememcard", callbackCardChanged__10cFEMemCard);
#ifdef SKIP_ASM
// Says a different memory card was put in, naming it.
void cFEMemCard::callbackCardChanged()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    unsigned short deviceName[256];
    manager->getDeviceNumberString(deviceName, manager->mSelectedDevice);
    unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[800];
    sprintf(message, SSXApp->getFELocale()->getString("kT_MEMDifferentMemcardPS2"), deviceName);
    mInstance->mPopupType = 24;
    mInstance->getPopup(message, true, false, 0, false, false);
    mInstance->mStatusPopup->setButtonText(SSXApp->getFELocale()->getString("kT_CMNContinue"), 0);
    mInstance->mState = 1;
    if (message != 0) {
        delete[] message;
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackDeleteDone__10cFEMemCard);
#ifdef SKIP_ASM
// Says the delete is done and offers to continue, except during an auto load.
bool cFEMemCard::callbackDeleteDone()
{
    if (!mInstance->mAutoLoadOn) {
        unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[1000];
        strcpy(message, SSXApp->getFELocale()->getString("kT_MEMDeleteSuccess"));
        mInstance->mPopupType = 7;
        mInstance->getPopup(message, true, false, 0, false, false);
        unsigned short* text = SSXApp->getFELocale()->getString("kT_CMNContinue");
        mInstance->mStatusPopup->setButtonText(text, 0);
        if (message != 0) {
            delete[] message;
        }
    }
    if (mInstance->mState == 4) {
        mInstance->mState = 1;
    }
    return true;
}
#endif

INCLUDE_ASM("fe/fememcard", callbackDeleteFailed__10cFEMemCard);
#ifdef SKIP_ASM
// Reports that deleting a file failed, naming the memory card.
bool cFEMemCard::callbackDeleteFailed()
{
    unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[1000];
    cMCOverlayManager* manager = SSXApp->getMCManager();
    unsigned short deviceName[256];
    manager->getDeviceNumberString(deviceName, manager->mSelectedDevice);
    sprintf(message, SSXApp->getFELocale()->getString("kT_MEMOVDeleteFailedError"), deviceName);
    mInstance->mPopupType = 8;
    mInstance->getPopup(message, true, false, 0, false, false);
    unsigned short* continueText = SSXApp->getFELocale()->getString("kT_CMNContinue");
    mInstance->mStatusPopup->setButtonText(continueText, 0);
    if (message != 0) {
        delete[] message;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/fememcard", callbackCardsChecked__10cFEMemCard);
#ifdef SKIP_ASM
// Checks the next memory card device; after the last one, goes back to the first.
void cFEMemCard::callbackCardsChecked()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    if (manager->mSelectedDevice + 1 < manager->mMaxDevices) {
        manager->selectDevice(manager->mSelectedDevice + 1);
        manager->SetState(kMCOverlay_InitCardsCheck);
    } else {
        manager->selectDevice(0);
        if (!manager->mpMemCard->IsAvailable(0)) {
            if (mInstance->mAutoSaveOn) {
                mInstance->mState = 6;
                manager->SetState(kMCOverlay_CheckCardsWait);
                return;
            }
            manager->OnHighlightNextDevice();
        }
        manager->setSelectedDevice();
        manager->SetState(kMCOverlay_InitFileCheckDevice);
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackDisplayNoCards__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::callbackDisplayNoCards()
{
    mInstance->mState = 1;
    if (mInstance->mScreenStatus != 1) {
        mInstance->mScreenStatus = 1;
        mInstance->triggerDisplayState(1);
    }
    cUIText* text = static_cast<cUIText*>(mInstance->mpScreen->getObjectByHashName(GetHashValue32("text box message")));
    if (text != 0) {
        unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[1000];
        strcpy(message, SSXApp->getFELocale()->getString("kT_MEMNoCardsPS2"));
        text->setUnicodeStringWrap(message);
        text->setVisible(true);
        delete[] message;
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackDisplayNoFiles__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::callbackDisplayNoFiles()
{
    if (mInstance->mScreenStatus != 2 && mInstance->mState == 0) {
        mInstance->mScreenStatus = 2;
        mInstance->triggerDisplayState(2);
    }
}
#endif

INCLUDE_ASM("fe/fememcard", callbackFileChecked__10cFEMemCard);
#ifdef SKIP_ASM
// After the file check: shows the file list, or the "no cards" message if no card is available.
void cFEMemCard::callbackFileChecked()
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    mInstance->mState = 1;
    manager->SetState(kMCOverlay_CheckCardsWait);
    if (manager->mpMemCard->IsAvailable()) {
        if (mInstance->mScreenStatus != 3) {
            mInstance->mScreenStatus = 3;
            mInstance->triggerDisplayState(3);
        }
    } else {
        if (mInstance->mScreenStatus != 1) {
            mInstance->mScreenStatus = 1;
            mInstance->triggerDisplayState(1);
        }
        cUIText* text = static_cast<cUIText*>(mInstance->mpScreen->getObjectByHashName(GetHashValue32("text box message")));
        if (text != 0) {
            unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[1000];
            strcpy(message, SSXApp->getFELocale()->getString("kT_MEMNoCardsPS2"));
            text->setUnicodeStringWrap(message);
            text->setVisible(true);
            delete[] message;
        }
    }
}
#endif

INCLUDE_ASM("fe/fememcard", getPopup__10cFEMemCardPUsbT2iT2T2);
#ifdef SKIP_ASM
// Shows a message in the status popup, opening the popup if it isn't up yet.
void cFEMemCard::getPopup(unsigned short* ustrDisplay, bool bYesOnly, bool bNoButtons, int layerOffset, bool passUpdate, bool bSnowFlake)
{
    if (mInstance->mPopupType != 22) {
        mIsStatusPopupOn = false;
    }
    if (mStatusPopup != 0) {
        mStatusPopup->initPopup(ustrDisplay, bYesOnly, bNoButtons, layerOffset, passUpdate, bSnowFlake);
    } else {
        mStatusPopup = new ("cFEPopupConfirm", 0x100, 0)
            cFEPopupConfirm(mInstance->getEngine(), mInstance, ustrDisplay, bYesOnly, bNoButtons, layerOffset, passUpdate, bSnowFlake);
        getEngine()->mStateStack.pushPopup(mStatusPopup);
    }
    if (mInstance->mPopupType == 1) {
        mStatusPopup->setDefaultButton(1);
    }
}
#endif

INCLUDE_ASM("fe/fememcard", exitDelete__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::exitDelete()
{
    if (mInstance->mState == 4) {
        mInstance->mState = 1;
    }
    mInstance->mIsProcessing = false;
    mInstance->mIsDeletePressed = false;
}
#endif

INCLUDE_ASM("fe/fememcard", exit__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::exit()
{
    mState = 6;
}
#endif

INCLUDE_ASM("fe/fememcard", startLoad__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::startLoad()
{
    SetLoadPressed(true);
    mIsProcessing = true;
    mState = 5;
    displayStatusPopup();
}
#endif

INCLUDE_RODATA("fe/fememcard", D_004677A8);

INCLUDE_RODATA("fe/fememcard", D_004677B8);

INCLUDE_RODATA("fe/fememcard", D_004677D0);

INCLUDE_RODATA("fe/fememcard", D_004677E8);

INCLUDE_RODATA("fe/fememcard", D_00467800);

INCLUDE_RODATA("fe/fememcard", D_00467818);

INCLUDE_RODATA("fe/fememcard", D_00467830);

INCLUDE_RODATA("fe/fememcard", D_00467848);

INCLUDE_RODATA("fe/fememcard", D_00467860);

INCLUDE_RODATA("fe/fememcard", D_00467878);

INCLUDE_RODATA("fe/fememcard", D_00467898);

INCLUDE_RODATA("fe/fememcard", D_004678B0);

INCLUDE_RODATA("fe/fememcard", D_004678C8);

INCLUDE_ASM("fe/fememcard", onPopupEvent__10cFEMemCardP8cUIStateUi);
#ifdef SKIP_ASM
// Handles the answer to the popup that is up (event 15 to 17 gives its button), or its closing (event 22).
void cFEMemCard::onPopupEvent(cUIState* pPopup, unsigned int Event)
{
    if (Event >= 15 && Event <= 17) {
int button = 0;
if (Event == 16) button = 1;
else if (Event == 17) button = 2;
        cMCOverlayManager* manager = SSXApp->getMCManager();
        switch (mPopupType) {
        case 2:
            if (button == 0) {
                startLoad();
            } else {
                mState = 1;
            }
            break;
        case 19:
            if (button != 0) {
                mIsRetryPressed = true;
            } else {
                mIsOverwriteOK = false;
                cancel();
                if (mAutoLoadOn == true) {
                    manager->mCurrDeviceStateAck = true;
                    exit();
                }
            }
            break;
        case 1:
            if (button == 0) {
                mState = 3;
                mIsOverwriteOK = true;
            } else {
                cancel();
                if (mAutoLoadOn == true) {
                    manager->mCurrDeviceStateAck = true;
                    exit();
                }
            }
            break;
        case 9:
            if (button != 0) {
                mIsRetryPressed = true;
            } else {
                cancel();
                if (mAutoLoadOn == true) {
                    manager->mCurrDeviceStateAck = true;
                    exit();
                }
            }
            break;
        case 18:
            if (button == 0) {
                mIsRetryPressed = true;
            } else {
                cancel();
                if (mAutoLoadOn == true) {
                    manager->mCurrDeviceStateAck = true;
                    exit();
                }
            }
            break;
        case 10:
            if (button == 0) {
                cancel();
                if (mAutoLoadOn == true) {
                    manager->mCurrDeviceStateAck = true;
                    exit();
                }
            }
            break;
        case 11:
            mIsOverwriteOK = false;
            cancel();
            if (mAutoLoadOn == true) {
                manager->mCurrDeviceStateAck = true;
                exit();
            }
            break;
        case 4:
        case 5:
        case 6:
            exit();
            break;
        case 3:
            mIsLoadWait = false;
            if (button == 0) {
                mIsProcessing = true;
                mIsDeletePressed = true;
            } else {
                cancel();
                if (mAutoLoadOn == true) {
                    manager->mCurrDeviceStateAck = true;
                    exit();
                }
            }
            break;
        case 12:
            if (button == 0) {
                cancel();
                mState = 1;
                if (mAutoLoadOn == true) {
                    manager->mCurrDeviceStateAck = true;
                    exit();
                }
            } else if (button == 1) {
                mIsRetryPressed = true;
            } else {
                callbackSaveFileCorrupt();
                return;
            }
            break;
        case 13:
            if (button == 0) {
                mState = 3;
                mIsOverwriteOK = true;
            } else {
                cancel();
                if (mAutoLoadOn == true) {
                    manager->mCurrDeviceStateAck = true;
                    exit();
                }
            }
            break;
        case 7:
            mIsProcessing = false;
            mIsDeletePressed = false;
            if (mIsLoadPressed) {
                cancel();
            }
            if (mIsSavePressed) {
                mIsProcessing = true;
            }
            if (mAutoLoadOn == true) {
                manager->mCurrDeviceStateAck = true;
                exit();
            }
            break;
        case 16:
            mIsFormatPressed = false;
            SetLoadPressed(false);
            if (mIsSavePressed) {
                mIsProcessing = true;
            } else {
                mIsProcessing = false;
            }
            if (mAutoLoadOn == true) {
                manager->mCurrDeviceStateAck = true;
                exit();
            }
            break;
        case 17:
            mIsFormatPressed = false;
            cancel();
            break;
        case 14:
        case 15:
            mIsLoadWait = false;
            if (button == 0) {
                mIsProcessing = true;
                mIsFormatPressed = true;
            } else if (button == 1) {
                mIsFormatPressed = false;
                cancel();
                if (mAutoLoadOn == true) {
                    manager->mCurrDeviceStateAck = true;
                    exit();
                }
            }
            break;
        case 8:
        case 23:
            cancel();
            break;
        case 24:
            cancel();
            break;
        }
        if (mPopupType != 22) {
            mInstance->getEngine()->getStateStack()->pop(1);
        }
        mIsStatusPopupOn = false;
    } else if (Event == 22) {
        if (mInstance->mProcessingKeyboard) {
            mInstance->mpKeyboard = 0;
            mInstance->mProcessingKeyboard = false;
        } else {
            if (mPopupType == 22) {
                mIsStatusPopupOn = false;
            }
            mInstance->mStatusPopup = 0;
        }
    }
}
#endif

INCLUDE_ASM("fe/fememcard", cancel__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::cancel()
{
    mIsProcessing = false;
    mIsOverwriteOK = false;
    mIsRetryPressed = false;
    mIsLoadWait = false;
    mIsCancelPressed = true;
    SetLoadPressed(false);
    mIsSavePressed = false;
    mIsDeletePressed = false;
    mIsFormatPressed = false;
    mState = 2;
}
#endif

INCLUDE_ASM("fe/fememcard", exitSave__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::exitSave()
{
    mIsSavePressed = false;
    mIsProcessing = false;
    mState = 1;
}
#endif

INCLUDE_ASM("fe/fememcard", onInputBegin__10cFEMemCardP8cUIInput);
#ifdef SKIP_ASM
// Left and right play the matching arrow animation.
bool cFEMemCard::onInputBegin(cUIInput* pInput)
{
    bool bProcessed = false;
    if (mIsProcessing == true) {
        return false;
    }
    if (pInput->isLeft()) {
        bProcessed = true;
        mDoPrevMemCard = true;
        if (mpScreen != 0) {
            unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("left arr"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
        }
    } else if (pInput->isRight()) {
        bProcessed = true;
        mDoNextMemCard = true;
        if (mpScreen != 0) {
            unsigned short frame = mpScreen->getFrameByLabel(GetHashValue32("right arr"));
            if (frame != 0xFFFF) {
                mpScreen->playFrame(frame, cUIThread::kTHREAD_NORMAL);
            }
        }
    }
    return bProcessed;
}
#endif

INCLUDE_ASM("fe/fememcard", displayStatusPopup__10cFEMemCard);
#ifdef SKIP_ASM
// Opens the popup that shows the memory card manager's current message.
void cFEMemCard::displayStatusPopup()
{
    unsigned short message[800];
    cMCOverlayManager* manager = SSXApp->getMCManager();
    mPopupType = 22;
    manager->GetMessage(message, 800);
    getPopup(message, true, true, 0, false, true);
    mIsStatusPopupOn = true;
}
#endif

INCLUDE_RODATA("fe/fememcard", D_00467940);

INCLUDE_RODATA("fe/fememcard", D_00467950);

INCLUDE_ASM("fe/fememcard", onUpdate__10cFEMemCard);
#ifdef SKIP_ASM
// Runs the memory card manager and the screen state, then the status popup and the menu buttons.
void cFEMemCard::onUpdate()
{
    if (mStatusPopup == 0 && mpKeyboard == 0) {
        if (SSXApp->getGame()) {
            cOVState::onUpdate();
        } else {
            cUIState::onUpdate();
        }
    }
    cMCOverlayManager* manager = SSXApp->getMCManager();
    if (!mIsManagerStarted) {
        manager->ManagerStart();
        mIsManagerStarted = true;
        mScreenStatus = 1;
        triggerDisplayState(1);
        manager->SetState(kMCOverlay_InitCardsCheck);
    }
    if (mState != 6 || (mIsLoadWait == true && !manager->isManagerDone()) ||
        (!mIsLoadWait && manager->mpMemCard->IsBusy())) {
        manager->update();
    }
    switch (mState) {
    case 0:
        updateStart();
        break;
    case 1:
        updateChecking();
        break;
    case 2:
        updateSkip();
        break;
    case 3:
        updateSaving();
        break;
    case 4:
        updateDeleting();
        break;
    case 5:
        updateLoading();
        break;
    case 6: {
        cMCOverlayManager* doneManager = SSXApp->getMCManager();
        if (!(mIsLoadWait == true && !doneManager->isManagerDone()) &&
            !(!mIsLoadWait && doneManager->mpMemCard->IsBusy())) {
            updateDone();
        }
        break;
    }
    }
    if (!mInstance->mIsStatusPopupOn && !mInstance->mAutoSaveOn && !mInstance->mAutoLoadOn) {
        tMCOverlayManagerState state = manager->GetState();
        if (state == kMCOverlay_InitFormatProgress ||
            state == kMCOverlay_FormatProgress ||
            state == kMCOverlay_CreateFile ||
            state == kMCOverlay_SaveFile ||
            state == kMCOverlay_SaveProgress ||
            state == kMCOverlay_SaveClosing ||
            state == kMCOverlay_LoadStart ||
            state == kMCOverlay_LoadClosing ||
            state == kMCOverlay_LoadProgress ||
            state == kMCOverlay_LoadDoneWait ||
            state == kMCOverlay_InitDeleteProgress ||
            state == kMCOverlay_DeleteProgress ||
            state == kMCOverlay_DeleteDoneWait) {
            displayStatusPopup();
        }
    }
    if (mInstance->mIsStatusPopupOn) {
        unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[1000];
        manager->GetMessage(message, 800);
        mStatusPopup->setMessage(message);
        if (message != 0) {
            delete[] message;
        }
    }
    displayStatus();
    if (mStatusPopup == 0 && manager->mpMemCard->func_002D39B0()) {
        cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("onmenu")));
        int slot = mSlot;
        if (menu) {
            slot = menu->mScrollItemCurrent;
        }
        hideDeleteButton(!manager->mpMemCard->HasFileName(slot) || !manager->mpMemCard->IsAvailable());
        bool hideMain = !manager->mpMemCard->HasFileName(slot);
        bool hideOther = !manager->mpMemCard->IsAvailable();
        hideMainButton(hideMain, hideOther);
    }
}
#endif

INCLUDE_ASM("fe/fememcard", setMenuHighlight__10cFEMemCard);
#ifdef SKIP_ASM
// Highlights the "onmenu" menu's selected item, or its first usable one.
void cFEMemCard::setMenuHighlight()
{
    cUIMenu* pMenu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("onmenu")));
    if (pMenu) {
        int index = pMenu->mScrollItemCurrent;
        if (pMenu->getSelected() == 0 || pMenu->getSelected()->isStatic()) {
            index = pMenu->findFirstHighlightable(0);
        }
        if (index != 0xFF) {
            pMenu->setSelectedByIndex(index);
            mSlot = index;
        } else {
            pMenu->setSelectedByIndex(0);
            mSlot = 0;
        }
    }
}
#endif

INCLUDE_ASM("fe/fememcard", SetLoadPressed__10cFEMemCardb);
#ifdef SKIP_ASM
void cFEMemCard::SetLoadPressed(bool isPressed)
{
    mIsLoadPressed = isPressed;
    if (isPressed)
    {
        cMCOverlayManager* manager = SSXApp->getMCManager();
        manager->mpMemCard->GetTitleString(manager->mFileCursor, mTitleString);
    }
    else
    {
        mTitleString[0] = 0;
    }
}
#endif

INCLUDE_ASM("fe/fememcard", updateStart__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::updateStart()
{
    if (mScreenStatus != 1) {
        mScreenStatus = 1;
        triggerDisplayState(1);
    }
}
#endif

INCLUDE_ASM("fe/fememcard", updateChecking__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::updateChecking()
{
}
#endif

#ifdef VERSION_EU200 // v2.00 emits these two header inlines here, not in inline/fememcard_1DDD28
INCLUDE_ASM("fe/fememcard", isNextMCPressed__10cFEMemCard);
#endif

#ifdef VERSION_EU200 // v2.00 emits these two header inlines here, not in inline/fememcard_1DDD28
INCLUDE_ASM("fe/fememcard", isPrevMCPressed__10cFEMemCard);
#endif

INCLUDE_ASM("fe/fememcard", updateSkip__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::updateSkip()
{
    mState = 1;
}
#endif

INCLUDE_ASM("fe/fememcard", updateSaving__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::updateSaving()
{
}
#endif

INCLUDE_ASM("fe/fememcard", updateDeleting__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::updateDeleting()
{
}
#endif

INCLUDE_ASM("fe/fememcard", updateLoading__10cFEMemCard);
#ifdef SKIP_ASM
void cFEMemCard::updateLoading()
{
}
#endif

INCLUDE_ASM("fe/fememcard", onLoseTransition__10cFEMemCard);
#ifdef SKIP_ASM
bool cFEMemCard::onLoseTransition()
{
    return mState == 6;
}
#endif

INCLUDE_ASM("fe/fememcard", triggerArrowPulse__10cFEMemCardPCcT1);
#ifdef SKIP_ASM
// Plays the named animation on the named widget of the screen.
void cFEMemCard::triggerArrowPulse(const char* strArrowName, const char* strAnimName)
{
    cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32(strArrowName));
    if (thing) {
        cUIAnimation* anim = getEngine()->getAnimBank()->getAnimationByHashName(GetHashValue32(strAnimName));
        if (anim) {
            thing->playAnimation(anim, 3, 0, true);
        }
    }
}
#endif

INCLUDE_ASM("fe/fememcard", triggerDisplayState__10cFEMemCardi);
#ifdef SKIP_ASM
// Shows the menu or the checking card message that goes with the screen status.
void cFEMemCard::triggerDisplayState(int gotoScreenState)
{
    int frame = 0xFFFF;
    mScreenStatus = gotoScreenState;
    switch (gotoScreenState) {
    case 1: {
        cUIThing* onMenu = mpScreen->getObjectByHashName(GetHashValue32("onmenu"));
        if (onMenu) {
            onMenu->setFocus(false);
        }
        cUIThing* offMenu = mpScreen->getObjectByHashName(GetHashValue32("offmenu"));
        if (offMenu) {
            offMenu->setFocus(true);
        }
        frame = mpScreen->getFrameByLabel(GetHashValue32("off"));
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("text box message")));
        if (text != 0) {
            unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[800];
            cMCOverlayManager* manager = SSXApp->getMCManager();
            unsigned short device[256];
            manager->getDeviceNumberString(device, manager->mSelectedDevice);
            sprintf(message, SSXApp->getFELocale()->getString("kT_MEMFECheckingCardPS2"), device);
            text->setUnicodeStringWrap(message);
            text->setVisible(true);
            if (message != 0) {
                delete[] message;
            }
        }
        break;
    }
    case 2: {
        cMCOverlayManager* manager = SSXApp->getMCManager();
        cUIThing* onMenu = mpScreen->getObjectByHashName(GetHashValue32("onmenu"));
        if (onMenu) {
            onMenu->setFocus(false);
        }
        cUIThing* offMenu = mpScreen->getObjectByHashName(GetHashValue32("offmenu"));
        if (offMenu) {
            offMenu->setFocus(true);
        }
        frame = mpScreen->getFrameByLabel(GetHashValue32("file display"));
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("text box message")));
        if (text != 0) {
            unsigned short* message = new ("Temp String", 0x100, 0) unsigned short[800];
            unsigned short device[256];
            manager->getDeviceNumberString(device, manager->mSelectedDevice);
            sprintf(message, SSXApp->getFELocale()->getString("kT_MEMFECheckingCardPS2"), device);
            text->setUnicodeStringWrap(message);
            text->setVisible(true);
            if (message != 0) {
                delete[] message;
            }
        }
        break;
    }
    case 3: {
        cUIThing* onMenu = mpScreen->getObjectByHashName(GetHashValue32("onmenu"));
        if (onMenu) {
            onMenu->setFocus(true);
        }
        cUIThing* offMenu = mpScreen->getObjectByHashName(GetHashValue32("offmenu"));
        if (offMenu) {
            offMenu->setFocus(false);
        }
        frame = mpScreen->getFrameByLabel(GetHashValue32("on"));
        break;
    }
    }
    if (frame != 0xFFFF) {
        mpScreen->jumpToFrame(frame);
    }
}
#endif

INCLUDE_ASM("fe/fememcard", checkNextAvailableDevice__10cFEMemCardP17cMCOverlayManagerib);
#ifdef SKIP_ASM
// 1 if there is a device after (or before, when previous is set) the given one, -1 if not.
int cFEMemCard::checkNextAvailableDevice(cMCOverlayManager* pMC, int currentDeviceIndex, bool leftOrRight)
{
    int step = leftOrRight ? -1 : 1;
    currentDeviceIndex += step;
    if (currentDeviceIndex >= 0 && currentDeviceIndex <= pMC->mMaxDevices - 1) {
        return 1;
    }
    return -1;
}
#endif

INCLUDE_ASM("fe/fememcard", onGainFocus__10cFEMemCardP8cUIState);
#ifdef SKIP_ASM
// Hides the message text box.
void cFEMemCard::onGainFocus(cUIState* pPreState)
{
    cUIState::onGainFocus(pPreState);
    cUIThing* textBox = mpScreen->getObjectByHashName(GetHashValue32("text box message"));
    if (textBox != 0) {
        textBox->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/fememcard", onLoseFocus__10cFEMemCardP8cUIState);
#ifdef SKIP_ASM
void cFEMemCard::onLoseFocus(cUIState* pNextState)
{
}
#endif

INCLUDE_ASM("fe/fememcard", displayFileOK__10cFEMemCard);
#ifdef SKIP_ASM
// Whether the files on the checked card can be listed.
bool cFEMemCard::displayFileOK()
{
    bool result = false;
    bool yes = true; // a register holding 1 gives retail's movn
    cMCOverlayManager* manager = SSXApp->getMCManager();
    if (mState != 0 && mState != 6 && manager->mCheckAllowed && !manager->mGetDir && !manager->mpMemCard->IsBusy()) {
        bool reading = manager->GetState() == kMCOverlay_ReadingCard;
        if (!reading) {
            bool done = manager->GetState() == kMCOverlay_Done;
            if (!done) {
                if (manager->mpMemCard->func_002D39B0()) {
                    result = yes;
                }
            }
        }
    }
    return result;
}
#endif

INCLUDE_ASM("fe/fememcard", createReadBuffer__10cFEMemCardi);
#ifdef SKIP_ASM
// Replaces the read buffer with a new one of size bytes.
void cFEMemCard::createReadBuffer(int iSize)
{
    if (mBufferState == keBufferState_Valid) {
        delete[] mpStartReadBuffer;
        mpStartReadBuffer = 0;
        mBufferState = keBufferState_Invalid;
    }
    char* buffer = new ("read buffer", 0x100, 0) char[iSize];
    mBufferState = keBufferState_Valid;
    mpReadBuffer = buffer;
    mpStartReadBuffer = buffer;
}
#endif

INCLUDE_RODATA("fe/fememcard", D_00467980);

INCLUDE_RODATA("fe/fememcard", D_00467990);

INCLUDE_ASM("fe/fememcard", __15cFEPopupConfirmP9cUIEngineP8cUIStatePUsbT4iT4T4);
#ifdef SKIP_ASM
cFEPopupConfirm::cFEPopupConfirm(cUIEngine* pEngine, cUIState* pParentState, unsigned short* ustrDisplay, bool bYesOnly, bool bNoButtons,
                                 int layerOffset, bool passUpdate, bool bSnowFlake)
    : cScreenPopup(pEngine, pParentState)
{
    if (!mUsePreFE) {
        info.meBackgroundType = ePopupBackground_Blue;
    } else {
        info.meBackgroundType = ePopupBackground_Black;
        info.miLayerOffset = 4;
    }
    initPopup(ustrDisplay, bYesOnly, bNoButtons, layerOffset, passUpdate, bSnowFlake);
}
#endif

INCLUDE_ASM("fe/fememcard", initPopup__15cFEPopupConfirmPUsbT2iT2T2);
#ifdef SKIP_ASM
// Sets up the popup's Yes and No options, text and buttons: none while the message stays up, one or two
// otherwise. The sixth argument is not used.
void cFEPopupConfirm::initPopup(unsigned short* ustrDisplay, bool bYesOnly, bool bNoButtons, int layerOffset,
                                bool passUpdate, bool bSnowFlake)
{
    cPopupInfo* pInfo = &info;
    pInfo->setPopupOptionNames(0, GetHashValue32("kT_CMNYes"));
    pInfo->setPopupOptionNames(1, GetHashValue32("kT_CMNNo"));
    pInfo->setDefaultOption(0);
    pInfo->setPopupType(ePopupType_2Option);
    pInfo->setPassUpdate(false);
    pInfo->setLayerOffset(layerOffset);
    pInfo->setReceivePrevCommand(false);
    if (ustrDisplay != 0) {
        strcpy(mDisplayText, ustrDisplay);
    } else {
        strcpy(mDisplayText, "");
    }
    strcpy(mDisplayText, ustrDisplay);
    if (bNoButtons) {
        mNumButtons = 0;
        pInfo->setPassUpdate(true);
        pInfo->setPopupType(ePopupType_NoButton);
    } else if (bYesOnly) {
        mNumButtons = 1;
        pInfo->setPopupType(ePopupType_1Option);
        pInfo->setPassUpdate(passUpdate);
    } else {
        mNumButtons = 2;
        pInfo->setPassUpdate(passUpdate);
    }
    pInfo->setPopupMessage(mDisplayText);
    if (mpScreen != 0) {
        redrawPopup();
    }
}
#endif

INCLUDE_ASM("fe/fememcard", setButtonText__15cFEPopupConfirmPUsUi);
#ifdef SKIP_ASM
// Button 1 only takes a name when the popup has two buttons; any other button makes it a three-button popup.
void cFEPopupConfirm::setButtonText(unsigned short* ustrText, unsigned int uiButton)
{
    cPopupInfo* pInfo = &info;
    if (uiButton == 0) {
        strcpy(mButtonText[0], ustrText);
        pInfo->setPopupOptionNames(0, mButtonText[0]);
    } else if (uiButton == 1) {
        if (mNumButtons >= 2) {
            strcpy(mButtonText[1], ustrText);
            pInfo->setPopupOptionNames(1, mButtonText[1]);
        }
    } else {
        mNumButtons = 3;
        pInfo->meType = ePopupType_3Option;
        strcpy(mButtonText[2], ustrText);
        pInfo->setPopupOptionNames(2, mButtonText[2]);
    }
    if (mpScreen) {
        redrawPopup();
    }
}
#endif

INCLUDE_ASM("fe/fememcard", setMessage__15cFEPopupConfirmPUs);
#ifdef SKIP_ASM
// Copies a non-empty message and shows it, redrawing the popup if it is already on screen.
void cFEPopupConfirm::setMessage(unsigned short* ustrText)
{
    if (ustrText != 0 && strlen(ustrText) != 0) {
        strcpy(mDisplayText, ustrText);
        info.setPopupMessage(mDisplayText);
        if (mpScreen != 0) {
            redrawPopup();
        }
    }
}
#endif

INCLUDE_ASM("fe/fememcard", setDefaultButton__15cFEPopupConfirmUi);
#ifdef SKIP_ASM
void cFEPopupConfirm::setDefaultButton(unsigned int uiButton)
{
    info.setDefaultOption(uiButton);
    if (mpScreen != 0) {
        redrawPopup();
    }
}
#endif

// Defined after the functions: retail's .sdata has it after their "off" and "on".
bool cFEPopupConfirm::mUsePreFE = 1;
