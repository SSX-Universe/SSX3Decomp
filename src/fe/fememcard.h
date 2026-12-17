#ifndef FE_FEMEMCARD_H
#define FE_FEMEMCARD_H

#pragma interface

#include "common.h"
#include "ui/uistate.h"
#include "fe/ovstates.h"

class cMCOverlayManager;
class cKeyboardPopup;
class cFEPopupConfirm;

// The front end's memory card screen. Offsets are the PS2 ones: PS2 bool is 4 bytes, so they're further
// apart than in the PSP build. Only the members used by decompiled code are declared.
class cUIInput;

class cFEMemCard : public cOVState {
protected:
    cFEMemCard(); // the default constructor (never called)

public:
    // PSP names: 1 is a buffer of its own, 2 the save system's replay buffer.
    enum eBufferState {
        keBufferState_Invalid = 0,
        keBufferState_Valid = 1,
        keBufferState_ReplayExternal = 2,
    };


protected:

public:
    cFEMemCard(cUIEngine* pEngine, int iType);
    cFEMemCard(cUIEngine* pEngine, int iType, tOVStateEnum eOVState);
    void initFEMemCard(int iType);
    void createReadBuffer(int iSize);
    virtual ~cFEMemCard();
    virtual void onCreateScreen();
    virtual void onPopupEvent(cUIState* pPopup, unsigned int Event);
    virtual void onDestroyScreen();
    virtual void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    virtual void onGainFocus(cUIState* pPreState);
    virtual void onLoseFocus(cUIState* pNextState);
    virtual void onMenuGainFocus(cUIGroup* pRootGroup);
    virtual int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);

    // Slots 26-47 of the retail vtable (0x46C980); slot 25 is cOVState::allowPauseMenu. Slots whose signature
    // isn't needed yet are placeholders; the comment gives the retail function where it has a name.
    virtual void displayStatus(); // slot 26
    virtual void updateChecking(); // slot 27
    virtual void updateSaving();
    virtual void updateLoading();
    virtual void updateDeleting(); // slot 30
    virtual void updateStart();
    virtual void updateSkip();
    virtual void updateDone(); // slot 33
    virtual void triggerArrowPulse(const char* strArrowName, const char* strAnimName);
    virtual void triggerDisplayState(int gotoScreenState);
    virtual void getPopup(unsigned short* ustrDisplay, bool bYesOnly, bool bNoButtons, int layerOffset, bool passUpdate, bool bSnowFlake);
    virtual void hideActionButtons(bool bHide); // slot 37
    virtual void hideDeleteButton(bool bHide); // slot 38
    virtual void hideMainButton(bool bLoadHide, bool bSaveHide); // slot 39
    virtual void exit();
    virtual void cancel();
    virtual bool displayFileOK();
    virtual void setMenuHighlight();
    virtual void confirmLoad(); // shows the kT_POPUP200CreateEdit question
    virtual void startLoad();
    virtual void exitDelete();
    virtual void displayStatusPopup();

    virtual void onUpdate();
    // The memory card manager's queries; those that clear their flag report a press once.
    static bool isActive() { return mInstance != 0; } // unnamed
    static bool isSavePressed();
    static bool isLoadPressed();
    static bool isDeletePressed();
    static bool isCancelPressed();
    static bool isOWPressed();
    static bool isDeviceSelected();
    static bool isNextMCPressed();
    static bool isPrevMCPressed();
    static bool isFormatPressed();
    static bool callbackIsRetryPressed();
    static void writeDone();
    static void callbackDisplayNoCards();
    static void callbackDisplayNoFiles();
    static bool callbackDeleteFailed();
    static void callbackSaveSuccess();
    static void callbackReadSuccess();
    static void callbackCardsChecked();
    static void callbackFileNotFound();
    static void callbackSaveFileCorrupt();
    static void callbackConfirmFormat();
    static bool callbackDeleteDone();
    static void callbackFileExists();
    static void callbackCardChanged();
    static void callbackFileCorrupt();
    static void callbackConfirmSaveTooBig();
    static void callbackConfirmInvalidCard();
    static void callbackConfirmNoCards();
    static void callbackConfirmOverwrite(); // asks whether to overwrite the highlighted file
    static void callbackConfirmFormatFail();
    static void callbackConfirmFormatDone();
    static void callbackFileChecked();
    static void readStart();
    static bool readDone();
    static void writeStart();
    static bool callbackReadUpdate(int size);
    static void setSoundMode(unsigned int mode);
    static void callbackConfirmLoadFailed();
    static void callbackConfirmSaveFailed();
    static void callbackConfirmNoFreeBlocks();
    static bool callbackWriteUpdate(int size);
    bool onLoseTransition();
    bool onInputBegin(cUIInput* pInput);
    void exitSave();
    int checkNextAvailableDevice(cMCOverlayManager* pMC, int currentDeviceIndex, bool leftOrRight);
    void SetLoadPressed(bool isPressed);
    static void callbackConfirmDelete();

    static cFEMemCard* mInstance; // gp-0x10C8

    /* 0x09C */ unsigned short mTitleString[32];
    /* 0x0DC */ char Unknown0DC[0x40];
    /* 0x11C */ unsigned short mFileName[64];
    /* 0x19C */ unsigned int mPopupType; // PSP 0x110
    /* 0x1A0 */ bool mProcessingKeyboard; // PSP 0x114
    /* 0x1A4 */ cKeyboardPopup* mpKeyboard; // PSP 0x118
    /* 0x1A8 */ bool mIsProcessing;
    /* 0x1AC */ bool mIsDone; // PSP 0x11D
    /* 0x1B0 */ bool mIsLoadWait;
    /* 0x1B4 */ bool mIsLoadDoneOK; // PSP 0x11F
    /* 0x1B8 */ bool mIsInvalidConfirmed; // PSP 0x120
    /* 0x1BC */ int mType; // PSP 0x124
    /* 0x1C0 */ int mState;
    /* 0x1C4 */ int mSlot; // PSP 0x12C: the highlighted menu item
    /* 0x1C8 */ bool mIsReplayAlloc; // PSP 0x130
    /* 0x1CC */ unsigned int mPlayerIdx; // PSP 0x134
    /* 0x1D0 */ char* mpReadBuffer; // PSP 0x138
    /* 0x1D4 */ char* mpStartReadBuffer;
    /* 0x1D8 */ bool mIsManagerStarted; // PSP 0x140
    /* 0x1DC */ bool mIsSavePressed;
    /* 0x1E0 */ bool mIsDeletePressed;
    /* 0x1E4 */ bool mIsCancelPressed;
    /* 0x1E8 */ bool mIsFormatPressed;
    /* 0x1EC */ bool mIsRetryPressed;
    /* 0x1F0 */ bool mIsOverwriteOK;
    /* 0x1F4 */ bool mIsLoadPressed;
    /* 0x1F8 */ bool mDoNextMemCard; // PSP 0x148
    /* 0x1FC */ bool mDoPrevMemCard; // PSP 0x149
    /* 0x200 */ bool mLoadBEData; // PSP 0x14A: a replay's back end data is still to be checked and loaded
    /* 0x204 */ bool mAutoLoadOn; // PSP 0x14B
    /* 0x208 */ bool mAutoSaveOn; // PSP 0x14C
    /* 0x20C */ bool mFirstCheck; // PSP 0x14D
    /* 0x210 */ bool mIsStatusPopupOn; // PSP 0x14E
    /* 0x214 */ int mScreenStatus;
    /* 0x218 */ cFEPopupConfirm* mStatusPopup; // PSP 0x154
    /* 0x21C */ int mLastSelectedDevice; // PSP 0x158
    /* 0x220 */ bool mDeleteButtonActive; // PSP 0x15C
    /* 0x224 */ bool mMainButtonActive; // PSP 0x15D
    /* 0x228 */ int mBufferState; // eBufferState
};


