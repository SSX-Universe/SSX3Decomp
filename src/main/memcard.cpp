#include "common.h"
#include "main/memcard.h"
#include "ustr.h"
#include "bx/hashname.h"
#include "fe/felocale.h"
#include "main/ssxapp.h"
#include "bx/memman.h"
#include "realmem.h"
#include "util/bxustr.h"
#include "be/be.h"
#include "be/beintsavefile.h"
#include "be/beintplayer.h"
#include "main/gamemodeman.h"

cGameModeMan* cGameModeHandler::pManager = 0;
cMCOverlayManager* cMCOverlayManager::instance = 0;
bool cMCOverlayManager::mSaveInProgress = false;

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A2C80[] = "%s-%s*";
char D_004A2C88[] = "%s%d";
char D_004A2C90[] = "Free";
char D_004A2C98[] = "%d %s";
char D_004A2CA0[] = "Total";
char D_004A2CA8[] = "REP";
char D_004A2CB0[] = "GAM";
char D_004A2CB8[] = "SET";
char D_004A2CC0[] = "";
char D_004A2CC8[] = "";
#endif

INCLUDE_ASM("main/memcard", getManager__17cMCOverlayManager);
#ifdef SKIP_ASM
cMCOverlayManager* cMCOverlayManager::getManager()
{
    if (!instance)
    {
        instance = new ("MCManager", 0, 0) cMCOverlayManager;
    }
    return instance;
}
#endif

