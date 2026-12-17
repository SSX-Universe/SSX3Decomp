#ifndef FE_OVSTATELODGE_H
#define FE_OVSTATELODGE_H
#pragma interface

#include "common.h"
#include "fe/ovstates.h"

class cUIMenu;
class cUIThing;

// The enter-lodge screen. Only what decompiled code uses is declared.
class cOVState_ENTERLODGE : public cOVState {
public:
    cOVState_ENTERLODGE(cUIEngine* pEngine, tOVStateEnum id) : cOVState(pEngine, id) {}
    virtual ~cOVState_ENTERLODGE();
    void onCreateScreen();
    void onDestroyScreen();
    void onGainFocus(cUIState* pPrevState);
    void onWidgetEvent(cUIThing* pWidget, unsigned int Event);
    int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
};


// Out-of-line copies in inline/ovstatelodge_220EB8 (#pragma implementation).

inline cOVState_ENTERLODGE::~cOVState_ENTERLODGE()
{
}

#endif /* FE_OVSTATELODGE_H */
