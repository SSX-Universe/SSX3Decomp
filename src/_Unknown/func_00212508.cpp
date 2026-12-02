#include "common.h"
#include "fe/ovstateautosave.h"
#include "fe/festatetitle.h"
#include "fe/festatelodge.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "main/loadscreens.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "bx/memman.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"

INCLUDE_ASM("_Unknown/func_00212508", onDestroyScreen__17cOVState_AUTOSAVE);
#ifdef SKIP_ASM
// Goes where the autosave was started from: 1 leaves the game, 6 the title screen, 7 the lodge, and 0 starts
// the halfpipe event at the last hub.
void cOVState_AUTOSAVE::onDestroyScreen()
{
    cFEMemCard::onDestroyScreen();
    if (mParentScreen == 1) {
        SSXApp->getGame()->exit(false);
    } else if (mParentScreen == 6) {
        cFEStateTitle* title = new ("cFEStateTitle", 0, 0) cFEStateTitle(getEngine());
        getEngine()->getStateStack()->push(title);
    } else if (mParentScreen == 7) {
        cFEStateLodge* lodge = new ("cFEStateLodge", 0, 0) cFEStateLodge(getEngine());
        getEngine()->getStateStack()->push(lodge);
    } else if (mParentScreen == 0) {
        cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
        cBENewPlayerInterface* players =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        race->setGameMode(static_cast<eBEGameMode>(4));
        race->setGameEvent(static_cast<eBEGameEvent>(0xC));
        race->setLocationID(players->getLastHub(0));
        race->submit();
        SSXApp->setNextModule(new ("cPreGameLoadScreen", 0x100, 0) cPreGameLoadScreen);
    }
}
#endif
