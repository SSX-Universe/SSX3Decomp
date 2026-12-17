#ifndef MAIN_MEMCARD_H
#define MAIN_MEMCARD_H

// main/gamerender emits the out-of-line copies of the inline functions.
#pragma interface

#include "common.h"

enum tMCOverlayManagerState {
    kMCOverlay_Idle = 0,
    kMCOverlay_Done = 1,
    kMCOverlay_CheckCardsWait = 2,
    kMCOverlay_CheckCards = 3,
    kMCOverlay_NoCardsError = 4,
    kMCOverlay_CardInvalid = 5,
    kMCOverlay_ReadingCard = 6,
    kMCOverlay_Save = 7,
    kMCOverlay_Cancel = 8,
    kMCOverlay_OverwriteConfirm = 9,
    kMCOverlay_FormatConfirm = 10,
    kMCOverlay_FormatProgress = 11,
    kMCOverlay_FormatFailed = 12,
    kMCOverlay_PreSaveFile = 13,
    kMCOverlay_PreSaveFileDelete = 14,
    kMCOverlay_CreateFile = 15,
    kMCOverlay_SaveFile = 16,
    kMCOverlay_SaveProgress = 17,
    kMCOverlay_SaveClosing = 18,
    kMCOverlay_SaveDone = 19,
    kMCOverlay_SaveFailed = 20,
    kMCOverlay_SaveTooBig = 21,
    kMCOverlay_SaveCorrupt = 22,
    kMCOverlay_NoFreeBlocks = 23,
    kMCOverlay_DeleteConfirm = 24,
    kMCOverlay_DeleteProgress = 25,
    kMCOverlay_DeleteDoneWait = 26,
    kMCOverlay_DeleteDone = 27,
    kMCOverlay_DeleteFailed = 28,
    kMCOverlay_Load = 29,
    kMCOverlay_LoadConfirm = 30,
    kMCOverlay_LoadStart = 31,
    kMCOverlay_LoadProgress = 32,
    kMCOverlay_LoadClosing = 33,
    kMCOverlay_LoadDoneWait = 34,
    kMCOverlay_LoadDone = 35,
    kMCOverlay_LoadFailed = 36,
    kMCOverlay_LoadCorrupt = 37,
    kMCOverlay_LoadFileNotFound = 38,
    kMCOverlay_InitFormatConfirm = 39,
    kMCOverlay_InitFormatProgress = 40,
    kMCOverlay_InitFormatFailed = 41,
    kMCOverlay_InitFormatDone = 42,
    kMCOverlay_InitDeleteConfirm = 43,
    kMCOverlay_InitDeleteProgress = 44,
    kMCOverlay_InitDeleteFailed = 45,
    kMCOverlay_InitDeleteDone = 46,
    kMCOverlay_CardUnusable = 47,
    kMCOverlay_CardDamaged = 48,
    kMCOverlay_InitCardsCheck = 49,
    kMCOverlay_InitCardsCheckDone = 50,
    kMCOverlay_InitFileCheck = 51,
    kMCOverlay_InitFileCheckDone = 52,
    kMCOverlay_InitFileCheckWait = 53,
    kMCOverlay_InitFileCheckDevice = 54,
    kMCOverlay_FileExists = 55,
    kMCOverlay_CardChanged = 56,
};

// Copies a fixed string into the buffer (see docs/unnamed_symbols.md).
void getProductCode(unsigned short* dest, int size);

// A memory card device's status. Size 0xE0 (bool is 4 bytes on PS2; 0xD4 in the PSP build).
struct sdevice {
    /* 0x00 */ bool bValid;
    /* 0x04 */ bool bFormatted;
    /* 0x08 */ bool bCorrectEncoding;
    /* 0x0C */ bool bPluggedIn;
    /* 0x10 */ int iFreeSpace;
    /* 0x14 */ int iTotalSpace;
    /* 0x18 */ unsigned short szName[100];
};

