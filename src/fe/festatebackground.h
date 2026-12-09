#ifndef FE_FESTATEBACKGROUND_H
#define FE_FESTATEBACKGROUND_H
#pragma interface

#include "common.h"
#include "ui/uistate.h"

// The front end's animated background (retail vtable 0x0046BC58). Only what decompiled code uses is declared.
class cFEStateBackground : public cUIState {
public:
    cFEStateBackground() : cUIState(0) {} // never called; only #pragma implementation emits it
    cFEStateBackground(cUIEngine* engine) : cUIState(engine) {} // inline (July 17 linkonce)
    virtual ~cFEStateBackground();
    virtual void onCreateScreen();
};


// Out-of-line copies in inline/festatebackground_1DE558 (#pragma implementation).

inline cFEStateBackground::~cFEStateBackground()
{
}

#endif /* FE_FESTATEBACKGROUND_H */
