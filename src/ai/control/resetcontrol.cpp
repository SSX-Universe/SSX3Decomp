#include "common.h"
#include "ai/control/resetcontrol.h"
#include "ai/rideranim.h"
#include "animation/animsequencer.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "visualfx/transitions.h"

INCLUDE_ASM("ai/control/resetcontrol", gainFocus__13cResetControl13eControlState);
#ifdef SKIP_ASM
// Fades the rider's view to white and back around the reset.
void cResetControl::gainFocus(eControlState prev)
{
    float* fadePercent = &FadePercent;
    *fadePercent = 0.0f;
    RiderAnim->getCurrentAnimSequence(static_cast<tAIAnimSequencerID>(2))->setTimeScale(0.0f);
    if (shouldTransition()) {
        int viewIndex = ViewIndex;
        cTransitionMan* transitions = SSXApp->getGame()->getTransitionMan(viewIndex);
        if (transitions->IsTransitionActive()) {
            transitions->EndTransition();
        }
        transitions->StartTransition(eTransitionInitiator_Rider, new cFade_TObj(tARGB(1.0f, 1.0f, 1.0f, 1.0f)),
            new cFade_TObj(tARGB(1.0f, 1.0f, 1.0f, 1.0f)), 0.5f, 0.0f, 0.5f, false, fadePercent);
    }
}
#endif

INCLUDE_ASM("ai/control/resetcontrol", update__13cResetControlRC9tResetCmd);

INCLUDE_ASM("ai/control/resetcontrol", shouldTransition__13cResetControl);
#ifdef SKIP_ASM
bool cResetControl::shouldTransition()
{
    bool transition = false;
    if (isLocal() && ViewIndex >= 0) {
        transition = true;
    }
    return transition;
}
#endif

