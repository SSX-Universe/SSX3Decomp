#include "common.h"
#include "fe/festatecredits.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "ui/uiicon.h"
#include "ui/uimenu.h"
#include "bx/hashname.h"

INCLUDE_ASM("fe/festatecredits", onCreateScreen__15cFEStateCredits);
#ifdef SKIP_ASM
void cFEStateCredits::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("26credits"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, static_cast<cUIThread::tType>(0));
    }
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("Menu0000")));
    if (menu) {
        menu->mDisableDirSound = 1;
    }
    mpDolbyIcon = static_cast<cUIIcon*>(mpScreen->getObjectByHashName(GetHashValue32("Bitmap0000")));
    if (mpDolbyIcon) {
        mpDolbyIcon->setVisible(false);
    }
    mpDolbyIcon = static_cast<cUIIcon*>(mpScreen->getObjectByHashName(GetHashValue32("Bitmap0001")));
    if (mpDolbyIcon) {
        mpDolbyIcon->setVisible(false);
    }
}
#endif

INCLUDE_ASM("fe/festatecredits", cFEStateCredits_onGainFocus);

INCLUDE_RODATA("fe/festatecredits", D_0045DB80);

INCLUDE_RODATA("fe/festatecredits", D_0045DB90);

INCLUDE_RODATA("fe/festatecredits", D_0045DBA0);

INCLUDE_RODATA("fe/festatecredits", D_0045DBB0);

INCLUDE_RODATA("fe/festatecredits", D_0045DBC0);

INCLUDE_RODATA("fe/festatecredits", D_0045DBD0);

INCLUDE_RODATA("fe/festatecredits", D_0045DBE0);

INCLUDE_RODATA("fe/festatecredits", D_0045DBF0);

INCLUDE_RODATA("fe/festatecredits", D_0045DC00);

INCLUDE_RODATA("fe/festatecredits", D_0045DC10);

INCLUDE_RODATA("fe/festatecredits", D_0045DC20);

INCLUDE_RODATA("fe/festatecredits", D_0045DC30);

INCLUDE_RODATA("fe/festatecredits", D_0045DC40);

