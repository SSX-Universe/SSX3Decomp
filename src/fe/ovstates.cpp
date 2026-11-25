#include "common.h"
#include "fe/ovstates.h"
#include "main/game.h"
#include "main/gamestate.h"
#include "main/ssxapp.h"

INCLUDE_ASM("fe/ovstates", func_0020A1A8);

INCLUDE_ASM("fe/ovstates", onCreateScreen__8cOVState);

INCLUDE_ASM("fe/ovstates", onDestroyScreen__8cOVState);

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

