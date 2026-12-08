#include "common.h"
#include "bx/hashname.h"
#include "fe/festateprofileselect.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/cFEStateProfileSelect_onCreateScreen", __21cFEStateProfileSelectP9cUIEngine);
#ifdef SKIP_ASM
cFEStateProfileSelect::cFEStateProfileSelect(cUIEngine* engine) : cFEState(engine)
{
    setHashName(8);
}
#endif

INCLUDE_ASM("_Unknown/cFEStateProfileSelect_onCreateScreen", onCreateScreen__21cFEStateProfileSelect);
#ifdef SKIP_ASM
void cFEStateProfileSelect::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("05sel_prof"), 0);
    if (mpScreen != 0) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif
