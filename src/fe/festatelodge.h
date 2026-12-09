#ifndef FE_FESTATELODGE_H
#define FE_FESTATELODGE_H
#pragma interface

#include "common.h"
#include "fe/festate.h"

// The lodge front-end screen. Only what decompiled code uses is declared.
class cUIMenu;
class cUIEngine;

class cFEStateLodge : public cFEState {
public:
    cFEStateLodge() {} // never called; only #pragma implementation emits it
    cFEStateLodge(cUIEngine* engine);
    virtual ~cFEStateLodge();
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void onWidgetCreate(cUIThing* widget);
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);

    // PSP names; the PS2 bools are 4 bytes.
    /* 0x48 */ int mCheatCharID;
    /* 0x4C */ bool bToNextState;
    /* 0x50 */ int mPathToSaveProfile;
    /* 0x54 */ bool mbIsYesOrNo;
};


// Out-of-line copies in inline/festatelodge_220D38 (#pragma implementation).

inline cFEStateLodge::~cFEStateLodge()
{
}

#endif /* FE_FESTATELODGE_H */
