#include "common.h"
#include "fe/messagecenter.h"
#include "main/game.h"
#include "be/beintnewrace.h"
#include "ui/uiengine.h"
#include "ui/uiscreen.h"
#include "bx/hashname.h"
#include "be/be.h"
#include "be/beintplayer.h"

INCLUDE_ASM("fe/messagecenter", func_001E2BB8);

INCLUDE_ASM("fe/messagecenter", func_001E2C60);

INCLUDE_ASM("fe/messagecenter", func_001E2C80);

INCLUDE_ASM("fe/messagecenter", func_001E2D58);

INCLUDE_ASM("fe/messagecenter", func_001E2D98);

INCLUDE_ASM("fe/messagecenter", func_001E2DC0);

INCLUDE_ASM("fe/messagecenter", func_001E2E80);

INCLUDE_ASM("fe/messagecenter", func_001E2EA0);

INCLUDE_ASM("fe/messagecenter", func_001E2FE0);

INCLUDE_ASM("fe/messagecenter", func_001E3100);

INCLUDE_ASM("fe/messagecenter", func_001E31B8);

INCLUDE_ASM("fe/messagecenter", func_001E3268);

INCLUDE_ASM("fe/messagecenter", func_001E32C8);

INCLUDE_ASM("fe/messagecenter", func_001E3388);

INCLUDE_ASM("fe/messagecenter", func_001E33E8);

INCLUDE_ASM("fe/messagecenter", func_001E3408__Fv);
#ifdef SKIP_ASM
int func_001E3408()
{
    tUnknownMessageList* list = func_001E39F8();
    int unread = 0;
    for (int i = 0; i < list->Count; i++) {
        if (!(list->ReadFlags & (1 << i))) {
            unread++;
        }
    }
    return unread;
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E3460);

INCLUDE_ASM("fe/messagecenter", func_001E34D8);

INCLUDE_ASM("fe/messagecenter", func_001E3510__FUiUi);
#ifdef SKIP_ASM
// The message itself isn't stored here: on the world circuit, the first rider's new-message flag is raised and the
// pending network error code is cleared.
void func_001E3510(unsigned int titleId, unsigned int msgId)
{
    if (static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGamePath() == kGAMEPATH_WORLDCIRCUIT) {
        D_004A20CC = 0;
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->func_001475C0(0, true);
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E3570);

INCLUDE_ASM("fe/messagecenter", func_001E35F0);

INCLUDE_ASM("fe/messagecenter", func_001E3620);

INCLUDE_ASM("fe/messagecenter", func_001E3650);

INCLUDE_ASM("fe/messagecenter", func_001E3680);

INCLUDE_ASM("fe/messagecenter", func_001E3760__Fii);

INCLUDE_ASM("fe/messagecenter", func_001E38B8__Fi);

INCLUDE_ASM("fe/messagecenter", func_001E39F8__Fv);
#ifdef SKIP_ASM
tUnknownMessageList* func_001E39F8()
{
    return static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->func_00147908(0);
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E3A30__Fi);
#ifdef SKIP_ASM
bool func_001E3A30(int flag)
{
    return static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->func_00147980(0, flag) != 0;
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E3A78__Fib);
#ifdef SKIP_ASM
void func_001E3A78(int flag, bool value)
{
    static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer))->func_00147A30(0, flag, value);
}
#endif

INCLUDE_ASM("fe/messagecenter", func_001E3AC8);

INCLUDE_ASM("fe/messagecenter", func_001E3C00);

INCLUDE_ASM("fe/messagecenter", onCreateScreen__22cOVState_MESSAGECENTER);

INCLUDE_ASM("fe/messagecenter", onDestroyScreen__22cOVState_MESSAGECENTER);

INCLUDE_ASM("fe/messagecenter", onWidgetCreate__22cOVState_MESSAGECENTERP8cUIThing);

INCLUDE_ASM("fe/messagecenter", onGainFocus__22cOVState_MESSAGECENTERP8cUIState);

INCLUDE_ASM("fe/messagecenter", onWidgetEvent__22cOVState_MESSAGECENTERP8cUIThingUi);

INCLUDE_ASM("fe/messagecenter", func_001E4458);

INCLUDE_ASM("fe/messagecenter", onWidgetMenu__22cOVState_MESSAGECENTERP7cUIMenuUiUi);

INCLUDE_ASM("fe/messagecenter", onPopupEvent__22cOVState_MESSAGECENTERP8cUIStateUi);

INCLUDE_ASM("fe/messagecenter", func_001E4658);

INCLUDE_ASM("fe/messagecenter", func_001E4758);

INCLUDE_ASM("fe/messagecenter", func_001E4840);

INCLUDE_ASM("fe/messagecenter", func_001E4878);

INCLUDE_ASM("fe/messagecenter", func_001E48B0);

INCLUDE_ASM("fe/messagecenter", func_001E4B80);

INCLUDE_ASM("fe/messagecenter", func_001E4C78);

INCLUDE_ASM("fe/messagecenter", func_001E4F70);

INCLUDE_ASM("fe/messagecenter", func_001E50C8);

INCLUDE_ASM("fe/messagecenter", func_001E5148);

INCLUDE_ASM("fe/messagecenter", func_001E51D0);

INCLUDE_ASM("fe/messagecenter", onCreateScreen__18cOVState_ViewPopup);
#ifdef SKIP_ASM
void cOVState_ViewPopup::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("113ViewMessage"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
}
#endif

INCLUDE_ASM("fe/messagecenter", onUpdate__18cOVState_ViewPopup);
#ifdef SKIP_ASM
void cOVState_ViewPopup::onUpdate()
{
    cUIState::onUpdate();
}
#endif

INCLUDE_ASM("fe/messagecenter", onGainTransition__18cOVState_ViewPopupb);

INCLUDE_ASM("fe/messagecenter", onWidgetCreate__18cOVState_ViewPopupP8cUIThing);

INCLUDE_ASM("fe/messagecenter", func_001E5428);

INCLUDE_ASM("fe/messagecenter", func_001E55D0);

INCLUDE_ASM("fe/messagecenter", func_001E5638);

INCLUDE_ASM("fe/messagecenter", func_001E5780);

INCLUDE_ASM("fe/messagecenter", onWidgetEvent__18cOVState_ViewPopupP8cUIThingUi);

INCLUDE_ASM("fe/messagecenter", func_001E58E0);

INCLUDE_ASM("fe/messagecenter", onWidgetMenu__18cOVState_ViewPopupP7cUIMenuUiUi);

INCLUDE_ASM("fe/messagecenter", func_001E5AA0);
