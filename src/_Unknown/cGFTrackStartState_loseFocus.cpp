#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/gamemodeman.h"
#include "main/ssxapp.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "camera/camera.h"
#include "replay/replay.h"
#include "world/worldcache.h"
#include "wscript/wscriptman.h"

INCLUDE_ASM("_Unknown/cGFTrackStartState_loseFocus", loseFocus__18cGFTrackStartState);
#ifdef SKIP_ASM
// The game (a small-data pointer; see docs/unnamed_symbols.md).
extern cGame* D_004A2C68;

void cGFTrackStartState::loseFocus()
{
    cWScriptMan::TheWScriptMan->purgeMissions();
    cWScriptMan::TheWScriptMan->setupMissions();
    cBENewRaceInterface* race = static_cast<cBENewRaceInterface*>(cBE::getBE()->getInterface(kInt_Newrace));
    D_004A2C68->getReplay()->reset();
    D_004A2C68->getReplay()->startRace();
    mPlayFirstTimeBCVideo = false;
    if (race->getGamePath() == 0) {
        cBENewPlayerInterface* player =
            static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
        player->setFirstTimeOnTrack(false, 0, race->getLocation()->locationID);
    }
    if (race->getGameMode() == 5 || race->getGameMode() == 6) {
        SSXApp->getGameManager()->riderCheckpointHit(0, 0);
    }
    // With one view, the stream focus that view's camera doesn't use is turned off.
    cGame* game = SSXApp->getGame();
    cGameViewMan* viewMan = game->getViewMan();
    if (viewMan->getNumView() == 1) {
        cCamera* camera = viewMan->getView(0);
        game->getWorld()->enableStreamFocus(static_cast<eStreamFocusID>(static_cast<int>(camera->StreamFocusID == 0)), false);
    }
}
#endif
