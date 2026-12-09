#include "common.h"
#include "replay/frameptr.h"
#include "eamath.h"
#include "ai/control/spincontrol.h"
#include "ai/rideranim.h"
#include "animation/animmodel.h"
#include "animation/animsequencer.h"
#include "be/be.h"
#include "be/beintstat.h"
#include "be/beintbagt.h"
#include "ai/ridermetrix.h"
#include "sound/audiointerface.h"
#include "sound/ssxaudio.h"

INCLUDE_ASM("ai/control/spincontrol", gainFocus__12cSpinControl13eControlState);
#ifdef SKIP_ASM
// Takes over from the prewind: without prewind there is no spin; otherwise the wound-up inputs set the top
// speeds, the desired spin and how fast the current animation plays.
void cSpinControl::gainFocus(eControlState prev)
{
    CurrentGrab = -1;
    GrabState = 0;
    CurFlip = 0.0f;
    CurSpin = 0.0f;
    DesFlip = 0.0f;
    DesSpin = 0.0f;
    TrickSpin = 0.0f;
    TrickFlip = 0.0f;
    AirAdjSpin = 0.0f;
    AirAdjFlip = 0.0f;
    TotalSpinAng = 0.0f;
    TotalFlipAng = 0.0f;
    MaxSpinAngVel = 4.4996614f;
    MaxFlipAngVel = 4.4996614f;
    FlipAxisWeight = 0.0f;
    IsPartialLateSpin = false;
    SpinAngVel = 0.0f;
    FlipAngVel = 0.0f;
    DesSpinInputSec = 0.0f;
    FlipSpinInputAng = 1e30f; // no input
    DesFlipInputSec = 0.0f;
    NullFlipSpinInputSec = 0.0f;

    if (PrewindSpin.Value != 0.0f || PrewindFlip.Value != 0.0f) {
        SpinState = kSS_Into;
        float absSpin = EA::Math::fAbs(PrewindSpin.Value);
        float absFlip = EA::Math::fAbs(PrewindFlip.Value);
        float prewind = absFlip < absSpin ? absSpin : absFlip;
        if (PrewindSpin.Value != 0.0f) {
            SpinAngVel = MaxSpinAngVel = EA::Math::fMax(prewind * 7.0003848f, 4.4996614f);
        }
        if (PrewindFlip.Value != 0.0f) {
            FlipAngVel = MaxFlipAngVel = EA::Math::fMax(prewind * 7.0003848f, 4.4996614f) * (2.0f / 3.0f);
        }
        FlipAxisWeight = calcFlipAxisWeight();
        initDesSpin(PrewindFlip.Value, PrewindSpin.Value);
        float attrib = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat))
                           ->getSpinAttrib(AIIndex, mForcedAttribLevel);
        float speed = (attrib * 0.50025916f + 1.0f) * (FlipAngVel >? SpinAngVel) * 0.1428493f;
        RiderAnim->getCurrentAnimSequence(static_cast<tAIAnimSequencerID>(2))->setTimeScale(speed);
        AirAdjState = kAS_Spin;
    } else {
        AirAdjState = kAS_AirAdj;
        SpinState = kSS_None;
    }
}
#endif

INCLUDE_ASM("ai/control/spincontrol", update__12cSpinControlRC8tSpinCmd);

INCLUDE_ASM("ai/control/spincontrol", loseFocus__12cSpinControl13eControlState);
#ifdef SKIP_ASM
void cSpinControl::loseFocus(eControlState next)
{
    RiderAnim->blendOutAll(static_cast<tAIAnimSequencerID>(1), 0.33f);
    {
        cRider* rider = this;
        rider->PrewindSpin.Terminus = 0.0f;
        rider->PrewindSpin.Value = 0.0f;
        rider->PrewindSpin.Rate = 0.0f;
    }
    {
        cRider* rider = this;
        rider->PrewindFlip.Terminus = 0.0f;
        rider->PrewindFlip.Value = 0.0f;
        rider->PrewindFlip.Rate = 0.0f;
    }
    {
        cRider* rider = this;
        rider->AirAdjRotFB.Terminus = 0.0f;
        rider->AirAdjRotFB.Rate = 1.0f / 60.0f;
    }
    {
        cRider* rider = this;
        rider->AirAdjRotLR.Terminus = 0.0f;
        rider->AirAdjRotLR.Rate = 1.0f / 60.0f;
    }
    cRider* rider = this;
    applyFlipSpinAngle(rider->Orientation);
    updateOrientationImplicit();
    SpinAngVel *= 0.750038f;
    if (SpinAngVel > deg2rad(270.0f)) {
        SpinAngVel = deg2rad(450.0f);
    } else if (SpinAngVel > deg2rad(180.0f)) {
        SpinAngVel = deg2rad(270.0f);
    } else if (SpinAngVel > 0.0f) {
        SpinAngVel = deg2rad(90.0f);
    } else {
        SpinAngVel = 0.0f;
    }
    FlipAngVel = 0.0f;
    if (CurSpin > DesSpin) {
        SpinAngVel = -SpinAngVel;
    }
}
#endif

