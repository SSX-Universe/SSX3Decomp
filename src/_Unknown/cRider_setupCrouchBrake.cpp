#include "common.h"
#include "eamath.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cRider_setupCrouchBrake", setupCrouchBrake__6cRiderff);
#ifdef SKIP_ASM
// Crouching and braking exclude each other: one slider must be back at 0 before the other moves.
void cRider::setupCrouchBrake(float crouch, float brake)
{
    if (crouch > 0.0f && Brake.Value != 0.0f) {
        Brake.RateSlide(0.0f, 0.041662414f);
        return;
    }
    if (brake > 0.0f && Crouch.Value != 0.0f) {
        Crouch.RateSlide(0.0f, 0.10000183f);
        return;
    }
    if (crouch > 0.0f && Brake.Value != 0.0f) {
        crouch = 0.0f;
    }
    float distance = EA::Math::fAbs(crouch - Crouch.Value);
    float rate = distance >= 0.1f ? distance * 0.10000183f : 0.010000183f;
    Crouch.RateSlide(crouch, rate);

    if (brake > 0.0f && (Crouch.Value > 0.0f || Velocity * SlipDir < 0.0f)) {
        brake = 0.0f;
    }
    if ((EA::Math::fAbs(Brake.Value) <= 0.1f && Lean.Value < 0.0f) || (Brake.Value < -0.1f && Lean.Value < 0.1f)) {
        brake = -brake;
    }
    Brake.RateSlide(brake, bracket(0.1f, EA::Math::fAbs(brake - Brake.Value), 1.0f) * 0.041662414f);
}
#endif
