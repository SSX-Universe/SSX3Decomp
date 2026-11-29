#ifndef FE_FESTATEBACKGROUND_H
#define FE_FESTATEBACKGROUND_H

#include "common.h"
#include "ui/uistate.h"

// The front end's animated background (retail vtable 0x0046BC58). Only what decompiled code uses is declared.
class cFEStateBackground : public cUIState {
public:
    virtual void onCreateScreen();
};

#endif /* FE_FESTATEBACKGROUND_H */