INCLUDE_ASM("ai/control/spincontrol", applyFlipSpinAngle__12cSpinControlR5tPose);
#ifdef SKIP_ASM
// Turns the pose about the hip bone: the spin about the z axis, then the flip about an axis blended from x and
// y, which slides towards calcFlipAxisWeight.
void cSpinControl::applyFlipSpinAngle(tPose& pose)
{
    float spin = TrickSpin + AirAdjSpin;
    float flip = TrickFlip + AirAdjFlip;
    t4Vector offset = AnimModel->getBoneOffset(HipSkelIndex) - t4Vector::Origin;
    pose.translate(offset);
    pose.rotate(t4Vector::ZAxis, -spin);
    float weight = calcFlipAxisWeight();
    FlipAxisWeight = rateslide(FlipAxisWeight, weight, EA::Math::fAbs(FlipAxisWeight - weight) * (2.0f / 60.0f));
    t4Vector axis = !(FlipAxisWeight * t4Vector::YAxis - (1.0f - FlipAxisWeight) * t4Vector::XAxis);
    pose.rotate(axis, flip);
    t4Vector back = -offset;
    pose.translate(back);
}
#endif

INCLUDE_ASM("ai/control/spincontrol", calcFlipAxisWeight__C12cSpinControl);
#ifdef SKIP_ASM
// How much the spin and flip axes are blended: none below a combined speed of 0.3, and most when the two
// speeds are equal.
float cSpinControl::calcFlipAxisWeight() const
{
    const float kStartSpeed = 0.3f;
    float speed = EA::Math::fSqrt(SpinAngVel * SpinAngVel + FlipAngVel * FlipAngVel) * 0.1428493f;
    float angle = EA::Math::fATan2(EA::Math::fAbs(FlipAngVel), EA::Math::fAbs(SpinAngVel));
    float weight = bracket(0.0f, speed - kStartSpeed, 1.0f - kStartSpeed) * (1.0f / (1.0f - kStartSpeed));
    float offDiagonal = 1.0f - EA::Math::fAbs(angle - deg2rad(45.0f)) / deg2rad(45.0f);
    return weight * offDiagonal;
}
#endif

