#include "common.h"
#include "fe/festatemainmenu.h"
#include "fe/ovstatepause.h"
#include "bx/hashname.h"
#include "main/ssxapp.h"
#include "ui/uiscreen.h"
#include "ui/uitext.h"

INCLUDE_ASM("_Unknown/func_00194BF0", onPreRender2D__16cFEStateMainMenu);
#ifdef SKIP_ASM
// Greys out multiplayer with fewer than two pads (and lights it fully in mode 5), and online when it's unavailable.
void cFEStateMainMenu::onPreRender2D()
{
    cUIText* multi = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32("3multi play")));
    if (multi) {
        if (mNumOfCtrl < 2) {
            DisableTextWidget(multi);
        } else if (getMode() == 5) {
            multi->setUseStaticColour(false);
            multi->setStatic(false);
            tARGB colour = multi->mColour;
            colour.A = 1.0f;
            multi->setColour(colour);
        }
    }
    if (!EnableOnline) {
        cUIThing* online = mpScreen->getObjectByHashName(GetHashValue32("5online"));
        if (online) {
            DisableTextWidget(online);
        }
    }
}
#endif
