#ifndef FE_OVSTATES_H
#define FE_OVSTATES_H

#include "common.h"

class cUIThing;

// An overlay (in-game menu) state. Only the methods used by decompiled code are declared.
class cOVState {
public:
    void onWidgetEvent(cUIThing* widget, unsigned int event);
};

#endif /* FE_OVSTATES_H */