INCLUDE_ASM("main/memcard", hasManager__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::hasManager()
{
    return instance != 0;
}
#endif

INCLUDE_ASM("main/memcard", purge__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::purge()
{
    delete instance;
    instance = 0;
}
#endif

INCLUDE_ASM("main/memcard", isManagerDone__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isManagerDone()
{
    return mState == kMCOverlay_Done;
}
#endif

INCLUDE_ASM("main/memcard", isManagerLoaded__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isManagerLoaded()
{
    return mState == kMCOverlay_LoadDone;
}
#endif

INCLUDE_ASM("main/memcard", isManagerSaved__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isManagerSaved()
{
    return mSaved;
}
#endif

INCLUDE_ASM("main/memcard", isSaveInProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isSaveInProgress()
{
    return static_cast<int>(mSaveInProgress) != 0;
}
#endif

INCLUDE_ASM("main/memcard", hasCardStatusCriticalError__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::hasCardStatusCriticalError()
{
    int state = mCurrDeviceStateLast;
    state &= ~4;
    state &= ~0x1E0;
    return state != 0;
}
#endif

INCLUDE_ASM("main/memcard", readSetFileType__17cMCOverlayManager11tMCFileType);
#ifdef SKIP_ASM
// Sets up for loading a file of this type: how many files and how much data to expect, and the name pattern
// to look for.
void cMCOverlayManager::readSetFileType(tMCFileType filetype)
{
    unsigned short prefix[256];
    unsigned short fileName[256];
    unsigned short format[256];
    mFileType = filetype;
    SetAction(kMCOVAction_DeviceSelect);
    mSaveProfileID = -1;
    mSave = false;
    if (mFileType == kMCFileType_Replay) {
        mMaxFiles = 4;
        mpMemCard->SetDataSize(0x80000);
    } else if (mFileType == kMCFileType_Profile) {
        mMaxFiles = 6;
        cBESaveInterface* save = static_cast<cBESaveInterface*>(cBE::getBE()->getInterface(kInt_Save));
        int size = save->getSaveProfileSize();
        mpMemCard->SetDataSize(size);
    } else {
        mMaxFiles = 1;
        cBESaveInterface* save = static_cast<cBESaveInterface*>(cBE::getBE()->getInterface(kInt_Save));
        int size = save->getSaveGameSize();
        mpMemCard->SetDataSize(size);
    }
    strcpy(format, "%s-%s*");
    getProductCode(prefix, sizeof(prefix));
    getFileName(mFileType, fileName, 256);
    sprintf(mMatch, format, prefix, fileName);
}
#endif

INCLUDE_ASM("main/memcard", readFile__17cMCOverlayManageriPci);
#ifdef SKIP_ASM
void cMCOverlayManager::readFile(int file, char* data, int size)
{
    mpMemCard->StartFileSlotRead(file, data, size);
    mLoadedSize = size;
}
#endif

INCLUDE_ASM("main/memcard", readClose__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::readClose()
{
    mpMemCard->SetReadClose();
}
#endif

INCLUDE_ASM("main/memcard", readSetSize__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::readSetSize(int size)
{
    mpMemCard->SetDataSize(size);
    mSize = size;
}
#endif

INCLUDE_ASM("main/memcard", writeSetFileType__17cMCOverlayManager11tMCFileTypei);
#ifdef SKIP_ASM
// Prepares a save of the given type: the card's data size and the pattern that matches its files.
void cMCOverlayManager::writeSetFileType(tMCFileType filetype, int prof)
{
    mFileType = filetype;
    SetAction(kMCOVAction_DeviceSelect);
    mSave = true;
    mSaveProfileID = prof;
    if (mFileType == kMCFileType_Replay) {
        mMaxFiles = 4;
        mpMemCard->SetDataSize(0x80000);
    } else if (mFileType == kMCFileType_Profile) {
        mMaxFiles = 6;
        cBESaveInterface* save = static_cast<cBESaveInterface*>(cBE::getBE()->getInterface(kInt_Save));
        int size = save->getSaveProfileSize();
        mpMemCard->SetDataSize(size);
    } else {
        mMaxFiles = 1;
        cBESaveInterface* save = static_cast<cBESaveInterface*>(cBE::getBE()->getInterface(kInt_Save));
        int size = save->getSaveGameSize();
        mpMemCard->SetDataSize(size);
    }
    unsigned short prefix[256];
    unsigned short fileName[256];
    unsigned short format[256];
    strcpy(format, "%s-%s*");
    getProductCode(prefix, sizeof(prefix));
    getFileName(mFileType, fileName, 256);
    sprintf(mMatch, format, prefix, fileName);
}
#endif

INCLUDE_ASM("main/memcard", writeClose__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::writeClose()
{
    if (mWriteInProgress)
    {
        mpMemCard->SetWriteClose();
    }
}
#endif

INCLUDE_ASM("main/memcard", writeSetSize__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::writeSetSize(int size)
{
    readSetSize(size);
}
#endif

INCLUDE_ASM("main/memcard", GetTitleString__17cMCOverlayManageriPUs);
#ifdef SKIP_ASM
void cMCOverlayManager::GetTitleString(int file, unsigned short* titlestring)
{
    switch (mFileType)
    {
    case kMCFileType_Replay:
    {
        unsigned short name[128];
        unsigned short format[256];
        strcpy(format, "%s%d");
        getFileName(mFileType, name, 128);
        sprintf(titlestring, format, name, file + 1);
        break;
    }
    case kMCFileType_Settings:
        strcpy(titlestring, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_OVGameOptions")));
        break;
    case kMCFileType_Profile:
    {
        unsigned short name[128];
        unsigned short format[256];
        strcpy(format, "%s%d");
        getFileName(mFileType, name, 128);
        sprintf(titlestring, format, name, file + 1);
        break;
    }
    }
}
#endif

INCLUDE_ASM("main/memcard", setTitleString__17cMCOverlayManageri);
#ifdef SKIP_ASM
// Gives the card the name the save in slot is listed under, and keeps it as the current title.
void cMCOverlayManager::setTitleString(int file)
{
    unsigned short fullTitle[256];
    unsigned short title[256];
    GetTitleString(file, title);
    unsigned short format[256];
    strcpy(format, "SSX 3 %s");

    switch (mFileType) {
    case kMCFileType_Replay:
        sprintf(title, format,
            SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMFileNameReplay")));
        sprintf(fullTitle, title, file);
        break;
    case kMCFileType_Profile: {
        cBENewPlayerInterface* player =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        unsigned short name[256];
        strcpy(name, player->getPlayerName(mSaveProfileID));
        sprintf(fullTitle, format, name);
        break;
    }
    default:
        strcpy(title, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_OVGameOptions")));
        sprintf(fullTitle, format, title);
        break;
    }
    mpMemCard->SetTitleString(fullTitle);
    strcpy(mActiveTitleString, fullTitle);
}
#endif

INCLUDE_RODATA("main/memcard", D_0047C128);

INCLUDE_RODATA("main/memcard", D_0047C138);

INCLUDE_RODATA("main/memcard", D_0047C150);

INCLUDE_RODATA("main/memcard", D_0047C160);

INCLUDE_RODATA("main/memcard", D_0047C178);

INCLUDE_RODATA("main/memcard", D_0047C188);

INCLUDE_ASM("main/memcard", SetState__17cMCOverlayManager22tMCOverlayManagerState);
#ifdef SKIP_ASM
void cMCOverlayManager::SetState(tMCOverlayManagerState state)
{
    switch (state)
    {
    case kMCOverlay_Done:
        mSaveInProgress = false;
        SetAction(kMCOVAction_DeviceSelect);
        mFormatPressedBuffered = false;
        mSaveProfileID = -1;
        mSave = false;
        mDelete = false;
        break;
    case kMCOverlay_InitCardsCheck:
        mCardChanged = false;
        checkDevice(mSelectedDevice);
        mCheckCard = true;
        break;
    case kMCOverlay_InitCardsCheckDone:
        mCurrCheckDevice = mSelectedDevice;
        GatherDeviceInfo();
        if (!mpMemCard->IsAvailable())
        {
            mDevices[mCurrCheckDevice].bPluggedIn = false;
        }
        callbackCardsChecked();
        return; // the state is not changed
    case kMCOverlay_InitFileCheck:
        mCardChanged = false;
        if (mpMemCard->IsBusy())
        {
            SetState(kMCOverlay_InitFileCheckWait);
            return;
        }
        mpMemCard->GetDir(mMatch);
        break;
    case kMCOverlay_InitFileCheckDone:
        callbackFileChecked();
        return; // the state is not changed
    case kMCOverlay_CheckCardsWait:
        mDisplayWaitTicks = 90;
        mFlash = 1.0f;
        mFlashStep = 0.01667f;
        break;
    case kMCOverlay_CheckCards:
        if (!mpMemCard->IsBusy() && !mCheckCard)
        {
            mpMemCard->CheckDevice(mSelectedDevice);
            mCheckCard = true;
        }
        break;
    case kMCOverlay_DeleteConfirm:
        mDelete = true;
        mFlash = 1.0f;
        mFlashStep = 0.01667f;
        callbackConfirmDelete();
        break;
    case kMCOverlay_ReadingCard:
        mCardChanged = false;
        mpMemCard->GetDir(mMatch);
        break;
    case kMCOverlay_FormatProgress:
        mSaveInProgress = true;
        mpMemCard->Format();
        mFlash = 1.0f;
        mFlashStep = 0.01667f;
        mDisplayWaitTicks = 120;
        break;
    case kMCOverlay_PreSaveFile:
        mSaveInProgress = true;
        setTitleString(mFileCursor);
        mProgress = 0.0f;
        mSavedSize = 0;
        mDisplayWaitTicks = 0;
        break;
    case kMCOverlay_LoadDone:
        mDisplayWaitTicks = 0;
        break;
    case kMCOverlay_PreSaveFileDelete:
        mDelete = true;
        mSaveInProgress = true;
        mpMemCard->DeleteFileSlot(mFileCursor);
        break;
    case kMCOverlay_CreateFile:
    {
        unsigned short name[256];
        unsigned short prefix[256];
        unsigned short format[256];
        if (mFileType == kMCFileType_Replay)
        {
            getFileName(kMCFileType_Replay, name, 0x100);
            strcpy(format, "%s-%s%04d");
            getProductCode(prefix, 0x100);
            sprintf(mFileName, format, prefix, name, mFileCursor + 1);
            mpMemCard->SetFileSlotInfo("data/icon", 0);
        }
        else if (mFileType == kMCFileType_Settings)
        {
            strcpy(format, "%s-%s%04d");
            getProductCode(name, 0x200);
            getFileName(kMCFileType_Settings, prefix, 0x200);
            sprintf(mFileName, format, name, prefix, 1);
            mpMemCard->SetFileSlotInfo("data/icon", 0);
        }
        else
        {
            getFileName(kMCFileType_Profile, name, 0x100);
            strcpy(format, "%s-%s%04d");
            getProductCode(prefix, 0x100);
            sprintf(mFileName, format, prefix, name, mFileCursor + 1);
            mpMemCard->SetFileSlotInfo("data/icon", 0);
        }
        mSaveInProgress = true;
        mWriteInProgress = true;
        mpMemCard->CreateFileSlot(&mFileName[0]);
        break;
    }
    case kMCOverlay_SaveProgress:
        mDisplayWaitTicks = 60;
        callbackWriteStart();
        break;
    case kMCOverlay_LoadStart:
        mFlash = 1.0f;
        mFlashStep = 0.01667f;
        mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
        mProgress = 0.0f;
        mLoadedSize = 77;
        callbackLoadStart();
        break;
    case kMCOverlay_LoadProgress:
        mDisplayWaitTicks = 60;
        callbackReadStart();
        break;
    case kMCOverlay_DeleteProgress:
        mDelete = true;
        mSaveInProgress = true;
        mDisplayWaitTicks = 60;
        mpMemCard->DeleteFileSlot(mFileCursor);
        break;
    case kMCOverlay_DeleteDone:
        mDelete = false;
        mSaveInProgress = false;
        break;
    case kMCOverlay_DeleteFailed:
        mDelete = false;
        callbackDeleteFailed();
        mSaveInProgress = false;
        break;
    case kMCOverlay_SaveDone:
        mSaveInProgress = false;
        mSaved = true;
        mSaveProfileID = -1;
        break;
    case kMCOverlay_FormatConfirm:
        callbackConfirmFormat();
        mFlash = 1.0f;
        mFlashStep = 0.01667f;
        break;
    case kMCOverlay_FormatFailed:
        callbackConfirmFormatFail();
        mSaveInProgress = false;
        break;
    case kMCOverlay_OverwriteConfirm:
        callbackConfirmOverwrite();
        mFlash = 1.0f;
        mFlashStep = 0.01667f;
        break;
    case kMCOverlay_SaveFailed:
        callbackConfirmSaveFailed();
        mSaveInProgress = false;
        break;
    case kMCOverlay_SaveTooBig:
        callbackConfirmSaveTooBig();
        break;
    case kMCOverlay_NoFreeBlocks:
        callbackConfirmNoFreeBlocks();
        break;
    case kMCOverlay_NoCardsError:
        callbackConfirmNoCards();
        break;
    case kMCOverlay_LoadFailed:
        callbackConfirmLoadFailed();
        mDisplayWaitTicks = 0;
        break;
    case kMCOverlay_LoadCorrupt:
        callbackFileCorrupt();
        break;
    case kMCOverlay_SaveCorrupt:
        callbackSaveFileCorrupt();
        break;
    case kMCOverlay_InitFormatConfirm:
        callbackConfirmFormat();
        mSaveInProgress = false;
        break;
    case kMCOverlay_InitFormatProgress:
        mSaveInProgress = true;
        mFlash = 1.0f;
        mFlashStep = 0.01667f;
        mDisplayWaitTicks = 120;
        mpMemCard->Format();
        break;
    case kMCOverlay_InitFormatFailed:
        callbackConfirmFormatFail();
        mSaveInProgress = false;
        break;
    case kMCOverlay_InitFormatDone:
        callbackConfirmFormatDone();
        mSaveInProgress = false;
        break;
    case kMCOverlay_InitDeleteConfirm:
        callbackConfirmDelete();
        mSaveInProgress = false;
        break;
    case kMCOverlay_InitDeleteProgress:
        mSaveInProgress = true;
        mFlash = 1.0f;
        mFlashStep = 0.01667f;
        mDisplayWaitTicks = 60;
        mCurrDeleteFile = 0;
        break;
    case kMCOverlay_InitDeleteFailed:
    case kMCOverlay_InitDeleteDone:
        mSaveInProgress = false;
        break;
    case kMCOverlay_CardInvalid:
    case kMCOverlay_CardDamaged:
        callbackConfirmInvalidCard();
        break;
    case kMCOverlay_FileExists:
        callbackFileExists();
        mSaveInProgress = false;
        break;
    case kMCOverlay_CardChanged:
        callbackCardChanged();
        mSaveInProgress = false;
        break;
    }
    mState = state;
}
#endif

INCLUDE_ASM("main/memcard", SetAction__17cMCOverlayManager23tMCOverlayManagerAction);
#ifdef SKIP_ASM
void cMCOverlayManager::SetAction(tMCOverlayManagerAction action)
{
    mAction = action;
    switch (action)
    {
    case kMCOVAction_LoadSave:
        break;
    case kMCOVAction_DeviceSelect:
        mFlash = 1.0f;
        mFlashStep = 0.01667f;
        mDisplayWaitTicks = 60;
        break;
    }
}
#endif

INCLUDE_ASM("main/memcard", ManagerGainState__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::ManagerGainState()
{
    mpMemCard = cMemCard::CreateInstance();
    mFlash = 1.0f;
    mStackDepth = 0;
    mFlashStep = 0.01667f;
}
#endif

INCLUDE_ASM("main/memcard", ManagerLoseState__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::ManagerLoseState()
{
    cMemCard::DeleteInstance(mpMemCard);
    mpMemCard = 0;
}
#endif

INCLUDE_ASM("main/memcard", update__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::update()
{
    switch (mAction)
    {
    case kMCOVAction_LoadSave:
        ManagerLoadSaveUpdate();
        break;
    case kMCOVAction_DeviceSelect:
        managerDeviceSelectUpdate();
        break;
    }
}
#endif

INCLUDE_ASM("main/memcard", managerDeviceSelectUpdate__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::managerDeviceSelectUpdate()
{
    mpMemCard->Update();
    if (mCheckCard)
    {
        if (mpMemCard->IsBusy())
        {
            return;
        }
        mCheckCard = false;
    }
    if (mMaxDevices == -1)
    {
        mMaxDevices = getMaxDevicesSupported();
    }
    if (!mpMemCard->IsBusy())
    {
        SetAction(kMCOVAction_LoadSave);
        // Built up as values: retail tests each state with xori/beqz rather than li/beq.
        bool notInitialising = false;
        bool initialising = GetState() == kMCOverlay_InitCardsCheck;
        if (!initialising)
        {
            initialising = GetState() == kMCOverlay_InitCardsCheckDone;
            if (!initialising)
            {
                initialising = GetState() == kMCOverlay_InitFileCheck;
                if (!initialising)
                {
                    initialising = GetState() == kMCOverlay_InitFileCheckDone;
                    if (!initialising)
                    {
                        notInitialising = GetState() != kMCOverlay_InitFileCheckDevice;
                    }
                }
            }
        }
        if (notInitialising)
        {
            SetState(kMCOverlay_CheckCards);
        }
    }
    if (mState == kMCOverlay_InitCardsCheck)
    {
        UpdateInitCardsCheck();
    }
    else if (mState == kMCOverlay_InitFileCheck)
    {
        UpdateInitFileCheck();
    }
    else if (mState == kMCOverlay_InitFileCheckDevice)
    {
        UpdateInitFileCheckDevice();
    }
}
#endif

INCLUDE_ASM("main/memcard", isLoadCardStatusErrorUnacknowledged__17cMCOverlayManager);
#ifdef SKIP_ASM
bool cMCOverlayManager::isLoadCardStatusErrorUnacknowledged()
{
    int state = mCurrDeviceStateLast;
    state &= ~4;
    state &= ~0x10;
    return !mCurrDeviceStateAck && state != 0;
}
#endif

INCLUDE_ASM("main/memcard", ManagerLoadSaveUpdate__17cMCOverlayManager);
#ifdef SKIP_ASM
// Inline state tests. With one side by reference an equality compiles to retail's xori chain, and the
// two grouped tests are built as 0/1 values before they are branched on.
static inline bool func_unknownIsSame(int value, const int& other)
{
    return value == other;
}

static inline bool func_unknownIsActive(const tMCOverlayManagerState& state)
{
    return !(func_unknownIsSame(state, kMCOverlay_SaveFailed) || func_unknownIsSame(state, kMCOverlay_LoadFailed) || func_unknownIsSame(state, kMCOverlay_LoadCorrupt) || func_unknownIsSame(state, kMCOverlay_DeleteFailed) || func_unknownIsSame(state, kMCOverlay_FormatFailed));
}

static inline bool func_unknownCanCheck(const tMCOverlayManagerState& state, const int& device)
{
    return !(func_unknownIsSame(state, kMCOverlay_SaveFailed) || func_unknownIsSame(state, kMCOverlay_LoadFailed) || func_unknownIsSame(state, kMCOverlay_LoadCorrupt) || func_unknownIsSame(state, kMCOverlay_DeleteFailed) || func_unknownIsSame(state, kMCOverlay_FormatFailed) || func_unknownIsSame(state, kMCOverlay_InitCardsCheck) || func_unknownIsSame(state, kMCOverlay_InitCardsCheckDone) || func_unknownIsSame(state, kMCOverlay_InitFileCheck) || func_unknownIsSame(state, kMCOverlay_InitFileCheckDone) || func_unknownIsSame(state, kMCOverlay_InitFileCheckWait) || func_unknownIsSame(state, kMCOverlay_InitFileCheckDevice) || device < 0);
}

void cMCOverlayManager::ManagerLoadSaveUpdate()
{
    if (mState == kMCOverlay_Done)
    {
        return;
    }

    mSaveOk = false;
    mLoadOk = false;
    mDeleteOk = false;
    mCancelOk = false;
    mpMemCard->Update();

    if (mpMemCard->IsBusy() || func_unknownIsActive(mState))
    {
        if (mState == kMCOverlay_Save || mState == kMCOverlay_Load)
        {
            mCancelOk = true;
            mSaveOk = mpMemCard->IsAvailable() && !mpMemCard->IsFileSlotBroken(mFileCursor)
                && !mpMemCard->IsFileSlotDisabled(mFileCursor);
            mLoadOk = mpMemCard->IsFormatted() && mpMemCard->IsEncodingCorrect() && !mpMemCard->IsDamaged()
                && !mpMemCard->IsWrongDevice() && mpMemCard->HasFileName(mFileCursor)
                && !mpMemCard->IsFileSlotBroken(mFileCursor) && !mpMemCard->IsFileSlotDisabled(mFileCursor);
            if (mState == kMCOverlay_Load)
            {
                mDeleteOk = false;
            }
            else
            {
                mDeleteOk = mpMemCard->HasFileName(mFileCursor);
            }
        }
        if (mpMemCard->CardChanged())
        {
            mCardChanged = true;
            mpMemCard->ClearCardChanged();
        }
    }

    // Keep the info of the last device checked up to date.
    if (!mpMemCard->IsBusy() && func_unknownCanCheck(mState, mLastCheckDevice))
    {
        if (!mDevices[mLastCheckDevice].bPluggedIn)
        {
            if (mpMemCard->IsAvailable(mLastCheckDevice))
            {
                if (mLastCheckDevice == mSelectedDevice)
                {
                    SetState(kMCOverlay_InitCardsCheck);
                }
                else
                {
                    GatherDeviceInfo(mLastCheckDevice);
                }
            }
            else
            {
                MEM_fill(&mDevices[mLastCheckDevice], 0, sizeof(sdevice));
                if (mSelectedDevice == mLastCheckDevice && !callbackIsDeviceSelected() && !callbackIsSavePressed()
                    && !callbackIsLoadPressed() && !callbackIsDeletePressed() && !callbackIsFormatPressed()
                    && !isInSaveOperation() && !isInDeleteOperation() && !isInLoadOperation())
                {
                    OnHighlightNextDevice();
                }
            }
        }
        else if (!mpMemCard->IsAvailable(mLastCheckDevice))
        {
            MEM_fill(&mDevices[mLastCheckDevice], 0, sizeof(sdevice));
        }
        else
        {
            GatherDeviceInfo(mLastCheckDevice);
        }
    }

    if (!mpMemCard->IsBusy())
    {
        if (mCheckCard)
        {
            mCheckCard = false;
            mCheckDeviceTicks = 5;
        }
        if (mState == kMCOverlay_Save || mState == kMCOverlay_Load)
        {
            if (callbackIsNextDevicePressed())
            {
                int device = mSelectedDevice;
                OnHighlightNextDevice();
                if (device != mSelectedDevice)
                {
                    InitiateFileCheck();
                }
            }
            else if (callbackIsPrevDevicePressed())
            {
                int device = mSelectedDevice;
                OnHighlightPrevDevice();
                if (device != mSelectedDevice)
                {
                    InitiateFileCheck();
                }
            }
        }
    }

    // Poll the other devices for changes every few ticks.
    bool poll = false;
    if (mState == kMCOverlay_Save || mState == kMCOverlay_SaveCorrupt || mState == kMCOverlay_SaveFailed
        || mState == kMCOverlay_Load || mState == kMCOverlay_NoCardsError || mState == kMCOverlay_NoFreeBlocks
        || mState == kMCOverlay_DeleteConfirm || mState == kMCOverlay_OverwriteConfirm
        || mState == kMCOverlay_FormatConfirm)
    {
        mCheckDeviceTicks--;
        if (!mCheckCard && mCheckDeviceTicks <= 0)
        {
            poll = mpMemCard->IsBusy() == false;
        }
    }
    if (poll)
    {
        bool recheck = false;
        int i;
        for (i = 0; i < getMaxDevicesSupported(); i++)
        {
            if (mpMemCard->IsDeviceChanged(i))
            {
                if (i > mLastCheckDevice || mLastCheckDevice == getMaxDevicesSupported() - 1)
                {
                    mCurrCheckDevice = i;
                    mLastCheckDevice = i;
                    if (i != mSelectedDevice)
                    {
                        recheck = true;
                    }
                    mpMemCard->CheckDevice(i);
                    mCheckCard = true;
                    mpMemCard->ClearDeviceChanges(mCurrCheckDevice);
                    break;
                }
            }
        }
        if (recheck)
        {
            checkDevice(mSelectedDevice);
        }
    }

    switch (mState)
    {
    case kMCOverlay_InitCardsCheck:
        UpdateInitCardsCheck();
        break;
    case kMCOverlay_InitCardsCheckDone:
        UpdateInitCardsCheckDone();
        break;
    case kMCOverlay_InitFileCheckWait:
        UpdateInitFileCheckWait();
        break;
    case kMCOverlay_InitFileCheckDevice:
        UpdateInitFileCheckDevice();
        break;
    case kMCOverlay_InitFileCheck:
        UpdateInitFileCheck();
        break;
    case kMCOverlay_InitFileCheckDone:
        UpdateInitFileCheckDone();
        break;
    case kMCOverlay_CheckCardsWait:
        UpdateCheckCardsWait();
        break;
    case kMCOverlay_CheckCards:
        UpdateCheckCards();
        break;
    case kMCOverlay_NoCardsError:
        UpdateNoCardsError();
        break;
    case kMCOverlay_CardInvalid:
        UpdateCardInvalid();
        break;
    case kMCOverlay_ReadingCard:
        UpdateReadingCard();
        break;
    case kMCOverlay_FormatConfirm:
        UpdateFormatConfirm();
        break;
    case kMCOverlay_FormatProgress:
        UpdateFormatProgress();
        break;
    case kMCOverlay_FormatFailed:
        UpdateFormatFailed();
        break;
    case kMCOverlay_SaveCorrupt:
        UpdateSaveCorrupt();
        break;
    case kMCOverlay_SaveDone:
        UpdateSaveDone();
        break;
    case kMCOverlay_SaveFailed:
        UpdateSaveFailed();
        break;
    case kMCOverlay_SaveTooBig:
        UpdateSaveTooBig();
        break;
    case kMCOverlay_NoFreeBlocks:
        UpdateNoFreeBlocks();
        break;
    case kMCOverlay_PreSaveFile:
        UpdatePreSaveFile();
        break;
    case kMCOverlay_PreSaveFileDelete:
        UpdatePreSaveFileDelete();
        break;
    case kMCOverlay_CreateFile:
        UpdateCreateFile();
        break;
    case kMCOverlay_SaveFile:
        UpdateSaveFile();
        break;
    case kMCOverlay_SaveProgress:
        UpdateSaveProgress();
        break;
    case kMCOverlay_Save:
        UpdateSave();
        break;
    case kMCOverlay_SaveClosing:
        UpdateSaveClosing();
        break;
    case kMCOverlay_LoadDoneWait:
        UpdateLoadDoneWait();
        break;
    case kMCOverlay_LoadDone:
        UpdateLoadDone();
        break;
    case kMCOverlay_LoadFailed:
        UpdateLoadFailed();
        break;
    case kMCOverlay_LoadCorrupt:
        UpdateLoadCorrupt();
        break;
    case kMCOverlay_LoadConfirm:
        UpdateLoadConfirm();
        break;
    case kMCOverlay_LoadStart:
        UpdateLoadStart();
        break;
    case kMCOverlay_LoadProgress:
        UpdateLoadProgress();
        break;
    case kMCOverlay_Load:
        UpdateLoad();
        break;
    case kMCOverlay_LoadClosing:
        UpdateLoadClosing();
        break;
    case kMCOverlay_LoadFileNotFound:
        UpdateLoadFileNotFound();
        break;
    case kMCOverlay_DeleteConfirm:
        UpdateDeleteConfirm();
        break;
    case kMCOverlay_DeleteProgress:
        UpdateDeleteProgress();
        break;
    case kMCOverlay_DeleteDoneWait:
        UpdateDeleteDoneWait();
        break;
    case kMCOverlay_DeleteDone:
        UpdateDeleteDone();
        break;
    case kMCOverlay_DeleteFailed:
        UpdateDeleteFailed();
        break;
    case kMCOverlay_OverwriteConfirm:
        UpdateOverwriteConfirm();
        break;
    case kMCOverlay_InitFormatConfirm:
        UpdateInitFormatConfirm();
        break;
    case kMCOverlay_InitFormatProgress:
        UpdateInitFormatProgress();
        break;
    case kMCOverlay_InitFormatFailed:
        UpdateInitFormatFailed();
        break;
    case kMCOverlay_InitFormatDone:
        UpdateInitFormatDone();
        break;
    case kMCOverlay_InitDeleteConfirm:
        UpdateInitDeleteConfirm();
        break;
    case kMCOverlay_InitDeleteProgress:
        UpdateInitDeleteProgress();
        break;
    case kMCOverlay_InitDeleteFailed:
        UpdateInitDeleteFailed();
        break;
    case kMCOverlay_InitDeleteDone:
        UpdateInitDeleteDone();
        break;
    case kMCOverlay_CardUnusable:
        UpdateCardUnusable();
        break;
    case kMCOverlay_CardDamaged:
        UpdateCardDamaged();
        break;
    case kMCOverlay_FileExists:
        UpdateFileExists();
        break;
    case kMCOverlay_CardChanged:
        UpdateCardChanged();
        break;
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateInitCardsCheck__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateInitCardsCheck()
{
    if (!mpMemCard->IsBusy())
    {
        SetState(kMCOverlay_InitCardsCheckDone);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateInitCardsCheckDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateInitCardsCheckDone()
{
}
#endif

INCLUDE_ASM("main/memcard", UpdateInitFileCheckWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateInitFileCheckWait()
{
    if (!mpMemCard->IsBusy())
    {
        SetState(kMCOverlay_InitFileCheck);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateInitFileCheckDevice__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateInitFileCheckDevice()
{
    if (!mpMemCard->IsBusy())
    {
        if (!mpMemCard->IsAvailable(mSelectedDevice))
        {
            SetState(kMCOverlay_CheckCardsWait);
            callbackDisplayNoCards();
        }
        else
        {
            InitiateFileCheck();
            callbackDisplayNoFiles();
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateFileExists__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateFileExists()
{
    if (!mpMemCard->IsBusy())
    {
        if (callbackIsCancelPressed())
        {
            SetState(kMCOverlay_CheckCards);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateCardChanged__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateCardChanged()
{
    if (!mpMemCard->IsBusy())
    {
        if (callbackIsCancelPressed())
        {
            CancelCardOp(false);
            mCardChanged = false;
            RecheckCard();
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateInitFileCheck__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateInitFileCheck()
{
    if (!mpMemCard->IsBusy())
    {
        SetState(kMCOverlay_InitFileCheckDone);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateInitFileCheckDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateInitFileCheckDone()
{
}
#endif

INCLUDE_ASM("main/memcard", UpdateCheckCardsWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateCheckCardsWait()
{
    if (mDisplayWaitTicks-- <= 0)
    {
        SetState(kMCOverlay_CheckCards);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateCheckCards__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateCheckCards()
{
    if (mpMemCard->IsBusy())
    {
        return;
    }

    bool inOperation = isInSaveOperation() || isInDeleteOperation() || isInLoadOperation();
    if (mShowCardChangeNotify && mCardChanged && inOperation)
    {
        SetState(kMCOverlay_CardChanged);
        return;
    }

    int lastState = mCurrDeviceStateLast;
    if (updateDeviceStateMonitor())
    {
        if (mPollForNoCard || inOperation)
        {
            if (mCurrDeviceStateLast & 8)
            {
                TriggerPollNoCardError();
                return;
            }
        }
        if (!(mCurrDeviceStateLast & 8))
        {
            if (mCurrDeviceStateLast & 1)
            {
                SetState(kMCOverlay_CardInvalid);
                return;
            }
            if (mPollForUnformatted && (mCurrDeviceStateLast & 0x10))
            {
                SetState(kMCOverlay_InitFormatConfirm);
                return;
            }
        }
        if (!(mCurrDeviceStateLast & 8) && (lastState & 8))
        {
            InitiateFileCheck();
            return;
        }
        int released = lastState & ~4;
        if (mCurrDeviceStateLast == 0 && released)
        {
            InitiateFileCheck();
            return;
        }
    }

    if (!inOperation)
    {
        if (mCardChanged)
        {
            mCardChanged = false;
            RecheckCard();
            return;
        }
        if (mCurrDeviceStateLast & 8)
        {
            SetState(kMCOverlay_InitCardsCheck);
            return;
        }
    }

    if (mSave)
    {
        if (!mpMemCard->IsFormatted() || !mpMemCard->IsEncodingCorrect() || mpMemCard->IsDamaged() ||
            mpMemCard->IsWrongDevice())
        {
            SetState(kMCOverlay_Save);
        }
        else
        {
            SetState(kMCOverlay_ReadingCard);
        }
    }
    else
    {
        if (mpMemCard->IsFormatted() && mpMemCard->IsEncodingCorrect() && !mpMemCard->IsDamaged() &&
            !mpMemCard->IsWrongDevice())
        {
            SetState(kMCOverlay_ReadingCard);
        }
        else
        {
            SetState(kMCOverlay_Load);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateNoCardsError__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateNoCardsError()
{
    if (!mpMemCard->IsBusy())
    {
        if (callbackIsCancelPressed())
        {
            CancelCardOp(false);
        }
        else if (callbackIsRetryPressed())
        {
            RetryCardOp();
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", CheckForCard__17cMCOverlayManagerb);
#ifdef SKIP_ASM
// Unnamed: moves to the state that matches the card's status. A usable card only moves on when asked to
// (the flag).
void cMCOverlayManager::CheckForCard(bool proceed)
{
    if (!mpMemCard->IsAvailable())
    {
        if (mpMemCard->IsInvalid() || mpMemCard->IsDamaged() || mpMemCard->IsWrongDevice())
        {
            SetState(kMCOverlay_CardInvalid);
        }
        else
        {
            // As a bool local: retail tests it with xori/beqz rather than li/beq.
            bool already = mState == kMCOverlay_NoCardsError;
            if (!already)
            {
                SetState(kMCOverlay_NoCardsError);
            }
        }
    }
    else if (mpMemCard->IsFormatted() && mpMemCard->IsEncodingCorrect() && !mpMemCard->IsDamaged() &&
             !mpMemCard->IsWrongDevice())
    {
        if (proceed)
        {
            SetState(kMCOverlay_ReadingCard);
        }
    }
    else
    {
        if (mSave)
        {
            SetState(kMCOverlay_Save);
        }
        else
        {
            SetState(kMCOverlay_Load);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", CancelCardOp__17cMCOverlayManagerb);
#ifdef SKIP_ASM
void cMCOverlayManager::CancelCardOp(bool showFailMessage)
{
    mSaveInProgress = false;
    if (mSave)
    {
        mSave = false;
        WriteFailed(showFailMessage);
    }
    mDelete = false;
    mFormatPressedBuffered = false;
    mCurrDeviceStateAck = true;
    SetState(kMCOverlay_Done);
}
#endif

INCLUDE_ASM("main/memcard", RetryCardOp__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::RetryCardOp()
{
    if (mSave)
    {
        mSaveInProgress = false;
        if (mWriteInProgress)
        {
            mpMemCard->SetWriteFailed();
        }
        SetState(kMCOverlay_CheckCardsWait);
    }
    else
    {
        mCurrDeviceStateAck = false;
        if (mRetryToInit)
        {
            selectDevice(0);
            setSelectedDevice();
            SetState(kMCOverlay_InitCardsCheck);
        }
        else if (!hasCardStatusCriticalError())
        {
            InitiateFileCheck();
        }
        else
        {
            RecheckCard();
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", TriggerPollNoCardError__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::TriggerPollNoCardError()
{
    SetState(kMCOverlay_NoCardsError);
}
#endif

INCLUDE_ASM("main/memcard", UpdateCardInvalid__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateCardInvalid()
{
    if (!mpMemCard->IsBusy())
    {
        if (callbackIsCancelPressed())
        {
            CancelCardOp(true);
        }
        else if (callbackIsRetryPressed())
        {
            RetryCardOp();
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateReadingCard__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateReadingCard()
{
    bool changed = updateDeviceStateMonitor();

    if (mDisplayWaitTicks-- > 0)
    {
        return;
    }
    if (mpMemCard->IsBusy())
    {
        return;
    }

    if (mCardChanged)
    {
        bool inOperation = isInSaveOperation() || isInDeleteOperation() || isInLoadOperation();
        if (mShowCardChangeNotify && inOperation)
        {
            SetState(kMCOverlay_CardChanged);
            return;
        }
        if (mpMemCard->IsFormatted() && mpMemCard->IsEncodingCorrect() && !mpMemCard->IsDamaged() &&
            !mpMemCard->IsWrongDevice())
        {
            SetState(kMCOverlay_ReadingCard);
            return;
        }
    }

    if (mSave)
    {
        int state = mCurrDeviceStateLast;
        if (!(state & 8))
        {
            if (state & 1)
            {
                SetState(kMCOverlay_SaveFailed);
                return;
            }
            if (mpMemCard->IsFormatted() && mpMemCard->IsEncodingCorrect() && !mpMemCard->IsDamaged() &&
                !mpMemCard->IsWrongDevice() && mpMemCard->GetNumFiles() == 0)
            {
                int required = mpMemCard->SpaceRequired();
                if (mpMemCard->GetFreeSpace() < required || mpMemCard->GetFreeDirEntries() == 0)
                {
                    SetState(kMCOverlay_SaveTooBig);
                    return;
                }
            }
        }
        else if (changed)
        {
            TriggerPollNoCardError();
            return;
        }
        GatherDeviceInfo();
        SetState(kMCOverlay_Save);
        return;
    }

    bool inOperation = isInSaveOperation() || isInDeleteOperation() || isInLoadOperation();
    if (mPollForNoCard || inOperation)
    {
        if (mCurrDeviceStateLast & 8)
        {
            TriggerPollNoCardError();
            return;
        }
    }
    else if (mCurrDeviceStateLast & 8)
    {
        // No card: straight to loading (retail shares the tail below).
        goto load;
    }
    if (mCurrDeviceStateLast & 1)
    {
        if (callbackIsLoadPressed())
        {
            SetState(kMCOverlay_LoadFailed);
        }
        else
        {
            SetState(kMCOverlay_CardInvalid);
        }
        return;
    }
load:
    GatherDeviceInfo();
    SetState(kMCOverlay_Load);
}
#endif

INCLUDE_ASM("main/memcard", UpdateFormatConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateFormatConfirm()
{
    if (!mCheckCard)
    {
        if (!mpMemCard->IsAvailable())
        {
            SetState(kMCOverlay_NoCardsError);
            return;
        }
        if (mpMemCard->DidFormatFail())
        {
            SetState(kMCOverlay_FormatFailed);
            return;
        }
        if (mFormatPressedBuffered)
        {
            mFormatPressedBuffered = false;
            SetState(kMCOverlay_FormatProgress);
            return;
        }
    }
    if (callbackIsCancelPressed())
    {
        CancelCardOp(false);
    }
    else if (callbackIsFormatPressed())
    {
        mFormatPressedBuffered = true;
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateFormatProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateFormatProgress()
{
    if (mDisplayWaitTicks-- <= 0)
    {
        if (!mpMemCard->IsBusy())
        {
            if (mpMemCard->DidFormatFail())
            {
                SetState(kMCOverlay_FormatFailed);
            }
            else
            {
                SetState(kMCOverlay_PreSaveFile);
            }
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateFormatFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateFormatFailed()
{
    if (callbackIsCancelPressed())
    {
        CancelCardOp(false);
        checkDevice(mSelectedDevice);
        mCheckCard = true;
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveFailed()
{
    if (!mpMemCard->IsBusy())
    {
        if (callbackIsCancelPressed())
        {
            CancelCardOp(false);
        }
        else if (callbackIsRetryPressed())
        {
            mSave = true;
            RetryCardOp();
            mCurrDeviceStateAck = false;
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveTooBig__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveTooBig()
{
    if (!mpMemCard->IsBusy())
    {
        if (callbackIsCancelPressed())
        {
            CancelCardOp(false);
        }
        else if (callbackIsRetryPressed())
        {
            RetryCardOp();
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateNoFreeBlocks__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateNoFreeBlocks()
{
    if (!mpMemCard->IsBusy())
    {
        if (callbackIsRetryPressed())
        {
            RetryCardOp();
        }
        else if (callbackIsCancelPressed())
        {
            CancelCardOp(false);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveDone()
{
    SetState(kMCOverlay_Done);
}
#endif

INCLUDE_ASM("main/memcard", UpdatePreSaveFile__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdatePreSaveFile()
{
    if (mpMemCard->HasFileName(mFileCursor) || mpMemCard->IsFileSlotBroken(mFileCursor))
    {
        SetState(kMCOverlay_PreSaveFileDelete);
    }
    else
    {
        SetState(kMCOverlay_CreateFile);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdatePreSaveFileDelete__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdatePreSaveFileDelete()
{
    if (!mpMemCard->IsBusy())
    {
        if (mpMemCard->DidErrorOccur())
        {
            SetState(kMCOverlay_SaveFailed);
        }
        else
        {
            SetState(kMCOverlay_CreateFile);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateCreateFile__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateCreateFile()
{
    if (!mpMemCard->IsBusy())
    {
        if (mpMemCard->DidErrorOccur())
        {
            if (mpMemCard->FileExistsError())
            {
                SetState(kMCOverlay_FileExists);
            }
            else
            {
                SetState(kMCOverlay_SaveFailed);
            }
        }
        else
        {
            SetState(kMCOverlay_SaveFile);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveFile__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveFile()
{
    mProgress = (float)mSavedSize / (float)mSize;
    if (mpMemCard->DidErrorOccur())
    {
        WriteFailed(true);
    }
    else
    {
        SetState(kMCOverlay_SaveProgress);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveProgress()
{
    mProgress = (float)mSavedSize / (float)mSize;
    mDisplayWaitTicks--;
    if (mpMemCard->DidErrorOccur())
    {
        WriteFailed(true);
    }
    else if (mpMemCard->IsWriteWaiting() == 1)
    {
        if (mSavedSize < mSize)
        {
            if (!callbackWriteUpdate(mSize - mSavedSize))
            {
                WriteFailed(true);
            }
        }
        else
        {
            writeClose();
            callbackWriteEnd();
            SetState(kMCOverlay_SaveClosing);
        }
    }
    else if (mpMemCard->DidErrorOccur())
    {
        WriteFailed(true);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateSave__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSave()
{
    if (mCheckCard)
    {
        return;
    }

    if (mShowCardChangeNotify && mCardChanged)
    {
        SetState(kMCOverlay_CardChanged);
        return;
    }

    bool changed = updateDeviceStateMonitor();
    if (!callbackIsSavePressed() && changed)
    {
        if (mCurrDeviceStateLast & 8)
        {
            TriggerPollNoCardError();
            return;
        }
        if (mCurrDeviceStateLast & 0x10)
        {
            SetState(kMCOverlay_InitFormatConfirm);
            return;
        }
        if (mCurrDeviceStateLast & 2)
        {
            SetState(kMCOverlay_CardDamaged);
            return;
        }
        if (mCurrDeviceStateLast & 1)
        {
            SetState(kMCOverlay_CardInvalid);
            return;
        }
        if (mCurrDeviceStateLast & 4)
        {
            SetState(kMCOverlay_NoFreeBlocks);
            return;
        }
    }

    if (mCardChanged)
    {
        mCardChanged = false;
        RecheckCard();
        return;
    }

    if (callbackIsCancelPressed())
    {
        SetState(kMCOverlay_Done);
        return;
    }

    if (callbackIsSavePressed())
    {
        mFlash = 1.0f;
        mFlashStep = 0.01667f;
        if (mSaveOk)
        {
            if (mpMemCard->IsFormatted() && mpMemCard->IsEncodingCorrect() && !mpMemCard->IsDamaged()
                && !mpMemCard->IsWrongDevice())
            {
                if (!mpMemCard->HasFileName(mFileCursor))
                {
                    if (mpMemCard->SpaceRequired() > mpMemCard->GetFreeSpace() || !mpMemCard->GetFreeDirEntries())
                    {
                        SetState(kMCOverlay_SaveTooBig);
                        return;
                    }
                }

                // The new name may not match another file's title.
                int i;
                for (i = 0; i < 6; i++)
                {
                    if (mpMemCard->HasFileName(i))
                    {
                        unsigned short title[256];
                        mpMemCard->GetTitleString(i, title);
                        if (USTR_compare(mNewFileName, title) == 0 && i != mFileCursor)
                        {
                            SetState(kMCOverlay_FileExists);
                            return;
                        }
                    }
                }

                if (mpMemCard->HasFileName(mFileCursor))
                {
                    mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
                    SetState(kMCOverlay_OverwriteConfirm);
                    return;
                }
                SetState(kMCOverlay_PreSaveFile);
            }
            else
            {
                SetState(kMCOverlay_FormatConfirm);
                return;
            }
        }
        else if (mpMemCard->IsFileSlotBroken(mFileCursor))
        {
            SetState(kMCOverlay_SaveCorrupt);
        }
        else if (mpMemCard->IsFileSlotDisabled(mFileCursor))
        {
            SetState(kMCOverlay_NoFreeBlocks);
        }
        else if (!mpMemCard->IsAvailable())
        {
            SetState(kMCOverlay_SaveFailed);
        }
    }

    if (callbackIsDeletePressed() && mDeleteOk)
    {
        mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
        SetState(kMCOverlay_DeleteConfirm);
    }
}
#endif

INCLUDE_ASM("main/memcard", setSelectedDevice__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::setSelectedDevice()
{
    if (mLastMountedDevice != mSelectedDevice)
    {
        mLastMountedDevice = mSelectedDevice;
        mCurrDeviceStateLast = 0;
        mCurrDeviceStateAck = false;
    }
    checkDevice(mSelectedDevice);
}
#endif

INCLUDE_ASM("main/memcard", selectDevice__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::selectDevice(int Device)
{
    mSelectedDevice = Device;
}
#endif

INCLUDE_ASM("main/memcard", checkDevice__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::checkDevice(int iSlot)
{
    mCurrCheckDevice = iSlot;
    mpMemCard->CheckDevice(iSlot);
}
#endif

INCLUDE_ASM("main/memcard", ReturnToDevSelectScreen__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::ReturnToDevSelectScreen()
{
    mLastCheckDevice = -1;
    mCurrCheckDevice = 0;
    mSave = false;
    mDelete = false;
    mFormatPressedBuffered = false;
    SetState(kMCOverlay_Idle);
    SetAction(kMCOVAction_DeviceSelect);
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveClosing__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveClosing()
{
    mDisplayWaitTicks--;
    if (!mpMemCard->IsBusy())
    {
        if (mpMemCard->DidErrorOccur())
        {
            SetState(kMCOverlay_SaveFailed);
        }
        else if (mDisplayWaitTicks <= 0)
        {
            callbackSaveSuccess();
            SetState(kMCOverlay_SaveDone);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadFailed()
{
    if (!mpMemCard->IsBusy())
    {
        if (callbackIsCancelPressed())
        {
            SetState(kMCOverlay_CheckCards);
        }
        else if (callbackIsRetryPressed())
        {
            SetState(kMCOverlay_ReadingCard);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadFileNotFound__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadFileNotFound()
{
    CancelCardOp(true);
    callbackFileNotFound();
}
#endif

INCLUDE_ASM("main/memcard", UpdateSaveCorrupt__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateSaveCorrupt()
{
    if (!mpMemCard->IsBusy())
    {
        if (!mCheckCard && !mpMemCard->IsAvailable())
        {
            SetState(kMCOverlay_NoCardsError);
        }
        else if (callbackIsCancelPressed())
        {
            CancelCardOp(false);
        }
        else if (callbackIsRetryPressed())
        {
            RetryCardOp();
        }
        else if (callbackIsDeletePressed())
        {
            mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
            SetState(kMCOverlay_DeleteProgress);
        }
        else if (callbackIsOverwritePressed())
        {
            SetState(kMCOverlay_PreSaveFile);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadCorrupt__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadCorrupt()
{
    if (!mpMemCard->IsBusy())
    {
        if (callbackIsCancelPressed())
        {
            CancelCardOp(true);
        }
        else if (callbackIsRetryPressed())
        {
            RetryCardOp();
        }
        else
        {
            callbackIsDeletePressed();
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadDoneWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadDoneWait()
{
    if (mDisplayWaitTicks > 0)
    {
        mDisplayWaitTicks--;
    }
    else if (!mpMemCard->IsBusy())
    {
        if (mpMemCard->DidErrorOccur())
        {
            SetState(kMCOverlay_LoadFailed);
            callbackReadFailed();
        }
        else
        {
            SetState(kMCOverlay_LoadDone);
            callbackReadSuccess();
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadDone()
{
    SetState(kMCOverlay_Done);
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadConfirm()
{
    if (!mpMemCard->IsBusy())
    {
        if (!mpMemCard->IsAvailable())
        {
            SetState(kMCOverlay_NoCardsError);
        }
        else if (callbackIsLoadPressed())
        {
            SetState(kMCOverlay_LoadStart);
        }
        else if (callbackIsCancelPressed())
        {
            SetState(kMCOverlay_Load);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadStart__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadStart()
{
    if (mpMemCard->DidErrorOccur())
    {
        SetState(kMCOverlay_LoadFailed);
        callbackReadFailed();
    }
    else
    {
        SetState(kMCOverlay_LoadProgress);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadProgress()
{
    mDisplayWaitTicks--;
    mProgress = (float)mpMemCard->GetDataSize() / (float)mSize;
    if (mpMemCard->DidErrorOccur())
    {
        SetState(kMCOverlay_LoadFailed);
        callbackReadFailed();
    }
    else if (mpMemCard->IsReadWaiting() == 1)
    {
        if (mLoadedSize < mSize)
        {
            if (!callbackReadUpdate(mSize - mLoadedSize))
            {
                ReadFailed();
            }
        }
        else if (!callbackReadEnd())
        {
            mpMemCard->SetBrokenFile(mFileCursor);
            ReadFailed();
        }
        else
        {
            readClose();
            SetState(kMCOverlay_LoadClosing);
        }
    }
    else if (mpMemCard->DidErrorOccur())
    {
        callbackReadFailed();
        SetState(kMCOverlay_LoadFailed);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoad__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoad()
{
    if (mCheckCard)
    {
        return;
    }

    bool inOperation = isInSaveOperation() || isInDeleteOperation() || isInLoadOperation();
    int lastState = mCurrDeviceStateLast;
    bool changed = updateDeviceStateMonitor();

    if (!callbackIsLoadPressed() && changed)
    {
        if (mCurrDeviceStateLast & 8)
        {
            if (mPollForNoCard || callbackIsLoadPressed() || callbackIsDeletePressed() || inOperation)
            {
                TriggerPollNoCardError();
                return;
            }
        }
        else
        {
            if (mPollForUnformatted && (mCurrDeviceStateLast & 0x10))
            {
                SetState(kMCOverlay_InitFormatConfirm);
                return;
            }
            if (mCurrDeviceStateLast & 1)
            {
                SetState(kMCOverlay_CardInvalid);
                return;
            }
            if (mPollForFullCard && (mCurrDeviceStateLast & 4))
            {
                SetState(kMCOverlay_NoFreeBlocks);
                return;
            }
        }
        if (!(mCurrDeviceStateLast & 8) && (lastState & 8))
        {
            InitiateFileCheck();
            return;
        }
        int released = lastState & ~4;
        if (mCurrDeviceStateLast == 0 && released)
        {
            InitiateFileCheck();
            return;
        }
    }

    if (!inOperation)
    {
        if (mCardChanged)
        {
            mCardChanged = false;
            RecheckCard();
        }
        if (mCurrDeviceStateLast & 8)
        {
            SetState(kMCOverlay_InitCardsCheck);
            return;
        }
    }

    callbackLoadReady();
    bool loading = GetState() == kMCOverlay_Load;
    if (!loading)
    {
        return;
    }

    if (callbackIsLoadPressed())
    {
        if (mLoadOk)
        {
            SetState(kMCOverlay_LoadStart);
        }
        else if (!mpMemCard->IsAvailable())
        {
            SetState(kMCOverlay_LoadFailed);
        }
        else if (!mpMemCard->HasFileName(mFileCursor))
        {
            SetState(kMCOverlay_LoadCorrupt);
        }
        else if (mpMemCard->IsFileSlotBroken(mFileCursor))
        {
            SetState(kMCOverlay_LoadCorrupt);
        }
    }
    else if (callbackIsDeletePressed())
    {
        if (mDeleteOk)
        {
            mpMemCard->GetTitleString(mFileCursor, mActiveTitleString);
            SetState(kMCOverlay_DeleteConfirm);
        }
    }
    else if (callbackIsCancelPressed())
    {
        SetState(kMCOverlay_Done);
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateLoadClosing__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateLoadClosing()
{
    mDisplayWaitTicks--;
    if (!mpMemCard->IsBusy())
    {
        if (mpMemCard->DidErrorOccur())
        {
            SetState(kMCOverlay_LoadFailed);
            callbackReadFailed();
        }
        else if (mDisplayWaitTicks <= 0)
        {
            SetState(kMCOverlay_LoadDoneWait);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateDeleteConfirm()
{
    if (!mpMemCard->IsBusy())
    {
        if (!mpMemCard->IsAvailable())
        {
            SetState(kMCOverlay_NoCardsError);
        }
        else if (mpMemCard->DidErrorOccur())
        {
            SetState(kMCOverlay_DeleteFailed);
        }
        else if (callbackIsDeletePressed())
        {
            SetState(kMCOverlay_DeleteProgress);
        }
        else if (callbackIsCancelPressed())
        {
            CancelCardOp(true);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateDeleteProgress()
{
    if (!mpMemCard->IsBusy())
    {
        if (mpMemCard->DidErrorOccur())
        {
            SetState(kMCOverlay_DeleteFailed);
        }
        else
        {
            SetState(kMCOverlay_DeleteDoneWait);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateDeleteFailed()
{
    if (!mpMemCard->IsBusy())
    {
        if (callbackIsCancelPressed())
        {
            CancelCardOp(false);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteDoneWait__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateDeleteDoneWait()
{
    if (mDisplayWaitTicks > 0)
    {
        if (!mpMemCard->IsBusy())
        {
            if (mpMemCard->DidErrorOccur())
            {
                SetState(kMCOverlay_DeleteFailed);
                return;
            }
            mpMemCard->CheckDevice(mSelectedDevice);
        }
        mDisplayWaitTicks--;
    }
    else if (!mpMemCard->IsBusy())
    {
        if (mpMemCard->DidErrorOccur())
        {
            SetState(kMCOverlay_DeleteFailed);
        }
        else
        {
            SetState(kMCOverlay_DeleteDone);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateDeleteDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateDeleteDone()
{
    if (!mpMemCard->IsBusy())
    {
        if (callbackDeleteDone())
        {
            SetState(kMCOverlay_ReadingCard);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateOverwriteConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateOverwriteConfirm()
{
    if (!mpMemCard->IsBusy())
    {
        if (!mpMemCard->IsAvailable())
        {
            SetState(kMCOverlay_NoCardsError);
        }
        else if (mpMemCard->DidErrorOccur())
        {
            SetState(kMCOverlay_SaveFailed);
        }
        else if (callbackIsOverwritePressed())
        {
            SetState(kMCOverlay_PreSaveFile);
        }
        else if (callbackIsCancelPressed())
        {
            SetState(kMCOverlay_Done);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateInitFormatConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateInitFormatConfirm()
{
    if (!mpMemCard->IsBusy())
    {
        if (!mpMemCard->IsAvailable())
        {
            SetState(kMCOverlay_NoCardsError);
        }
        else if (callbackIsFormatPressed())
        {
            SetState(kMCOverlay_InitFormatProgress);
        }
        else if (callbackIsCancelPressed())
        {
            CancelCardOp(true);
        }
        else if (callbackIsRetryPressed())
        {
            RetryCardOp();
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateInitFormatProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateInitFormatProgress()
{
    if (mDisplayWaitTicks-- <= 0)
    {
        if (!mpMemCard->IsBusy())
        {
            if (mpMemCard->DidFormatFail())
            {
                SetState(kMCOverlay_InitFormatFailed);
            }
            else
            {
                SetState(kMCOverlay_InitFormatDone);
            }
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateInitFormatFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateInitFormatFailed()
{
    if (callbackIsCancelPressed())
    {
        SetState(kMCOverlay_Done);
        checkDevice(mSelectedDevice);
        mCheckCard = true;
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateInitFormatDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateInitFormatDone()
{
    SetState(kMCOverlay_ReadingCard);
}
#endif

INCLUDE_ASM("main/memcard", UpdateInitDeleteConfirm__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateInitDeleteConfirm()
{
    if (!mpMemCard->IsBusy())
    {
        if (!mpMemCard->IsAvailable())
        {
            SetState(kMCOverlay_NoCardsError);
        }
        else if (callbackIsDeletePressed())
        {
            SetState(kMCOverlay_InitDeleteProgress);
        }
        else if (callbackIsCancelPressed())
        {
            SetState(kMCOverlay_ReadingCard);
        }
        else
        {
            mpMemCard->CheckDevice(mSelectedDevice);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateInitDeleteProgress__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateInitDeleteProgress()
{
    mDisplayWaitTicks--;
    if (!mpMemCard->IsBusy() && mDisplayWaitTicks <= 0)
    {
        if (mpMemCard->DidErrorOccur())
        {
            SetState(kMCOverlay_InitDeleteFailed);
        }
        else if (mCurrDeleteFile < mpMemCard->GetNumFiles())
        {
            if (mpMemCard->IsFileSlotBroken(mCurrDeleteFile))
            {
                mpMemCard->DeleteFileSlot(mCurrDeleteFile);
            }
            mCurrDeleteFile++;
        }
        else
        {
            SetState(kMCOverlay_InitDeleteDone);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", UpdateInitDeleteFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateInitDeleteFailed()
{
    SetState(kMCOverlay_Done);
}
#endif

INCLUDE_ASM("main/memcard", UpdateInitDeleteDone__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateInitDeleteDone()
{
    SetState(kMCOverlay_ReadingCard);
}
#endif

INCLUDE_ASM("main/memcard", UpdateCardUnusable__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateCardUnusable()
{
    ReturnToDevSelectScreen();
}
#endif

INCLUDE_ASM("main/memcard", UpdateCardDamaged__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::UpdateCardDamaged()
{
    if (!mpMemCard->IsBusy())
    {
        if (callbackIsRetryPressed())
        {
            RetryCardOp();
        }
        else if (callbackIsCancelPressed())
        {
            CancelCardOp(true);
        }
    }
}
#endif

INCLUDE_ASM("main/memcard", WriteFile__17cMCOverlayManagerPCcPci);
#ifdef SKIP_ASM
void cMCOverlayManager::WriteFile(const char* name, char* data, int size)
{
    mSaveInProgress = true;
    mpMemCard->StartFileSlotWrite(name, data, size);
    mSavedSize = size;
}
#endif

INCLUDE_ASM("main/memcard", WriteFile__17cMCOverlayManagerPCUsPci);
#ifdef SKIP_ASM
void cMCOverlayManager::WriteFile(const unsigned short* name, char* data, int size)
{
    mSaveInProgress = true;
    mpMemCard->StartFileSlotWrite(name, data, size);
    mSavedSize = size;
}
#endif

INCLUDE_ASM("main/memcard", WriteFile__17cMCOverlayManageriPci);
#ifdef SKIP_ASM
void cMCOverlayManager::WriteFile(int slot, char* data, int size)
{
    mSaveInProgress = true;
    mpMemCard->StartFileSlotWrite(slot, data, size);
    mSavedSize = size;
}
#endif

INCLUDE_ASM("main/memcard", cleanUp__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::cleanUp()
{
    mpMemCard->CleanUp();
}
#endif

INCLUDE_ASM("main/memcard", GetMaxFiles__17cMCOverlayManager);
#ifdef SKIP_ASM
int cMCOverlayManager::GetMaxFiles()
{
    return mMaxFiles < mpMemCard->GetMaxFiles() ? mMaxFiles : mpMemCard->GetMaxFiles();
}
#endif

INCLUDE_ASM("main/memcard", WriteData__17cMCOverlayManagerPci);
#ifdef SKIP_ASM
void cMCOverlayManager::WriteData(char* data, int size)
{
    mSavedSize += size;
    mSaveInProgress = true;
    mpMemCard->WriteData(data, size);
}
#endif

INCLUDE_ASM("main/memcard", WriteFailed__17cMCOverlayManagerb);
#ifdef SKIP_ASM
void cMCOverlayManager::WriteFailed(bool showWriteFailPopup)
{
    mSaveInProgress = false;
    if (mWriteInProgress)
    {
        mpMemCard->SetWriteFailed();
    }
    if (showWriteFailPopup)
    {
        SetAction(kMCOVAction_LoadSave);
        SetState(kMCOverlay_SaveFailed);
    }
}
#endif

INCLUDE_ASM("main/memcard", ReadData__17cMCOverlayManagerPci);
#ifdef SKIP_ASM
void cMCOverlayManager::ReadData(char* data, int size)
{
    mLoadedSize += size;
    mpMemCard->ReadData(data, size);
}
#endif

INCLUDE_ASM("main/memcard", ReadFailed__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::ReadFailed()
{
    mpMemCard->SetReadFailed();
    SetState(kMCOverlay_LoadFailed);
    callbackReadFailed();
}
#endif

INCLUDE_ASM("main/memcard", SettingsWriteStart__17cMCOverlayManager);
#ifdef SKIP_ASM
// Builds the save data and the settings file's name, then starts writing it.
void cMCOverlayManager::SettingsWriteStart()
{
    unsigned short name[65];
    unsigned short fileName[65];
    unsigned short prefix[256];
    unsigned short format[256];
    mSaveInProgress = true;
    cBESaveInterface* save = static_cast<cBESaveInterface*>(cBE::getBE()->getInterface(kInt_Save));
    char* data = save->generateSaveGame();
    int size = cBESaveInterface::getSaveGameSize();
    strcpy(format, "%s-%s%04d");
    getFileName(kMCFileType_Settings, fileName, sizeof(fileName));
    getProductCode(prefix, sizeof(prefix));
    sprintf(name, format, prefix, fileName, mFileCursor + 1);
    WriteFile(name, data, size);
}
#endif

INCLUDE_ASM("main/memcard", ManagerStart__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::ManagerStart()
{
    mSaved = false;
    mCurrCheckDevice = 0;
    mLastCheckDevice = -1;
    mCheckAllowed = true;
    mFileCursor = 0;
    mSaveProfileID = -1;
    mLastMountedDevice = -1;
    selectDevice(0);
    setSelectedDevice();
    mCheckCard = true;
    mState = kMCOverlay_CheckCardsWait;
    mpMemCard->Update();
}
#endif

INCLUDE_ASM("main/memcard", OnHighlightNextDevice__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::OnHighlightNextDevice()
{
    int device = mSelectedDevice;
    if (mMaxDevices == -1)
    {
        return;
    }
    for (;;)
    {
        if (device < mMaxDevices - 1)
        {
            device++;
        }
        else if (mWrapItems)
        {
            device = 0;
        }
        if (mpMemCard->IsAvailable(device))
        {
            break;
        }
        if (device == mMaxDevices - 1 || mWrapItems)
        {
            if (device == mSelectedDevice || mWrapItems != true)
            {
                break;
            }
        }
    }

    if (!mWrapItems && device == mMaxDevices - 1 && !mpMemCard->IsAvailable(device))
    {
        device = mSelectedDevice;
        if (!mpMemCard->IsAvailable(device))
        {
            device = 0;
        }
    }
    if (mSelectedDevice != device)
    {
        selectDevice(device);
        setSelectedDevice();
    }
    mGetDir = false;
}
#endif

INCLUDE_ASM("main/memcard", OnHighlightPrevDevice__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::OnHighlightPrevDevice()
{
    int device = mSelectedDevice;
    if (mMaxDevices == -1)
    {
        return;
    }
    for (;;)
    {
        if (device > 0)
        {
            device--;
        }
        else if (mWrapItems)
        {
            device = mMaxDevices - 1;
        }
        if (mpMemCard->IsAvailable(device))
        {
            break;
        }
        if (device == 0 || mWrapItems)
        {
            if (device == mSelectedDevice || mWrapItems != true)
            {
                break;
            }
        }
    }

    if (!mWrapItems && device == 0 && !mpMemCard->IsAvailable(device))
    {
        device = mSelectedDevice;
        if (!mpMemCard->IsAvailable(device))
        {
            device = 0;
        }
    }
    if (mSelectedDevice != device)
    {
        selectDevice(device);
        setSelectedDevice();
    }
    mGetDir = false;
}
#endif

INCLUDE_ASM("main/memcard", OnHighlightPrevFile__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::OnHighlightPrevFile()
{
    if (mFileCursor > 0) {
        mFileCursor--;
    } else if (mWrapItems) {
        mFileCursor = GetMaxFiles() - 1;
    }
}
#endif

INCLUDE_ASM("main/memcard", OnHighlightNextFile__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::OnHighlightNextFile()
{
    if (mFileCursor < GetMaxFiles() - 1) {
        mFileCursor++;
    } else if (mWrapItems) {
        mFileCursor = 0;
    }
}
#endif

INCLUDE_ASM("main/memcard", GetDeviceDisplayString__17cMCOverlayManageriPUsi);
#ifdef SKIP_ASM
// A device's name for the selection list, or why it can't be used. length is not used.
void cMCOverlayManager::GetDeviceDisplayString(int iDevice, unsigned short* pString, int iNumberOfChars)
{
    unsigned short number[256];

    if (mpMemCard->IsAvailable(iDevice)) {
        if (mpMemCard->IsInvalid(iDevice) || mpMemCard->IsDamaged(iDevice) || mpMemCard->IsWrongDevice(iDevice)) {
            getDeviceNumberString(number, iDevice);
            sprintf(pString, SSXApp->getFELocale()->getString("kT_MEMOVNotDetectedPS2"), number);
        } else if (!mpMemCard->IsFormatted(iDevice)) {
            getDeviceNumberString(number, iDevice);
            sprintf(pString, SSXApp->getFELocale()->getString("kT_MEMOVNotFormattedPS2"), number);
        } else if (mpMemCard->IsEncodingCorrect(iDevice)) {
            getDeviceNumberString(number, iDevice);
            if (strlen(mDevices[iDevice].szName) == 0) {
                sprintf(pString, SSXApp->getFELocale()->getString("kT_MEMMemDevicePS2"), number);
            } else {
                strcpy(pString, mDevices[iDevice].szName);
            }
        }
    } else {
        getDeviceNumberString(number, iDevice);
        sprintf(pString, SSXApp->getFELocale()->getString("kT_MEMOVNotDetectedPS2"), number);
    }
}
#endif

INCLUDE_ASM("main/memcard", GetDeviceFreeString__17cMCOverlayManageriPUs);
#ifdef SKIP_ASM
void cMCOverlayManager::GetDeviceFreeString(int device, unsigned short* string)
{
    if (mDevices[device].bPluggedIn && mDevices[device].bValid && mDevices[device].bFormatted &&
        mDevices[device].bCorrectEncoding)
    {
        unsigned short label[256];
        unsigned short format[256];

        strcpy(label, "Free");
        strcpy(format, "%d %s");
        sprintf(string, format, mDevices[device].iFreeSpace, label);
    }
}
#endif

INCLUDE_ASM("main/memcard", GetFreeSpace__17cMCOverlayManageri);
#ifdef SKIP_ASM
// Unnamed: the free space of a device (the PSP GetFreeSpace has no device argument).
int cMCOverlayManager::GetFreeSpace(int device)
{
    return mDevices[device].iFreeSpace;
}
#endif

INCLUDE_ASM("main/memcard", GetDeviceTotalString__17cMCOverlayManageriPUs);
#ifdef SKIP_ASM
void cMCOverlayManager::GetDeviceTotalString(int device, unsigned short* string)
{
    if (mDevices[device].bPluggedIn && mDevices[device].bValid && mDevices[device].bFormatted &&
        mDevices[device].bCorrectEncoding)
    {
        unsigned short label[256];
        unsigned short format[256];

        strcpy(label, "Total");
        strcpy(format, "%d %s");
        sprintf(string, format, mDevices[device].iTotalSpace, label);
    }
}
#endif

INCLUDE_ASM("main/memcard", getProductCode__FPUsi);
#ifdef SKIP_ASM
// Copies the product code (the PSP's getProductCode); size isn't used. Retail's string is D_0047C3A8.
void getProductCode(unsigned short* dest, int size)
{
    strcpy(dest, "BASLUS-20772");
}
#endif

INCLUDE_ASM("main/memcard", getMaxDevicesSupported__17cMCOverlayManager);
#ifdef SKIP_ASM
int cMCOverlayManager::getMaxDevicesSupported()
{
    if (mMaxDevices < 0)
    {
        mMaxDevices = mpMemCard->GetMaxDevices();
        if (mMaxDevices > 1)
        {
            mMaxDevices = 1;
        }
    }
    return mMaxDevices;
}
#endif

INCLUDE_ASM("main/memcard", getDeviceState__17cMCOverlayManager);
#ifdef SKIP_ASM
// The state of the selected card; while another card is being checked, the last known one.
int cMCOverlayManager::getDeviceState()
{
    if (mCurrCheckDevice != mSelectedDevice) {
        return mCurrDeviceStateLast;
    }
    sDeviceState state;
    state.stateReg = 0;
    state.bits.Invalid = mpMemCard->IsInvalid();
    state.bits.Damaged = mpMemCard->IsDamaged() || mpMemCard->IsWrongDevice();
    state.bits.Full = mpMemCard->GetNumFiles() == 0 && mpMemCard->GetFreeSpace() < mpMemCard->SpaceRequired();
    state.bits.Unavailable = !mpMemCard->IsAvailable();
    state.bits.Unformatted = !mpMemCard->IsFormatted() || !mpMemCard->IsEncodingCorrect();
    state.bits.Unknown5 = 0;
    sDeviceState result = state; // retail needs the copy (it changes the register allocation)
    return result.stateReg;
}
#endif

INCLUDE_ASM("main/memcard", updateDeviceStateMonitor__17cMCOverlayManager);
#ifdef SKIP_ASM
// True while a change of the device state hasn't been acknowledged by the front end.
bool cMCOverlayManager::updateDeviceStateMonitor()
{
    int state = getDeviceState();
    bool changed = mCurrDeviceStateLast != state;
    if (!mCurrDeviceStateAck || changed) {
        mCurrDeviceStateLast = state;
        if (changed) {
            mCurrDeviceStateAck = callbackAcknowledgeCardStatusChange();
        }
        return !mCurrDeviceStateAck;
    }
    return false;
}
#endif

INCLUDE_ASM("main/memcard", getFileName__17cMCOverlayManager11tMCFileTypePUsi);
#ifdef SKIP_ASM
void cMCOverlayManager::getFileName(tMCFileType fileType, unsigned short* pBuffer, int iNumChars)
{
    switch (fileType)
    {
    case kMCFileType_Replay:
        strcpy(pBuffer, "REP");
        break;
    case kMCFileType_Profile:
        strcpy(pBuffer, "GAM");
        break;
    case kMCFileType_Settings:
        strcpy(pBuffer, "SET");
        break;
    }
}
#endif

INCLUDE_ASM("main/memcard", getExpansionSlot__17cMCOverlayManager);
#ifdef SKIP_ASM
// Unnamed: returns the character '0' (PSP getExpansionSlot returns a char; placed by file order only).
char cMCOverlayManager::getExpansionSlot()
{
    return 0x30;
}
#endif

INCLUDE_ASM("main/memcard", getDeviceNumberString__17cMCOverlayManagerPUsi);
#ifdef SKIP_ASM
void cMCOverlayManager::getDeviceNumberString(unsigned short* pBuffer, int iDevice)
{
    unsigned short format[256];

    strcpy(format, "%d");
    sprintf(pBuffer, format, iDevice + 1);
}
#endif

INCLUDE_RODATA("main/memcard", D_0047C360);

INCLUDE_RODATA("main/memcard", D_0047C378);

INCLUDE_RODATA("main/memcard", D_0047C390);

INCLUDE_RODATA("main/memcard", D_0047C3A8);

INCLUDE_RODATA("main/memcard", D_0047C3B8);

INCLUDE_RODATA("main/memcard", D_0047C3D0);

INCLUDE_RODATA("main/memcard", D_0047C3E8);

INCLUDE_RODATA("main/memcard", D_0047C408);

INCLUDE_RODATA("main/memcard", D_0047C420);

INCLUDE_ASM("main/memcard", GetMessage__17cMCOverlayManagerPUsi);
#ifdef SKIP_ASM
// The message for the current state, naming the selected device where it says which. length is not used.
void cMCOverlayManager::GetMessage(unsigned short* pString, int iNumberOfChars)
{
    strcpy(pString, "");
    unsigned short device[256];
    getDeviceNumberString(device, mSelectedDevice);

    switch (mState) {
    case kMCOverlay_Idle:
    case kMCOverlay_CheckCardsWait:
    case kMCOverlay_CheckCards:
    case kMCOverlay_ReadingCard:
    case kMCOverlay_Save:
    case kMCOverlay_PreSaveFile:
    case kMCOverlay_Load:
    case kMCOverlay_InitCardsCheck:
    case kMCOverlay_InitCardsCheckDone:
    case kMCOverlay_InitFileCheck:
    case kMCOverlay_InitFileCheckDone:
    case kMCOverlay_InitFileCheckWait:
    case kMCOverlay_InitFileCheckDevice:
        sprintf(pString, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMFECheckingCardPS2")), device);
        break;
    case kMCOverlay_NoCardsError: {
        unsigned short missingDevice[256];
        getDeviceNumberString(missingDevice, mSelectedDevice);
        sprintf(pString, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOVNotDetectedPS2")), missingDevice);
        break;
    }
    case kMCOverlay_FormatConfirm:
    case kMCOverlay_FormatProgress:
    case kMCOverlay_InitFormatConfirm:
    case kMCOverlay_InitFormatProgress:
        sprintf(pString, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMFormattingPS2")), device);
        break;
    case kMCOverlay_CreateFile:
    case kMCOverlay_SaveFile:
    case kMCOverlay_SaveProgress:
    case kMCOverlay_SaveClosing:
        sprintf(pString, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOVSaveSavingPS2NGC")), device);
        break;
    case kMCOverlay_LoadStart:
    case kMCOverlay_LoadProgress:
    case kMCOverlay_LoadClosing:
    case kMCOverlay_LoadDoneWait:
        sprintf(pString, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMOVLoadingPS2NGC")), device);
        break;
    case kMCOverlay_DeleteProgress:
    case kMCOverlay_DeleteDoneWait:
    case kMCOverlay_InitDeleteProgress:
        strcpy(pString, SSXApp->getFELocale()->getStringByHash(GetHashValue32("kT_MEMDeletingPS2")));
        break;
    case kMCOverlay_FileExists:
    default:
        break;
    }
}
#endif

INCLUDE_ASM("main/memcard", GatherDeviceInfo__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::GatherDeviceInfo()
{
    GatherDeviceInfo(mCurrCheckDevice);
}
#endif

INCLUDE_ASM("main/memcard", InitiateFileCheck__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::InitiateFileCheck()
{
    callbackSysRecheckFile();
    if (!mpMemCard->IsBusy())
    {
        SetState(kMCOverlay_InitFileCheck);
    }
    else
    {
        SetState(kMCOverlay_InitFileCheckWait);
    }
}
#endif

INCLUDE_ASM("main/memcard", RecheckCard__17cMCOverlayManager);
#ifdef SKIP_ASM
void cMCOverlayManager::RecheckCard()
{
    mCheckCard = false;
    if (!mpMemCard->IsBusy())
    {
        SetState(kMCOverlay_CheckCardsWait);
    }
    else
    {
        SetState(kMCOverlay_CheckCards);
    }
}
#endif

INCLUDE_ASM("main/memcard", GatherDeviceInfo__17cMCOverlayManageri);
#ifdef SKIP_ASM
void cMCOverlayManager::GatherDeviceInfo(int iDevice)
{
    mDevices[iDevice].bValid = true;
    mDevices[iDevice].bFormatted = true;
    mDevices[iDevice].bCorrectEncoding = true;
    mDevices[iDevice].bPluggedIn = true;
    MEM_fill(mDevices[iDevice].szName, 0, sizeof(mDevices[iDevice].szName));

    if (mpMemCard->IsInvalid(iDevice) || mpMemCard->IsDamaged(iDevice) || mpMemCard->IsWrongDevice(iDevice))
    {
        mDevices[iDevice].bValid = false;
        return;
    }
    if (!mpMemCard->IsFormatted(iDevice))
    {
        mDevices[iDevice].bFormatted = false;
        return;
    }
    if (!mpMemCard->IsEncodingCorrect(iDevice))
    {
        mDevices[iDevice].bCorrectEncoding = false;
        return;
    }
    if (iDevice == mCurrCheckDevice)
    {
        mDevices[mCurrCheckDevice].iFreeSpace = mpMemCard->GetFreeSpace();
    }
    mpMemCard->GetDeviceName(iDevice, mDevices[iDevice].szName, 100);
}
#endif

INCLUDE_ASM("main/memcard", __17cMCOverlayManager);
#ifdef SKIP_ASM
cMCOverlayManager::cMCOverlayManager()
    : mFileType(kMCFileType_Settings), mSave(false), mDelete(false), mFormatPressedBuffered(false)
{
    SetAction(kMCOVAction_DeviceSelect);
    mState = kMCOverlay_Idle;
    mFileCursor = 0;
    mSaveProfileID = -1;
    mProgress = 0.0f;
    mStackDepth = 0;
    mDisplayWaitTicks = 0;
    mCardChanged = false;
    mSaveOk = false;
    mLoadOk = false;
    mDeleteOk = false;
    mCancelOk = false;
    mGetDir = false;
    mSize = 0;
    mLoadedSize = 0;
    mSavedSize = 0;
    mCheckSize = 0;
    mSaved = false;
    mMaxFiles = 0;
    mMaxDevices = -1;
    mWrapItems = false;
    mRetryToInit = false;
    mWriteInProgress = false;
    mPollForFullCard = false;
    mPollForUnformatted = false;
    mPollForNoCard = false;
    mShowCardChangeNotify = true;
    mFlash = 1.0f;
    mFlashStep = 0.01667f;
    MEM_fill(mDevices, 0, sizeof(mDevices));
    mLastMountedDevice = -1;
    mSelectedDevice = 0;
    mCurrCheckDevice = 0;
    mCurrDeviceStateLast = 0;
    mCurrDeviceStateAck = false;
    MEM_fill(mActiveTitleString, 0, 0x42);
    mpMemCard = 0;
    mCheckDeviceTicks = 5;
    mCheckAllowed = false;
    mCheckCard = false;
    mSaveInProgress = false;
    mCurrDeleteFile = 0;
    callbackWriteStart = CallbackMemcard;
    callbackWriteUpdate = Callbackpdate;
    callbackWriteEnd = CallbackMemcard;
    callbackSaveSuccess = CallbackMemcard;
    callbackConfirmSaveFailed = CallbackMemcard;
    callbackLoadStart = CallbackMemcard;
    callbackReadStart = CallbackMemcard;
    callbackReadUpdate = Callbackpdate;
    callbackReadEnd = CallbackFalse;
    callbackConfirmLoadFailed = CallbackMemcard;
    callbackReadSuccess = CallbackMemcard;
    callbackReadFailed = CallbackMemcard;
    callbackDeleteDone = CallbackTrue;
    callbackDeleteFailed = CallbackTrue;
    callbackFileNotFound = CallbackMemcard;
    callbackConfirmNoCards = CallbackMemcard;
    callbackFileCorrupt = CallbackMemcard;
    callbackConfirmOverwrite = CallbackMemcard;
    callbackConfirmFormat = CallbackMemcard;
    callbackConfirmFormatFail = CallbackMemcard;
    callbackConfirmFormatDone = CallbackMemcard;
    callbackConfirmDelete = CallbackMemcard;
    callbackConfirmInvalidCard = CallbackMemcard;
    callbackConfirmNoFreeBlocks = CallbackMemcard;
    callbackConfirmSaveTooBig = CallbackMemcard;
    callbackIsSavePressed = CallbackFalse;
    callbackIsDeletePressed = CallbackFalse;
    callbackIsCancelPressed = CallbackFalse;
    callbackIsOverwritePressed = CallbackFalse;
    callbackIsDeviceSelected = CallbackFalse;
    callbackIsLoadPressed = CallbackFalse;
    callbackIsNextDevicePressed = CallbackFalse;
    callbackIsPrevDevicePressed = CallbackFalse;
    callbackIsRetryPressed = CallbackFalse;
    callbackIsFormatPressed = CallbackFalse;
    callbackSaveFileCorrupt = CallbackMemcard;
    callbackCardsChecked = CallbackMemcard;
    callbackFileChecked = CallbackMemcard;
    callbackDisplayNoFiles = CallbackMemcard;
    callbackDisplayNoCards = CallbackMemcard;
    callbackFileExists = CallbackMemcard;
    callbackLoadReady = CallbackMemcard;
    callbackCardChanged = CallbackMemcard;
    callbackSysRecheckFile = CallbackMemcard;
    callbackAcknowledgeCardStatusChange = CallbackFalse;
    for (int i = 0; i < 1; i++) {
        MEM_fill(&mDevices[i], 0, sizeof(mDevices[i]));
    }
}
#endif

INCLUDE_ASM("main/memcard", _$_17cMCOverlayManager);
#ifdef SKIP_ASM
cMCOverlayManager::~cMCOverlayManager()
{
    instance = 0;
}
#endif

