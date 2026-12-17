#ifndef FE_OVSTATEREWARDSLIST_H
#define FE_OVSTATEREWARDSLIST_H

#pragma interface

#include "common.h"
#include "fe/ovstates.h"

// The in-game rewards list overlay. Only what decompiled code uses is declared.
class cOVStateRewardsList : public cOVState {
public:
    cOVStateRewardsList() : cOVState(0, kOVSTATE_NULL) {} // never called; only #pragma implementation emits it
    cOVStateRewardsList(cUIEngine* engine, tOVStateEnum id) : cOVState(engine, id) {}
    void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual ~cOVStateRewardsList();
};

// The rewards list screen. Only what decompiled code uses is declared.
class cOVState_REWARDS : public cOVState {
public:
    cOVState_REWARDS(cUIEngine* pEngine, tOVStateEnum id) : cOVState(pEngine, id) {}
    virtual ~cOVState_REWARDS();
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* pPre);
    virtual bool onGainTransition(bool bFirstTime);
    virtual void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    virtual int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
    void checkRewardList(unsigned short* pText, int index);
    void updateMenu(int offset);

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
