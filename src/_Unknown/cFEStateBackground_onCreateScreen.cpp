#include "common.h"
#include "fe/festatebackground.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("_Unknown/cFEStateBackground_onCreateScreen", onCreateScreen__18cFEStateBackground);

#ifdef SKIP_ASM
void cFEStateBackground::onCreateScreen()
{
    cUIScreen* screen = getEngine()->addScreenByHashName(this, GetHashValue32("snowanim"), 0);
    if (screen) {
        screen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif
