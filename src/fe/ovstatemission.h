#ifndef FE_OVSTATEMISSION_H
#define FE_OVSTATEMISSION_H

#include "common.h"
#include "fe/ovstates.h"

class cUIMenu;
class cUIThing;

// The big challenge start screen. Only what decompiled code uses is declared.
class cOVState_BIGCHALLENGE_START : public cOVState {
public:
    void onCreateScreen();
    void onWidgetCreate(cUIThing* thing);
    void onWidgetEvent(cUIThing* thing, unsigned int event);
    int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
    virtual bool onGainTransition(bool bFirstTime);
    virtual ~cOVState_BIGCHALLENGE_START();

    /* 0x9C */ unsigned int mMissionId; // PSP 0x90
};

// The screen after a big challenge is failed: retry, quit, or look at the challenge's info.
class cOVState_BIGCHALLENGE_FAIL : public cOVState {
public:
    void onCreateScreen();
    void onWidgetCreate(cUIThing* thing);
    void onWidgetEvent(cUIThing* thing, unsigned int event);
    int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
    virtual ~cOVState_BIGCHALLENGE_FAIL();

    /* 0x9C */ unsigned int mMissionId;
};

#endif /* FE_OVSTATEMISSION_H */
