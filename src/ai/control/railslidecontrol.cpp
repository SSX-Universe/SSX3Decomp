#include "common.h"
#include "replay/frameptr.h"
#include "ai/control/railslidecontrol.h"
#include "animation/animsequencer.h"
#include "ai/riderhandler.h"
#include "ai/rideranim.h"
#include "ai/ridermetrix.h"
#include "eamath.h"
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
#ifdef SKIP_ASM
void cRailslideControl::update(const tRailslideCmd& cmd)
{
    if (checkForReset(cmd.Reset, eAR_None)) {
        return;
    }
    if (checkAirMotion(cmd)) {
        return;
    }
    if (checkForPrewind(cmd.JumpHeld, cmd.JumpPressed)) {
        return;
    }
    if (checkForUberGrind(cmd.UberGrindID)) {
        return;
    }
    setupBoostWarp(cmd.BoostHeld, cmd.BoostPressed);
    setupRailBalance(cmd.getRailBalance());
    setupCrouchBrake(0.0f, 0.0f);
    checkForReaction();
    checkForProximityAction();

    if (RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_RailSpin) {
        // Mid spin: only a finished spin can be followed by another.
        if (!RiderAnim->getCurrentAnimSequence(kSEQR_Body)->isEventSet(0)) {
            return;
        }
        if (checkForBoardPress(cmd.getBoardPress())) {
            return;
        }
        float spin = cmd.getRailSpin();
        if (spin != 0.0f) {
            chooseRailSpin(spin < 0.0f);
        }
        return;
    }

    if (checkForBoardPress(cmd.getBoardPress())) {
        return;
    }
    float spin = cmd.getRailSpin();
    if (cmd.getBoardPress() != 0.0f && spin == 0.0f) {
        spin = cmd.getBoardPress();
    }
    if (spin != 0.0f) {
        AnimRailBalance.RateSlide(0.0f, 4.0f * (1.0f / 60.0f));
        chooseRailSpin(spin < 0.0f);
        return;
    }
    if (RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_Land) {
        AnimRailBalance.RateSlide(0.0f, 4.0f * (1.0f / 60.0f));
        return;
    }
    AnimRailBalance.RateSlide(bracket(-1.0f, RiderHandler->RailOffCenter * 1.2f, 1.0f), 4.0f * (1.0f / 60.0f));
    tAIAnimID current = RiderAnim->getCurrentAnimID(kSEQR_Body);
    tAIAnimID anim;
    if (RailslideMode == kRSM_BS) {
        anim = kAID_RSBSBalance;
    } else if (RailslideMode == kRSM_FS) {
        anim = kAID_RSFSBalance;
    } else {
        anim = kAID_RSBalance;
    }
    if (current != anim) {
        RiderAnim->play(anim, false, -1.0f);
    }
}
#endif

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
#ifdef SKIP_ASM
// A quarter turn on the rail: each stance moves to the next one around (riding, front side, fakie, back side),
// facing the board's new heading. Turning into or out of fakie flips the animation and the balance.
void cRailslideControl::chooseRailSpin(bool isCCW)
{
    if (isCCW) {
        RSpinAngle -= deg2rad(90.0f);
        switch (RailslideMode) {
        case kRSM_Riding:
            RiderAnim->setHeadingOffset(-EA::Math::kPi / 2.0f);
            RiderAnim->play(kAID_RSReg2FS, false, -1.0f);
            RailslideMode = kRSM_FS;
            break;
        case kRSM_Fakie:
            IsRidingFakie = false;
            RiderAnim->setIsFlipped(false);
            AnimRailBalance.Value = -AnimRailBalance.Value;
            AnimRailBalance.Terminus = -AnimRailBalance.Terminus;
            RiderAnim->setHeadingOffset(EA::Math::kPi / 2.0f);
            RiderAnim->play(kAID_RSFakie2BS, false, -1.0f);
            RailslideMode = kRSM_BS;
            break;
        case kRSM_FS:
            IsRidingFakie = true;
            RiderAnim->setIsFlipped(true);
            AnimRailBalance.Value = -AnimRailBalance.Value;
            AnimRailBalance.Terminus = -AnimRailBalance.Terminus;
            RiderAnim->setHeadingOffset(EA::Math::kPi);
            RiderAnim->play(kAID_RSFS2Reg, false, -1.0f);
            RailslideMode = kRSM_Fakie;
            break;
        case kRSM_BS:
            RiderAnim->setHeadingOffset(0.0f);
            RiderAnim->play(kAID_RSBS2Reg, false, -1.0f);
            RailslideMode = kRSM_Riding;
            break;
        }
    } else {
        RSpinAngle += deg2rad(90.0f);
        switch (RailslideMode) {
        case kRSM_Riding:
            RiderAnim->setHeadingOffset(EA::Math::kPi / 2.0f);
            RiderAnim->play(kAID_RSReg2BS, false, -1.0f);
            RailslideMode = kRSM_BS;
            break;
        case kRSM_Fakie:
            IsRidingFakie = false;
            RiderAnim->setIsFlipped(false);
            AnimRailBalance.Value = -AnimRailBalance.Value;
            AnimRailBalance.Terminus = -AnimRailBalance.Terminus;
            RiderAnim->setHeadingOffset(-EA::Math::kPi / 2.0f);
            RiderAnim->play(kAID_RSFakie2FS, false, -1.0f);
            RailslideMode = kRSM_FS;
            break;
        case kRSM_FS:
            RiderAnim->setHeadingOffset(0.0f);
            RiderAnim->play(kAID_RSFS2Reg, false, -1.0f);
            RailslideMode = kRSM_Riding;
            break;
        case kRSM_BS:
            IsRidingFakie = true;
            RiderAnim->setIsFlipped(true);
            AnimRailBalance.Value = -AnimRailBalance.Value;
            AnimRailBalance.Terminus = -AnimRailBalance.Terminus;
            RiderAnim->setHeadingOffset(EA::Math::kPi);
            RiderAnim->play(kAID_RSBS2Reg, false, -1.0f);
            RailslideMode = kRSM_Fakie;
            break;
        }
    }
    flagEventBoostPowerUp(RiderMetrix->evRailSpin(RSpinAngle, RailslideMode), 1);
    verifyRailslideModeDEBUG();
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", checkForUberGrind__17cRailslideControli);
#ifdef SKIP_ASM
bool cRailslideControl::checkForUberGrind(int grindHeld)
{
    if (grindHeld != -1) {
        if (UberStateSec > 0.0f && isUberRailAllowed()) {
            RiderHandler->setCurrentGrind(grindHeld);
            setControlState(CS_UberGrind);
            return true;
        }
        if (grindHeld != PrevGrindHeld) {
            cAudioInterface::bxAudio()->UberRailDeny(this);
        }
    }
    PrevGrindHeld = grindHeld;
    return false;
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", playGainFocusAnim__17cRailslideControlb);
#ifdef SKIP_ASM
void cRailslideControl::playGainFocusAnim(bool isLanding)
{
    if (RailslideMode == kRSM_BS) {
        if (isLanding) {
            RiderAnim->play(kAID_RSBSLandNormal, false, -1.0f);
        } else {
            RiderAnim->play(kAID_RSBSBalance, false, -1.0f);
        }
    } else if (RailslideMode == kRSM_FS) {
        if (isLanding) {
            RiderAnim->play(kAID_RSFSLandNormal, false, -1.0f);
        } else {
            RiderAnim->play(kAID_RSFSBalance, false, -1.0f);
        }
    } else {
        if (isLanding) {
            RiderAnim->play(kAID_RSLandNormal, false, -1.0f);
        } else {
            RiderAnim->play(kAID_RSBalance, false, -1.0f);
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
void cRailslideControl::writeToReplayFrame(cReplayFramePtr* data)
{
    data->write(reinterpret_cast<const char*>(static_cast<cRailslideControlState*>(this)), sizeof(cRailslideControlState));
}
#endif

INCLUDE_ASM("ai/control/railslidecontrol", readFromReplayFrame__17cRailslideControlP15cReplayFramePtr);
#ifdef SKIP_ASM
void cRailslideControl::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(static_cast<cRailslideControlState*>(this)), sizeof(cRailslideControlState));
}
#endif
