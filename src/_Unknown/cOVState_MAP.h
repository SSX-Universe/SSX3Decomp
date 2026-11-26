#ifndef COVSTATE_MAP_H
#define COVSTATE_MAP_H

#include "common.h"
#include "fe/ovstates.h"

class cUIGroup;
class cUIThing;
class cUIMenu;
class cUIText;

class cOVState_MAP : public cOVState {
public:
    void onDestroyScreen();
    void cleanupIndicators();
    void setWidgetHiliteColor(cUIText* text, bool hilite);
    void setWidgetUnHiliteColor(cUIText* text, bool hilite);
    void onMenuGainFocus(cUIGroup *);
    void onWidgetCreate(cUIThing *);
    int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);

    /* 0x58 */ char Unknown58[0x6C];
    /* 0xC4 */ int mFEAsyncMapFileIndex; // PSP 0xA0
};

#endif /* COVSTATE_MAP_H */
