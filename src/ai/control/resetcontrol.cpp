#include "common.h"
#include "replay/frameptr.h"
#include "ai/control/resetcontrol.h"
#include "ai/rideranim.h"
#include "animation/animsequencer.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "visualfx/transitions.h"
#include "ai/ridermetrix.h"
#include "be/be.h"
#include "be/beintnewrace.h"
#include "path/basepath.h"
#include "path/pathsys.h"
#include "eamath.h"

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
#ifdef SKIP_ASM
// Runs the fade: halfway through, the rider is put back on the reset path; at the end it rides on.
void cResetControl::update(const tResetCmd& cmd)
{
    float lastPercent = FadePercent;
    FadePercent = rateslide(lastPercent, 1.0f, TimeWarp * (1.5f * (1.0f / 60.0f)));
    if (lastPercent <= 0.5f && FadePercent > 0.5f) {
        switchToResetPath();
        const t4Vector& heading = AIPath->getPathHeading(Unknown4C4);
        float speed = 200.0f;
        if (cBE::getBE()->getInterface(kInt_Newrace) && cBENewRaceInterface::newRace.cGameEvent == 2) {
            speed = 1000.0f;
        }
        putAt(PathPos, heading, speed, static_cast<tAIAnimID>(0x11F)); // no PSP name for the anim
        cleanupAfterPutAt(true);
        if (IsAutoReset) {
            flagEventBoostPowerUp(RiderMetrix->evReset(false), 1);
        } else {
            flagEventBoostPowerUp(RiderMetrix->evReset(true), 1);
        }
    }
    if (FadePercent == 1.0f) {
        if (shouldTransition()) {
            SSXApp->getGame()->getTransitionMan(ViewIndex)->EndTransition();
        }
        RiderMetrix->evTakeoff(false, false);
        RiderAnim->getCurrentAnimSequence(static_cast<tAIAnimSequencerID>(2))->setTimeScale(1.0f);
        setControlState(static_cast<eControlState>(4));
        setMotionState(static_cast<eMotionState>(1));
    }
}
#endif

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

INCLUDE_ASM("ai/control/resetcontrol", writeToReplayFrame__13cResetControlP15cReplayFramePtr);
#ifdef SKIP_ASM
void cResetControl::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(static_cast<cResetControlState*>(this)), sizeof(cResetControlState));
}
#endif

INCLUDE_ASM("ai/control/resetcontrol", readFromReplayFrame__13cResetControlP15cReplayFramePtr);
#ifdef SKIP_ASM
void cResetControl::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cResetControlState*>(this)), sizeof(cResetControlState));
}
#endif
