#ifndef FE_FESTATEPROFILESELECT_H
#define FE_FESTATEPROFILESELECT_H
#pragma interface

#include "common.h"
#include "fe/festate.h"

// A front-end screen (PSP class name and base). Only what decompiled code uses is declared.
class cFEStateProfileSelect : public cFEState {
public:
    cFEStateProfileSelect() {} // never called; only #pragma implementation emits it
    cFEStateProfileSelect(cUIEngine* engine);
    virtual ~cFEStateProfileSelect();
    virtual void onCreateScreen();
    virtual void onWidgetEvent(cUIThing* widget, unsigned int event);
};

#endif /* FE_FESTATEPROFILESELECT_H */
