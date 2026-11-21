#ifndef COVSTATE_MAP_H
#define COVSTATE_MAP_H

#include "common.h"

class cUIGroup;
class cUIThing;

class cOVState_MAP {
public:
    void onMenuGainFocus(cUIGroup *);
    void onWidgetCreate(cUIThing *);
};

#endif /* COVSTATE_MAP_H */
