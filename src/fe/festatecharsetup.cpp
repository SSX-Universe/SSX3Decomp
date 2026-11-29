#include "common.h"
#include "fe/festatecharsetup.h"
#include "ui/uithing.h"
#include "fe/ovstatepause.h"
#include "fe/fecustom.h"
#include "ui/uiengine.h"
#include "bx/hashname.h"
#include "ui/uimenu.h"
#include "ui/uitext.h"
#include "ui/uiscreen.h"

INCLUDE_ASM("fe/festatecharsetup", func_001817E8);

INCLUDE_ASM("fe/festatecharsetup", func_00181BD0);

INCLUDE_ASM("fe/festatecharsetup", func_00181EF0);

INCLUDE_ASM("fe/festatecharsetup", func_00182220);

INCLUDE_ASM("fe/festatecharsetup", onCreateScreen__23cFEStateCheatCharSelect);
#ifdef SKIP_ASM
void cFEStateCheatCharSelect::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("131cheat_char"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onWidgetCreate__23cFEStateCheatCharSelectP8cUIThing);
#ifdef SKIP_ASM
// The names of the six character picture widgets and the first picture's size (see docs/unnamed_symbols.md).
extern const char* D_00440FA0[6];
extern t3Vector D_004C66B8;

// Collects the screen's widgets. Pictures beyond the number of characters are hidden, and the arrows only
// show with more than six characters.
void cFEStateCheatCharSelect::onWidgetCreate(cUIThing* widget)
{
    unsigned int hashName = widget->getHashName();
    if (hashName == GetHashValue32("6pics")) {
        mpMenu = static_cast<cUIMenu*>(widget);
        widget->setMiscData(0);
        mpMenu->setOrientation(0);
        if (mNumCharacters >= 6) {
            mpMenu->setScrollableMenu(mNumCharacters);
        }
    } else if (hashName == GetHashValue32("arrowleft")) {
        mpArrowPrev = widget;
        widget->setVisible(mNumCharacters > 6);
    } else if (hashName == GetHashValue32("arrowright")) {
        mpArrowNext = widget;
        widget->setVisible(mNumCharacters > 6);
    } else if (hashName == GetHashValue32("nametext")) {
        mpNameWidget = static_cast<cUIText*>(widget);
        mpNameWidget->setAsciiString("");
    } else {
        for (int i = 0; i < 6; i++) {
            if (hashName == GetHashValue32(D_00440FA0[i])) {
                mpCharWidget[i] = static_cast<cUIIcon*>(widget);
                widget->setMiscData(i);
                if (i == 0) {
                    mpCharWidget[0]->setSize(D_004C66B8);
                }
                if (i >= mNumCharacters) {
                    mpCharWidget[i]->setVisible(false);
                    mpCharWidget[i]->setStatic(true);
                } else {
                    mpCharWidget[i]->setElement(mpCharElem[i]);
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", func_00182690);

INCLUDE_ASM("fe/festatecharsetup", onWidgetMenu__23cFEStateCheatCharSelectP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateCheatCharSelect::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value)
{
    switch (event) {
    case 7:
    case 8:
    case 9:
        return 0x100;
    case 1:
        return static_cast<int>(value) < mNumCharacters;
    case 5:
        updateCharWidgets();
        break;
    }
    return 0x101;
}
#endif

INCLUDE_ASM("fe/festatecharsetup", updateCharWidgets__23cFEStateCheatCharSelect);

INCLUDE_ASM("fe/festatecharsetup", __17cFEStateCharSetupP9cUIEnginec);
#ifdef SKIP_ASM
cFEStateCharSetup::cFEStateCharSetup(cUIEngine* engine, char userNum) : cFEState(engine)
{
    setHashName(0xC);
    mUserNum = userNum;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(userNum);
    Unknown04C = 0;
}
#endif

INCLUDE_ASM("fe/festatecharsetup", cFEStateCharSetup_onCreateScreen);

INCLUDE_ASM("fe/festatecharsetup", onDestroyScreen__17cFEStateCharSetup);
#ifdef SKIP_ASM
void cFEStateCharSetup::onDestroyScreen()
{
    func_001831D0(0);
    cUIState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onUpdate__17cFEStateCharSetup);
#ifdef SKIP_ASM
void cFEStateCharSetup::onUpdate()
{
    cUIState::onUpdate();
    func_00182EC0();
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onWidgetMenu__17cFEStateCharSetupP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cFEStateCharSetup::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int value)
{
    switch (event) {
    case 9:
        return 0x100;
    default:
        return 0x101;
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", func_00182C80);

INCLUDE_ASM("fe/festatecharsetup", func_00182DB8);

INCLUDE_ASM("fe/festatecharsetup", func_00182EC0__17cFEStateCharSetup);

INCLUDE_ASM("fe/festatecharsetup", func_001831D0__17cFEStateCharSetupi);

INCLUDE_ASM("fe/festatecharsetup", __19cFEStateRiderDetailP9cUIEnginec);
#ifdef SKIP_ASM
cFEStateRiderDetail::cFEStateRiderDetail(cUIEngine* engine, char userNum) : cFEStateCharSetup(engine, userNum)
{
    setHashName(0xD);
    mUserNum = userNum;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(userNum);
    Unknown04C = 0;
}
#endif

INCLUDE_ASM("fe/festatecharsetup", cFEStateRiderDetail_onCreateScreen);

INCLUDE_ASM("fe/festatecharsetup", func_001833D0);

INCLUDE_ASM("fe/festatecharsetup", onPreRender2D__19cFEStateRiderDetail);
#ifdef SKIP_ASM
void cFEStateRiderDetail::onPreRender2D()
{
    if (!Unknown050) {
        cUIThing* widget = mpScreen->getObjectByHashName(GetHashValue32("Option_2"));
        if (widget) {
            DisableTextWidget(widget);
        }
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onRender2D__19cFEStateRiderDetail);
#ifdef SKIP_ASM
void cFEStateRiderDetail::onRender2D()
{
    cUIState::onRender2D();
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onUpdate__19cFEStateRiderDetail);
#ifdef SKIP_ASM
void cFEStateRiderDetail::onUpdate()
{
    cUIState::onUpdate();
    func_00182EC0();
}
#endif

INCLUDE_ASM("fe/festatecharsetup", func_001835F8);

INCLUDE_ASM("fe/festatecharsetup", func_00183710);

INCLUDE_ASM("fe/festatecharsetup", __17cFEStateUberTrickP9cUIEnginec);
#ifdef SKIP_ASM
cFEStateUberTrick::cFEStateUberTrick(cUIEngine* engine, char userNum) : cFEState(engine)
{
    setHashName(0x12);
    mUserNum = userNum;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(userNum);
    Unknown04C = 0;
    Unknown050 = 0;
    Unknown048 = 0;
}
#endif

INCLUDE_ASM("fe/festatecharsetup", func_00183B08);

INCLUDE_ASM("fe/festatecharsetup", func_00183C08);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D6E0);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D6F0);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D700);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D710);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D720);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D730);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D740);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D750);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D760);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D770);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D780);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D790);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D7A0);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D7B0);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D7C0);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D7D0);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D7F0);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D810);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D820);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D830);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D840);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D850);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D860);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D870);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D888);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D898);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D8A8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D8B8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D8C8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D8D8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D8E8);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D900);

