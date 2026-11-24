#ifndef MAIN_MEMCARD_H
#define MAIN_MEMCARD_H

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

enum tMCOverlayManagerAction {
    kMCOVAction_LoadSave = 0,
    kMCOVAction_DeviceSelect = 1,
};

// The memory card device interface. Virtual order is from the PSP build; slot 5 (CheckDevice) is
// confirmed by cMCOverlayManager::checkDevice.
class cMemCard {
public:
    static cMemCard* CreateInstance();

    virtual ~cMemCard();
    virtual void Init();
    virtual void Update();
    virtual int GetDevice();
    virtual void CheckDevice(int device);
};

// The memory card overlay. Size 0x74C, with the vtable pointer at the end (0x748). Most PS2 offsets differ
// from the PSP build: bool is 4 bytes here, so mStackDepth and the flash fields sit 0x1C later, mState 0x2C
// later and the device fields 0xFC later. Only the members used by decompiled code are declared.
class cMCOverlayManager {
public:
    typedef void (*tCallback)();

    static cMCOverlayManager* getManager();
    bool isManagerDone();
    void GatherDeviceInfo();
    void GatherDeviceInfo(int device);
    void update();
    void ManagerLoadSaveUpdate();
    void managerDeviceSelectUpdate();
    void SetAction(tMCOverlayManagerAction action);
    void ManagerGainState();
    void checkDevice(int device);
    void CancelCardOp(bool cancel);
    void ReturnToDevSelectScreen();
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

    virtual void SetState(tMCOverlayManagerState state);
    virtual ~cMCOverlayManager();

    /* 0x000 */ char Unknown000[0x38];
    /* 0x038 */ tCallback callbackFileNotFound;
    /* 0x03C */ char Unknown03C[0x7C];
    /* 0x0B8 */ tMCOverlayManagerAction mAction;
    /* 0x0BC */ char Unknown0BC[0x48];
    /* 0x104 */ int mStackDepth;
    /* 0x108 */ int mDisplayWaitTicks;
    /* 0x10C */ float mProgress;
    /* 0x110 */ float mFlash;
    /* 0x114 */ float mFlashStep;
    /* 0x118 */ char Unknown118[0x18];
    /* 0x130 */ tMCOverlayManagerState mState;
    /* 0x134 */ char Unknown134[0x2F4];
    /* 0x428 */ int mSelectedDevice; // PSP 0x32C
    /* 0x42C */ int mCurrCheckDevice;
    /* 0x430 */ char Unknown430[0x4];
    /* 0x434 */ cMemCard* mpMemCard;
    /* 0x438 */ char Unknown438[0x310];
    // vtable pointer at 0x748
};

#endif /* MAIN_MEMCARD_H */
