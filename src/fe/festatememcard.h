#ifndef FE_FESTATEMEMCARD_H
#define FE_FESTATEMEMCARD_H

#include "common.h"
#include "fe/fememcard.h"

// The front end's memory card state, a cFEMemCard. Named after its vtable's owner; the PSP has no such class.
class cFEStateMemCard : public cFEMemCard {
public:
    cFEStateMemCard(cUIEngine* engine); // allocated as "cFEStateMemCard" (cStartScreen::load)
    virtual ~cFEStateMemCard();
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    virtual bool onInputBegin(cUIInput* input);
    virtual void onPopupEvent(cUIState* popup, unsigned int event);

    // PSP names; bool is 4 bytes here. Size 0x248 (cStartScreen::load allocates it).
    /* 0x22C */ int mMissingSavedFileTypeFlags;
    /* 0x230 */ int mTotalSpaceRequired;
    /* 0x234 */ bool mFreespaceCheckDone;
    /* 0x238 */ int mCard1MissingSavedFileTypeFlags;
    /* 0x23C */ bool mCard1Available;
    /* 0x240 */ bool mCard1Full;
    /* 0x244 */ bool mCard1Error;

    // The memory card manager callbacks the constructor installs (PSP names, statics). func_00186C98 and
    // func_00186D60 go in the callbackConfirmFormat and callbackConfirmNoCards slots and use mInstance, but the PSP
    // class has no static for them.
    static bool callbackAcknowledgeCardStatusChange();
    static void callbackConfirmNoFreeBlocks();
    static void callbackLoadReady();
    static void callbackFileNotFound();
    static void callbackFileChecked();
    static void callbackCardsChecked();
    static void callbackSysRecheckFile();
    static void func_00186C98();
    static void func_00186D60();
    // Unnamed: steps the file reads through mStage (it calls readSetFileType); callbackFileChecked runs it on
    // mInstance.
    void func_00187A38();
    // Unnamed steps onPopupEvent takes: two statics that work on mInstance and mStage, and two methods.
    static void func_00187920();
    static void func_001877B0();
    void func_00187318();
    void func_00187270();

    // PSP statics, in PSP order. mStage is the screen's step (callbackAcknowledgeCardStatusChange checks it is at
    // least 4); mProfileFile is the chosen profile file; mInstance is set by the constructor and cleared by the
    // destructor.
    static int mStage;
    static int mProfileFile;
    static cFEStateMemCard* mInstance;
};

#endif /* FE_FESTATEMEMCARD_H */
