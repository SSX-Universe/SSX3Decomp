#ifndef FE_FESTATECHARSELECT_H
#define FE_FESTATECHARSELECT_H

#include "common.h"
#include "fe/festate.h"

// The character select screen. Only the methods used by decompiled code are declared.
class cFEStateCharSelect : public cFEState {
public:
    virtual void onWidgetCreate(cUIThing* widget);
};

#endif /* FE_FESTATECHARSELECT_H */
