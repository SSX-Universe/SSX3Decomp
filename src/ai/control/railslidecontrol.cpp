#include "common.h"
#include "replay/frameptr.h"
#include "ai/control/railslidecontrol.h"
#include "animation/animsequencer.h"
#include "ai/riderhandler.h"
#include "ai/rideranim.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("ai/control/railslidecontrol", gainFocus__17cRailslideControl13eControlState);
#ifdef SKIP_ASM
void cRailslideControl::gainFocus(eControlState prev)
{
    RSpinAngle = 0.0f;
    JumpHeldSec = 0.0f;
    PrevGrindHeld = -1;
    cRider* rider = this;
    rider->AnimLean.Rate = 4.0f * (1.0f / 60.0f);
    rider->AnimLean.Terminus = 0.0f;
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", update__17cRailslideControlRC13tRailslideCmd);

INCLUDE_ASM("ai/control/railslidecontrol", loseFocus__17cRailslideControl13eControlState);
#ifdef SKIP_ASM
void cRailslideControl::loseFocus(eControlState next)
{
    cRider* rider = this;
    rider->AnimRailBalance.Terminus = 0.0f;
    rider->AnimRailBalance.Rate = 4.0f * (1.0f / 60.0f);
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", chooseRailSpin__17cRailslideControlb);

INCLUDE_ASM("ai/control/railslidecontrol", checkForUberGrind__17cRailslideControli);
#ifdef SKIP_ASM
bool cRailslideControl::checkForUberGrind(int grind)
{
    if (grind != -1) {
        if (UberStateSec > 0.0f && isUberRailAllowed()) {
            RiderHandler->setCurrentGrind(grind);
            setControlState(CS_UberGrind);
            return true;
        }
        if (grind != PrevGrindHeld) {
            cAudioInterface::bxAudio()->UberRailDeny(this);
        }
    }
    PrevGrindHeld = grind;
    return false;
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", playGainFocusAnim__17cRailslideControlb);
#ifdef SKIP_ASM
void cRailslideControl::playGainFocusAnim(bool isFirst)
{
    if (RailslideMode == kRSM_BS) {
        if (isFirst) {
            RiderAnim->play((tAIAnimID)0x45, false, -1.0f);
        } else {
            RiderAnim->play((tAIAnimID)0x14, false, -1.0f);
        }
    } else if (RailslideMode == kRSM_FS) {
        if (isFirst) {
            RiderAnim->play((tAIAnimID)0x46, false, -1.0f);
        } else {
            RiderAnim->play((tAIAnimID)0x13, false, -1.0f);
        }
    } else {
        if (isFirst) {
            RiderAnim->play((tAIAnimID)0x44, false, -1.0f);
        } else {
            RiderAnim->play((tAIAnimID)0x12, false, -1.0f);
        }
    }
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", checkAirMotion__17cRailslideControlRC13tRailslideCmd);
#ifdef SKIP_ASM
bool cRailslideControl::checkAirMotion(const tRailslideCmd& cmd)
{
    if (getMotionState() == MS_Air) {
        if (RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_RailSpin &&
            !RiderAnim->getCurrentAnimSequence(kSEQR_Body)->isEventSet(0)) {
            return false;
        }
        undoRailslideModeOrientation();
        if (cmd.getRailSpin() != 0.0f) {
            setControlState(CS_Spin);
        } else {
            setControlState(CS_NaturalAir);
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", writeToReplayFrame__17cRailslideControlP15cReplayFramePtr);
#ifdef SKIP_ASM
void cRailslideControl::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(static_cast<cRailslideControlState*>(this)), sizeof(cRailslideControlState));
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", readFromReplayFrame__17cRailslideControlP15cReplayFramePtr);
#ifdef SKIP_ASM
void cRailslideControl::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cRailslideControlState*>(this)), sizeof(cRailslideControlState));
}
#endif
