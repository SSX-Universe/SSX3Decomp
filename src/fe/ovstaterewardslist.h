#ifndef FE_OVSTATEREWARDSLIST_H
#define FE_OVSTATEREWARDSLIST_H

#pragma interface

#include "common.h"
#include "fe/ovstates.h"

// The in-game rewards list overlay. Only what decompiled code uses is declared.
class cOVStateRewardsList : public cOVState {
public:
    cOVStateRewardsList() : cOVState(0, (tOVStateEnum)0) {} // never called; only #pragma implementation emits it
    cOVStateRewardsList(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id) {}
    void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual ~cOVStateRewardsList();
};

// The rewards list screen. Only what decompiled code uses is declared.
class cOVState_REWARDS : public cOVState {
public:
    cOVState_REWARDS(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id) {}
    virtual ~cOVState_REWARDS();
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* previous);
    virtual bool onGainTransition(bool gained);
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);
    void checkRewardList(unsigned short* rewards, int index);
    void updateMenu(int selection);

    /* 0x9C */ int mItemSize; // PSP 0x90
};


// Out-of-line copies in inline/ovstaterewardslist_222100 (#pragma implementation).

inline cOVStateRewardsList::~cOVStateRewardsList()
{
}

inline cOVState_REWARDS::~cOVState_REWARDS()
{
}

#endif /* FE_OVSTATEREWARDSLIST_H */
