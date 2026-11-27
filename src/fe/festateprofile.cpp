#include "common.h"
#include "ui/uithing.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "fe/festateprofile.h"
#include "main/memcard.h"
#include "main/ssxapp.h"

INCLUDE_ASM("fe/festateprofile", __19cFEStateProfileLoadP9cUIEngineiUc);

INCLUDE_ASM("fe/festateprofile", onCreateScreen__19cFEStateProfileLoad);

INCLUDE_ASM("fe/festateprofile", onRender2D__19cFEStateProfileLoad);
#ifdef SKIP_ASM
void cFEStateProfileLoad::onRender2D()
{
    cUIState::onRender2D();
}
#endif

INCLUDE_ASM("fe/festateprofile", onWidgetMenu__19cFEStateProfileLoadP7cUIMenuUiUi);
#ifdef SKIP_ASM
extern int D_004A15E8;

int cFEStateProfileLoad::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int item)
{
    cMCOverlayManager* manager = SSXApp->getMCManager();
    switch (event) {
    case 6:
        if (!manager->mpMemCard->unknownSlot54(manager->mSelectedDevice)) {
            return 0x100;
        }
        break;
    case 8:
        if (D_004A15E8 == 2 || !mDeleteButtonActive) {
            return 0x100;
        }
        break;
    case 9:
        return 0x100;
    }
    return defaultWidgetMenuResult();
}
#endif

INCLUDE_ASM("fe/festateprofile", hideActionButtons__19cFEStateProfileLoadb);

INCLUDE_ASM("fe/festateprofile", hideDeleteButton__19cFEStateProfileLoadb);
#ifdef SKIP_ASM
// When it's 2, the screen has no delete button to show or hide (see docs/unnamed_symbols.md).
extern int D_004A15E8;

void cFEStateProfileLoad::hideDeleteButton(bool hide)
{
    if (D_004A15E8 != 2) {
        mpScreen->getObjectByHashName(GetHashValue32("btext5"))->setVisible(!hide);
        mpScreen->getObjectByHashName(GetHashValue32("ps2sq"))->setVisible(!hide);
    }
    mDeleteButtonActive = !hide;
}
#endif

INCLUDE_ASM("fe/festateprofile", hideMainButton__19cFEStateProfileLoadbT1);

INCLUDE_ASM("fe/festateprofile", displayStatus__19cFEStateProfileLoad);
#ifdef SKIP_ASM
void cFEStateProfileLoad::displayStatus()
{
    if (mScreenStatus == 3) {
        displayOn();
    } else {
        displayOff();
    }
}
#endif

INCLUDE_ASM("fe/festateprofile", displayOn__19cFEStateProfileLoad);

INCLUDE_ASM("fe/festateprofile", displayOff__19cFEStateProfileLoad);

INCLUDE_ASM("fe/festateprofile", updateDone__19cFEStateProfileLoad);

INCLUDE_ASM("fe/festateprofile", onDestroyScreen__19cFEStateProfileLoad);
#ifdef SKIP_ASM
void cFEStateProfileLoad::onDestroyScreen()
{
    cFEMemCard::onDestroyScreen();
    mpKeyboard = 0;
}
#endif

INCLUDE_ASM("fe/festateprofile", startSave__19cFEStateProfileLoad);

INCLUDE_ASM("fe/festateprofile", onWidgetEvent__19cFEStateProfileLoadP8cUIThingUi);

INCLUDE_ASM("fe/festateprofile", initGeneral__19cFEStateProfileLoad);

INCLUDE_ASM("fe/festateprofile", initCreateScreen__19cFEStateProfileLoad);

INCLUDE_ASM("fe/festateprofile", initLoadScreen__19cFEStateProfileLoad);

INCLUDE_ASM("fe/festateprofile", initSaveScreen__19cFEStateProfileLoad);