INCLUDE_ASM("ai/control/spincontrol", isGrabPlaying__12cSpinControlib);
#ifdef SKIP_ASM
// Steps the grab, tweak and uber animations through their states for the grab the input asks for (-1 for none),
// scoring the holds and releases; true while a grab, tweak or uber animation is playing.
bool cSpinControl::isGrabPlaying(int grab, bool unknown)
{
    float speedScale = getGrabAnimSpeedScale();
    cBEBAGTInterface* bagt = static_cast<cBEBAGTInterface*>(cBE::getBE()->getInterface(kInt_BAGT));
    bool secondUber = UberState >= eUS_SuperUberCapable;

    if (GrabState == kGS_Start) {
        if (grab == -1) {
            if (CurrentGrab != grab) {
                RiderAnim->getCurrentAnimSequence(kSEQR_Body)->setTimeScale(-1.0f);
                RiderAnim->play(kAID_AirCycle, false, -1.0f);
                CurrentGrab = grab;
            }
        } else if (CurrentGrab != grab) {
            CurrentGrab = grab;
            if (RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_Grab) {
                RiderAnim->play(bagt->getGrabAnim(AIIndex, CurrentGrab), true, -1.0f);
            } else {
                RiderAnim->play(bagt->getGrabAnim(AIIndex, CurrentGrab), false, -1.0f);
            }
            RiderAnim->getCurrentAnimSequence(kSEQR_Body)->setTimeScale(speedScale);
        } else if (RiderAnim->getCurrentAnimSequence(kSEQR_Body)->isEventSet(0)) {
            GrabState = kGS_Locked;
        }
    }

    if (GrabState == kGS_Locked && RiderAnim->getCurrentAnimSequence(kSEQR_Body)->isEventSet(1)) {
        flagEventBoostPowerUp(
            RiderMetrix->evGrabHold(static_cast<eTrickNameGrab>(bagt->getGrabName(AIIndex, CurrentGrab))), 1);
        RiderAnim->getCurrentAnimSequence(kSEQR_Body)->setTimeScale(0.0f);
        if (bagt->getGrabCycleAnim(AIIndex, CurrentGrab) != kAID_Invalid) {
            RiderAnim->play(static_cast<tAIAnimID>(bagt->getGrabCycleAnim(AIIndex, CurrentGrab)), false, -1.0f);
            RiderAnim->getCurrentAnimSequence(kSEQR_Graft)->setTimeScale(speedScale);
        }
        GrabState = kGS_Hold;
    }

    if (GrabState == kGS_Hold) {
        if (grab != CurrentGrab) {
            flagEventBoostPowerUp(
                RiderMetrix->evReleaseGrab(static_cast<eTrickNameGrab>(bagt->getGrabName(AIIndex, CurrentGrab))), 1);
            RiderAnim->blendOutAll(kSEQR_Graft, 0.33f);
            RiderAnim->getCurrentAnimSequence(kSEQR_Body)->setTimeScale(speedScale);
            GrabState = kGS_Over;
        } else if (unknown) {
            RiderAnim->blendOutAll(kSEQR_Graft, 0.1f);
            RiderAnim->blendOutAll(kSEQR_Body, 0.1f);
            if (UberStateSec == 0.0f || (UbersAllowed & 1) == 0 ||
                bagt->getUberAnim(AIIndex, CurrentGrab, secondUber) == kAID_Invalid) {
                RiderAnim->play(bagt->getTweakAnim(AIIndex, CurrentGrab), false, -1.0f);
            } else {
                RiderAnim->play(bagt->getUberAnim(AIIndex, CurrentGrab, secondUber), false, -1.0f);
            }
            cAudioInterface::bxAudio()->Tweak(this);
            RiderAnim->getCurrentAnimSequence(kSEQR_Body)->setTimeScale(speedScale);
            GrabState = kGS_TweakLocked;
        }
    }

    if (GrabState == kGS_TweakLocked) {
        if (grab == CurrentGrab && unknown && RiderAnim->getCurrentAnimSequence(kSEQR_Body)->isEventSet(1)) {
            RiderAnim->getCurrentAnimSequence(kSEQR_Body)->setTimeScale(0.0f);
            if (RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_Tweak) {
                flagEventBoostPowerUp(
                    RiderMetrix->evGrabHold(static_cast<eTrickNameGrab>(bagt->getTweakName(AIIndex, CurrentGrab))), 1);
                if (bagt->getTweakCycleAnim(AIIndex, CurrentGrab) != kAID_Invalid) {
                    RiderAnim->play(static_cast<tAIAnimID>(bagt->getTweakCycleAnim(AIIndex, CurrentGrab)), false,
                                    -1.0f);
                    RiderAnim->getCurrentAnimSequence(kSEQR_Graft)->setTimeScale(speedScale);
                }
            } else {
                flagEventBoostPowerUp(RiderMetrix->evGrabHold(bagt->getUberName(AIIndex, CurrentGrab, secondUber)), 1);
                if (bagt->getUberCycleAnim(AIIndex, CurrentGrab, secondUber) != kAID_Invalid) {
                    RiderAnim->play(bagt->getUberCycleAnim(AIIndex, CurrentGrab, secondUber), false, -1.0f);
                    RiderAnim->getCurrentAnimSequence(kSEQR_Graft)->setTimeScale(speedScale);
                }
            }
            GrabState = kGS_TweakHold;
        } else if (RiderAnim->getCurrentAnimSequence(kSEQR_Body)->isEventSet(1) ||
                   RiderAnim->getCurrentAnimSequence(kSEQR_Body)->isEventSet(3) ||
                   RiderAnim->getCurrentAnimSequence(kSEQR_Body)->isEventSet(2)) {
            if (RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_Tweak) {
                flagEventBoostPowerUp(
                    RiderMetrix->evGrabHold(static_cast<eTrickNameGrab>(bagt->getTweakName(AIIndex, CurrentGrab))), 1);
                flagEventBoostPowerUp(
                    RiderMetrix->evReleaseGrab(static_cast<eTrickNameGrab>(bagt->getTweakName(AIIndex, CurrentGrab))),
                    1);
            } else {
                flagEventBoostPowerUp(RiderMetrix->evGrabHold(bagt->getUberName(AIIndex, CurrentGrab, secondUber)), 1);
                flagEventBoostPowerUp(RiderMetrix->evReleaseGrab(bagt->getUberName(AIIndex, CurrentGrab, secondUber)),
                                      1);
            }
            GrabState = kGS_Over;
        }
    }

    if (GrabState == kGS_TweakHold && (grab != CurrentGrab || !unknown)) {
        if (RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_Tweak) {
            flagEventBoostPowerUp(
                RiderMetrix->evReleaseGrab(static_cast<eTrickNameGrab>(bagt->getTweakName(AIIndex, CurrentGrab))), 1);
        } else {
            flagEventBoostPowerUp(RiderMetrix->evReleaseGrab(bagt->getUberName(AIIndex, CurrentGrab, secondUber)), 1);
        }
        RiderAnim->blendOutAll(kSEQR_Graft, 0.33f);
        RiderAnim->getCurrentAnimSequence(kSEQR_Body)->setTimeScale(speedScale);
        GrabState = kGS_Over;
    }

    tAIAnimCategoryID category = RiderAnim->getCurrentAnimCategory(kSEQR_Body);
    if (GrabState == kGS_Over &&
        (category == kANCAT_AirCycle || RiderAnim->getCurrentAnimSequence(kSEQR_Body)->isEventSet(3))) {
        if (category == kANCAT_Uber && unknown && grab != -1 &&
            bagt->getUberAnim(AIIndex, grab, secondUber) != kAID_Invalid) {
            CurrentGrab = grab;
            RiderAnim->blendOutAll(kSEQR_Graft, 0.33f);
            RiderAnim->play(bagt->getUberAnim(AIIndex, CurrentGrab, secondUber), true, -1.0f);
            RiderAnim->getCurrentAnimSequence(kSEQR_Body)->setTimeScale(speedScale);
            GrabState = kGS_TweakLocked;
        } else {
            GrabState = kGS_Start;
            CurrentGrab = -1;
        }
    }
    return category >= kANCAT_Grab && category <= kANCAT_Uber;
}
#endif

