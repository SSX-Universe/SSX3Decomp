#include "common.h"
#include "fe/ovstateautosave.h"
#include "ui/uithing.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/cOVState_AUTOSAVE_displayStatus", displayStatus__17cOVState_AUTOSAVE);
#ifdef SKIP_ASM
// In states 0 and 6 the autosave text is hidden; otherwise it's shown.
void cOVState_AUTOSAVE::displayStatus()
{
    if (mState != 0 && mState != 6) {
        displayOn();
    } else {
        mpScreen->getObjectByHashName(GetHashValue32("autosave_text"))->setVisible(false);
    }
}
#endif