INCLUDE_RODATA("fe/festatecharsetup", D_0045D910);

INCLUDE_ASM("fe/festatecharsetup", func_00183D08);

INCLUDE_ASM("fe/festatecharsetup", cWScriptMan_checkGate);

INCLUDE_ASM("fe/festatecharsetup", func_00184520);

INCLUDE_ASM("fe/festatecharsetup", cFEStateUberTrick_costVisible);

INCLUDE_ASM("fe/festatecharsetup", func_00184780);

INCLUDE_ASM("fe/festatecharsetup", trickVisible__17cFEStateUberTrickb);
#ifdef SKIP_ASM
// Shows or hides the trick list and its button instructions.
void cFEStateUberTrick::trickVisible(bool visible)
{
    cUIScreen* screen = static_cast<cUIScreen*>(mScreens.first());
    cUIThing* thing;

    thing = screen->getObjectByHashName(GetHashValue32("To Execute info"));
    if (thing) {
        thing->setVisible(visible);
    }

    thing = screen->getObjectByHashName(GetHashValue32("Checkboxes"));
    if (thing) {
        thing->setVisible(visible);
    }

    thing = screen->getObjectByHashName(GetHashValue32("MenuTrick"));
    if (thing) {
        thing->setVisible(visible);
    }

    thing = screen->getObjectByHashName(GetHashValue32("InstBtn0"));
    if (thing) {
        thing->setVisible(visible);
    }

    thing = screen->getObjectByHashName(GetHashValue32("InstBtn1"));
    if (thing) {
        thing->setVisible(visible);
    }

    thing = screen->getObjectByHashName(GetHashValue32("InstBtn2"));
    if (thing) {
        thing->setVisible(visible);
    }
}
#endif

INCLUDE_ASM("fe/festatecharsetup", onCreateScreen__17cFEStateUberTrick);

INCLUDE_ASM("fe/festatecharsetup", func_00184B70);

INCLUDE_ASM("fe/festatecharsetup", func_00184BB8);

INCLUDE_ASM("fe/festatecharsetup", func_00184BE0);

INCLUDE_ASM("fe/festatecharsetup", func_00184C60);

INCLUDE_ASM("fe/festatecharsetup", func_00184F40);

INCLUDE_ASM("fe/festatecharsetup", cFEStateUberTrick_onWidgetCreate);

INCLUDE_ASM("fe/festatecharsetup", func_00185268);