INCLUDE_ASM("ai/control/spincontrol", initDesSpin__12cSpinControlff);
#ifdef SKIP_ASM
void cSpinControl::initDesSpin(float flipInput, float spinInput)
{
    if (spinInput > 0.0f) {
        DesSpin = deg2rad(180.0f);
    } else if (spinInput < 0.0f) {
        DesSpin = -deg2rad(180.0f);
    } else {
        DesSpin = 0.0f;
    }
    if (flipInput > 0.0f) {
        DesFlip = deg2rad(360.0f);
    } else if (flipInput < 0.0f) {
        DesFlip = -deg2rad(360.0f);
    } else {
        DesFlip = 0.0f;
    }
    CurSpin += AirAdjSpin;
    CurFlip += AirAdjFlip;
    TrickSpin += AirAdjSpin;
    TrickFlip += AirAdjFlip;
    AirAdjSpin = 0.0f;
    AirAdjFlip = 0.0f;
}
#endif

INCLUDE_ASM("ai/control/spincontrol", checkChangeFakieAir__12cSpinControl);
#ifdef SKIP_ASM
bool cSpinControl::checkChangeFakieAir()
{
    if (isChangeFakieAir()) {
        TrickSpin = minradian(TrickSpin + EA::Math::kPi);
        TrickFlip = -TrickFlip;
        AirAdjFlip = -AirAdjFlip;
        CurFlip = -CurFlip;
        DesFlip = -DesFlip;
        RiderAnim->play((tAIAnimID)0x120, false, -1.0f);
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("ai/control/spincontrol", predictSpinSec__12cSpinControlRfT1);
#ifdef SKIP_ASM
// How long the rest of the current half spin takes (spinSec) and a whole half spin (halfSpinSec), shortened
// by a trick boost and by the rider spin attribute.
void cSpinControl::predictSpinSec(float& spinSec, float& halfSpinSec)
{
    float angle = EA::Math::fAbs(CurSpin - DesSpin);
    if (angle > deg2rad(180.0f)) {
        angle -= deg2rad(180.0f);
    }
    spinSec = angle / MaxSpinAngVel;
    halfSpinSec = deg2rad(180.0f) / MaxSpinAngVel;
    if (TrickBoostSec > 0.0f) {
        halfSpinSec *= 0.50006247f;
        spinSec *= 0.50006247f;
    }
    cBEStatInterface* stats = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat));
    float scale = 1.0f / (stats->getSpinAttrib(AIIndex, mForcedAttribLevel) * 0.50025916f + 1.0f);
    halfSpinSec *= scale;
    spinSec *= scale;
}
#endif

