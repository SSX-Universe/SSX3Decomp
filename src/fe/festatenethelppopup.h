#ifndef FE_FESTATENETHELPPOPUP_H
#define FE_FESTATENETHELPPOPUP_H

#include "common.h"
#include "ui/uistate.h"

// The online help popup (the class is not in the PSP build). Only what decompiled code uses is declared.
class cFEStateNetHelpPopup : public cUIState {
public:
    virtual void onCreateScreen();
};

#endif /* FE_FESTATENETHELPPOPUP_H */
