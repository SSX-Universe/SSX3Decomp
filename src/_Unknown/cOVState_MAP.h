#ifndef COVSTATE_MAP_H
#define COVSTATE_MAP_H

#include "common.h"

class cUIGroup;
class cUIThing;
class cUIMenu;

class cOVState_MAP {
public:
    void onMenuGainFocus(cUIGroup *);
    void onWidgetCreate(cUIThing *);
    int onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value);
};

#endif /* COVSTATE_MAP_H */
