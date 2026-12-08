#include "common.h"
#include "fe/festateoptions.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "ui/uistatestack.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cFEPopupOptionReset", _$_19cFEPopupOptionReset);
#ifdef SKIP_ASM
cFEPopupOptionReset::~cFEPopupOptionReset()
{
}
#endif

INCLUDE_ASM("_Unknown/cFEPopupOptionReset", onCreateScreen__19cFEPopupOptionReset);
#ifdef SKIP_ASM
void cFEPopupOptionReset::onCreateScreen()
{
    mHashName = GetHashValue32("111resetopts");
    mpScreen = getEngine()->addScreenByHashName(this, mHashName, 0);
    if (mpScreen != 0) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("_Unknown/cFEPopupOptionReset", onWidgetMenu__19cFEPopupOptionResetP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEPopupOptionReset::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    switch (message) {
    case 7:
    case 8:
    case 9:
        return 0x100;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("_Unknown/cFEPopupOptionReset", onWidgetEvent__19cFEPopupOptionResetP8cUIThingUi);
#ifdef SKIP_ASM
// "yes" accepts the reset and "no" refuses it; either closes the popup.
void cFEPopupOptionReset::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget != 0 && event == 5) {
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

INCLUDE_ASM("_Unknown/cFEPopupOptionReset", getData__19cFEPopupOptionReseti);
#ifdef SKIP_ASM
void* cFEPopupOptionReset::getData(int index)
{
    return (void*)mAccept;
}
#endif
