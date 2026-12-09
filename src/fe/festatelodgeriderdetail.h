#ifndef FE_FESTATELODGERIDERDETAIL_H
#define FE_FESTATELODGERIDERDETAIL_H
#pragma interface

#include "common.h"
#include "fe/festate.h"

// A front-end screen (PSP class name and base). Only what decompiled code uses is declared.
class cUIThing;
class cUIMenu;
class cUIEngine;

class cFEStateLodgeRiderDetail : public cFEState {
public:
    cFEStateLodgeRiderDetail() {} // never called; only #pragma implementation emits it
    cFEStateLodgeRiderDetail(cUIEngine* engine);
    virtual ~cFEStateLodgeRiderDetail();
    virtual void onPreRender2D();
    virtual int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item);
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
    virtual void onPopupEvent(cUIState* popup, unsigned int event);
    virtual void onWidgetCreate(cUIThing* widget);

    /* 0x48 */ bool mbCheatCharEnable;
};


// Out-of-line copies in inline/festatelodgeriderdetail_220D98 (#pragma implementation).

inline cFEStateLodgeRiderDetail::~cFEStateLodgeRiderDetail()
{
}

#endif /* FE_FESTATELODGERIDERDETAIL_H */