// The selected memory card's problems, one bit each (PSP name; the PSP debug info doesn't name the bits).
union sDeviceState {
    unsigned int stateReg;
    struct {
        unsigned int Invalid : 1;
        unsigned int Damaged : 1; // damaged, or the wrong kind of device
        unsigned int Full : 1;    // no files of ours, and too little free space
        unsigned int Unavailable : 1;
        unsigned int Unformatted : 1; // or its encoding is wrong
        unsigned int Unknown5 : 4;    // always cleared
    } bits;
};

enum tMCFileType {
    kMCFileType_Replay = 0,
    kMCFileType_Profile = 1,
    kMCFileType_Settings = 2,
};

enum tMCOverlayManagerAction {
    kMCOVAction_LoadSave = 0,
    kMCOVAction_DeviceSelect = 1,
};

// The memory card device interface. Virtual order is the PSP build's declaration order; PS2 code confirms
// slots 5, 9, 11, 26, 27, 29, 44, 52, 53, 65, 67, 69, 73 and 74.
// The PSP build has no implementation class, so parameter lists are unknown: the second and third
// overloads only have placeholder parameters (WriteFile confirms the second one's).
class cMemCard {
public:
    static cMemCard* CreateInstance();
    static void DeleteInstance(cMemCard* pMemCard);

    virtual ~cMemCard() {}
    virtual void Init() = 0;
    virtual void Update() = 0;
    virtual int GetDevice() = 0;
    virtual void CheckDevice(int device) = 0;
    virtual void GetDir(const char* dir) = 0;
    virtual void GetDir(const unsigned short* dir) = 0;
    virtual void Format() = 0;
    virtual bool DidFormatFail() = 0;
    virtual void DeleteFileSlot(int slot) = 0;
    virtual bool IsBusy() = 0;
    virtual void CleanUp() = 0;
    virtual int GetNumFiles() = 0;
    virtual void GetTitleString(int slot, unsigned short* title) = 0;
    virtual void GetFileDate(int slot, unsigned short* date) = 0;
    virtual void GetFileTime(int slot, unsigned short* time) = 0;
    virtual int GetLastSavedFile() = 0;
    virtual int GetDataSize() = 0;
    virtual void SetDataSize(int size) = 0;
    virtual int GetFreeSpace() = 0;
    virtual int GetTotalSpace() = 0;
    virtual int SpaceRequired(int) = 0;
    virtual int SpaceRequired() = 0;
    virtual int GetBlockSize() = 0;
    virtual int GetFreeDirEntries() = 0;
    virtual bool IsDeviceChanged(int device) { return true; } // the device parameter is from PS2 code
    virtual void ClearDeviceChanges(int device) {} // the device parameter is from PS2 code
    virtual void SetAllDevicesChanged() {}
    virtual void StartFileSlotRead(int slot, char* data, int size) = 0;
    virtual void ReadData(char* data, int size) = 0;
    virtual int IsReadWaiting() = 0;
    virtual void SetReadClose() = 0;
    virtual void SetReadFailed() = 0;
    virtual void CreateFileSlot(const char* name) = 0;
    virtual void CreateFileSlot(const unsigned short* name) = 0;
    virtual void StartFileSlotWrite(const char* name, char* data, int size) = 0;
    virtual void StartFileSlotWrite(const unsigned short* name, char* data, int size) = 0;
    virtual void StartFileSlotWrite(int slot, char* data, int size) = 0;
    virtual void SetFileSlotInfo(const char* name, int unknown) = 0;
    virtual void SetBrokenFile(int slot) = 0;
    virtual void WriteData(char* data, int size) = 0;
    virtual int IsWriteWaiting() = 0;
    virtual void SetWriteClose() = 0;
    virtual void SetWriteFailed() = 0;
    virtual void SetTitleString(const unsigned short* title) = 0;
    virtual void SetTitleString(int) = 0;
    virtual void ClearCardChanged() = 0;
    virtual bool IsInvalid(int device) = 0;
    virtual bool IsInvalid() = 0;
    virtual bool IsDamaged(int device) = 0;
    virtual bool IsDamaged() = 0;
    virtual bool IsAvailable(int device) = 0;
    virtual bool IsAvailable() = 0;
    virtual bool IsUsable(int device) = 0; // descriptive name: not invalid or damaged, formatted and available (no PSP name)
    virtual bool IsFormatted() = 0;
    virtual bool IsFormatted(int device) = 0;
    virtual bool IsEncodingCorrect(int device) = 0;
    virtual bool IsEncodingCorrect() = 0;
    virtual bool IsWrongDevice() = 0;
    virtual bool IsWrongDevice(int device) = 0;
    virtual bool IsRemovable(int device) = 0;
    virtual bool IsRemovable() = 0;
    virtual bool CardChanged() = 0;
    virtual void GetStatus(unsigned short* text) = 0; // the status line for the current device
    virtual bool IsFileSlotBroken(int slot) = 0;
    virtual bool IsFileSlotDisabled(int slot) = 0;
    virtual bool HasFileName(int slot) = 0;
    virtual int GetMaxFiles() = 0;
    virtual int GetMaxDevices() = 0;
    virtual void GetDeviceName(int device, unsigned short* name, int size) = 0;
    virtual void GetDeviceNameRaw(int device, unsigned short* name, int size) = 0;
    virtual bool HasCustomDeviceName() = 0;
    virtual bool DidErrorOccur() = 0;
    virtual bool FileExistsError() { return false; }
    virtual int func_002D39B0() = 0; // slot 75 (unnamed; cPS2MemCard's returns Unknown003C): cFEMemCard::displayFileOK needs it set
};

