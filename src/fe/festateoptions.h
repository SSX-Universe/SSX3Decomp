#ifndef FE_FESTATEOPTIONS_H
#define FE_FESTATEOPTIONS_H

#include "common.h"
#include "ui/uistate.h"

// The save and load options screen. The PSP build derives it from cFEState; only what decompiled code uses
// is declared.
class cFEStateOptionsSaveLoad : public cUIState {
public:
    virtual void onCreateScreen();
};

#endif /* FE_FESTATEOPTIONS_H */
