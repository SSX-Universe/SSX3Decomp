#include "common.h"
#include "ui/uiinput.h"
#include "ui/uistatestack.h"
#include <stdio.h>
#include "fe/festatecredits.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "ui/uiicon.h"
#include "ui/uimenu.h"
#include "ui/uitextscroll.h"
#include "bx/hashname.h"

INCLUDE_ASM("fe/festatecredits", __17cFEOptionsCreditsP9cUIEngine);
#ifdef SKIP_ASM
cFEOptionsCredits::cFEOptionsCredits(cUIEngine* engine) : cFEState(engine)
{
    mScrollPos = -100;
    mScrollSpeed = 1;
    setHashName(0x24);
    Unknown58 = 0;
    Unknown5C = 0;
    Unknown48 = 0;
}
#endif

INCLUDE_ASM("fe/festatecredits", _$_17cFEOptionsCredits);
#ifdef SKIP_ASM
cFEOptionsCredits::~cFEOptionsCredits()
{
}
#endif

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

INCLUDE_ASM("fe/festatecredits", onRender2D__17cFEOptionsCredits);

INCLUDE_ASM("fe/festatecredits", onUpdate__17cFEOptionsCredits);
#ifdef SKIP_ASM
void cFEOptionsCredits::onUpdate()
{
    mScrollPos += mScrollSpeed;
    cUIState::onUpdate();
}
#endif

INCLUDE_ASM("fe/festatecredits", onInputBegin__17cFEOptionsCreditsP8cUIInput);
#ifdef SKIP_ASM
bool cFEOptionsCredits::onInputBegin(cUIInput* input)
{
    if (input->isUp()) {
        if (mScrollSpeed >= -7) {
            mScrollSpeed--;
        }
        return true;
    }
    if (input->isDown()) {
        if (mScrollSpeed < 8) {
            mScrollSpeed++;
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("fe/festatecredits", onWidgetMenu__17cFEOptionsCreditsP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEOptionsCredits::onWidgetMenu(cUIMenu* menu, unsigned int message, unsigned int index)
{
    switch (message) {
    case 6:
    case 8:
    case 9:
        return 0x100;
    }
    return 0x101;
}
#endif

INCLUDE_ASM("fe/festatecredits", onWidgetEvent__17cFEOptionsCreditsP8cUIThingUi);
#ifdef SKIP_ASM
void cFEOptionsCredits::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget == 0) {
        return;
    }
    if (event == 6) {
        cUIState* prev = getEngine()->getCustomInterface()->getPrevState(this, 0x24);
        if (prev != 0) {
            getEngine()->getStateStack()->push(prev);
        }
    }
}
#endif
