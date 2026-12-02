#include "common.h"
#include "bx/hashname.h"
#include "fe/festatempcircuit.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "ui/uithing.h"

INCLUDE_ASM("_Unknown/cFEStateMPCircuit_onCreateScreen", onCreateScreen__17cFEStateMPCircuit);
#ifdef SKIP_ASM
void cFEStateMPCircuit::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("108cct_select"), 0);
    if (mpScreen != 0) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIThing* list = mpScreen->getObjectByHashName(GetHashValue32("ListBox"));
    if (list != 0) {
        list->setOrientation(cUIThing::kOrientation_Horizontal);
        list->setWrap(true);
        func_001A34A0(list);
    }
}
#endif
