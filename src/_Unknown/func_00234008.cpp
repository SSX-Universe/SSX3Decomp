#include "common.h"
#include "main/gamestate.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "scripter/ssxscriptengine.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "camera/camera.h"
#include "camera/cameracontroller.h"

INCLUDE_ASM("_Unknown/func_00234008", loseFocus__18cGFFinishlineState);
#ifdef SKIP_ASM
// Switches every view's chase camera to its post-race mode and starts the main NIS list.
void cGFFinishlineState::loseFocus()
{
    int numViews = SSXApp->getGame()->getViewMan()->getNumView();
    for (int i = 0; i < numViews; i++) {
        SSXApp->getGame()->getViewMan()->getView(i)->ChaseController->switchCamera_EndPostRace();
    }
    mSubState = 2;
    ScriptEngine->PlayNISList(keNISList_Main, true, false);
    ScriptEngine->DisallowNISListSkip(1);
    mNextState = 7;
}
#endif