INCLUDE_ASM("ai/control/spincontrol", predictFlipSec__12cSpinControlRfT1);
#ifdef SKIP_ASM
// How long the rest of the current flip takes (flipSec) and a whole flip (fullFlipSec), shortened by a trick
// boost and by the rider spin attribute.
void cSpinControl::predictFlipSec(float& flipSec, float& fullFlipSec)
{
    float angle = EA::Math::fAbs(CurFlip - DesFlip);
    if (angle > deg2rad(360.0f)) {
        angle -= deg2rad(360.0f);
    }
    flipSec = angle / MaxFlipAngVel;
    fullFlipSec = deg2rad(360.0f) / MaxFlipAngVel;
    if (TrickBoostSec > 0.0f) {
        fullFlipSec *= 0.50006247f;
        flipSec *= 0.50006247f;
    }
    cBEStatInterface* stats = static_cast<cBEStatInterface*>(cBE::getBE()->getInterface(kInt_Stat));
    float scale = 1.0f / (stats->getSpinAttrib(AIIndex, mForcedAttribLevel) * 0.50025916f + 1.0f);
    fullFlipSec *= scale;
    flipSec *= scale;
}
#endif

INCLUDE_ASM("ai/control/spincontrol", isGrabHeld__C12cSpinControl);
#ifdef SKIP_ASM
bool cSpinControl::isGrabHeld() const
{
    return GrabState == 2 && RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_Grab;
}
#endif

INCLUDE_ASM("ai/control/spincontrol", isTweakHeld__C12cSpinControl);
#ifdef SKIP_ASM
bool cSpinControl::isTweakHeld() const
{
    return GrabState == 4 && RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_Tweak;
}
#endif

INCLUDE_ASM("ai/control/spincontrol", isUberHeld__C12cSpinControl);
#ifdef SKIP_ASM
bool cSpinControl::isUberHeld() const
{
    return GrabState == 4 && RiderAnim->getCurrentAnimCategory(kSEQR_Body) == kANCAT_Uber;
}
#endif

INCLUDE_ASM("ai/control/spincontrol", getFlipSpinAng__C12cSpinControlRb);
#ifdef SKIP_ASM
// The direction of the current flip and spin as an angle, taking only the sign of each. noInput is set when
// there is neither.
float cSpinControl::getFlipSpinAng(bool& noInput) const
{
    float flip = CurFlip >= 0.0f ? (CurFlip > 0.0f ? 1.0f : 0.0f) : -1.0f;
    float spin = CurSpin >= 0.0f ? (CurSpin > 0.0f ? 1.0f : 0.0f) : -1.0f;
    noInput = flip == 0.0f && spin == 0.0f;
    return noInput ? 0.0f : EA::Math::fATan2(flip, spin);
}
#endif

INCLUDE_ASM("ai/control/spincontrol", getFlipSpinInputAng__C12cSpinControlRb);
#ifdef SKIP_ASM
float cSpinControl::getFlipSpinInputAng(bool& noInput) const
{
    noInput = FlipSpinInputAng == 1e30f;
    return noInput ? 0.0f : FlipSpinInputAng;
}
#endif

INCLUDE_ASM("ai/control/spincontrol", getInvertScale__C12cSpinControl);
#ifdef SKIP_ASM
float cSpinControl::getInvertScale() const
{
    float scale = EA::Math::fAbs(minradian(CurFlip)) * (1.0f / EA::Math::kPi);
    return ((scale - 0.5f) >? 0.0f) * 2.0f; // >? because EA::Math::fMax does not match
}
#endif

INCLUDE_ASM("ai/control/spincontrol", getOffAxisScale__C12cSpinControl);
#ifdef SKIP_ASM
float cSpinControl::getOffAxisScale() const
{
    float scale = EA::Math::fAbs(minradian(CurSpin)) * (2.0f / EA::Math::kPi);
    if (scale > 1.0f) {
        scale = 2.0f - scale;
    }
    scale = (scale - 0.25f) >? 0.0f; // >? because EA::Math::fMax does not match
    return scale * (1.0f / 0.75f);
}
#endif

INCLUDE_ASM("ai/control/spincontrol", writeToReplayFrame__12cSpinControlP15cReplayFramePtr);
#ifdef SKIP_ASM
void cSpinControl::writeToReplayFrame(cReplayFramePtr* frame)
{
    frame->write(reinterpret_cast<const char*>(static_cast<cSpinControlState*>(this)), sizeof(cSpinControlState));
}
#endif

INCLUDE_ASM("ai/control/spincontrol", readFromReplayFrame__12cSpinControlP15cReplayFramePtr);
#ifdef SKIP_ASM
void cSpinControl::readFromReplayFrame(cReplayFramePtr* frame)
{
    frame->read(reinterpret_cast<char*>(static_cast<cSpinControlState*>(this)), sizeof(cSpinControlState));
}
#endif
