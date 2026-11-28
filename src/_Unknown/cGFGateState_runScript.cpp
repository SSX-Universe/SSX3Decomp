#include "common.h"
#include "main/gamestate.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "main/sectionman.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/belibrary.h"
#include "wscript/wscriptman.h"

INCLUDE_ASM("_Unknown/cGFGateState_runScript", runScript__12cGFGateStateUi);
#ifdef SKIP_ASM
void cGFGateState::runScript(unsigned int funcId)
{
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    cSectionMan* sectionMan = SSXApp->getGame()->getSectionMan();
    int section = sectionMan->getWorldSectionIDFromBELocationID(race->getLocation()->locationID);
    if (cWScriptMan::TheWScriptMan->isFunc(section, funcId)) {
        cWScriptMan::TheWScriptMan->runFunc(section, funcId);
    }
}
#endif
