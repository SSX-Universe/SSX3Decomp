#ifndef FE_FESTATEBONUSMATERIAL_H
#define FE_FESTATEBONUSMATERIAL_H

#include "fe/festate.h"

// Only the parts used by decompiled code are declared.
class cFEStateBonusMaterial : public cFEState {
public:
    virtual ~cFEStateBonusMaterial();
    virtual void onCreateScreen();
    virtual void onGainFocus(cUIState* state);
};

#endif /* FE_FESTATEBONUSMATERIAL_H */
