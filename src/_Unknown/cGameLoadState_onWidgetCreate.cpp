#include "common.h"
#include "_Unknown/cGameLoadState.h"
#include "be/be.h"
#include "be/beintnewrace.h"

INCLUDE_ASM("_Unknown/cGameLoadState_onWidgetCreate", onWidgetCreate__14cGameLoadStateP8cUIThing);
#ifdef SKIP_ASM
// A multiplayer match fills the 102MPMatch screen, the others 99QPEvent.
void cGameLoadState::onWidgetCreate(cUIThing* widget)
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    bool multiplayer = race->getGamePath() == kGAMEPATH_MULTIPLAYER;

    if (!multiplayer) {
        func_002464E8(widget);
    } else {
        widgetCreateQP(widget);
    }
}
#endif
