#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "main/sectionman.h"
#include "scripter/ssxscriptengine.h"
#include "visualfx/transitionman.h"
#include "camera/camera.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "ai/ai.h"
#include "ai/player.h"

INCLUDE_ASM("_Unknown/func_00236960", update__19cGFSectionLoadState);
#ifdef SKIP_ASM
// After a transport: once the new location is loaded, streams around where the rider ends up (on the view's
// other stream focus); once that area is streamed in and no transition or transition NIS is running, ends the
// transport sequence and activates the location.
void cGFSectionLoadState::update()
{
    cSectionMan* sections = SSXApp->getGame()->getSectionMan();
    if (!sections->mWaitTransport) {
        return;
    }
    cGame* game = SSXApp->getGame();
    cWorld* world = game->getWorld();
    eStreamFocusID focus =
        static_cast<eStreamFocusID>(static_cast<int>(game->getViewMan()->getView(0)->StreamFocusID == 0));
    switch (mSubState) {
    case 0:
        if (sections->isLoaded(sections->mBELocationID)) {
            t4Vector pos = SSXApp->getGame()->getAI()->getPlayer(0)->GetNISEndPosition();
            world->enableStreamFocus(focus, true);
            world->setStreamFocus(focus, pos, 45000.0f);
            mSubState = 1;
        }
        break;
    case 1: {
        t4Vector pos;
        float radius;
        world->m_pWorldCache->m_WorldView.getTestFocus(focus, pos, radius);
        if (radius < 20000.0f) {
            break;
        }
        cTransitionMan* transitions = SSXApp->getGame()->getTransitionMan(0);
        if (transitions->unknownSlot8() || transitions->IsTransitionActive()) {
            break;
        }
        if (ScriptEngine->IsActiveNISInTransition()) {
            break;
        }
        ScriptEngine->EndTransportSequence();
        sections->mWaitTransport = false;
        sections->activate(sections->mBELocationID, kSMMode_Default);
        mSubState = 2;
        break;
    }
    case 2:
        break;
    }
}
#endif
