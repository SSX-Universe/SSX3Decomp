#ifndef FE_FESTATEMEMCARD_H
#define FE_FESTATEMEMCARD_H

#pragma interface

#include "common.h"
#include "fe/fememcard.h"

// The front end's memory card state, a cFEMemCard. The PSP name (its debug info lists the class and its members).
class cFEStateMemCard : public cFEMemCard {
public:
    cFEStateMemCard(); // the default constructor (never called)
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event); // empty in retail
    virtual void hideActionButtons(bool hide); // empty in retail
    cFEStateMemCard(cUIEngine* engine); // allocated as "cFEStateMemCard" (cStartScreen::load)
    virtual ~cFEStateMemCard();
    virtual void onCreateScreen();
    virtual void onUpdate();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    virtual bool onInputBegin(cUIInput* input);
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void displayStatus();
    virtual void updateDone();

    // PSP names; bool is 4 bytes here. Size 0x248 (cStartScreen::load allocates it).
    /* 0x22C */ int mMissingSavedFileTypeFlags;
    /* 0x230 */ int mTotalSpaceRequired;
    /* 0x234 */ bool mFreespaceCheckDone;
    /* 0x238 */ int mCard1MissingSavedFileTypeFlags;
    /* 0x23C */ bool mCard1Available;
    /* 0x240 */ bool mCard1Full;
    /* 0x244 */ bool mCard1Error;

    // The memory card manager callbacks the constructor installs (PSP names, statics). showNotFormatted and
    // showNoCardAtStart go in the callbackConfirmFormat and callbackConfirmNoCards slots and use mInstance, but the PSP
    // class has no static for them.
    static bool callbackAcknowledgeCardStatusChange();
    static void callbackConfirmNoFreeBlocks();
    static void callbackLoadReady();
    static void callbackFileNotFound();
    static void callbackFileChecked();
    static void callbackCardsChecked();
    static void callbackSysRecheckFile();
    static void showNotFormatted(); // descriptive name
    static void showNoCardAtStart(); // descriptive name
    // The screen's steps. The names are the PSP class's, matched by order and behaviour: the PSP map has no code for
    // this class. updateFreeSpaceCheckState steps the file reads through mStage (callbackFileChecked runs it on
    // mInstance); the two start...Read statics work on mInstance and mStage.
    static void startProfileRead();
    static void startSettingsRead();
    void updateFreeSpaceCheckState();
    void terminateFreeSpaceCheck();
    void exitScreen();

    // PSP statics, in PSP order. mStage is the screen's step (callbackAcknowledgeCardStatusChange checks it is at
    // least 4); mProfileFile is the chosen profile file; mInstance is set by the constructor and cleared by the
    // destructor.
    static int mStage;
    static int mProfileFile;
    static cFEStateMemCard* mInstance;
};


// Out-of-line copies in inline/festatememcard_1DE940 (#pragma implementation).

inline void cFEStateMemCard::onWidgetEvent(cUIThing* widget, unsigned int event)
{
}

inline void cFEStateMemCard::hideActionButtons(bool hide)
{
}

inline cFEStateMemCard::cFEStateMemCard() : cFEMemCard(0, 0)
{
}

#endif /* FE_FESTATEMEMCARD_H */
