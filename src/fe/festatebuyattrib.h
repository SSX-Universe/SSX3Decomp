#ifndef FE_FESTATEBUYATTRIB_H
#define FE_FESTATEBUYATTRIB_H
#pragma interface

#include "common.h"
#include "fe/festate.h"
#include "be/belibrary.h"

class cUIScreen;
class cUIThing;
class cUIMenu;
class cUIEngine;
class cUIInput;

// The attribute-buying screen (PSP class and member names). Only what decompiled code uses is declared.
class cFEStateBuyAttrib : public cFEState {
public:
    cFEStateBuyAttrib() {} // never called; only #pragma implementation emits it
    cFEStateBuyAttrib(cUIEngine* engine);
    virtual ~cFEStateBuyAttrib();
    virtual bool onGainTransition(bool firstTime);
    virtual void onGainFocus(cUIState* previous);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    virtual void onCreateScreen();
    virtual void onInputAlways(cUIInput* input);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    void buyExperience(); // buys the chosen levels (unnamed)
    void promptBuyExperience(); // PSP name; empty
    void updateExperienceDisplay(); // descriptive name
    void updateTotalCost();
    void updateBank();
    void updateLevels();       // descriptive name
    void updateCostPerLevel(); // descriptive name
    virtual void onWidgetCreate(cUIThing* widget);

    /* 0x48 */ cUIScreen* mpScreen;
    /* 0x4C */ int mExperience[kATTRIB_NUM];
    /* 0x68 */ int mExperienceLevel[kATTRIB_NUM];
    /* 0x84 */ int mPotentialExperience[kATTRIB_NUM];
    /* 0xA0 */ int mTotalCost;
    /* 0xA4 */ int mBank;
    /* 0xA8 */ int mBuyPrompt; // cleared when the screen opens
    /* 0xAC */ cUIThing* mpAttribMenu; // the "AttribMenu" widget
};


// Out-of-line copies in inline/festatebuyattrib_220DF8 (#pragma implementation).

inline cFEStateBuyAttrib::~cFEStateBuyAttrib()
{
}

#endif /* FE_FESTATEBUYATTRIB_H */
