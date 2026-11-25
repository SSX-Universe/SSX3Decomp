#include "common.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "visualfx/cutscenetransitionman.h"
#include "fe/ovstates.h"
#include "main/game.h"
#include "main/gamestate.h"
#include "main/ssxapp.h"

INCLUDE_ASM("fe/ovstates", func_0020A1A8);

INCLUDE_ASM("fe/ovstates", onCreateScreen__8cOVState);
#ifdef SKIP_ASM
// Overlays show in regular mode: a cut scene is cut short and put back when the overlay closes. The HUD is
// told an overlay opened (event 3).
void cOVState::onCreateScreen()
{
    mRestoreCutSceneMode = false;
    if (SSXApp->Game != 0) {
        cCutSceneTransitionMan* cutScene = SSXApp->Game->CutSceneTransitionMan;
        cCutSceneTransitionMan::eCurrentState state = cutScene->mCurrentState;
        if (state != cCutSceneTransitionMan::kRegularMode) {
            cutScene->ForceToRegularMode();
            if (state == cCutSceneTransitionMan::kCutSceneMode || state == cCutSceneTransitionMan::kTransitionToCutSceneMode) {
                mRestoreCutSceneMode = true;
            }
        }
    }
    cUIState* hud = getEngine()->mStateStack.findState(GetHashValue32("hud"));
    if (hud != 0) {
        hud->handleEvent(3, 0);
    }
}
#endif

INCLUDE_ASM("fe/ovstates", onDestroyScreen__8cOVState);
#ifdef SKIP_ASM
void cOVState::onDestroyScreen()
{
    if (mRestoreCutSceneMode && SSXApp->Game != 0) {
        SSXApp->Game->CutSceneTransitionMan->ForceToCutSceneMode();
        mRestoreCutSceneMode = false;
    }
    cUIState* hud = getEngine()->mStateStack.findState(GetHashValue32("hud"));
    if (hud != 0) {
        hud->handleEvent(4, 0);
    }
    if (mRemovePDA) {
        cOVStateManager::removePDATemplate();
    }
    cUIState::onDestroyScreen();
}
#endif

INCLUDE_ASM("fe/ovstates", func_0020A4E0);

INCLUDE_ASM("fe/ovstates", onWidgetEvent__8cOVStateP8cUIThingUi);
#ifdef SKIP_ASM
// Passes the widget event on to the game's current state.
void cOVState::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    cGame* game = SSXApp->getGame();
    if (game) {
        cGameState* state = game->getCurrentStateInstance();
        if (state) {
            state->onWidgetEvent(widget, event);
        }
    }
}
#endif

INCLUDE_ASM("fe/ovstates", triggerTextFade__8cOVStatePcT1);