// The memory card overlay. Size 0x74C, with the vtable pointer at the end (0x748). Most PS2 offsets differ
// from the PSP build: bool is 4 bytes here, so mStackDepth and the flash fields sit 0x1C later, mState 0x2C
// later and the device fields 0xFC later. Only the members used by decompiled code are declared.
class cMCOverlayManager {
public:
    void GetMessage(unsigned short* pString, int iNumberOfChars);
    typedef void (*tCallback)();
    typedef bool (*tQueryCallback)();

    static cMCOverlayManager* getManager();
    // Default callbacks (PSP names; "Callbackpdate" is the PSP spelling).
    static void CallbackMemcard();
    static bool CallbackFalse();
    static bool CallbackTrue();
    static bool Callbackpdate(int);
    void purge(); // uses no members; retail calls it on the manager
    void cleanUp();
    bool isManagerDone();
    tMCOverlayManagerState GetState() { return mState; }
    bool isInSaveOperation() { return mSave; }
    void PollForFullCard(bool doPoll) { mPollForFullCard = doPoll; }
    bool isInDeleteOperation() { return mDelete; }
    bool isInLoadOperation() { return callbackIsLoadPressed(); }
    cMemCard* getMemCard() const { return mpMemCard; }
    void forceCardStatusAck() { mCurrDeviceStateAck = true; }
    // Inline in the PSP build; defined in main/gamerender, because including util/bxustr.h here changes how
    // cFEMemCard's constructor compiles.
    void setNewFileName(const unsigned short* newfilename);
    void setNewFileName(const char* newfilename);
    unsigned short* getNewFileName() { return mNewFileName; }
    // Inline copies with no PSP name (main/gamerender).
    void PollForUnformatted(bool poll) { mPollForUnformatted = poll; }
    void PollForNoCard(bool poll) { mPollForNoCard = poll; }
    void ShowCardChangeNotify(bool show) { mShowCardChangeNotify = show; }
    void RetryToInit(bool retry) { mRetryToInit = retry; }
    bool isCardStatusErrorUnacknowledged() { return !mCurrDeviceStateAck && mCurrDeviceStateLast != 0; }
    bool isCardStatusError() { return mCurrDeviceStateLast != 0; }
    int getCardStatus() { return mCurrDeviceStateLast; }
    int getLastDeviceIndex() { return ((static_cast<unsigned int>(mCurrDeviceStateLast) >> 5) & 0xF) - 1; }
    bool updateDeviceStateMonitor();
    int getDeviceState(); // sDeviceState in the PSP build
    void TriggerPollNoCardError();
    void UpdateLoad();
    void UpdateSave();
    void UpdateCheckCards();
    void UpdateReadingCard();
    void OnHighlightNextDevice();
    void OnHighlightPrevDevice();
    cMCOverlayManager();
    void GatherDeviceInfo();
    void GatherDeviceInfo(int iDevice);
    void update();
    void ManagerLoadSaveUpdate();
    void managerDeviceSelectUpdate();
    void SetAction(tMCOverlayManagerAction action);
    void ManagerStart();
    void ManagerGainState();
    void checkDevice(int iSlot);
    void CancelCardOp(bool showFailMessage);
    void ReturnToDevSelectScreen();
    void WriteData(char* data, int size);
    void WriteFailed(bool showWriteFailPopup);
    void RecheckCard();
    void RetryCardOp();
    void InitiateFileCheck();
    void UpdateCardDamaged();
    void UpdateCardInvalid();
    void UpdateLoadStart();
    void UpdateNoCardsError();
    void UpdateNoFreeBlocks();
    void UpdateSaveFile();
    void UpdateSaveTooBig();
    void UpdateSaveFailed();
    void UpdateLoadCorrupt();
    void writeClose();
    void SettingsWriteStart();
    void WriteFile(const unsigned short* name, char* data, int size);
    void readFile(int file, char* data, int size);
    void readClose();
    void ReadData(char* data, int size);
    void readSetSize(int size);
    void writeSetSize(int size);
    void ReadFailed();
    void UpdateLoadProgress();
    void UpdateDeleteDoneWait();
    void UpdateInitDeleteProgress();
    void UpdateSaveProgress();
    void UpdateSaveCorrupt();
    void selectDevice(int Device);
    void setSelectedDevice();
    void getDeviceNumberString(unsigned short* pBuffer, int iDevice);
    void getFileName(tMCFileType fileType, unsigned short* pBuffer, int iNumChars);
    void writeSetFileType(tMCFileType filetype, int prof);
    void readSetFileType(tMCFileType filetype);
    void GetTitleString(int file, unsigned short* titlestring);
    void GetDeviceDisplayString(int iDevice, unsigned short* pString, int iNumberOfChars);
    void GetDeviceFreeString(int device, unsigned short* string);
    void setTitleString(int file);
    void GetDeviceTotalString(int device, unsigned short* string);
    void CheckForCard(bool proceed);
    int GetFreeSpace(int device);
    char getExpansionSlot();
    bool hasCardStatusCriticalError();
    void ManagerLoseState();
    void UpdateLoadClosing();
    void UpdateSaveClosing();
    void UpdateCreateFile();
    void UpdateLoadConfirm();
    void UpdateLoadDoneWait();
    void UpdateInitDeleteConfirm();
    void UpdateInitFormatConfirm();
    void UpdateDeleteConfirm();
    void UpdateFormatConfirm();
    void UpdateOverwriteConfirm();
    void UpdateDeleteProgress();
    void UpdateLoadFailed();
    void UpdatePreSaveFileDelete();
    void UpdatePreSaveFile();
    void UpdateInitFileCheckDevice();
    void UpdateFormatProgress();
    void UpdateInitFormatProgress();
    int getMaxDevicesSupported();
    void UpdateFormatFailed();
    void UpdateInitFormatFailed();
    void UpdateInitCardsCheck();
    void UpdateInitFileCheckWait();
    void UpdateInitFileCheck();
    void UpdateDeleteFailed();
    void UpdateDeleteDone();
    void UpdateFileExists();
    void UpdateCardChanged();

