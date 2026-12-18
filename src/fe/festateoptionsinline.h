#ifndef FE_FESTATEOPTIONSINLINE_H
#define FE_FESTATEOPTIONSINLINE_H

#include "fe/festateoptions.h"

// The fe/festateoptions.h inlines with string literals (out-of-line copies in inline/festateoptions_1DE9F8), kept
// out of that header (see there). The real build (which links every function from asm) only gets the declarations
// (docs/data_sections.md).
#ifdef SKIP_ASM
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "ui/uistatestack.h"
#include "ui/uithing.h"
inline void cFEPopupOptionReset::onCreateScreen()
{
    mHashName = GetHashValue32("111resetopts");
    mpScreen = getEngine()->addScreenByHashName(this, mHashName, 0);
    if (mpScreen != 0) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}

// "yes" accepts the reset and "no" refuses it; either closes the popup.
inline void cFEPopupOptionReset::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget != 0 && event == cUIState::kONNEXT) {
        if (widget->getHashName() == GetHashValue32("yes")) {
            mAccept = 1;
            getEngine()->getStateStack()->pop(1);
        } else if (widget->getHashName() == GetHashValue32("no")) {
            mAccept = 0;
            getEngine()->getStateStack()->pop(1);
        }
    }
}
#endif

#endif
