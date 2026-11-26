#ifndef FE_OVSTATELODGE_H
#define FE_OVSTATELODGE_H

#include "common.h"
#include "fe/ovstates.h"

class cUIMenu;

// The enter-lodge screen. Only what decompiled code uses is declared.
class cOVState_ENTERLODGE : public cOVState {
public:
    void onCreateScreen();
    void onGainFocus(cUIState* pPrevState);
    int onWidgetMenu(cUIMenu* pMenu, unsigned int Event, unsigned int index);
};

#endif /* FE_OVSTATELODGE_H */