    static bool mSaveInProgress;
    static cMCOverlayManager* instance;
    void UpdateInitCardsCheckDone();
    void UpdateInitFileCheckDone();
    void UpdateCheckCardsWait();
    void UpdateLoadFileNotFound();
    void UpdateCardUnusable();
    void UpdateLoadDone();
    void UpdateSaveDone();
    void UpdateInitDeleteDone();
    void UpdateInitDeleteFailed();
    void UpdateInitFormatDone();

    static bool hasManager();
    bool isManagerLoaded();
    bool isManagerSaved();
    static bool isSaveInProgress();
    // Unnamed (see docs/unnamed_symbols.md): the last device state has an error nobody has acknowledged.
    bool isLoadCardStatusErrorUnacknowledged();
    void WriteFile(const char* name, char* data, int size);
    void WriteFile(int slot, char* data, int size);
    // The number of files to list: mMaxFiles, or the card's limit if that is smaller.
    int GetMaxFiles();
    void OnHighlightPrevFile();
    void OnHighlightNextFile();

    virtual void SetState(tMCOverlayManagerState state);
    virtual ~cMCOverlayManager();

    /* 0x000 */ tCallback callbackWriteStart;
    /* 0x004 */ bool (*callbackWriteUpdate)(int remaining);
    /* 0x008 */ tCallback callbackWriteEnd;
    /* 0x00C */ tCallback callbackSaveSuccess;
    /* 0x010 */ tCallback callbackConfirmSaveFailed;
    /* 0x014 */ tCallback callbackLoadStart;
    /* 0x018 */ tCallback callbackReadStart;
    /* 0x01C */ bool (*callbackReadUpdate)(int remaining);
    /* 0x020 */ tQueryCallback callbackReadEnd;
    /* 0x024 */ tCallback callbackConfirmLoadFailed;
    /* 0x028 */ tCallback callbackReadSuccess;
    /* 0x02C */ tCallback callbackReadFailed;
    /* 0x030 */ tQueryCallback callbackDeleteDone;
    /* 0x034 */ tQueryCallback callbackDeleteFailed;
    /* 0x038 */ tCallback callbackFileNotFound;
    /* 0x03C */ tCallback callbackConfirmNoCards;
    /* 0x040 */ tCallback callbackFileCorrupt;
    /* 0x044 */ tCallback callbackConfirmOverwrite;
    /* 0x048 */ tCallback callbackConfirmFormat;
    /* 0x04C */ tCallback callbackConfirmFormatFail;
    /* 0x050 */ tCallback callbackConfirmFormatDone;
    /* 0x054 */ tCallback callbackConfirmDelete;
    /* 0x058 */ tCallback callbackConfirmInvalidCard;
    /* 0x05C */ tCallback callbackConfirmNoFreeBlocks;
    /* 0x060 */ tCallback callbackConfirmSaveTooBig;
    /* 0x064 */ tQueryCallback callbackIsSavePressed;
    /* 0x068 */ tQueryCallback callbackIsDeletePressed;
    /* 0x06C */ tQueryCallback callbackIsCancelPressed;
    /* 0x070 */ tQueryCallback callbackIsOverwritePressed;
    /* 0x074 */ tQueryCallback callbackIsDeviceSelected;
    /* 0x078 */ tQueryCallback callbackIsLoadPressed;
    /* 0x07C */ tQueryCallback callbackIsNextDevicePressed;
    /* 0x080 */ tQueryCallback callbackIsPrevDevicePressed;
    /* 0x084 */ tQueryCallback callbackIsRetryPressed;
    /* 0x088 */ tQueryCallback callbackIsFormatPressed;
    /* 0x08C */ tCallback callbackSaveFileCorrupt;
    /* 0x090 */ tCallback callbackCardsChecked;
    /* 0x094 */ tCallback callbackFileChecked;
    /* 0x098 */ tCallback callbackDisplayNoFiles;
    /* 0x09C */ tCallback callbackDisplayNoCards;
    /* 0x0A0 */ tCallback callbackFileExists;
    /* 0x0A4 */ tCallback callbackLoadReady;
    /* 0x0A8 */ tCallback callbackCardChanged;
    /* 0x0AC */ tCallback callbackSysRecheckFile;
    /* 0x0B0 */ tQueryCallback callbackAcknowledgeCardStatusChange;
    /* 0x0B4 */ tMCFileType mFileType;
    /* 0x0B8 */ tMCOverlayManagerAction mAction;
    /* 0x0BC */ bool mSave;
    /* 0x0C0 */ bool mDelete;
    /* 0x0C4 */ bool mFormatPressedBuffered;
    /* 0x0C8 */ bool mCardChanged;
    /* 0x0CC */ bool mSaveOk;
    /* 0x0D0 */ bool mLoadOk;
    /* 0x0D4 */ bool mDeleteOk;
    /* 0x0D8 */ bool mCancelOk;
    /* 0x0DC */ bool mSaved;
    /* 0x0E0 */ bool mGetDir;
    /* 0x0E4 */ int mSavedSize;
    /* 0x0E8 */ int mLoadedSize;
    /* 0x0EC */ int mMaxFiles;
    /* 0x0F0 */ int mSize;
    /* 0x0F4 */ int mCheckSize; // PSP name (PSP 0xD8)
    /* 0x0F8 */ int mFileCursor;
    /* 0x0FC */ int mSaveProfileID; // PSP 0xE0
    /* 0x100 */ bool mWrapItems; // PSP 0xE4
    /* 0x104 */ int mStackDepth;
    /* 0x108 */ int mDisplayWaitTicks;
    /* 0x10C */ float mProgress;
    /* 0x110 */ float mFlash;
    /* 0x114 */ float mFlashStep;
    /* 0x118 */ bool mWriteInProgress;
    /* 0x11C */ bool mPollForFullCard;
    /* 0x120 */ bool mPollForUnformatted;
    /* 0x124 */ bool mPollForNoCard;
    /* 0x128 */ bool mShowCardChangeNotify;
    /* 0x12C */ bool mRetryToInit;
    /* 0x130 */ tMCOverlayManagerState mState;
    /* 0x134 */ unsigned short mFileName[64]; // PSP name (32 there; the PS2 size follows from mMatch at 0x1B4)
    /* 0x1B4 */ unsigned short mMatch[32]; // the file name pattern a load looks for
    /* 0x1F4 */ char Unknown1F4[0x40];
    /* 0x234 */ unsigned short mActiveTitleString[32]; // PSP 0x188
    /* 0x274 */ char Unknown274[0x2];
    /* 0x276 */ unsigned short mNewFileName[32]; // the length is not known
    /* 0x2B6 */ char Unknown2B6[0x82];
    /* 0x338 */ bool mCheckCard; // PSP 0x248
    /* 0x33C */ int mCheckDeviceTicks;
    /* 0x340 */ bool mCheckAllowed;
    /* 0x344 */ sdevice mDevices[1];
    /* 0x424 */ int mMaxDevices; // PSP 0x328
    /* 0x428 */ int mSelectedDevice; // PSP 0x32C
    /* 0x42C */ int mCurrCheckDevice;
    /* 0x430 */ int mLastCheckDevice;
    /* 0x434 */ cMemCard* mpMemCard;
    /* 0x438 */ int mCurrDeleteFile; // PSP 0x33C
    /* 0x43C */ int mCurrDeviceStateLast; // sDeviceState in the PSP build
    /* 0x440 */ bool mCurrDeviceStateAck; // PSP 0x344
    /* 0x444 */ int mLastMountedDevice; // PSP 0x348
    /* 0x448 */ char Unknown448[0x300];
    // vtable pointer at 0x748
};


// Out-of-line copies in inline/game_244240 (#pragma implementation).

// These need util/bxustr.h's UTF-16 strcpy overloads, which turn off the builtin strcpy in every file that sees
// them, so only the files that already include bxustr.h get the bodies.
#ifdef UTIL_BXUSTR_H
inline void cMCOverlayManager::setNewFileName(const unsigned short* newfilename)
{
    strcpy(mNewFileName, newfilename);
}

inline void cMCOverlayManager::setNewFileName(const char* newfilename)
{
    strcpy(mNewFileName, newfilename);
}
#endif

inline void cMCOverlayManager::CallbackMemcard()
{
}

inline bool cMCOverlayManager::CallbackFalse()
{
    return false;
}

inline bool cMCOverlayManager::CallbackTrue()
{
    return true;
}

inline bool cMCOverlayManager::Callbackpdate(int)
{
    return false;
}

#endif /* MAIN_MEMCARD_H */
