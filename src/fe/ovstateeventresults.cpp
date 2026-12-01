#include "common.h"
#include "fe/ovstateeventresults.h"
#include "be/beintnewrace.h"
#include "be/be.h"
#include "bx/hashname.h"
#include "ui/uiscreen.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "ui/uithing.h"
#include "ui/uimenu.h"
#include "ui/uiinput.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "replay/replay.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("fe/ovstateeventresults", onCreateScreen__23cOVState_HEAT_STANDINGS);

INCLUDE_ASM("fe/ovstateeventresults", onUpdate__23cOVState_HEAT_STANDINGS);
#ifdef SKIP_ASM
void cOVState_HEAT_STANDINGS::onUpdate()
{
    cOVState::onUpdate();
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onGainFocus__23cOVState_HEAT_STANDINGSP8cUIState);

INCLUDE_ASM("fe/ovstateeventresults", onInputBegin__23cOVState_HEAT_STANDINGSP8cUIInput);
#ifdef SKIP_ASM
// With the overlay menu on its third item, the pad that pressed becomes the replay's pad.
bool cOVState_HEAT_STANDINGS::onInputBegin(cUIInput* input)
{
    cUIMenu* menu = static_cast<cUIMenu*>(mpScreen->getObjectByHashName(GetHashValue32("overlayMenu")));
    if (menu && menu->mScrollItemCurrent == 2) {
        SSXApp->getGame()->getReplay()->setReplayPadNum(input->mPadNum);
    }
    return false;
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetMenu__23cOVState_HEAT_STANDINGSP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_HEAT_STANDINGS::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index)
{
    if (event == 6) {
        return 0x101;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetEvent__23cOVState_HEAT_STANDINGSP8cUIThingUi);
#ifdef SKIP_ASM
// Choosing an item hands its misc data to the overlay manager and moves on.
void cOVState_HEAT_STANDINGS::onWidgetEvent(cUIThing* thing, unsigned int event)
{
    if (thing && event == 5) {
        cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
        cOVStateManager::mMiscData = thing->getMiscData();
    }
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onCreateScreen__24cOVState_FINAL_STANDINGS);

INCLUDE_ASM("fe/ovstateeventresults", onGainTransition__24cOVState_FINAL_STANDINGSb);

INCLUDE_ASM("fe/ovstateeventresults", onWidgetCreate__24cOVState_FINAL_STANDINGSP8cUIThing);
#ifdef SKIP_ASM
// In a single event, the overlay menu starts on its second item.
void cOVState_FINAL_STANDINGS::onWidgetCreate(cUIThing* thing)
{
    if (thing->getHashName() == GetHashValue32("overlayMenu")) {
        if (static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace))->getGamePath() == kGAMEPATH_SINGLEEVENT) {
            static_cast<cUIMenu*>(thing)->setSelectedByIndex(1);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onGainFocus__24cOVState_FINAL_STANDINGSP8cUIState);

INCLUDE_ASM("fe/ovstateeventresults", func_001E7920__Fv);
#ifdef SKIP_ASM
void func_001E7920() {}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onUpdate__24cOVState_FINAL_STANDINGS);

INCLUDE_ASM("fe/ovstateeventresults", onInputBegin__24cOVState_FINAL_STANDINGSP8cUIInput);

