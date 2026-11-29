#ifndef FE_FELOADSTATEINLODGE_H
#define FE_FELOADSTATEINLODGE_H

#include "common.h"
#include "ui/uistate.h"

// The loading screen shown in the lodge (PSP name). Only what decompiled code uses is declared.
class cFELoadStateInLodge : public cUIState {
public:
    virtual void onCreateScreen();
};

#endif /* FE_FELOADSTATEINLODGE_H */
