#ifndef FE_OVSTATEMISSION_H
#define FE_OVSTATEMISSION_H

#include "common.h"

class cUIMenu;
class cUIThing;

// The big challenge start screen. Only what decompiled code uses is declared.
class cOVState_BIGCHALLENGE_START {
public:
    void onWidgetCreate(cUIThing* thing);
    int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
};

#endif /* FE_OVSTATEMISSION_H */
