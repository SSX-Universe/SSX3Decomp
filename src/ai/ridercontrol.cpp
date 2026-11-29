#include "common.h"
#include "ai/rider.h"
#include "eamath.h"
#include "replay/replay.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "ai/ridermetrix.h"
#include "ai/riderhandler.h"
#include "be/beintcharacter.h"
#include "be/be.h"

INCLUDE_ASM("ai/ridercontrol", isChangeFakieGround__6cRider);

INCLUDE_ASM("ai/ridercontrol", isChangeFakieAir__6cRider);

INCLUDE_ASM("ai/ridercontrol", doChangeFakie__6cRider);
#ifdef SKIP_ASM
// Turns the rider round: flips the fakie flag, the animation heading and the ground directions, and mirrors the
// lean, brake, tilt and pivot sliders.
void cRider::doChangeFakie()
{
    IsRidingFakie = !IsRidingFakie;
    RiderAnim->changeHeadingOffset(EA::Math::kPi);
    if (IsRidingFakie) {
        RiderAnim->setHeadingOffset(EA::Math::kPi);
    } else {
        RiderAnim->setHeadingOffset(0.0f);
    }
    RiderAnim->setIsFlipped(IsRidingFakie);
    SlipDir = SlipDir * -1.0f;
    DigDir = DigDir * -1.0f;
    Lean.Value = -Lean.Value;
    Lean.Terminus = -Lean.Terminus;
    Brake.Value = -Brake.Value;
    Brake.Terminus = -Brake.Terminus;
    TiltBwd.Value = -TiltBwd.Value;
    TiltBwd.Terminus = -TiltBwd.Terminus;
    AnimLean.Value = -AnimLean.Value;
    AnimLean.Terminus = -AnimLean.Terminus;
    BoardPressPivot.Value = -BoardPressPivot.Value;
    BoardPressPivot.Terminus = -BoardPressPivot.Terminus;
}
#endif

INCLUDE_ASM("ai/ridercontrol", doRailslideModeOrientation__6cRider);

INCLUDE_ASM("ai/ridercontrol", undoRailslideModeOrientation__6cRider);

INCLUDE_ASM("ai/ridercontrol", snapAxisIncrement__6cRiderRfT1ff);
#ifdef SKIP_ASM
// Snaps a stick direction to the nearest multiple of step (radians), keeping its length; components within eps
// of zero count as zero.
void cRider::snapAxisIncrement(float& y, float& x, float step, float eps)
{
    if (EA::Math::fAbs(x) <= eps) {
        x = 0.0f;
    }
    if (EA::Math::fAbs(y) <= eps) {
        y = 0.0f;
    }
    float px = x;
    float py = y;
    float length = EA::Math::fSqrt(px * px + py * py);
    if (length == 0.0f) {
        return;
    }
    float angle = EA::Math::fATan2(py, px);
    float steps = angle / step;
    float rounded;
    if (angle < 0.0f) {
        rounded = steps + -0.5f;
    } else {
        rounded = steps + 0.5f;
    }
    float s, c;
    EA::Math::fSinCos(static_cast<int>(rounded) * step, s, c);
    x = bracket(-1.0f, c * length, 1.0f);
    y = bracket(-1.0f, s * length, 1.0f);
    if (EA::Math::fAbs(x) < 0.001f) {
        x = 0.0f;
    }
    if (EA::Math::fAbs(y) < 0.001f) {
        y = 0.0f;
    }
}
#endif

INCLUDE_ASM("ai/ridercontrol", getStartGateKneeOffset__6cRider);
#ifdef SKIP_ASM
// How far the rider crouches at the start gate, from the character's scale.
float cRider::getStartGateKneeOffset()
{
    cBECharacterInterface* character = static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
    return character->getScale(AIIndex) * -90.0f + 75.0f;
}
#endif

INCLUDE_ASM("ai/ridercontrol", getStartGateHorizOffset__6cRider);
#ifdef SKIP_ASM
float cRider::getStartGateHorizOffset()
{
    cBECharacterInterface* character = static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
    return character->getScale(AIIndex) * 90.0f - 90.0f;
}
#endif

INCLUDE_ASM("ai/ridercontrol", checkForReaction__6cRider);

INCLUDE_ASM("ai/ridercontrol", checkForProximityAction__6cRider);

INCLUDE_ASM("ai/ridercontrol", checkForReset__6cRiderb10eAutoReset);
#ifdef SKIP_ASM
// Starts a reset (forced, or for an automatic reason); false when there is nothing to do.
bool cRider::checkForReset(bool force, eAutoReset reason)
{
    if (force || reason != eAR_None) {
        SpeedBoostSec = 0.0f;
        TrickBoostSec = 0.0f;
        if (reason == eAR_ResetSurface || reason == eAR_Scripted) {
            RiderMetrix->evAutoResetSurface();
        }
        RiderHandler->setIsAutoReset(reason != eAR_None);
        setControlState(CS_Reset);
        setMotionState(MS_Static);
        cAudioInterface::bxAudio()->PlayerResetEvent(this);
        SSXApp->getGame()->getReplay()->eventReset(AIIndex);
        return true;
    }
    return false;
}
#endif

