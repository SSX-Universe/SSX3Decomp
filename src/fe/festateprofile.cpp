#include "common.h"
#include "fe/festateprofile.h"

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

INCLUDE_ASM("fe/festateprofile", hideActionButtons__19cFEStateProfileLoadb);

INCLUDE_ASM("fe/festateprofile", hideDeleteButton__19cFEStateProfileLoadb);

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

