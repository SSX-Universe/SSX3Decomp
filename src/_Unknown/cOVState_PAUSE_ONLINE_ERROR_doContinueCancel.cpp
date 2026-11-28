#include "common.h"
#include "fe/ovstatepause.h"
#include "ui/uithing.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "ai/ai.h"

INCLUDE_ASM("_Unknown/cOVState_PAUSE_ONLINE_ERROR_doContinueCancel", doContinueCancel__27cOVState_PAUSE_ONLINE_ERRORP8cUIThingUi);
#ifdef SKIP_ASM
// Closes the error popup; choice 4 finishes the remote player and carries on, otherwise the game exits.
void cOVState_PAUSE_ONLINE_ERROR::doContinueCancel(cUIThing* widget, unsigned int event)
{
    getEngine()->getStateStack()->pop(1);
    setMode(7);
    setPendingDelete(true);
    switch (widget->getMiscData()) {
    case 4:
        SSXApp->getGame()->getAI()->finishRemotePlayer();
        cPauseState::pop();
        break;
    case 0:
    default:
        SSXApp->getGame()->exit(false);
        break;
    }
}
#endif
