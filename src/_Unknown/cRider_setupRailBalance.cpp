#include "common.h"
#include "eamath.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cRider_setupRailBalance", setupRailBalance__6cRiderf);
#ifdef SKIP_ASM
// The slide speed grows with the distance to the new balance.
void cRider::setupRailBalance(float balance)
{
    float speed = bracket(0.1f, 7.0f * EA::Math::fAbs(balance - RailBalance.Value), 8.0f);
    RailBalance.RateSlide(balance, speed * (1.0f / 60.0f));
}
#endif
