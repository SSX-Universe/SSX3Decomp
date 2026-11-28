#include "common.h"
#include "fe/festateload.h"
#include "be/be.h"
#include "be/beintnewrace.h"

INCLUDE_ASM("_Unknown/cFELoadState_onWidgetCreate", onWidgetCreate__12cFELoadStateP8cUIThing);
#ifdef SKIP_ASM
void cFELoadState::onWidgetCreate(cUIThing* thing)
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    if (race->getGamePath() != kGAMEPATH_MULTIPLAYER) {
        widgetCreateQP(thing);
    }
}
#endif
