#include "common.h"
#include "fe/ovstatepause.h"
#include "ui/uithing.h"
#include "ui/uitext.h"
#include "ui/uimenu.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"

INCLUDE_ASM("_Unknown/cOVState_PAUSE_ONLINE_ERROR_setContinueOptionVisible", setContinueOptionVisible__27cOVState_PAUSE_ONLINE_ERRORb);
#ifdef SKIP_ASM
// Shows or hides the "continue racing" option (choice 4); the menu goes back to its first item when shown.
void cOVState_PAUSE_ONLINE_ERROR::setContinueOptionVisible(bool visible)
{
    cUIThing* thing = mpScreen->getObjectByHashName(GetHashValue32("Text_ContinueGame"));
    if (thing) {
        cUIText* text = static_cast<cUIText*>(thing);
        text->setUnicodeStringByID(GetHashValue32("kT_OVRContinueRacing"));
        text->setStatic(!visible);
        text->setVisible(visible);
        text->setMiscData(4);
    }

    thing = mpScreen->getObjectByHashName(GetHashValue32("Menu"));
    if (thing) {
        if (visible) {
            static_cast<cUIMenu*>(thing)->setSelectedByIndex(0);
        }
    }
}
#endif
