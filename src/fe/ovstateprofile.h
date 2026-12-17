#ifndef FE_OVSTATEPROFILE_H
#define FE_OVSTATEPROFILE_H

#pragma interface

#include "common.h"
#include "fe/fememcard.h"

// The profile overlay. Only the members used by decompiled code are declared. displayStatus overrides
// cFEMemCard::displayStatus (vtable offset 0xD4); the virtual functions are not declared yet.
class cOVState_PROFILE : public cFEMemCard {
public:
    cOVState_PROFILE(); // the default constructor (never called)
    cOVState_PROFILE(cUIEngine* pEngine, unsigned char ucActiveControl, tOVStateEnum ov);
    virtual ~cOVState_PROFILE();
    void onCreateScreen();
    virtual void onDestroyScreen();
    void initGeneral();
    void displayStatus();
    void displayOn();
    void displayOff();
    virtual void updateDone(); // cFEMemCard slot 33
    virtual int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
    virtual void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    virtual void hideActionButtons(bool bHide); // cFEMemCard slot 37
    virtual void hideDeleteButton(bool bHide); // cFEMemCard slot 38
    virtual void hideMainButton(bool bLoadHide, bool bSaveHide); // cFEMemCard slot 39

    /* 0x22C */ bool mIsOn;
    /* 0x230 */ bool mIsHidden;
    /* 0x234 */ unsigned short mTitle[32]; // PSP name: the title of the file slot being listed
    /* 0x274 */ char Unknown274[0x4];
    /* 0x278 */ tOVStateEnum mParentOV;
};


// Out-of-line copies in inline/ovstateprofile_221D88 (#pragma implementation).

inline cOVState_PROFILE::~cOVState_PROFILE()
{
}

inline cOVState_PROFILE::cOVState_PROFILE() : cFEMemCard(0, 0)
{
}

#endif /* FE_OVSTATEPROFILE_H */