// Out-of-line copies in inline/fememcard_1DDD28 (#pragma implementation).

inline cFEMemCard::cFEMemCard() : cOVState(0, kOVSTATE_NULL)
{
}


inline bool cFEMemCard::isSavePressed()
{
    return mInstance->mIsSavePressed;
}

inline bool cFEMemCard::isLoadPressed()
{
    return mInstance->mIsLoadPressed;
}

inline bool cFEMemCard::isDeletePressed()
{
    return mInstance->mIsDeletePressed;
}

inline bool cFEMemCard::isCancelPressed()
{
    bool pressed = mInstance->mIsCancelPressed;
    mInstance->mIsCancelPressed = false;
    return pressed;
}

inline bool cFEMemCard::isOWPressed()
{
    return mInstance->mIsOverwriteOK;
}

inline bool cFEMemCard::isDeviceSelected()
{
    return mInstance->mIsProcessing;
}

inline bool cFEMemCard::isNextMCPressed()
{
    bool pressed = mInstance->mDoNextMemCard;
    mInstance->mDoNextMemCard = false;
    return pressed;
}

inline bool cFEMemCard::isPrevMCPressed()
{
    bool pressed = mInstance->mDoPrevMemCard;
    mInstance->mDoPrevMemCard = false;
    return pressed;
}

inline bool cFEMemCard::isFormatPressed()
{
    return mInstance->mIsFormatPressed;
}

inline bool cFEMemCard::callbackIsRetryPressed()
{
    bool pressed = mInstance->mIsRetryPressed;
    mInstance->mIsRetryPressed = false;
    return pressed;
}

inline void cFEMemCard::onCreateScreen()
{
}

inline void cFEMemCard::onMenuGainFocus(cUIGroup* pRootGroup)
{
}

inline void cFEMemCard::onWidgetEvent(cUIThing* pWidget, unsigned int Event)
{
}

inline void cFEMemCard::displayStatus()
{
}

inline void cFEMemCard::updateDone()
{
}

inline void cFEMemCard::hideActionButtons(bool bHide)
{
}

inline void cFEMemCard::hideDeleteButton(bool bHide)
{
}

inline void cFEMemCard::hideMainButton(bool bLoadHide, bool bSaveHide)
{
}

#endif /* FE_FEMEMCARD_H */
