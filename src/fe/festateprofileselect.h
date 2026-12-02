#ifndef FE_FESTATEPROFILESELECT_H
#define FE_FESTATEPROFILESELECT_H

#include "common.h"
#include "fe/festate.h"

// A front-end screen (PSP class name and base). Only what decompiled code uses is declared.
class cFEStateProfileSelect : public cFEState {
public:
    virtual ~cFEStateProfileSelect();
    virtual void onCreateScreen();
};

#endif /* FE_FESTATEPROFILESELECT_H */