INCLUDE_ASM("fe/ovstateeventresults", onWidgetMenu__24cOVState_FINAL_STANDINGSP7cUIMenuUiUi);
#ifdef SKIP_ASM
int cOVState_FINAL_STANDINGS::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index)
{
    if (event == 6) {
        return 0x101;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetEvent__24cOVState_FINAL_STANDINGSP8cUIThingUi);
#ifdef SKIP_ASM
// Choosing an item hands its misc data to the overlay manager and moves on.
void cOVState_FINAL_STANDINGS::onWidgetEvent(cUIThing* thing, unsigned int event)
{
    if (thing && event == 5) {
        cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
        cOVStateManager::mMiscData = thing->getMiscData();
    }
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onCreateScreen__21cUnknownOVState473E00);

INCLUDE_ASM("fe/ovstateeventresults", onUpdate__21cUnknownOVState473E00);

INCLUDE_ASM("fe/ovstateeventresults", onWidgetEvent__21cUnknownOVState473E00P8cUIThingUi);
#ifdef SKIP_ASM
void cUnknownOVState473E00::onWidgetEvent(cUIThing* thing, unsigned int event)
{
    if (thing && event == 5 && Unknown0A0) {
        cGame* game = SSXApp->getGame();
        game->UI->getStateStack()->purgeNormalStates();
        game->doNextState();
    }
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetMenu__21cUnknownOVState473E00P7cUIMenuUiUi);
#ifdef SKIP_ASM
// 88.12%: v0/v1 swapped (see docs/problematic_functions.md).
int cUnknownOVState473E00::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index)
{
    int result = 0;
    if (event == 6) {
        result = Unknown0A0 ? 0x101 : 0;
    }
    return result;
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", handleEvent__21cUnknownOVState473E00iPv);
#ifdef SKIP_ASM
// 91.67%: retail returns 0 from a shared delay slot; ours is one instruction longer.
int cUnknownOVState473E00::handleEvent(int event, void* data)
{
    switch (event) {
    case 0:
        Unknown0A0 = 0;
        break;
    case 1:
        Unknown0A0 = event;
        break;
    default:
        return 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onCreateScreen__21cUnknownOVState473D28);

INCLUDE_ASM("fe/ovstateeventresults", onUpdate__21cUnknownOVState473D28);

INCLUDE_ASM("fe/ovstateeventresults", onWidgetEvent__21cUnknownOVState473D28P8cUIThingUi);
#ifdef SKIP_ASM
void cUnknownOVState473D28::onWidgetEvent(cUIThing* thing, unsigned int event)
{
    if (thing && event == 5 && Unknown0A0) {
        cGame* game = SSXApp->getGame();
        game->UI->getStateStack()->purgeNormalStates();
        game->doNextState();
    }
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetMenu__21cUnknownOVState473D28P7cUIMenuUiUi);
#ifdef SKIP_ASM
// 88.12%: v0/v1 swapped (see docs/problematic_functions.md).
int cUnknownOVState473D28::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index)
{
    int result = 0;
    if (event == 6) {
        result = Unknown0A0 ? 0x101 : 0;
    }
    return result;
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", handleEvent__21cUnknownOVState473D28iPv);
#ifdef SKIP_ASM
// 91.67%: retail returns 0 from a shared delay slot; ours is one instruction longer.
int cUnknownOVState473D28::handleEvent(int event, void* data)
{
    switch (event) {
    case 0:
        Unknown0A0 = 0;
        break;
    case 1:
        Unknown0A0 = event;
        break;
    default:
        return 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onCreateScreen__21cUnknownOVState473ED8);

INCLUDE_ASM("fe/ovstateeventresults", onUpdate__21cUnknownOVState473ED8);
#ifdef SKIP_ASM
void cUnknownOVState473ED8::onUpdate()
{
    cOVState::onUpdate();
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onInputBegin__21cUnknownOVState473ED8P8cUIInput);
#ifdef SKIP_ASM
bool cUnknownOVState473ED8::onInputBegin(cUIInput* input)
{
    return false;
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetMenu__21cUnknownOVState473ED8P7cUIMenuUiUi);
#ifdef SKIP_ASM
int cUnknownOVState473ED8::onWidgetMenu(cUIMenu* menu, unsigned int event, unsigned int index)
{
    if (event == 6) {
        return 0x101;
    }
    return 0;
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetEvent__21cUnknownOVState473ED8P8cUIThingUi);
#ifdef SKIP_ASM
// Choosing an item hands its misc data to the overlay manager and moves on.
void cUnknownOVState473ED8::onWidgetEvent(cUIThing* thing, unsigned int event)
{
    if (thing && event == 5) {
        cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
        cOVStateManager::mMiscData = thing->getMiscData();
    }
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onGainFocus__21cUnknownOVState473ED8P8cUIState);
#ifdef SKIP_ASM
void cUnknownOVState473ED8::onGainFocus(cUIState* previous)
{
    cUIState::onGainFocus(previous);
    cAudioInterface::bxAudio()->func_00294F78(0xE);
}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onCreateScreen__21cUnknownOVState473C50);

INCLUDE_ASM("fe/ovstateeventresults", func_001E8FC0__Fv);
#ifdef SKIP_ASM
void func_001E8FC0() {}
#endif

INCLUDE_ASM("fe/ovstateeventresults", onWidgetEvent__21cUnknownOVState473C50P8cUIThingUi);
#ifdef SKIP_ASM
// Choosing an item hands its misc data to the overlay manager and moves on.
void cUnknownOVState473C50::onWidgetEvent(cUIThing* thing, unsigned int event)
{
    if (thing && event == 5) {
        cOVStateManager::setStatus(kOVSTATUS_GOTONEXT);
        cOVStateManager::mMiscData = thing->getMiscData();
    }
}
#endif
