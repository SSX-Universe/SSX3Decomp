#include "common.h"
#include <stdio.h>
#include "fe/festatecredits.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "ui/uiicon.h"
#include "ui/uimenu.h"
#include "ui/uitextscroll.h"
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

INCLUDE_ASM("fe/festatecredits", onGainFocus__15cFEStateCreditsP8cUIState);
#ifdef SKIP_ASM
void cFEStateCredits::onGainFocus(cUIState* state)
{
    t3Vector size;
    char name[32];
    int i;

    mpTextScroll = static_cast<cUITextScroll*>(mpScreen->getObjectByHashName(GetHashValue32("TextScroll")));
    if (mpTextScroll) {
        mpTextScroll->getSize(size);
        size.x = 600.0f;
        mpTextScroll->setSize(size);
        mpTextScroll->setVisible(false);

        for (i = 0; i < 7; i++) {
            sprintf(name, "kT_CREDITS%03d", i);
            mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        }
        mpTextScroll->addUnicodeStringByID(GetHashValue32("kT_CREDITS006a"));
        mpTextScroll->addUnicodeStringByID(GetHashValue32("kT_CREDITS006b"));
        for (i = 7; i < 47; i++) {
            sprintf(name, "kT_CREDITS%03d", i);
            mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        }
        for (i = 49; i < 75; i++) {
            sprintf(name, "kT_CREDITS%03d", i);
            mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        }
        mpTextScroll->addUnicodeStringByID(GetHashValue32("kT_CREDITS074a"));
        for (i = 75; i < 81; i++) {
            sprintf(name, "kT_CREDITS%03d", i);
            mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        }
        mpTextScroll->addUnicodeStringByID(GetHashValue32("kT_CREDITS087"));
        mpTextScroll->addUnicodeStringByID(GetHashValue32("kT_CREDITS088"));
        for (i = 90; i < 146; i++) {
            sprintf(name, "kT_CREDITS%03d", i);
            mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        }
        mpTextScroll->addUnicodeStringByID(GetHashValue32("kT_CREDITS147"));
        mpTextScroll->addUnicodeStringByID(GetHashValue32("kT_CREDITS148"));
        sprintf(name, "kT_CREDITS%03d", 150);
        mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        sprintf(name, "kT_CREDITS%03d", 151);
        mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        sprintf(name, "kT_CREDITS%03d", 152);
        mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        sprintf(name, "kT_CREDITS%03d", 153);
        mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        for (i = 154; i < 168; i++) {
            sprintf(name, "kT_CREDITS%03d", i);
            mpTextScroll->addUnicodeStringByID(GetHashValue32(name));
        }
    }
    cFEState::onGainFocus(state);
}
#endif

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

