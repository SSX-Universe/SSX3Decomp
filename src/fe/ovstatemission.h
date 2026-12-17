#ifndef FE_OVSTATEMISSION_H
#define FE_OVSTATEMISSION_H
#pragma interface

#include "common.h"
#include "fe/ovstates.h"

class cUIMenu;
class cUIThing;

// The big challenge start screen. Only what decompiled code uses is declared.
class cOVState_BIGCHALLENGE_START : public cOVState {
public:
    cOVState_BIGCHALLENGE_START() : cOVState(0, kOVSTATE_NULL) {} // never called; only #pragma implementation emits it
    cOVState_BIGCHALLENGE_START(cUIEngine* pEngine, tOVStateEnum id) : cOVState(pEngine, id) { getChallengeData(); }
    // Reads the mission id of the queued (or current) big challenge (PSP name; the PSP constructor calls it).
    void getChallengeData();
    void onCreateScreen();
    void onWidgetCreate(cUIThing* pWidget);
    void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
    virtual bool onGainTransition(bool bFirstTime);
    virtual ~cOVState_BIGCHALLENGE_START();

    /* 0x9C */ unsigned int mMissionId; // PSP 0x90
};

// The screen after a big challenge is failed: retry, quit, or look at the challenge's info.
class cOVState_BIGCHALLENGE_FAIL : public cOVState {
public:
    cOVState_BIGCHALLENGE_FAIL() : cOVState(0, kOVSTATE_NULL) {} // never called; only #pragma implementation emits it
    cOVState_BIGCHALLENGE_FAIL(cUIEngine* pEngine, tOVStateEnum id) : cOVState(pEngine, id) { getChallengeData(); }
    void getChallengeData(); // PSP name; the PSP constructor calls it
    void onCreateScreen();
    void onWidgetCreate(cUIThing* pWidget);
    void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
    virtual ~cOVState_BIGCHALLENGE_FAIL();

    /* 0x9C */ unsigned int mMissionId;
    /* 0xA0 */ int mRider; // PSP name and place; no decompiled code uses it yet
};


// Out-of-line copies in inline/ovstatemission_220F48 (#pragma implementation).

inline cOVState_BIGCHALLENGE_START::~cOVState_BIGCHALLENGE_START() {}

inline cOVState_BIGCHALLENGE_FAIL::~cOVState_BIGCHALLENGE_FAIL()
{
}

#endif /* FE_OVSTATEMISSION_H */
